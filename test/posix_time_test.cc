// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "gtest/gtest.h"
#include "platform/host/posix_time.h"

namespace iota {
namespace testing {

class TestTimeProvider {
 public:
  TestTimeProvider() : time_provider_(posix_iota_time_provider_create()) {
    assert(time_provider_ != 0);
  }
  ~TestTimeProvider() { posix_iota_time_provider_destroy(time_provider_); }
  time_t get_ticks() const { return time_provider_->get_ticks(time_provider_); }
  time_t get() const { return time_provider_->get(time_provider_); }
  uint32_t get_accuracy_bound() const {
    return time_provider_->get_accuracy_bound(time_provider_);
  }

 private:
  IotaTimeProvider* time_provider_;
};

}  // end of namespace testing
}  // end of namespace iota

using namespace iota::testing;

TEST(PosixTimeTest, Get) {
  ASSERT_GE(TestTimeProvider().get(), 0);
}

TEST(PosixTimeTest, GetTicks) {
  TestTimeProvider time_provider;
  time_t tick1 = time_provider.get_ticks();
  time_t tick2 = time_provider.get_ticks();

  time_t delta = tick2 - tick1;
  EXPECT_GE(1.0, delta);
  EXPECT_LE(0, delta);
}

TEST(PosixTimeTest, GetAccuracyBound) {
  EXPECT_EQ(10000, TestTimeProvider().get_accuracy_bound());
}
