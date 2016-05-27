// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef LIBIOTA_TEST_TEST_HTTPC_H_
#define LIBIOTA_TEST_TEST_HTTPC_H_

#include "iota/provider/httpc.h"

#include <mutex>
#include <memory>
#include <string>
#include <list>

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

  virtual ~TestHttpcRequest();

  // TODO(jmccullough): Implement.
  MOCK_METHOD2(AddHeader, IotaStatus(std::string name, std::string value));

  IotaStatus SetStreamCallback(IotaHttpClientResponseCallback c);

  IotaHttpClientRequest* request() { return req_.get(); }

  uint16_t httpc_request_id() const { return httpc_request_id_; }

  IotaHttpMethod method() const { return method_; }
  const std::string& url() const { return url_; }
  const std::string& data() const { return data_; }

  std::string ToString() const;

  IotaHttpClientResponseCallback stream_callback() { return stream_callback_; }

  bool is_canceled() const { return is_canceled_; }

  void Cancel() { is_canceled_ = true; }

 private:
  IotaStatus AddHeaderInternal(std::string name, std::string value) {
    return kIotaStatusSuccess;
  }

  std::unique_ptr<IotaHttpClientRequest> req_;

  IotaHttpMethod method_;
  std::string url_;
  std::string data_;
  IotaHttpClientResponseCallback stream_callback_;

  bool is_canceled_ = false;

  // Unique identifier of the request, stored separately from the response due
  // to creative response handling.
  uint16_t httpc_request_id_;
};

/** Generic response wrapper. */
class TestHttpcResponse {
 public:
  virtual const std::string& content_type() = 0;

  virtual const std::string& data() = 0;

  virtual uint32_t status() = 0;

  /** Returns whether this request should be processed in an iteration. */
  virtual bool is_active() = 0;

  /**
   * Returns whether this request is complete and should be collected after an
   * iteration.
   */
  virtual bool is_complete() = 0;

  /** Applied to streaming responses. */
  virtual void ConsumeData(size_t len) = 0;

  virtual void Close() = 0;

  /** Pause any response generation for this response. */
  virtual void Pause() = 0;

  /** Resume any response generation for this request. */
  virtual void Resume() = 0;
};

class StaticTestHttpcResponse : public TestHttpcResponse {
 public:
  StaticTestHttpcResponse(std::string content_type, std::string data)
      : content_type_(std::move(content_type)), data_(std::move(data)) {}

  const std::string& content_type() override { return content_type_; }

  const std::string& data() override { return data_; }

  uint32_t status() override { return status_; }

  bool is_active() override { return !paused_; }

  bool is_complete() override { return !paused_; }

  void ConsumeData(size_t len) override {}

  void Close() override {}

  void Pause() override { paused_ = true; }

  void Resume() override { paused_ = false; }

 protected:
  std::string content_type_;
  std::string data_;

  uint16_t status_ = 200;
  bool paused_ = false;
};

/**
 * A streaming response is a handle for a single http response that can be
 * activated with individual pieces of data.  When the response is closed, the
 * final callback will be issued with any remaining data.
 */
class StreamingTestHttpcResponse : public TestHttpcResponse {
 public:
  StreamingTestHttpcResponse(std::string content_type)
      : content_type_(std::move(content_type)) {}

  const std::string& content_type() override { return content_type_; }

  const std::string& data() override { return data_; }

  uint32_t status() override { return status_; }

  bool is_active() override { return !paused_ && active_; }

  bool is_complete() override { return !paused_ && complete_; }

  /**
   * Sends a chunk of data to the client, activating the request.
   *
   * If the client did not consume the entire previous chunk, the new chunk is
   * apended.
   */
  void AddChunk(const std::string& chunk);

  /**
   * Removes len bytes from the front of data.
   */
  void ConsumeData(size_t len) override;

  void Close() override { complete_ = true; }

  void Pause() override { paused_ = true; }

  void Resume() override { paused_ = false; }

 protected:
  std::string content_type_;
  std::string data_;

  uint16_t status_ = 200;

  // Remain in the queue until data is added or the connection is closed.
  bool active_ = false;
  bool complete_ = false;
  bool paused_ = false;
};

/** Returns a fixed JSON payload in an HttpcResponse. */
class TestHttpcJsonResponse : public StaticTestHttpcResponse {
 public:
  TestHttpcJsonResponse(std::string data)
      : StaticTestHttpcResponse("application/json; charset=UTF-8",
                                std::move(data)) {}
};

/** Returns a fixed JSON payload in an HttpcResponse. */
class TestHttpcJsonErrorResponse : public TestHttpcJsonResponse {
 public:
  TestHttpcJsonErrorResponse(std::string data)
      : TestHttpcJsonResponse(std::move(data)) {
    status_ = 400;
  }
};

/** Returns a fixed 400 error response. */
class TestHttpcFatalResponse : public StaticTestHttpcResponse {
 public:
  TestHttpcFatalResponse() : StaticTestHttpcResponse("text/html", "") {
    status_ = 400;
  }
};

/** Returns a fixed 401 error response. */
class TestHttpcAuthFailureResponse : public StaticTestHttpcResponse {
 public:
  TestHttpcAuthFailureResponse() : StaticTestHttpcResponse("text/html", "") {
    status_ = 401;
  }
};

/** Returns a fixed 500 error response. */
class TestHttpcTransportErrorResponse : public StaticTestHttpcResponse {
 public:
  TestHttpcTransportErrorResponse() : StaticTestHttpcResponse("text/html", "") {
    status_ = 500;
  }
};

/** A text/html content streaming response object. */
class TestHttpcStreamingTextHtmlResponse : public StreamingTestHttpcResponse {
 public:
  TestHttpcStreamingTextHtmlResponse()
      : StreamingTestHttpcResponse("text/html") {}

  using StreamingTestHttpcResponse::AddChunk;
};

/** Holds the state for the response to a given request. */
class TestHttpcActiveRequest {
 public:
  TestHttpcActiveRequest(std::unique_ptr<TestHttpcRequest> r,
                         IotaHttpClientResponseCallback c,
                         void* ud,
                         TestHttpcResponse* resp)
      : request_(std::move(r)), callback_(c), user_data_(ud), response_(resp) {}

  // Returns true if more work remains or false if more data is left in the
  // stream.
  bool Run();

  // Ensures the underlying request is closed.
  void Cancel() { request_->Cancel(); }

 private:
  std::unique_ptr<TestHttpcRequest> request_;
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

  virtual ~TestHttpcProvider() {}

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
                                       const std::string& data);

  TestHttpcRequest* CreateDefaultHttpcRequest(IotaHttpMethod method,
                                              const std::string& url,
                                              const std::string& data);

  MOCK_METHOD3(CreateHttpcRequest,
               TestHttpcRequest*(IotaHttpMethod method,
                                 const std::string& url,
                                 const std::string& data));

  /**
   * Invoked indirectly by send_request.
   */
  void SendRequest(std::unique_ptr<TestHttpcRequest> request,
                   IotaHttpClientResponseCallback callback,
                   void* user_data);

  /**
   * Invoked directly by send_request.  Takens ownership of request.
   */
  void SendIotaRequest(IotaHttpClientRequest* request,
                       IotaHttpClientResponseCallback callback,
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

  /**
   * Sets the connection state.  Cancels outstanding requests when disconnected.
   */
  void SetConnected(bool is_connected);

 private:
  ProviderHeader provider_;

  bool is_connected_ = true;

  std::mutex requests_mutex_;
  std::list<std::unique_ptr<TestHttpcActiveRequest>> active_requests_;
};

}  // namespace testing
}  // namespace iota

#endif  // LIBIOTA_TEST_TEST_HTTPC_H_
