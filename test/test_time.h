// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef LIBIOTA_TEST_TEST_TIME_H_
#define LIBIOTA_TEST_TEST_TIME_H_

#include <time.h>

#include "iota/provider/time.h"

namespace iota {
namespace testing {

class TestTimeProvider {
 public:
  struct ProviderHeader {
    IotaTimeProvider time;
    TestTimeProvider* self;
  };

  TestTimeProvider();

  time_t now() const { return now_; }
  time_t ticks() const { return ticks_; }
  int64_t ticks_ms() const { return ticks_ * 1000; }

  void set_now(time_t now) { now_ = now; }

  void AdvanceTime(time_t delta);

  IotaTimeProvider* provider() {
    return reinterpret_cast<IotaTimeProvider*>(&provider_);
  }

 private:
  time_t now_;
  time_t ticks_;
  ProviderHeader provider_;
};

}  // namespace testing
}  // namespace iota

#endif  // LIBIOTA_TEST_TEST_TIME_H_
