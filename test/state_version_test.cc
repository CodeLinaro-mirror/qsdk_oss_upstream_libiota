// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include <limits>

#include "iota/state_version.h"
#include "gtest/gtest.h"

namespace iota {
namespace testing {
namespace {

TEST(StateVersionTest, RegularIncrement) {
  IotaStateVersion a = 0;
  IotaStateVersion b = 0;

  EXPECT_TRUE(is_iota_state_version_before_equal(a, b));

  ++a;

  EXPECT_FALSE(is_iota_state_version_before_equal(a, b));

  b += 5;

  EXPECT_TRUE(is_iota_state_version_before_equal(a, b));
}

TEST(StateVersionTest, OverflowIncrement) {
  IotaStateVersion a = 0;
  IotaStateVersion b = 0;

  a = b = std::numeric_limits<IotaStateVersion>::max();

  EXPECT_TRUE(is_iota_state_version_before_equal(a, b));

  ++b;

  EXPECT_TRUE(is_iota_state_version_before_equal(a, b));

  b += std::numeric_limits<IotaStateVersion>::max() / 2 - 1;

  EXPECT_TRUE(is_iota_state_version_before_equal(a, b));

  // Flips when the delta is MAX / 2.
  b += 1;

  EXPECT_FALSE(is_iota_state_version_before_equal(a, b));
}

}  //  namespace
}  //  namespace testing
}  //  namespace iota
