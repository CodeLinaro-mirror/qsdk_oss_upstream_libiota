// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef LIBIOTA_TEST_FAKE_CURL_H_
#define LIBIOTA_TEST_FAKE_CURL_H_

#include <memory>
#include <vector>

#include "iota/provider/httpc.h"
#include "test/test_httpc.h"

namespace iota {
namespace testing {

struct FakeCurlEasy;

struct FakeCurlMulti {
  FakeCurlMulti(std::unique_ptr<TestHttpcProvider> httpc)
      : test_httpc(std::move(httpc)) {}

  std::unique_ptr<TestHttpcProvider> test_httpc;
  std::vector<FakeCurlEasy*> active;
};

/**
 * Global pointer used by the fake curl library functions to dispatch into a
 * TestHttpcProvider.
 *
 * Must be initialized by the test.
 */
extern FakeCurlMulti* global_fake_curl_multi;

}  // namespace testing
}  // namespace iota

#endif  // LIBIOTA_TEST_FAKE_CURL_H_
