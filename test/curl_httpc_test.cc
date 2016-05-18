// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "platform/host/curl_httpc.h"

#include <memory>

#include "gtest/gtest.h"
#include "test/fake_curl.h"
#include "test/test_httpc.h"

using ::testing::Return;
using ::testing::_;

namespace iota {
namespace testing {
namespace {

class CurlHttpcTest : public ::testing::Test {
 protected:
  void SetUp() override {
    global_fake_curl_multi =
        new FakeCurlMulti(std::unique_ptr<TestHttpcProvider>(
            new ::testing::NiceMock<TestHttpcProvider>));
    test_httpc_ = global_fake_curl_multi->test_httpc.get();
    httpc_ = curl_iota_httpc_create();
  }

  void TearDown() override {
    httpc_->destroy(httpc_);
    delete global_fake_curl_multi;
    global_fake_curl_multi = nullptr;
  }

  void Run() { curl_iota_httpc_execute(httpc_, 10); }

  TestHttpcProvider* test_httpc_ = nullptr;
  IotaHttpClientProvider* httpc_ = nullptr;
};

static size_t data_saver_(IotaHttpClientResponse* response,
                          IotaHttpClientError* error,
                          void* user_data) {
  std::string* data_ptr = reinterpret_cast<std::string*>(user_data);
  data_ptr->append(iota_buffer_str_ptr(&response->data_buf),
                   iota_buffer_get_length(&response->data_buf));
  return iota_buffer_get_length(&response->data_buf);
}

static size_t status_saver_(IotaHttpClientResponse* response,
                            IotaHttpClientError* error,
                            void* user_data) {
  uint32_t* status_ptr = reinterpret_cast<uint32_t*>(user_data);
  *status_ptr = response->status_code;
  return iota_buffer_get_length(&response->data_buf);
}

TEST_F(CurlHttpcTest, BasicGet) {
  TestHttpcJsonResponse response("\"hello\"");
  EXPECT_CALL(*test_httpc_,
              GetResponse(kIotaHttpMethodGet, "http://foo.bar", _))
      .WillOnce(Return(&response));

  IotaHttpClientRequest* request = httpc_->create_request(
      httpc_, kIotaHttpMethodGet, "http://foo.bar", NULL);

  uint32_t status = 0;
  httpc_->send_request(httpc_, request, status_saver_, &status);

  Run();

  EXPECT_EQ(200U, status);
}

TEST_F(CurlHttpcTest, BasicMultiRequest) {
  TestHttpcJsonResponse response("\"hello\"");
  EXPECT_CALL(*test_httpc_, GetResponse(_, "http://foo.bar", _))
      .WillRepeatedly(Return(&response));

  IotaHttpClientRequest* request1 = httpc_->create_request(
      httpc_, kIotaHttpMethodGet, "http://foo.bar", NULL);

  IotaHttpClientRequest* request2 = httpc_->create_request(
      httpc_, kIotaHttpMethodPost, "http://foo.bar", "test_data");

  IotaHttpClientRequest* request3 = httpc_->create_request(
      httpc_, kIotaHttpMethodPatch, "http://foo.bar", "test_data");

  IotaHttpClientRequest* request4 = httpc_->create_request(
      httpc_, kIotaHttpMethodPut, "http://foo.bar", "test_data");

  // TODO(jmccullough): Test header inclusion.
  httpc_->add_request_header(httpc_, request4, "Content-type", "video/webm");

  uint32_t status1 = 0;
  httpc_->send_request(httpc_, request1, status_saver_, &status1);
  uint32_t status2 = 0;
  httpc_->send_request(httpc_, request2, status_saver_, &status2);
  uint32_t status3 = 0;
  httpc_->send_request(httpc_, request3, status_saver_, &status3);
  uint32_t status4 = 0;
  httpc_->send_request(httpc_, request4, status_saver_, &status4);

  Run();

  EXPECT_EQ(200U, status1);
  EXPECT_EQ(200U, status2);
  EXPECT_EQ(200U, status3);
  EXPECT_EQ(200U, status4);
}

TEST_F(CurlHttpcTest, StreamingGet) {
  TestHttpcStreamingTextHtmlResponse stream_response;
  EXPECT_CALL(*test_httpc_, GetResponse(_, "http://foo.bar", _))
      .WillRepeatedly(Return(&stream_response));

  IotaHttpClientRequest* request = httpc_->create_request(
      httpc_, kIotaHttpMethodGet, "http://foo.bar", NULL);

  std::string data;
  httpc_->set_stream_response_callback(httpc_, request, data_saver_);
  httpc_->send_request(httpc_, request, data_saver_, &data);

  stream_response.AddChunk("abc");
  Run();
  EXPECT_EQ("abc", data);

  stream_response.AddChunk("def");
  stream_response.AddChunk("g");
  stream_response.Close();
  Run();

  EXPECT_EQ("abcdefg", data);
}

TEST_F(CurlHttpcTest, DanglingStreamingCleanup) {
  TestHttpcStreamingTextHtmlResponse stream_response;
  EXPECT_CALL(*test_httpc_, GetResponse(_, "http://foo.bar", _))
      .WillRepeatedly(Return(&stream_response));

  IotaHttpClientRequest* request = httpc_->create_request(
      httpc_, kIotaHttpMethodGet, "http://foo.bar", NULL);

  std::string data;
  httpc_->set_stream_response_callback(httpc_, request, data_saver_);
  httpc_->send_request(httpc_, request, data_saver_, &data);

  stream_response.AddChunk("abc");
  Run();
  EXPECT_EQ("abc", data);

  // Verifies that the request/response is cleaned up by heapcheck.
}

TEST_F(CurlHttpcTest, LargeResponse) {
  TestHttpcJsonResponse response(
      std::string(IOTA_HTTP_MAX_DATA_LENGTH * 2, 'a'));

  EXPECT_CALL(*test_httpc_,
              GetResponse(kIotaHttpMethodGet, "http://foo.bar", _))
      .WillOnce(Return(&response));

  IotaHttpClientRequest* request = httpc_->create_request(
      httpc_, kIotaHttpMethodGet, "http://foo.bar", NULL);

  uint32_t status = 0;
  httpc_->send_request(httpc_, request, status_saver_, &status);

  Run();

  EXPECT_EQ(200U, status);
}

}  //  namespace
}  //  namespace testing
}  //  namespace iota
