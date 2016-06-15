// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "platform/qc4010/qc_httpc.h"

#include "iota/alloc.h"
#include "iota/status.h"

#include "threadx/tx_api.h"

typedef struct {
  IotaHttpClientProvider iota_provider;
  bool is_connected;
} QcHttpClientProvider;

static IotaStatus send_request_(IotaHttpClientProvider* iota_provider,
                                IotaHttpClientRequest* iota_request,
                                IotaHttpClientRequestId* request_id) {
  return kIotaStatusSuccess;
}

static void set_connected_(IotaHttpClientProvider* provider,
                           bool is_connected) {}

static void destroy_(IotaHttpClientProvider* provider) {
  QcHttpClientProvider* qc_httpc = (QcHttpClientProvider*)provider;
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
  };

  return (IotaHttpClientProvider*)provider;
}

void qc_iota_httpc_run_once(IotaHttpClientProvider* provider, int wait_ms) {
  tx_thread_sleep(wait_ms);
}
