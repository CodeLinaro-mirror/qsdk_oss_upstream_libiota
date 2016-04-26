// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "test_httpc.h"

extern "C" {
struct IotaHttpClientRequest_ {
  iota::testing::TestHttpcRequest* self;
};
}

namespace iota {
namespace testing {

static IotaHttpClientRequest* create_request_(
    const IotaHttpClientProvider* provider,
    IotaHttpMethod method,
    const char* url,
    const char* data) {
  const TestHttpcProvider::ProviderHeader* header =
      reinterpret_cast<const TestHttpcProvider::ProviderHeader*>(provider);
  return header->self->CreateRequest(method, url, data == nullptr ? "" : data);
}

static IotaStatus add_request_header_(const IotaHttpClientProvider* provider,
                                      IotaHttpClientRequest* request,
                                      const char* name,
                                      const char* value) {
  request->self->AddHeader(name, value);
  return kIotaStatusSuccess;
}

static void send_request_(IotaHttpClientProvider* provider,
                          IotaHttpClientRequest* request,
                          IotaHttpClientResponseCallback response_callback,
                          void* user_data) {
  TestHttpcProvider::ProviderHeader* header =
      reinterpret_cast<TestHttpcProvider::ProviderHeader*>(provider);
  header->self->SendRequest(std::unique_ptr<TestHttpcRequest>(request->self),
                            response_callback, user_data);
}

static void destroy_(const IotaHttpClientProvider* provider) {
  // No-op.
}

bool TestHttpcActiveRequest::Run() {
  IotaHttpClientResponse response = {};
  IotaHttpClientError error = {};

  if (response_ != nullptr) {
    // XXX Headers.
    const std::string& rdata = response_->data();
    assert(rdata.size() < IOTA_HTTP_MAX_DATA_LENGTH);
    memcpy(response.data, rdata.data(), rdata.size());
    response.data_size = rdata.size();

    response.status_code = 200;
  }

  callback_(&response, &error, user_data_);

  return false;
}

TestHttpcProvider::TestHttpcProvider() {
  provider_.self = this;
  provider_.httpc.create_request = &create_request_;
  provider_.httpc.add_request_header = &add_request_header_;
  provider_.httpc.send_request = &send_request_;
  provider_.httpc.destroy = &destroy_;
}

IotaHttpClientRequest* TestHttpcProvider::CreateRequest(
    IotaHttpMethod method,
    const std::string& url,
    const std::string& data) const {
  TestHttpcRequest* req = new TestHttpcRequest(method, url, data);
  return req->request();
}

void TestHttpcProvider::SendRequest(std::unique_ptr<TestHttpcRequest> request,
                                    IotaHttpClientResponseCallback callback,
                                    void* user_data) {
  std::lock_guard<std::mutex> l(requests_mutex_);
  TestHttpcResponse* response =
      GetResponse(request->method(), request->url(), request->data());
  ASSERT_FALSE(response == nullptr) << "Response not found for "
                                    << request->ToString();
  active_requests_.emplace(new TestHttpcActiveRequest(
      std::move(request), callback, user_data, response));
}

bool TestHttpcProvider::RunOnce() {
  // TODO(jmccullough): streaming.
  bool ran_requests = !active_requests_.empty();

  // Holds any requests that require further execution (streams).
  std::queue<std::unique_ptr<TestHttpcActiveRequest>> next;

  // Iterate through the active_requests_ in a thread-safe manner.
  while (true) {
    std::unique_ptr<TestHttpcActiveRequest> r;
    {
      std::lock_guard<std::mutex> l(requests_mutex_);
      if (active_requests_.empty()) {
        active_requests_ = std::move(next);
        return ran_requests;
      }
      r = std::move(active_requests_.front());
      active_requests_.pop();
    }
    if (r->Run()) {
      next.emplace(std::move(r));
    } else {
      // TODO(jmccullough): Collect from the requests_ vector.
    }
  }

  return ran_requests;
}

TestHttpcRequest::TestHttpcRequest(IotaHttpMethod method,
                                   std::string url,
                                   std::string data)
    : req_(new IotaHttpClientRequest),
      method_(method),
      url_(std::move(url)),
      data_(std::move(data)) {
  req_->self = this;
}

TestHttpcRequest::~TestHttpcRequest() {
  // Declared here so that the IotaHttpClientRequest definition is in scope.
}

std::string TestHttpcRequest::ToString() const {
  std::string result("Request(method=");
  switch (method_) {
    case kIotaHttpMethodGet:
      result.append("get");
      break;
    case kIotaHttpMethodPut:
      result.append("put");
      break;
    case kIotaHttpMethodPatch:
      result.append("patch");
      break;
    case kIotaHttpMethodPost:
      result.append("post");
      break;
    default:
      result.append("unknown");
      break;
  }

  result.append(", url=");
  result.append(url_);

  // TODO(jmccullough): Add Headers.
  result.append(")");

  return result;
}

}  // namespace testing
}  // namepsace iota
