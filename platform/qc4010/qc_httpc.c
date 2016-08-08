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
#include "iota/config.h"
#include "iota/status.h"
#include "iota/root_certs.h"
#include "platform/qc4010/qc_log.h"

// SSL port.
static A_UINT8* qc_iota_http_port = (A_UINT8*)"443";

typedef struct IotaQcRequest_ IotaQcRequest;

struct IotaQcRequest_ {
  IotaHttpClientResponse* response;
  void* user_data;
  IotaStatus status;
  IotaHttpClientCallback stream_response_callback;
  IotaHttpClientCallback final_callback;
  char hostname[128];  // TODO(borthakur): Check whether 128 bytes are
                       // sufficient for hostname.

  // TODO(borthakur): Investigate how to remove this double buffer usage.
  // QC SDK uses the buffer that is passed to it for storing data in a special
  // format and hence cannot be directly passed back to the iota code as
  // response.
  A_UINT8 response_buffer[IOTA_HTTP_MAX_DATA_LENGTH];

  A_UINT8* path;
  bool is_http_connected;

  IotaQcRequest* next;
};

typedef struct {
  IotaHttpClientProvider iota_provider;
  bool is_wifi_connected;
  SSL_CTX* ssl_ctx;
  SSL_CONFIG ssl_config;
  IotaQcRequest* request;
} QcHttpClientProvider;

// Structure of the QC HTTP response body.
typedef struct http_rsp_cont {
  struct http_rsp_cont* next;
  A_UINT32 flag;
  A_UINT32 totalLen;
  A_UINT32 length;
  A_UINT8 data[1];
} QcHttpResponse;

// Removes a particular request from the ongoing request list.
// TODO(borthakur): A seperate list struct/file could be written to remove this
// duplicate code of list management and cleanup between httpc providers across
// platforms.
static void remove_request_from_list_(QcHttpClientProvider* qc_httpc,
                                      IotaQcRequest* request) {
  if (qc_httpc->request == request) {
    qc_httpc->request = request->next;
  } else {
    for (IotaQcRequest* r = qc_httpc->request; r != NULL; r = r->next) {
      if (r->next == request) {
        r->next = request->next;
        break;
      }
    }
  }
}

static void append_request_to_list_(QcHttpClientProvider* qc_httpc,
                                    IotaQcRequest* request) {
  if (qc_httpc->request == NULL) {
    qc_httpc->request = request;
  } else {
    IotaQcRequest* r = qc_httpc->request;
    while (r->next) {
      r = r->next;
    }
    r->next = request;
  }
}

// Releases resources from a request, removes the request from pending request
// list and frees the request.
void release_request_(QcHttpClientProvider* qc_httpc, IotaQcRequest* request) {
  iota_httpc_response_destroy(request->response);
  remove_request_from_list_(qc_httpc, request);
  IOTA_FREE(request);
}

// Extracts the hostname from url and start index of the path.
// Size provides the length in bytes of the hostname buffer.
static bool extract_hostname_path_(const char* url,
                                   char* hostname,
                                   size_t size,
                                   size_t* path_start_index) {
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
static bool handle_response_(QcHttpClientProvider* qc_httpc,
                             IotaQcRequest* qc_request) {
  HTTPC_RESPONSE* response = (HTTPC_RESPONSE*)qc_request->response_buffer;
  QC_IOTA_LOG("Response length:%d code:%d ", response->length,
              response->resp_code);

  IotaHttpClientResponse* iota_response = qc_request->response;
  iota_response->http_status_code = response->resp_code;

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
        iota_buffer_append(&iota_response->data_buf, current->data,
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
      iota_buffer_append(&iota_response->data_buf, response->data,
                         response->length);
      for (int i = 0; i < response->length; i++) {
        A_PRINTF("%c", response->data[i]);
      }
    }
  }

  return true;
}

// Establishes a https connection to destination host provided in iota_request.
static bool connect_(QcHttpClientProvider* qc_httpc,
                     IotaQcRequest* qc_request,
                     IotaHttpClientRequest* iota_request,
                     SSL_CTX* ssl_ctx) {
  const char* url = iota_request->url;
  SSL_CONFIG* ssl_config = &qc_httpc->ssl_config;

  // TODO(borthakur): Remove this code once hanging get is available.
  if (strncmp(url, IOTA_GCM_URL, strlen(IOTA_GCM_URL)) == 0) {
    QC_IOTA_LOG("Abort GCM request");
    return false;
  }

  if (qc_request == NULL) {
    return false;
  }

  size_t path_start_index;
  if (!extract_hostname_path_(url, qc_request->hostname,
                              sizeof(qc_request->hostname),
                              &path_start_index)) {
    return false;
  }
  qc_request->path = (A_UINT8*)url + path_start_index;

  QC_IOTA_LOG("Connecting to: %s path: %s", qc_request->hostname,
              url + path_start_index);

  strncpy(ssl_config->matchName, qc_request->hostname,
          sizeof(ssl_config->matchName));

  if (qcom_SSL_context_configure(ssl_ctx, ssl_config) != 1) {
    QC_IOTA_LOG("Failed to configure ssl context");
    return false;
  }

  // Connect to weave server.
  if (qcom_http_client_method(HTTPC_CONNECT_SSL_CMD,
                              (A_UINT8*)qc_request->hostname, qc_iota_http_port,
                              NULL, ssl_ctx) == A_ERROR) {
    QC_IOTA_LOG("Error connecting to %s", qc_request->hostname);
    return false;
  }
  qc_request->is_http_connected = true;
  return true;
}

// Adds headers and the payload to first http request in the outgoing request
// list and sends it out to the destination host.
// This function assumes that connection has already been established.
static bool send_(QcHttpClientProvider* qc_httpc,
                  IotaQcRequest* qc_request,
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

  if (qcom_http_client_method(request_type, qc_request->path, (A_UINT8*)"",
                              qc_request->response_buffer, ssl_ctx) == A_OK) {
    handle_response_(qc_httpc, qc_request);
  } else {
    QC_IOTA_LOG("Request failed for %s", qc_request->path);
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

    if (iota_request->final_callback == NULL) {
      QC_IOTA_LOG("Null response CB");
    }

    if (iota_request->stream_response_callback == NULL) {
      QC_IOTA_LOG("Null Stram CB");
    }
  }  // End of debug logging.
#endif

  SSL_CTX* ssl_ctx = qc_httpc->ssl_ctx;

  if (qc_httpc->request != NULL) {
    QC_IOTA_LOG("Concurrent request");
  }

  IotaQcRequest* request = IOTA_ALLOC(sizeof(IotaQcRequest));

  *request = (IotaQcRequest){
      .response = iota_httpc_response_create(IOTA_HTTP_MAX_DATA_LENGTH),
      .user_data = iota_request->user_data,
      .status = kIotaStatusHttpRequestFailure,
      .final_callback = iota_request->final_callback,
      .stream_response_callback = iota_request->stream_response_callback,
      .is_http_connected = false,
      .next = NULL,
  };

  append_request_to_list_(qc_httpc, request);

  if (request_id != NULL) {
    *request_id = request->response->request_id;
  }

  if (connect_(qc_httpc, request, iota_request, ssl_ctx) == true) {
    if (send_(qc_httpc, request, iota_request, ssl_ctx) == true) {
      request->status = kIotaStatusSuccess;
    }
  }

  if (request->is_http_connected) {
    if (qcom_http_client_method(HTTPC_DISCONNECT_CMD,
                                (A_UINT8*)request->hostname, qc_iota_http_port,
                                NULL, ssl_ctx) == A_ERROR) {
      QC_IOTA_LOG("Error disconnecting from %s", request->hostname);
    }
    // Irrespective of the disconect success or failure, set state to failure
    // to ensure that this flag can be correctly used for the next
    // connect/disconnect operations.
    request->is_http_connected = false;
  }

  return kIotaStatusSuccess;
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
      .ssl_config =
          (SSL_CONFIG){
              .protocol = SSL_PROTOCOL_TLS_1_2,
              .cipher = {TLS_ECDHE_ECDSA_WITH_AES_128_GCM_SHA256,
                         TLS_ECDHE_ECDSA_WITH_AES_256_GCM_SHA384,
                         TLS_ECDHE_RSA_WITH_AES_128_GCM_SHA256,
                         TLS_ECDHE_RSA_WITH_AES_256_GCM_SHA384,
                         TLS_ECDHE_RSA_WITH_AES_256_GCM_SHA384,
                         TLS_ECDHE_RSA_WITH_AES_256_GCM_SHA384,
                         TLS_ECDHE_RSA_WITH_AES_256_GCM_SHA384,
                         TLS_ECDHE_RSA_WITH_AES_256_GCM_SHA384},
              .verify =
                  (SSL_VERIFY_POLICY){
                      .domain = true, .timeValidity = true, .sendAlert = true,
                  },
          },
  };

  // TODO(borthakur): STOPSHIP certs.
  provider->ssl_ctx =
      qcom_SSL_ctx_new(SSL_CLIENT, 6000 /*input buf*/, 3500 /*output buf*/, 0);
  if (provider->ssl_ctx == NULL) {
    QC_IOTA_LOG("Failed to create ssl context");
    destroy_((IotaHttpClientProvider*)provider);
    return NULL;
  }

  if (qcom_SSL_setCaList(provider->ssl_ctx, (A_UINT8*)kIotaRootCertsSharkBin,
                         kIotaRootCertsSharkBinSize) != 1) {
    QC_IOTA_LOG("Failed to set CA list of ssl context");
    destroy_((IotaHttpClientProvider*)provider);
    return NULL;
  }

  return (IotaHttpClientProvider*)provider;
}

void qc_iota_httpc_run_once(IotaHttpClientProvider* iota_provider,
                            int wait_ms) {
  QcHttpClientProvider* qc_httpc = (QcHttpClientProvider*)iota_provider;

  IotaQcRequest* request = qc_httpc->request;
  if (request == NULL) {
    // Avoid busy-spinning if no work is present.
    // All requests are initiated from elsewhere in the daemon loop.
    qcom_thread_msleep(wait_ms);
    return;
  }

  request->final_callback(request->status, request->response,
                          request->user_data);
  release_request_(qc_httpc, request);
}
