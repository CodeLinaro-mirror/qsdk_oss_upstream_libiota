// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "platform/mw302/mw_httpc.h"

#include <assert.h>
#include <string.h>
#include <wm_os.h>
#include <wmstdio.h>

#include <httpc.h>

#include "iota/alloc.h"
#include "iota/status.h"

static const char kLogger[] = "iota-httpc";

typedef struct {
  IotaHttpClientProvider iota_provider;
  IotaHttpClientRequest* first_request;
  bool is_connected;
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

static void release_request_(IotaHttpClientProvider* provider,
                             IotaHttpClientRequest* request);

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

  IotaHttpClientError* error =
      (IotaHttpClientError*)IOTA_ALLOC(sizeof(IotaHttpClientError));
  *error = (IotaHttpClientError){};

  IotaHttpClientRequest* request =
      (IotaHttpClientRequest*)IOTA_ALLOC(sizeof(IotaHttpClientRequest));
  *request = (IotaHttpClientRequest){
      .response = iota_httpc_response_create(),
      .error = error,
      .url = strdup(url),
      .post_data = (data == NULL ? NULL : strdup(data)),
      .user_data = NULL,
      .stream_response_callback = NULL,
      .next = mw_httpc->first_request,
  };

  // TODO(jmccullough): Cache sessions?
  // TODO(jmccullough): stopship -- certs.
  int ret = http_open_session(&request->handle, url, NULL);
  if (ret < 0) {
    // Truncated url to cope with wmlogs max output length.
    wmlog_e(kLogger, "open_session failed rv=%d url=%.70s", ret, url);
    request->response->status_code = 504;
    request->is_error = true;
  }

  if (!request->is_error) {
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
        wmlog_e(kLogger, "unknown method %d\r\n", method);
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
      request->response->status_code = 504;
      request->is_error = true;
    }
  }

  if (!mw_httpc->is_connected) {
    request->response->status_code = 504;
    request->is_error = true;
  }

  mw_httpc->first_request = request;
  return request;
}

static IotaStatus add_request_header_(const IotaHttpClientProvider* provider,
                                      IotaHttpClientRequest* request,
                                      const char* name,
                                      const char* value) {
  // Only attempt to add the header if the session is valid.
  if (request->handle &&
      (http_add_header(request->handle, &request->req, name, value) < 0)) {
    return kIotaStatusHttpClientHeaderListAppendFailed;
  }
  return kIotaStatusSuccess;
}

static uint16_t get_request_id_(const IotaHttpClientProvider* provider,
                                IotaHttpClientRequest* request) {
  return request->response->request_id;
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

  char* buf;
  size_t remaining_buf;
  iota_buffer_get_remaining_bytes(&response->data_buf, (uint8_t**)&buf,
                                  &remaining_buf);

  // No space remaining.
  if (remaining_buf <= 0) {
    response->truncated = true;
    request->is_complete = true;
    return;
  }

  int ret = http_read_content(request->handle, buf, remaining_buf);

  if (ret < 0) {
    request->is_error = true;
    return;
  }

  if (ret > 0) {
    iota_buffer_set_length(&response->data_buf,
                           iota_buffer_get_length(&response->data_buf) + ret);
    if (request->stream_response_callback != NULL) {
      size_t consumed = request->stream_response_callback(
          response, request->error, request->user_data);
      iota_buffer_consume(&response->data_buf, consumed);
    }
  }

  if (ret == 0 || (request->resp->content_length_field_present &&
                   (request->resp->content_length ==
                    iota_buffer_get_length(&response->data_buf)))) {
    request->is_complete = true;
  }
}

void release_sdk_handles_from_request_(IotaHttpClientRequest* request) {
  // http_close_session releases the sdk resources and zeros the handle.
  if (request->handle) {
    http_close_session(&request->handle);
  }
}

void release_request_(IotaHttpClientProvider* provider,
                      IotaHttpClientRequest* request) {
  release_sdk_handles_from_request_(request);

  IOTA_FREE(request->url);
  IOTA_FREE(request->post_data);
  IOTA_FREE(request->error);
  iota_httpc_response_destroy(request->response);
  remove_request_from_list_((MwHttpClientProvider*)provider, request);
  IOTA_FREE(request);
}

static void send_request_(IotaHttpClientProvider* provider,
                          IotaHttpClientRequest* request,
                          IotaHttpClientResponseCallback response_callback,
                          void* user_data) {
  request->final_callback = response_callback;
  request->user_data = user_data;

  if (request->is_error) {
    return;
  }

  if (http_send_request(request->handle, &request->req) < 0) {
    request->is_error = true;
  }
}

static void set_connected_(IotaHttpClientProvider* provider,
                           bool is_connected) {
  MwHttpClientProvider* mw_httpc = (MwHttpClientProvider*)provider;
  if (is_connected != mw_httpc->is_connected) {
    mw_httpc->is_connected = is_connected;
    IotaHttpClientRequest* req = mw_httpc->first_request;
    while (req != NULL) {
      req->is_error = true;
      req = req->next;
    }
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
  IOTA_FREE(mw_httpc);
}

IotaHttpClientProvider* mw_iota_httpc_create() {
  MwHttpClientProvider* provider =
      (MwHttpClientProvider*)IOTA_ALLOC(sizeof(MwHttpClientProvider));

  *provider = (MwHttpClientProvider){
      .iota_provider =
          (IotaHttpClientProvider){
              .create_request = &create_request_,
              .add_request_header = &add_request_header_,
              .get_request_id = &get_request_id_,
              .set_stream_response_callback = &set_stream_response_callback_,
              .send_request = &send_request_,
              .release_request = &release_request_,
              .set_connected = &set_connected_,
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
    if (s < 0) {
      req->is_error = true;
      continue;
    }
    FD_SET(s, &read_fds);
    if (max_fd < s) {
      max_fd = s;
    }
  }

  struct timeval timeout = {.tv_usec = wait_ms * 1000};
  int rv = select(max_fd + 1, &read_fds, NULL, NULL, &timeout);

  if (rv < 0) {
    // TODO(jmccullough): Error behavior for < 0?
    return;
  }

  // Keep a pointer to the next element so that we can easily remove elements.
  IotaHttpClientRequest* next = mw_httpc->first_request;
  while (next != NULL) {
    IotaHttpClientRequest* req = next;
    next = next->next;

    int s = http_get_sockfd_from_handle(req->handle);
    // Data available, or the request has failed for some reason.
    if (s >= 0 && FD_ISSET(s, &read_fds)) {
      read_from_request_(req);
    }
    if (is_request_complete_(req)) {
      release_sdk_handles_from_request_(req);
      if (req->final_callback != NULL) {
        req->final_callback(req->response, req->error, req->user_data);
      }
      release_request_(provider, req);
    }
  }
}
