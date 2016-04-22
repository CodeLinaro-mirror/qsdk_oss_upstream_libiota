// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "platform/host/curl_httpc.h"

#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>

#include "iota/status.h"

typedef struct { IotaHttpClientProvider iota_provider; } CurlHttpClientProvider;

struct IotaHttpClientRequest_ {
  CURL* curl;
  struct curl_slist* slist;
  IotaHttpClientResponse* response;
  IotaHttpClientError* error;
  void* user_data;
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
  size_t realsize = size * nmemb;
  IotaHttpClientResponse* response = (IotaHttpClientResponse*)userp;

  // TODO(mcolagrosso): Grow receive buffer in a sane fashion.
  memcpy(&(response->data[response->data_size]), contents, realsize);
  response->data_size += realsize;
  response->data[response->data_size] = 0;

  return realsize;
}

static IotaHttpClientRequest* create_request_(
    const IotaHttpClientProvider* provider,
    IotaHttpMethod method,
    const char* url,
    const char* data) {
  IotaHttpClientRequest* request =
      (IotaHttpClientRequest*)malloc(sizeof(IotaHttpClientRequest));
  IotaHttpClientResponse* response =
      (IotaHttpClientResponse*)malloc(sizeof(IotaHttpClientResponse));
  *response = (IotaHttpClientResponse){};
  IotaHttpClientError* error =
      (IotaHttpClientError*)malloc(sizeof(IotaHttpClientError));
  *error = (IotaHttpClientError){};
  *request = (IotaHttpClientRequest){
      .curl = curl_easy_init(),
      .slist = NULL,
      .response = response,
      .error = error,
  };

  switch (method) {
    case kIotaHttpMethodGet:
      curl_easy_setopt(request->curl, CURLOPT_HTTPGET, 1L);
      break;
    case kIotaHttpMethodPost:
      curl_easy_setopt(request->curl, CURLOPT_HTTPPOST, 1L);
      break;
    case kIotaHttpMethodPut:
      curl_easy_setopt(request->curl, CURLOPT_CUSTOMREQUEST, "PUT");
      break;
    case kIotaHttpMethodPatch:
      curl_easy_setopt(request->curl, CURLOPT_CUSTOMREQUEST, "PATCH");
      break;
  }

  curl_easy_setopt(request->curl, CURLOPT_URL, url);

  if ((data && strlen(data)) || method == kIotaHttpMethodPost) {
    curl_easy_setopt(request->curl, CURLOPT_POSTFIELDS, data);
  }

  curl_easy_setopt(request->curl, CURLOPT_WRITEFUNCTION, &write_response_data_);
  curl_easy_setopt(request->curl, CURLOPT_WRITEDATA, request->response);

  curl_easy_setopt(request->curl, CURLOPT_HEADERFUNCTION, &write_header_data_);
  curl_easy_setopt(request->curl, CURLOPT_HEADERDATA, request->response);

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

  CURLcode res =
      curl_easy_setopt(request->curl, CURLOPT_HTTPHEADER, request->slist);
  if (res != CURLE_OK) {
    return kIotaStatusHttpClientAddHeaderSetFailed;
  }

  return kIotaStatusSuccess;
}

static void send_request_(IotaHttpClientProvider* provider,
                          IotaHttpClientRequest* request,
                          IotaHttpClientResponseCallback response_callback,
                          void* user_data) {
  CURLcode res = curl_easy_perform(request->curl);

  if (res != CURLE_OK) {
    // TODO(mcolagrosso): Handle errors and populate error struct.
    fprintf(stderr, "curl error: %s", curl_easy_strerror(res));
  }

  curl_easy_getinfo(request->curl, CURLINFO_RESPONSE_CODE,
                    &request->response->status_code);
  response_callback(request->response, request->error, user_data);
  curl_easy_cleanup(request->curl);
  if (request->slist) {
    curl_slist_free_all(request->slist);
  }
  free(request);
}

static void destroy_(const IotaHttpClientProvider* iota_provider) {
  CurlHttpClientProvider* provider = (CurlHttpClientProvider*)iota_provider;
  free(provider);
}

IotaHttpClientProvider* curl_iota_httpc_create() {
  CurlHttpClientProvider* provider =
      (CurlHttpClientProvider*)malloc(sizeof(CurlHttpClientProvider));

  *provider = (CurlHttpClientProvider){
      .iota_provider =
          (IotaHttpClientProvider){
              .create_request = &create_request_,
              .add_request_header = &add_request_header_,
              .send_request = &send_request_,
              .destroy = &destroy_,
          },
  };

  curl_global_init(CURL_GLOBAL_ALL);

  return (IotaHttpClientProvider*)provider;
}
