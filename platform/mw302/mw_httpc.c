// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "platform/mw302/mw_httpc.h"

#include <assert.h>
#include <stdlib.h>
#include <string.h>
#include <wm_os.h>

#include <httpc.h>

#include "iota/status.h"

typedef struct {
  IotaHttpClientProvider iota_provider;
  IotaHttpClientRequest* first_request;
} MwHttpClientProvider;

struct IotaHttpClientRequest_ {
  http_session_t handle;
  http_req_t req;
  http_resp_t* resp;

  char* url;
  char* post_data;

  bool is_complete;
  bool is_error;

  IotaHttpClientResponse* response;
  IotaHttpClientError* error;
  void* user_data;
  IotaHttpClientResponseCallback stream_response_callback;
  IotaHttpClientResponseCallback final_callback;
  IotaHttpClientRequest* next;
};

static void remove_request_from_list_(MwHttpClientProvider* provider,
                                      IotaHttpClientRequest* request) {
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
}

static IotaHttpClientRequest* create_request_(IotaHttpClientProvider* provider,
                                              IotaHttpMethod method,
                                              const char* url,
                                              const char* data) {
  MwHttpClientProvider* mw_httpc = (MwHttpClientProvider*)provider;

  IotaHttpClientResponse* response =
      (IotaHttpClientResponse*)malloc(sizeof(IotaHttpClientResponse));
  *response = (IotaHttpClientResponse){};

  IotaHttpClientError* error =
      (IotaHttpClientError*)malloc(sizeof(IotaHttpClientError));
  *error = (IotaHttpClientError){};

  IotaHttpClientRequest* request =
      (IotaHttpClientRequest*)malloc(sizeof(IotaHttpClientRequest));
  *request = (IotaHttpClientRequest){
      .response = response,
      .error = error,
      .url = strdup(url),
      .post_data = (data == NULL ? NULL : strdup(data)),
      .user_data = NULL,
      .stream_response_callback = NULL,
      .next = mw_httpc->first_request,
  };

  mw_httpc->first_request = request;

  // TODO(jmccullough): Cache sessions?
  // TODO(jmccullough): stopship -- certs.
  // TODO(jmccullough): Move to send?
  int ret = http_open_session(&request->handle, url, NULL);
  if (ret < 0) {
    assert(false);
  }

  switch (method) {
    case kIotaHttpMethodGet:
      request->req.type = HTTP_GET;
      break;
    case kIotaHttpMethodPut:
      request->req.type = HTTP_PUT;
      break;
    case kIotaHttpMethodPost:
      request->req.type = HTTP_POST;
      break;
    case kIotaHttpMethodPatch:
      request->req.type = HTTP_PATCH;
      break;
    default:
      assert(false);
      return NULL;
  }

  request->req.version = HTTP_VER_1_0;
  request->req.resource = request->url;
  request->req.content = request->post_data;
  request->req.content_len =
      (request->post_data != NULL ? strlen(request->post_data) : 0);

  // TODO(jmccullough): use custom json flag here?
  ret = http_prepare_req(request->handle, &request->req, 0);
  if (ret < 0) {
    assert(false);
  }

  return request;
}

static IotaStatus add_request_header_(const IotaHttpClientProvider* provider,
                                      IotaHttpClientRequest* request,
                                      const char* name,
                                      const char* value) {
  if (http_add_header(request->handle, &request->req, name, value) < 0) {
    return kIotaStatusHttpClientHeaderListAppendFailed;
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

static bool is_request_complete_(IotaHttpClientRequest* request) {
  return request->is_complete || request->is_error;
}

static void read_from_request_(IotaHttpClientRequest* request) {
  if (request->resp == NULL) {
    if (http_get_response_hdr(request->handle, &request->resp) < 0) {
      // TODO(jmccullough): Fail the request.
      return;
    }
    request->response->status_code = request->resp->status_code;
    // TODO(jmccullough): stopship headers.
  }

  IotaHttpClientResponse* response = request->response;
  int remaining = response->data_size - sizeof(response->data);

  if (remaining <= 0) {
    // TODO(jmccullough): pants.
  }

  int ret = http_read_content(request->handle,
                              response->data + response->data_size, remaining);

  if (ret < 0) {
    request->is_error = true;
    return;
  }

  if (ret == 0) {
    request->is_complete = true;
  }

  if (ret > 0) {
    // TODO(jmccullough): Factor this logic out.
    request->response->data_size += ret;
    if (request->stream_response_callback != NULL) {
      int consumed = request->stream_response_callback(response, request->error,
                                                       request->user_data);
      memmove(response->data, response->data + consumed,
              response->data_size - consumed);
      response->data_size -= consumed;
    }
  }
}

static void release_request_(IotaHttpClientProvider* provider,
                             IotaHttpClientRequest* request) {
  http_close_session(&request->handle);
  free(request->url);
  free(request->post_data);
  free(request->response);
  free(request->error);
  remove_request_from_list_((MwHttpClientProvider*)provider, request);
  free(request);
}

static void send_request_(IotaHttpClientProvider* provider,
                          IotaHttpClientRequest* request,
                          IotaHttpClientResponseCallback response_callback,
                          void* user_data) {
  if (http_send_request(request->handle, &request->req) < 0) {
    request->is_error = true;
  }
}

static void destroy_(IotaHttpClientProvider* provider) {
  MwHttpClientProvider* mw_httpc = (MwHttpClientProvider*)provider;

  IotaHttpClientRequest* req = mw_httpc->first_request;
  while (req != NULL) {
    IotaHttpClientRequest* cur = req;
    req = req->next;
    release_request_(provider, cur);
  }
  free(provider);
}

IotaHttpClientProvider* mw_iota_httpc_create() {
  MwHttpClientProvider* provider =
      (MwHttpClientProvider*)malloc(sizeof(MwHttpClientProvider));

  *provider = (MwHttpClientProvider){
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

  return (IotaHttpClientProvider*)provider;
}

void mw_iota_httpc_run_once(IotaHttpClientProvider* provider, int wait_ms) {
  MwHttpClientProvider* mw_httpc = (MwHttpClientProvider*)provider;

  if (mw_httpc->first_request == NULL) {
    // Avoid busy-spinning if no work is present.
    // All requests are initiated from elsewhere in the daemon loop.
    os_thread_sleep(os_msec_to_ticks(wait_ms));
    return;
  }

  fd_set read_fds;
  FD_ZERO(&read_fds);

  int max_fd = -1;
  for (IotaHttpClientRequest* req = mw_httpc->first_request; req != NULL;
       req = req->next) {
    int s = http_get_sockfd_from_handle(req->handle);
    FD_SET(s, &read_fds);
    if (max_fd < s) {
      max_fd = s;
    }
  }

  struct timeval timeout = {.tv_usec = wait_ms * 1000};

  int rv = select(max_fd + 1, &read_fds, NULL, NULL, &timeout);

  if (rv <= 0) {
    // TODO(jmccullough): Error behavior for < 0?
    return;
  }

  IotaHttpClientRequest* prev = NULL;
  for (IotaHttpClientRequest* req = mw_httpc->first_request; req != NULL;) {
    int s = http_get_sockfd_from_handle(req->handle);
    // Data available, or the request has failed for some reason.
    if (FD_ISSET(s, &read_fds) || is_request_complete_(req)) {
      // XXX Do read and stuff.
      read_from_request_(req);

      if (is_request_complete_(req)) {
        // Update the linked list and outer pointers.
        if (prev != NULL) {
          prev->next = req->next;
        } else {
          mw_httpc->first_request = req->next;
        }

        if (req->final_callback != NULL) {
          req->final_callback(req->response, req->error, req->user_data);
        }

        IotaHttpClientRequest* cur = req;
        req = req->next;
        release_request_(provider, cur);
        continue;
      }
    }
    prev = req;
    req = req->next;
  }
}
