// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include <string>

#include "gtest/gtest.h"
#include "src/cloud/weave_http.h"
#include "test/buffer_util.h"
#include "test/test_daemon.h"

using ::testing::InSequence;
using ::testing::Return;
using ::testing::Invoke;
using ::testing::_;

namespace iota {
namespace testing {
namespace {

static size_t unreachable_callback_(IotaHttpClientResponse* response,
                                    IotaHttpClientError* error,
                                    void* user_data) {
  assert(false);
  return iota_buffer_get_length(&response->data_buf);
}

TEST(WeaveHttpTest, GetFailEarlyUrl) {
  TestDaemon daemon;

  // Make a really big url to fail the get builder early.
  std::vector<char> big_path(1000, 'a');
  // null terminate.
  big_path[big_path.size() - 1] = 0;

  IotaConstBuffer url_pieces[] = {
      iota_const_buffer_from_string("https://www.google.com"),
      iota_const_buffer_from_string(big_path.data()),
  };

  EXPECT_NE(kIotaStatusSuccess, iota_weave_cloud_send_get_with_oauth_(
                                    daemon.cloud(), url_pieces,
                                    sizeof(url_pieces) / sizeof(url_pieces[0]),
                                    nullptr, 0, unreachable_callback_));
}

TEST(WeaveHttpTest, GetFailEarlyAuthToken) {
  TestDaemon daemon;

  IotaConstBuffer url_pieces[] = {
      iota_const_buffer_from_string("https://www.google.com"),
  };

  // Fail the AddHeader call on Authorization.
  EXPECT_CALL(daemon.httpc(), CreateHttpcRequest(kIotaHttpMethodGet,
                                                 "https://www.google.com", _))
      .WillOnce(Invoke([&daemon](IotaHttpMethod method, const std::string& url,
                                 const std::string& data) {
        TestHttpcRequest* req =
            daemon.httpc().CreateDefaultHttpcRequest(method, url, data);
        EXPECT_CALL(*req, AddHeader("Authorization", _))
            .WillOnce(Return(kIotaStatusOAuthInsufficientSpace));
        return req;
      }));

  EXPECT_NE(kIotaStatusSuccess, iota_weave_cloud_send_get_with_oauth_(
                                    daemon.cloud(), url_pieces,
                                    sizeof(url_pieces) / sizeof(url_pieces[0]),
                                    nullptr, 0, unreachable_callback_));
}

TEST(WeaveHttpTest, GetFailEarlyDataSize) {
  TestDaemon daemon;

  IotaConstBuffer url_pieces[] = {
      iota_const_buffer_from_string("https://www.google.com"),
  };

  // Fail the CreateRequest call.
  EXPECT_CALL(daemon.httpc(), CreateHttpcRequest(kIotaHttpMethodGet,
                                                 "https://www.google.com", _))
      .WillOnce(Invoke([&daemon](IotaHttpMethod method, const std::string& url,
                                 const std::string& data) { return nullptr; }));

  EXPECT_NE(kIotaStatusSuccess, iota_weave_cloud_send_get_with_oauth_(
                                    daemon.cloud(), url_pieces,
                                    sizeof(url_pieces) / sizeof(url_pieces[0]),
                                    nullptr, 0, unreachable_callback_));
}

TEST(WeaveHttpTest, PatchFailEarlyUrl) {
  TestDaemon daemon;

  // Make a really big url to fail the get builder early.
  std::vector<char> big_path(1000, 'a');
  // null terminate.
  big_path[big_path.size() - 1] = 0;

  IotaConstBuffer url_pieces[] = {
      iota_const_buffer_from_string("https://www.google.com"),
      iota_const_buffer_from_string(big_path.data()),
  };

  TestBuffer data;
  EXPECT_NE(kIotaStatusSuccess,
            iota_weave_cloud_send_body_with_oauth_(
                kIotaHttpMethodPatch, kIotaHttpContentTypeJson, daemon.cloud(),
                url_pieces, sizeof(url_pieces) / sizeof(url_pieces[0]),
                &data.buf(), unreachable_callback_));
}

TEST(WeaveHttpTest, PatchFailEarlyAuthToken) {
  TestDaemon daemon;

  IotaConstBuffer url_pieces[] = {
      iota_const_buffer_from_string("https://www.google.com"),
  };

  // Fail the AddHeader call on Authorization.
  EXPECT_CALL(daemon.httpc(), CreateHttpcRequest(kIotaHttpMethodPatch,
                                                 "https://www.google.com", _))
      .WillOnce(Invoke([&daemon](IotaHttpMethod method, const std::string& url,
                                 const std::string& data) {
        TestHttpcRequest* req =
            daemon.httpc().CreateDefaultHttpcRequest(method, url, data);
        EXPECT_CALL(*req, AddHeader("Authorization", _))
            .WillOnce(Return(kIotaStatusOAuthInsufficientSpace));
        return req;
      }));

  TestBuffer data;
  EXPECT_NE(kIotaStatusSuccess,
            iota_weave_cloud_send_body_with_oauth_(
                kIotaHttpMethodPatch, kIotaHttpContentTypeJson, daemon.cloud(),
                url_pieces, sizeof(url_pieces) / sizeof(url_pieces[0]),
                &data.buf(), unreachable_callback_));
}

TEST(WeaveHttpTest, PatchFailEarlyContentType) {
  TestDaemon daemon;

  IotaConstBuffer url_pieces[] = {
      iota_const_buffer_from_string("https://www.google.com"),
  };

  // Fail the AddHeader call on Content Type.
  EXPECT_CALL(daemon.httpc(), CreateHttpcRequest(kIotaHttpMethodPatch,
                                                 "https://www.google.com", _))
      .WillOnce(Invoke([&daemon](IotaHttpMethod method, const std::string& url,
                                 const std::string& data) {
        TestHttpcRequest* req =
            daemon.httpc().CreateDefaultHttpcRequest(method, url, data);
        EXPECT_CALL(*req, AddHeader(_, _)).WillOnce(Return(kIotaStatusSuccess));
        EXPECT_CALL(*req, AddHeader("Content-Type", _))
            .WillOnce(Return(kIotaStatusOAuthInsufficientSpace));
        return req;
      }));

  TestBuffer data;
  EXPECT_NE(kIotaStatusSuccess,
            iota_weave_cloud_send_body_with_oauth_(
                kIotaHttpMethodPatch, kIotaHttpContentTypeJson, daemon.cloud(),
                url_pieces, sizeof(url_pieces) / sizeof(url_pieces[0]),
                &data.buf(), unreachable_callback_));
}

TEST(WeaveHttpTest, PatchFailEarlyDataSize) {
  TestDaemon daemon;

  IotaConstBuffer url_pieces[] = {
      iota_const_buffer_from_string("https://www.google.com"),
  };

  // Fail the CreateRequest call.
  EXPECT_CALL(daemon.httpc(), CreateHttpcRequest(kIotaHttpMethodPatch,
                                                 "https://www.google.com", _))
      .WillOnce(Invoke([&daemon](IotaHttpMethod method, const std::string& url,
                                 const std::string& data) { return nullptr; }));

  TestBuffer data;
  EXPECT_NE(kIotaStatusSuccess,
            iota_weave_cloud_send_body_with_oauth_(
                kIotaHttpMethodPatch, kIotaHttpContentTypeJson, daemon.cloud(),
                url_pieces, sizeof(url_pieces) / sizeof(url_pieces[0]),
                &data.buf(), unreachable_callback_));
}

}  //  namespace
}  //  namespace testing
}  //  namespace iota
