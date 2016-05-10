// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "platform/host/curl_httpc.h"

#include <assert.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <curl/curl.h>

#include "iota/status.h"

typedef struct {
  IotaHttpClientProvider iota_provider;
  CURLM* curl;
  IotaHttpClientRequest* first_request;
} CurlHttpClientProvider;

struct IotaHttpClientRequest_ {
  CURL* curl_handle;
  struct curl_slist* slist;
  IotaHttpClientResponse* response;
  IotaHttpClientError* error;
  // A copy of the post-data.
  char* post_data;
  void* user_data;
  IotaHttpClientResponseCallback response_callback;
  IotaHttpClientResponseCallback stream_response_callback;
  IotaHttpClientRequest* next;
};

static size_t write_header_data_(char* contents,
                                 size_t size,
                                 size_t nmemb,
                                 void* userp) {
  size_t realsize = size * nmemb;
  IotaHttpClientResponse* response = (IotaHttpClientResponse*)userp;

  memcpy(&(response->headers[response->headers_size]), contents, realsize);
  response->headers_size += realsize;
  response->headers[response->headers_size] = 0;

  return realsize;
}

static size_t write_response_data_(void* contents,
                                   size_t size,
                                   size_t nmemb,
                                   void* userp) {
  IotaHttpClientRequest* request = (IotaHttpClientRequest*)userp;
  IotaHttpClientResponse* response = request->response;

  size_t realsize = size * nmemb;
  if (realsize > IOTA_HTTP_MAX_DATA_LENGTH - response->data_size) {
    fprintf(stderr,
            "Response data size %d is larger than remaining buffer space %d\n",
            realsize > IOTA_HTTP_MAX_DATA_LENGTH - response->data_size);
    return 0;  // Returning this will cause a CURLE_WRITE_ERROR.
  }

  // TODO(mcolagrosso): Grow receive buffer in a sane fashion.
  memcpy(&(response->data[response->data_size]), contents, realsize);
  response->data_size += realsize;
  response->data[response->data_size] = 0;

  if (request->stream_response_callback != NULL) {
    size_t bytes_processed = request->stream_response_callback(
        response, request->error, request->user_data);
    if (bytes_processed > 0) {
      if (bytes_processed > response->data_size) {
        fprintf(stderr,
                "bytes_processed too large. bytes_processed > "
                "response->data_size: %d > %d\n",
                bytes_processed > response->data_size);
        return realsize;
      }

      // Remove the bytes already processed by the the callback and left-shift
      // the remaining.
      memmove(response->data, &response->data[bytes_processed],
              bytes_processed);
      response->data_size -= bytes_processed;
      response->data[response->data_size] = 0;
    }
  }

  return realsize;
}

static IotaHttpClientRequest* create_request_(
    IotaHttpClientProvider* iota_provider,
    IotaHttpMethod method,
    const char* url,
    const char* data) {
  CurlHttpClientProvider* provider = (CurlHttpClientProvider*)iota_provider;

  IotaHttpClientRequest* request =
      (IotaHttpClientRequest*)malloc(sizeof(IotaHttpClientRequest));
  IotaHttpClientResponse* response =
      (IotaHttpClientResponse*)malloc(sizeof(IotaHttpClientResponse));
  *response = (IotaHttpClientResponse){};
  IotaHttpClientError* error =
      (IotaHttpClientError*)malloc(sizeof(IotaHttpClientError));
  *error = (IotaHttpClientError){};
  *request = (IotaHttpClientRequest){
      .curl_handle = curl_easy_init(),
      .slist = NULL,
      .response = response,
      .error = error,
      .post_data = (data != NULL ? strdup(data) : NULL),
      .user_data = NULL,
      .stream_response_callback = NULL,
      .next = provider->first_request,
  };

  provider->first_request = request;

  switch (method) {
    case kIotaHttpMethodGet:
      curl_easy_setopt(request->curl_handle, CURLOPT_HTTPGET, 1L);
      break;
    case kIotaHttpMethodPost:
      curl_easy_setopt(request->curl_handle, CURLOPT_HTTPPOST, 1L);
      break;
    case kIotaHttpMethodPut:
      curl_easy_setopt(request->curl_handle, CURLOPT_CUSTOMREQUEST, "PUT");
      break;
    case kIotaHttpMethodPatch:
      curl_easy_setopt(request->curl_handle, CURLOPT_CUSTOMREQUEST, "PATCH");
      break;
  }

  curl_easy_setopt(request->curl_handle, CURLOPT_URL, url);

  if ((data && strlen(data)) || method == kIotaHttpMethodPost) {
    curl_easy_setopt(request->curl_handle, CURLOPT_POSTFIELDS,
                     request->post_data);
  }

  curl_easy_setopt(request->curl_handle, CURLOPT_WRITEFUNCTION,
                   &write_response_data_);
  curl_easy_setopt(request->curl_handle, CURLOPT_WRITEDATA, request);

  curl_easy_setopt(request->curl_handle, CURLOPT_HEADERFUNCTION,
                   &write_header_data_);
  curl_easy_setopt(request->curl_handle, CURLOPT_HEADERDATA, request->response);

  curl_easy_setopt(request->curl_handle, CURLOPT_PRIVATE, (void*)request);

  return request;
}

static IotaStatus add_request_header_(const IotaHttpClientProvider* provider,
                                      IotaHttpClientRequest* request,
                                      const char* name,
                                      const char* value) {
  if (strlen(name) + strlen(value) > IOTA_HTTP_MAX_HEADER_LENGTH) {
    return kIotaStatusHttpClientHeaderTooLong;
  }

  char header_line[IOTA_HTTP_MAX_HEADER_LENGTH];
  memset(header_line, 0, IOTA_HTTP_MAX_HEADER_LENGTH);
  strncpy(header_line, name, sizeof(header_line));
  strncat(header_line, ": ", 2);
  strncat(header_line, value, sizeof(header_line) - strlen(header_line) - 1);

  request->slist = curl_slist_append(request->slist, header_line);
  if (request->slist == NULL) {
    return kIotaStatusHttpClientHeaderListAppendFailed;
  }

  CURLcode res = curl_easy_setopt(request->curl_handle, CURLOPT_HTTPHEADER,
                                  request->slist);
  if (res != CURLE_OK) {
    return kIotaStatusHttpClientAddHeaderSetFailed;
  }

  return kIotaStatusSuccess;
}

static IotaStatus set_stream_response_callback_(
    const IotaHttpClientProvider* provider,
    IotaHttpClientRequest* request,
    IotaHttpClientResponseCallback stream_response_callback) {
  request->stream_response_callback = stream_response_callback;
  return kIotaStatusSuccess;
}

static void release_request_(IotaHttpClientProvider* iota_provider,
                             IotaHttpClientRequest* request) {
  CurlHttpClientProvider* provider = (CurlHttpClientProvider*)iota_provider;

  curl_easy_cleanup(request->curl_handle);
  if (request->slist != NULL) {
    curl_slist_free_all(request->slist);
  }
  if (request->response != NULL) {
    free(request->response);
  }
  if (request->error != NULL) {
    free(request->error);
  }
  if (request->post_data != NULL) {
    free(request->post_data);
  }

  // Update the request linked list.
  if (provider->first_request == request) {
    provider->first_request = request->next;
  } else {
    for (IotaHttpClientRequest* r = provider->first_request; r != NULL;
         r = r->next) {
      if (r->next == request) {
        r->next = request->next;
        break;
      }
    }
  }

  free(request);
}

static void complete_request_(IotaHttpClientProvider* iota_provider,
                              IotaHttpClientRequest* request) {
  CurlHttpClientProvider* provider = (CurlHttpClientProvider*)iota_provider;

  long curl_response_status_code;
  curl_easy_getinfo(request->curl_handle, CURLINFO_RESPONSE_CODE,
                    &curl_response_status_code);
  request->response->status_code = curl_response_status_code;

  if (request->response_callback != NULL) {
    request->response_callback(request->response, request->error,
                               request->user_data);
  }
  // Cleanup the linked list.
  if (provider->first_request == request) {
    provider->first_request = request->next;
  } else {
    for (IotaHttpClientRequest* r = provider->first_request; r != NULL;
         r = r->next) {
      if (r->next == request) {
        r->next = request->next;
        break;
      }
    }
  }
  release_request_(iota_provider, request);
}

static void send_request_(IotaHttpClientProvider* provider,
                          IotaHttpClientRequest* request,
                          IotaHttpClientResponseCallback response_callback,
                          void* user_data) {
  CurlHttpClientProvider* curl_provider = (CurlHttpClientProvider*)provider;

  request->user_data = user_data;
  request->response_callback = response_callback;

  CURLMcode res =
      curl_multi_add_handle(curl_provider->curl, request->curl_handle);
  if (res != CURLM_OK) {
    // TODO(mcolagrosso): Handle errors and populate error struct.
    fprintf(stderr, "curl error: %s", curl_easy_strerror(res));
    release_request_(provider, request);
  }
}

static void destroy_(IotaHttpClientProvider* iota_provider) {
  CurlHttpClientProvider* provider = (CurlHttpClientProvider*)iota_provider;

  // Clean up outstanding requests.
  IotaHttpClientRequest* req = provider->first_request;
  while (req != NULL) {
    IotaHttpClientRequest* cur = req;
    req = req->next;
    curl_multi_remove_handle(provider->curl, cur->curl_handle);
    release_request_(iota_provider, cur);
  }

  curl_multi_cleanup(provider->curl);
  free(provider);
}

IotaHttpClientProvider* curl_iota_httpc_create() {
  curl_global_init(CURL_GLOBAL_ALL);

  CurlHttpClientProvider* provider =
      (CurlHttpClientProvider*)malloc(sizeof(CurlHttpClientProvider));

  *provider = (CurlHttpClientProvider){
      .curl = curl_multi_init(),
      .iota_provider =
          (IotaHttpClientProvider){
              .create_request = &create_request_,
              .add_request_header = &add_request_header_,
              .set_stream_response_callback = &set_stream_response_callback_,
              .send_request = &send_request_,
              .release_request = &release_request_,
              .destroy = &destroy_,
          },
  };

  assert(provider->curl != NULL);

  return (IotaHttpClientProvider*)provider;
}

void curl_iota_httpc_execute(IotaHttpClientProvider* provider, int timeout_ms) {
  CurlHttpClientProvider* curl_provider = (CurlHttpClientProvider*)provider;

  int numfds = 0;

  // TODO(jmccullough): What to do with wait failures?
  curl_multi_wait(curl_provider->curl, NULL, 0, timeout_ms, &numfds);

  if (numfds == 0) {
    usleep(timeout_ms * 1000);
  }

  int running_handles = 0;
  curl_multi_perform(curl_provider->curl, &running_handles);

  // Complete transfers.
  struct CURLMsg* m = NULL;
  do {
    int msgq = 0;
    m = curl_multi_info_read(curl_provider->curl, &msgq);
    if (m && (m->msg == CURLMSG_DONE)) {
      CURL* e = m->easy_handle;
      IotaHttpClientRequest* request;
      // TODO(jmccullough): what to do in case of failures?
      curl_easy_getinfo(e, CURLINFO_PRIVATE, (char**)&request);
      curl_multi_remove_handle(curl_provider->curl, e);
      complete_request_(provider, request);
    }
  } while (m != NULL);
}
