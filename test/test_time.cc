// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "test/test_time.h"

namespace iota {
namespace testing {

static time_t get_time_(IotaTimeProvider* provider) {
  TestTimeProvider::ProviderHeader* header =
      reinterpret_cast<TestTimeProvider::ProviderHeader*>(provider);
  return header->self->now();
}

static time_t get_ticks_(IotaTimeProvider* provider) {
  TestTimeProvider::ProviderHeader* header =
      reinterpret_cast<TestTimeProvider::ProviderHeader*>(provider);
  return header->self->ticks();
}

static uint32_t get_accuracy_bound_(IotaTimeProvider* provider) {
  TestTimeProvider::ProviderHeader* header =
      reinterpret_cast<TestTimeProvider::ProviderHeader*>(provider);
  return header->self->accuracy_bound();
}

TestTimeProvider::TestTimeProvider() : now_(100000000), ticks_(0) {
  provider_.time.get = &get_time_;
  provider_.time.get_ticks = &get_ticks_;
  provider_.time.get_accuracy_bound = &get_accuracy_bound_;
  provider_.self = this;
}

void TestTimeProvider::AdvanceTime(time_t delta) {
  now_ += delta;
  ticks_ += delta;
}

}  // namespace testing
}  // namespace iota
