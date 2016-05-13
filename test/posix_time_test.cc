// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "gtest/gtest.h"
#include "platform/host/posix_time.h"

namespace iota {
namespace testing {
namespace {

class ProviderWrapper {
 public:
  ProviderWrapper() : time_provider_(posix_iota_time_provider_create()) {
    assert(time_provider_ != nullptr);
  }
  ~ProviderWrapper() { posix_iota_time_provider_destroy(time_provider_); }
  time_t get_ticks() const { return time_provider_->get_ticks(time_provider_); }
  time_t get() const { return time_provider_->get(time_provider_); }
  uint32_t get_accuracy_bound() const {
    return time_provider_->get_accuracy_bound(time_provider_);
  }

 private:
  IotaTimeProvider* time_provider_;
};

TEST(PosixTimeTest, Get) {
  ASSERT_LE(0, ProviderWrapper().get());
}

TEST(PosixTimeTest, GetTicks) {
  ProviderWrapper time_provider;
  time_t tick1 = time_provider.get_ticks();
  time_t tick2 = time_provider.get_ticks();

  time_t delta = tick2 - tick1;
  EXPECT_GE(1.0, delta);
  EXPECT_LE(0, delta);
}

TEST(PosixTimeTest, GetAccuracyBound) {
  EXPECT_EQ(10000U, ProviderWrapper().get_accuracy_bound());
}

}  //  namespace
}  //  namespace testing
}  //  namespace iota
