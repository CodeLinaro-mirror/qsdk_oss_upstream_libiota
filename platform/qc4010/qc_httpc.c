/*
 * Copyright 2016 Google Inc.
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *      http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include "platform/qc4010/qc_httpc.h"

#include "qcom/basetypes.h"
#include "qcom/qcom_common.h"
#include "qcom/qcom_network.h"
#include "qcom/qcom_ssl.h"
#include "qcom/socket_api.h"
#include "malloc_api.h"

#include "iota/alloc.h"
#include "iota/status.h"
#include "platform/qc4010/qc_log.h"

// SSL port.
static A_UINT8* qc_iota_http_port = (A_UINT8*)"443";

//TODO(borthakur): Remove this global variable once artificial delay between
// back to back connects start to work.
time_t g_last_disconnect_ts = 0;

struct IotaQcRequest_ {
  IotaHttpClientResponse* response;
  void* user_data;
  IotaHttpClientResponseCallback stream_response_callback;
  IotaHttpClientResponseCallback final_callback;
  char hostname[128];  // TODO(borthakur): Check whether 128 bytes are
                       // sufficient for hostname.
  A_UINT8* path;
  bool is_response_ready;
};

typedef struct IotaQcRequest_ IotaQcRequest;

typedef struct {
  IotaHttpClientProvider iota_provider;
  bool is_wifi_connected;
  bool is_http_connected;
  SSL_CTX* ssl_ctx;
  IotaQcRequest request;
  // TODO(borthakur): Investigate how to remove this double buffer usage.
  // QC SDK uses the buffer that is passed to it for storing data in a special
  // format and hence cannot be directly passed back to the iota code as
  // response.
  A_UINT8 response_buffer[IOTA_HTTP_MAX_DATA_LENGTH];

} QcHttpClientProvider;

// Structure of the QC HTTP response body.
typedef struct http_rsp_cont {
  struct http_rsp_cont* next;
  A_UINT32 flag;
  A_UINT32 totalLen;
  A_UINT32 length;
  A_UINT8 data[1];
} QcHttpResponse;

// Extracts the hostname from url and start index of the path.
// Size provides the length in bytes of the hostname buffer.
static bool extract_hostname_path_(const char* url,
                                   char* hostname,
                                   size_t size,
                                   int* path_start_index) {
  int scheme_length = 0;
  int hostname_length = 0;

  // Locate http or https prefix.
  if (strncmp(url, "http://", 7) == 0) {
    scheme_length = 7;
  } else if (strncmp(url, "https://", 8) == 0) {
    scheme_length = 8;
  } else {
    QC_IOTA_LOG("Unsupported scheme");
    return false;
  }

  // Locate the first '/' after the scheme.
  // TODO(borthakur): If present, extract destination port from the url before
  // the '/'
  char* slash = strchr(url + scheme_length, '/');
  if (slash == NULL) {
    hostname_length = strlen(url + scheme_length);
  } else {
    hostname_length = slash - (url + scheme_length);
  }

  if (hostname_length >= size) {
    QC_IOTA_LOG("hostname too long");
    return false;
  }

  strncpy(hostname, url + scheme_length, hostname_length);
  hostname[hostname_length] = '\0';

  *path_start_index = scheme_length + hostname_length + 1;

  return true;
}

// Parses the http response buffer and fills in the iota response structure.
// TODO(borthakur): Response parsing code to be deciphered and cleaned up.
static bool handle_response_(QcHttpClientProvider* qc_httpc) {
  HTTPC_RESPONSE* response = (HTTPC_RESPONSE*)qc_httpc->response_buffer;
  qc_httpc->request.response->status_code = response->resp_code;
  QC_IOTA_LOG("Response length:%d code:%d ", response->length,
              response->resp_code);

  if (response->more) {
    QC_IOTA_LOG("Processing more response payloads");

    if (response->length != 4) {
      QC_IOTA_LOG("rsp length is not matched with the requirement");
      return false;
    }

    QcHttpResponse** http_rsp_head =
        (QcHttpResponse**)(*(A_UINT32*)(response->data));
    QcHttpResponse* current = *http_rsp_head;
    QcHttpResponse* prev = NULL;

    while (current) {
      if (current->data) {
        // TODO(borthakur): move this result buffer to httpc->request.response
        // to avoid double buffering and copy.
        iota_buffer_append(&qc_httpc->request.response->data_buf, current->data,
                           current->length);

        for (int i = 0; i < current->length; i++) {
          A_PRINTF("%c", current->data[i]);
        }
      }
      prev = current;
      current = current->next;
      // Cant use IOTA_FREE here as this memory is allocated internally by SDK.
      free(prev);

      *http_rsp_head = NULL;
    }

  } else {
    if (response->length) {
      // TODO(borthakur): Move this result buffer to httpc->request.response to
      // avoid double buffering and copy.
      iota_buffer_append(&qc_httpc->request.response->data_buf, response->data,
                         response->length);
      for (int i = 0; i < response->length; i++) {
        A_PRINTF("%c", response->data[i]);
      }
    }
  }

  qc_httpc->request.is_response_ready = true;
  return true;
}

// Establishes a https connection to destination host provided in iota_request.
static bool connect_(QcHttpClientProvider* qc_httpc,
                     IotaHttpClientRequest* iota_request,
                     SSL_CTX* ssl_ctx) {
  const char* url = iota_request->url;
  int path_start_index;
  if (extract_hostname_path_(url, qc_httpc->request.hostname,
                             sizeof(qc_httpc->request.hostname),
                             &path_start_index) == false) {
    return false;
  }

  qc_httpc->request.path = (A_UINT8*)url + path_start_index;
  QC_IOTA_LOG("Connecting to: %s path: %s", qc_httpc->request.hostname,
              url + path_start_index);

  // TODO(borthakur): Investigate removing this artificial delay in establishing
  // connections.
  time_t delta_ts = tx_time_get() / XT_TICK_PER_SEC - g_last_disconnect_ts;
  if (delta_ts <= 3) {
    qcom_thread_msleep( (3-delta_ts) * 1000);
  }

  // Connect to weave server.
  if (qcom_http_client_method(HTTPC_CONNECT_SSL_CMD,
                              (A_UINT8*)qc_httpc->request.hostname,
                              qc_iota_http_port, NULL, ssl_ctx) == A_ERROR) {
    QC_IOTA_LOG("Error connecting to %s", qc_httpc->request.hostname);
    return false;
  }
  qc_httpc->is_http_connected = true;
  return true;
}

// Adds headers and the payload to http request and sends it out to the
// destination host.
// This function assumes that connection has already been established.
static bool send_(QcHttpClientProvider* qc_httpc,
                  IotaHttpClientRequest* iota_request,
                  SSL_CTX* ssl_ctx) {
  // Clear and Set headers.
  if (qcom_http_client_method(HTTPC_CLEAR_HEADER_CMD, NULL, NULL, NULL,
                              ssl_ctx) != A_OK) {
    QC_IOTA_LOG("Failed to clear previous headers");
    return false;
  }
  for (size_t i = 0; i < iota_request->header_count; ++i) {
    if (qcom_http_client_method(
            HTTPC_HEADER_CMD, (A_UINT8*)iota_request->headers[i].name,
            (A_UINT8*)iota_request->headers[i].value, NULL, ssl_ctx) != A_OK) {
      QC_IOTA_LOG("Failed to set header");
      return false;
    }
  }

  // Set body with request payload.
  if (iota_request->post_data != NULL) {
    if (qcom_http_client_body(HTTPC_BODY_CMD, (A_UINT8*)iota_request->post_data,
                              strlen(iota_request->post_data)) != A_OK) {
      QC_IOTA_LOG("Failed to set body");
      return false;
    }
  }

  int request_type;
  switch (iota_request->method) {
    case kIotaHttpMethodGet:
      request_type = HTTPC_GET_CMD;
      break;
    case kIotaHttpMethodPut:
      request_type = HTTPC_PUT_CMD;
      break;
    case kIotaHttpMethodPost:
      request_type = HTTPC_POST_CMD;
      break;
    case kIotaHttpMethodPatch:
      request_type = HTTPC_PATCH_CMD;
      break;
    default:
      QC_IOTA_LOG("unknown method %d", iota_request->method);
      return false;
  }

  if (qcom_http_client_method(request_type, qc_httpc->request.path,
                              (A_UINT8*)"", qc_httpc->response_buffer,
                              ssl_ctx) == A_OK) {
    handle_response_(qc_httpc);
  } else {
    QC_IOTA_LOG("Request failed for %s", qc_httpc->request.path);
    return false;
  }

  return true;
}

// Sends a HTTP request with parameters and payload provided in iota_request.
// If request_id is not NULL, it is filled in with a request id with which the
// caller can associate the response callback.
static IotaStatus send_request_(IotaHttpClientProvider* iota_provider,
                                IotaHttpClientRequest* iota_request,
                                IotaHttpClientRequestId* request_id) {
  IotaStatus status = kIotaStatusHttpRequestFailure;

  QcHttpClientProvider* qc_httpc = (QcHttpClientProvider*)iota_provider;

#if 0
  {  // TODO(borthakur): Remove this commented debug logging portion.
    if (iota_request->post_data != NULL) {
      int total_len = strlen(iota_request->post_data);
      QC_IOTA_LOG("Request Payload lenght:%d %s", total_len,
                  iota_request->post_data);

      for (int k = 0; k < total_len; ++k) {
        A_PRINTF("%c", iota_request->post_data[k]);
        if (k % 128 == 0) {
          A_PRINTF("\n");
        }
      }
    } else {
      QC_IOTA_LOG("No request payload");
    }

    if (iota_request->response_callback == NULL) {
      QC_IOTA_LOG("Null response CB");
    }

    if (iota_request->stream_response_callback == NULL) {
      QC_IOTA_LOG("Null Stram CB");
    }
  }  // End of debug logging.
#endif

  // TODO(borthakur): Queue incoming requests once hanging GET is available.
  if (qc_httpc->request.is_response_ready == true) {
    QC_IOTA_LOG("Another request in progress, failing this one");
    return status;
  }

  SSL_CTX* ssl_ctx = qc_httpc->ssl_ctx;

  qc_httpc->request = (IotaQcRequest){
      .response = iota_httpc_response_create(IOTA_HTTP_MAX_DATA_LENGTH),
      .user_data = iota_request->user_data,
      .final_callback = iota_request->response_callback,
      .stream_response_callback = iota_request->stream_response_callback,
  };

  if (request_id != NULL) {
    *request_id = qc_httpc->request.response->request_id;
  }

  if (connect_(qc_httpc, iota_request, ssl_ctx) == true) {
    if (send_(qc_httpc, iota_request, ssl_ctx) == true) {
      status = kIotaStatusSuccess;
    }
  }

  if (status != kIotaStatusSuccess) {
    iota_httpc_response_destroy(qc_httpc->request.response);
  }
  if (qc_httpc->is_http_connected) {
    if (qcom_http_client_method(HTTPC_DISCONNECT_CMD,
                                (A_UINT8*)qc_httpc->request.hostname,
                                qc_iota_http_port, NULL, ssl_ctx) == A_ERROR) {
      QC_IOTA_LOG("Error disconnecting from %s", qc_httpc->request.hostname);
      qc_httpc->is_http_connected = false;
    }
  }

  g_last_disconnect_ts = tx_time_get() / XT_TICK_PER_SEC;

  return status;
}

static void set_connected_(IotaHttpClientProvider* provider,
                           bool is_connected) {}

static void destroy_(IotaHttpClientProvider* provider) {
  QcHttpClientProvider* qc_httpc = (QcHttpClientProvider*)provider;
  if (qc_httpc->ssl_ctx) {
    qcom_SSL_ctx_free(qc_httpc->ssl_ctx);
  }
  IOTA_FREE(qc_httpc);
}

IotaHttpClientProvider* qc_iota_httpc_create() {
  QcHttpClientProvider* provider =
      (QcHttpClientProvider*)IOTA_ALLOC(sizeof(QcHttpClientProvider));

  *provider = (QcHttpClientProvider){
      .iota_provider =
          (IotaHttpClientProvider){
              .send_request = &send_request_,
              .set_connected = &set_connected_,
              .destroy = &destroy_,
          },
      .is_wifi_connected = false,
      .is_http_connected = false,
      .request.is_response_ready = false,
  };

  // TODO(borthakur): STOPSHIP certs.
  provider->ssl_ctx =
      qcom_SSL_ctx_new(SSL_CLIENT, 6000 /*input buf*/, 3500 /*output buf*/, 0);
  if (provider->ssl_ctx == NULL) {
    QC_IOTA_LOG("Failed to create ssl context");
  }

  return (IotaHttpClientProvider*)provider;
}

void qc_iota_httpc_run_once(IotaHttpClientProvider* iota_provider,
                            int wait_ms) {
  QcHttpClientProvider* qc_httpc = (QcHttpClientProvider*)iota_provider;

  if (qc_httpc->request.is_response_ready == false) {
    // Avoid busy-spinning if no work is present.
    // All requests are initiated from elsewhere in the daemon loop.
    qcom_thread_msleep(wait_ms);
    return;
  }

  IotaQcRequest* req = &qc_httpc->request;
  qc_httpc->request.is_response_ready = false;
  req->final_callback(req->response, req->user_data);
  iota_httpc_response_destroy(qc_httpc->request.response);
}
