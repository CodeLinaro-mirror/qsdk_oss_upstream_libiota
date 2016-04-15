// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef LIBIOTA_INCLUDE_IOTA_TRAIT_ONOFF_H_
#define LIBIOTA_INCLUDE_IOTA_TRAIT_ONOFF_H_

#ifdef __cplusplus
extern "C" {
#endif

typedef struct IotaOnOffTrait_ IotaOnOffTrait;

/**
 * Mallocs and initializes an onoff trait with the specified name.
 */
IotaOnOffTrait* iota_onoff_trait_create(const char* name);

#ifdef __cplusplus
}
#endif

#endif  // LIBIOTA_INCLUDE_TRAIT_ONOFF_H_
