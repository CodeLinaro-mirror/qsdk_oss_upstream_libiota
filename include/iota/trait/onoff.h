// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef LIBIOTA_INCLUDE_IOTA_TRAIT_ONOFF_H_
#define LIBIOTA_INCLUDE_IOTA_TRAIT_ONOFF_H_

#include "iota/command.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct IotaOnOffTrait_ IotaOnOffTrait;

/**
 * Mallocs and initializes an onoff trait with the specified name.
 */
IotaOnOffTrait* iota_onoff_trait_create(const char* name);

typedef enum { ON_OFF_STATE_OFF = 0, ON_OFF_STATE_ON } OnOffStateValues;

extern const size_t kOnOffStateTableSize;
extern EnumConversion kOnOffStateTable[];

typedef struct { int state; } OnOff_SetConfig;

#define ON_OFF_TRAIT "onOff"
#define ON_OFF_TRAIT_SET_CONIG "setConfig"

extern const char kOnOffTraitConfigState[];

#ifdef __cplusplus
}
#endif

#endif  // LIBIOTA_INCLUDE_TRAIT_ONOFF_H_
