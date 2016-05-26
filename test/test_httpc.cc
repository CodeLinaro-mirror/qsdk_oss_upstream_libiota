// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "test/test_httpc.h"

#include "src/provider/httpc.h"
#include "test/json_util.h"

extern "C" {
struct IotaHttpClientRequest_ {
  iota::testing::TestHttpcRequest* self;
};
}

using ::testing::AnyNumber;
using ::testing::Invoke;
using ::testing::_;

namespace iota {
namespace testing {

static IotaHttpClientRequest* create_request_(IotaHttpClientProvider* provider,
                                              IotaHttpMethod method,
                                              const char* url,
                                              const char* data) {
  TestHttpcProvider::ProviderHeader* header =
      reinterpret_cast<TestHttpcProvider::ProviderHeader*>(provider);
  return header->self->CreateRequest(method, url, data == nullptr ? "" : data);
}

static IotaStatus add_request_header_(const IotaHttpClientProvider* provider,
                                      IotaHttpClientRequest* request,
                                      const char* name,
                                      const char* value) {
  return request->self->AddHeader(name, value);
}

static uint16_t get_request_id_(const IotaHttpClientProvider* provider,
                                IotaHttpClientRequest* request) {
  return request->self->httpc_request_id();
}

static IotaStatus set_stream_response_callback_(
    const IotaHttpClientProvider* provider,
    IotaHttpClientRequest* request,
    IotaHttpClientResponseCallback stream_response_callback) {
  request->self->SetStreamCallback(stream_response_callback);
  return kIotaStatusSuccess;
}

static void send_request_(IotaHttpClientProvider* provider,
                          IotaHttpClientRequest* request,
                          IotaHttpClientResponseCallback response_callback,
                          void* user_data) {
  TestHttpcProvider::ProviderHeader* header =
      reinterpret_cast<TestHttpcProvider::ProviderHeader*>(provider);
  header->self->SendIotaRequest(request, response_callback, user_data);
}

static void set_connected_(IotaHttpClientProvider* provider,
                           bool is_connected) {
  TestHttpcProvider::ProviderHeader* header =
      reinterpret_cast<TestHttpcProvider::ProviderHeader*>(provider);
  header->self->SetConnected(is_connected);
}

static void release_request_(IotaHttpClientProvider* provider,
                             IotaHttpClientRequest* request) {
  delete request->self;
}

static void destroy_(IotaHttpClientProvider* provider) {
  // No-op.
}

bool TestHttpcActiveRequest::Run() {
  if (response_ != nullptr && !response_->is_active() &&
      !response_->is_complete() && !request_->is_canceled()) {
    return true;
  }

  // Create a buffer with space for the whole response and a \0.
  size_t response_buffer_size = IOTA_HTTP_MAX_DATA_LENGTH;
  if (response_ != nullptr) {
    response_buffer_size = response_->data().size() + 1;
  }

  std::unique_ptr<IotaHttpClientResponse,
                  decltype(iota_httpc_response_destroy)*>
      chunk(iota_httpc_response_create_with_size(response_buffer_size),
            iota_httpc_response_destroy);
  // Override the generated value.
  chunk->request_id = request_->httpc_request_id();

  IotaHttpClientError error = {};

  if (response_ != nullptr) {
    if (!request_->is_canceled()) {
      // XXX Headers.
      const std::string& rdata = response_->data();
      bool append_success = iota_buffer_append(
          &chunk->data_buf, reinterpret_cast<const uint8_t*>(rdata.c_str()),
          rdata.size());
      assert(append_success);
      chunk->status_code = response_->status();
    } else {
      printf("Cancelling request to %s\n", request_->url().c_str());
      chunk->status_code = 408 /* Request Timeout */;
      // Force close.
      response_->Close();
    }
  }

  if (request_ != nullptr && request_->stream_callback() != nullptr) {
    size_t len = request_->stream_callback()(chunk.get(), &error, user_data_);
    response_->ConsumeData(len);
  }
  if (callback_ != nullptr &&
      (response_ == nullptr || response_->is_complete())) {
    callback_(chunk.get(), &error, user_data_);
  }

  return (response_ != nullptr && !response_->is_complete());
}

TestHttpcProvider::TestHttpcProvider() {
  provider_.self = this;
  provider_.httpc.create_request = &create_request_;
  provider_.httpc.add_request_header = &add_request_header_;
  provider_.httpc.get_request_id = &get_request_id_;
  provider_.httpc.set_stream_response_callback = &set_stream_response_callback_,
  provider_.httpc.send_request = &send_request_;
  provider_.httpc.release_request = &release_request_;
  provider_.httpc.set_connected = &set_connected_;
  provider_.httpc.destroy = &destroy_;

  // We use EXPECT_CALL for the default behavior because it the C-trampoline
  // won't know it is a nice mock.
  ON_CALL(*this, CreateHttpcRequest(_, _, _))
      .WillByDefault(
          Invoke(this, &TestHttpcProvider::CreateDefaultHttpcRequest));
}

IotaHttpClientRequest* TestHttpcProvider::CreateRequest(
    IotaHttpMethod method,
    const std::string& url,
    const std::string& data) {
  TestHttpcRequest* req = CreateHttpcRequest(method, url, data);
  if (req == nullptr) {
    return nullptr;
  }
  return req->request();
}

TestHttpcRequest* TestHttpcProvider::CreateDefaultHttpcRequest(
    IotaHttpMethod method,
    const std::string& url,
    const std::string& data) {
  TestHttpcRequest* request =
      new ::testing::NiceMock<TestHttpcRequest>(method, url, data);
  // Set the outer_self to capture the NiceMock for deletion.
  request->request()->self = request;
  // Drop disconnected requests.
  if (!is_connected_) {
    request->Cancel();
  }
  return request;
}

void TestHttpcProvider::SendRequest(std::unique_ptr<TestHttpcRequest> request,
                                    IotaHttpClientResponseCallback callback,
                                    void* user_data) {
  std::lock_guard<std::mutex> l(requests_mutex_);
  TestHttpcResponse* response = GetResponse(request->method(), request->url(),
                                            CompactJson(request->data()));
  ASSERT_FALSE(response == nullptr) << "Response not found for "
                                    << request->ToString();
  active_requests_.emplace_back(new TestHttpcActiveRequest(
      std::move(request), callback, user_data, response));
}

void TestHttpcProvider::SendIotaRequest(IotaHttpClientRequest* request,
                                        IotaHttpClientResponseCallback callback,
                                        void* user_data) {
  SendRequest(std::unique_ptr<TestHttpcRequest>(request->self), callback,
              user_data);
}

bool TestHttpcProvider::RunOnce() {
  // Holds any requests that require further execution (streams).
  std::list<std::unique_ptr<TestHttpcActiveRequest>> next;

  // Iterate through the active_requests_ in a thread-safe manner.
  while (true) {
    std::unique_ptr<TestHttpcActiveRequest> r;
    {
      std::lock_guard<std::mutex> l(requests_mutex_);
      if (active_requests_.empty()) {
        active_requests_ = std::move(next);
        // In our current model, there isn't more immediate work to do after we
        // have just done work.
        return false;
      }
      r = std::move(active_requests_.front());
      active_requests_.pop_front();
    }
    if (r->Run()) {
      next.emplace_front(std::move(r));
    }
  }

  return false;
}

void TestHttpcProvider::SetConnected(bool is_connected) {
  std::lock_guard<std::mutex> l(requests_mutex_);
  is_connected_ = is_connected;

  if (!is_connected_) {
    for (auto& req : active_requests_) {
      req->Cancel();
    }
  }
}

TestHttpcRequest::TestHttpcRequest(IotaHttpMethod method,
                                   std::string url,
                                   std::string data)
    : req_(new IotaHttpClientRequest),
      method_(method),
      url_(std::move(url)),
      data_(std::move(data)),
      stream_callback_(nullptr) {
  req_->self = this;
  ON_CALL(*this, AddHeader(_, _))
      .WillByDefault(Invoke(this, &TestHttpcRequest::AddHeaderInternal));

  static uint16_t request_id_sequence = 0;
  httpc_request_id_ = ++request_id_sequence;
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

IotaStatus TestHttpcRequest::SetStreamCallback(
    IotaHttpClientResponseCallback c) {
  stream_callback_ = c;
  return kIotaStatusSuccess;
}

void StreamingTestHttpcResponse::AddChunk(const std::string& chunk) {
  assert(!complete_);
  data_.append(chunk);
  active_ = true;
}

void StreamingTestHttpcResponse::ConsumeData(size_t len) {
  data_ = data_.erase(0, len);
  active_ = false;
}

}  // namespace testing
}  // namepsace iota
