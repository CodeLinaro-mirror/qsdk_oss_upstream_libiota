// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef LIBIOTA_INCLUDE_IOTA_TRAIT_BRIGHTNESS_H_
#define LIBIOTA_INCLUDE_IOTA_TRAIT_BRIGHTNESS_H_

#ifdef __cplusplus
extern "C" {
#endif

// TODO(dkhawk) delete this file

typedef struct IotaBrightnessTrait_ IotaBrightnessTrait;

/**
 * Mallocs and initializes brightness trait with the specified name.
 */
IotaBrightnessTrait* iota_brightness_trait_create(const char* name);

typedef struct { float brightness; } Brightness_SetConfig;

#define BRIGHTNESS_TRAIT "brightness"
#define BRIGHTNESS_TRAIT_SET_CONIG "setConfig"

#ifdef __cplusplus
}
#endif

#endif  // LIBIOTA_INCLUDE_TRAIT_BRIGHTNESS_H_
