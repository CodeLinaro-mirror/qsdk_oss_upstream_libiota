// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef LIBIOTA_TEST_TEST_HTTPC_H_
#define LIBIOTA_TEST_TEST_HTTPC_H_

#include "iota/provider/httpc.h"

#include <mutex>
#include <memory>
#include <string>
#include <queue>

#include "gmock/gmock.h"

/* Provides a fake/mock infrastructure for the IotaHttpClientProvider that can
 * dispatch responses to requests based on url/parameter matching.
 */

namespace iota {
namespace testing {

/** Encapsulates the core of an IotaHttpClientRequest. */
class TestHttpcRequest {
 public:
  TestHttpcRequest(IotaHttpMethod method, std::string url, std::string data);

  ~TestHttpcRequest();

  // TODO(jmccullough): Fix.
  void AddHeader(std::string name, std::string value) {}

  IotaStatus SetStreamCallback(IotaHttpClientResponseCallback c);

  IotaHttpClientRequest* request() { return req_.get(); }

  IotaHttpMethod method() const { return method_; }
  const std::string& url() const { return url_; }
  const std::string& data() const { return data_; }

  std::string ToString() const;

  IotaHttpClientResponseCallback stream_callback() { return stream_callback_; }

 private:
  std::unique_ptr<IotaHttpClientRequest> req_;

  IotaHttpMethod method_;
  std::string url_;
  std::string data_;
  IotaHttpClientResponseCallback stream_callback_;
};

/** Generic response wrapper. */
class TestHttpcResponse {
 public:
  virtual const std::string& content_type() = 0;

  virtual const std::string& data() = 0;

  virtual uint32_t status() = 0;
};

/** A json content response object. */
class TestHttpcJsonResponse : public TestHttpcResponse {
 public:
  TestHttpcJsonResponse(std::string data) : data_(std::move(data)) {}

  const std::string& content_type() override {
    static std::string content_type("application/json; charset=UTF-8");
    return content_type;
  }

  const std::string& data() override { return data_; }

  uint32_t status() override { return 200; }

 private:
  std::string data_;
};

/** Holds the state for the response to a given request. */
class TestHttpcActiveRequest {
 public:
  TestHttpcActiveRequest(IotaHttpClientResponseCallback c,
                         void* ud,
                         TestHttpcResponse* resp)
      : callback_(c), user_data_(ud), response_(resp) {}

  // Returns true if more work remains or false if more data is left in the
  // stream.
  bool Run();

 private:
  IotaHttpClientResponseCallback callback_;
  void* user_data_;
  TestHttpcResponse* response_;
};

/**
 * Provides the core functionality of an IotaHttpClientProvider.
 *
 * Executed via the TestDaemon RunOnce/RunUntilInactive logic.
 *
 * Response data is to be provided via the GetResponse mock method.
 */
class TestHttpcProvider {
 public:
  struct ProviderHeader {
    IotaHttpClientProvider httpc;
    TestHttpcProvider* self;
  };

  TestHttpcProvider();

  /** Returns an IotaHttpClientProvider representing this object. */
  IotaHttpClientProvider* provider() {
    return reinterpret_cast<IotaHttpClientProvider*>(&provider_);
  }

  /**
   * Stub used for executing the create_request.
   * Pointers are owned by caller until the response is sent.
   */
  IotaHttpClientRequest* CreateRequest(IotaHttpMethod method,
                                       const std::string& url,
                                       const std::string& data) const;

  /**
   * Invoked indirectly by send_request.
   */
  void SendRequest(std::unique_ptr<TestHttpcRequest> request,
                   IotaHttpClientResponseCallback callback,
                   void* user_data);

  /**
   * Reactivates the request to process more response data. Simulates new data
   * arriving on the socket from, say, a stream response.
   */
  void ReactivateRequest(IotaHttpClientResponseCallback callback,
                         TestHttpcResponse* response,
                         void* user_data);

  /**
   * Mock entry point for specifying the results of a request.
   */
  // TODO(jmccullough): Add headers.
  MOCK_METHOD3(GetResponse,
               TestHttpcResponse*(IotaHttpMethod method,
                                  const std::string& url,
                                  const std::string& data));

  /**
   * Attempt to execute all active (sent) requests.  Returns true if more
   * execution is expected in the future.
   *
   * Enables execution of additional requests off of the callback stack.
   */
  bool RunOnce();

 private:
  ProviderHeader provider_;

  std::mutex requests_mutex_;
  std::vector<std::unique_ptr<TestHttpcRequest>> requests_;
  std::queue<std::unique_ptr<TestHttpcActiveRequest>> active_requests_;
};

/** A text/html content streaming response object. */
class TestHttpcStreamingTextHtmlResponse : public TestHttpcResponse {
 public:
  TestHttpcStreamingTextHtmlResponse(TestHttpcProvider* provider)
      : provider_(provider), streaming_(true) {}

  const std::string& content_type() override {
    static std::string content_type("text/html");
    return content_type;
  }

  const std::string& data() override { return data_; }

  uint32_t status() override { return 200; }

  void AddChunk(std::string chunk,
                IotaHttpClientResponseCallback callback,
                void* user_data);

 private:
  std::string data_;
  TestHttpcProvider* provider_;
  bool streaming_;
};

}  // namespace testing
}  // namespace iota

#endif  // LIBIOTA_TEST_TEST_HTTPC_H_
