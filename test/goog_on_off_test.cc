// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "iota/trait/gen/goog_on_off.h"

#include "gtest/gtest.h"

TEST(OnOffTraitTest, DispatchTest) {
#if 0
  // Given a device, implement the OnOff trait, and ensure our
  // callback is called.

  IotaOnOffTrait* onOffTrait = iota_onoff_trait_create("switch");

  IotaTrait* traits = {
    { /* on off trait */}
  };

  IotaDevice* device = iota_device_create(&traits, iota_traits_count(traits));

  free(onOffTrait);

  iota_device_destroy(device);
#endif
}
