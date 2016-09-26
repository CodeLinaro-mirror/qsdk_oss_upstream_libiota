/*
 * Copyright 2016 Google Inc.
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *      http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

// GENERATED FILE, DO NOT EDIT.
// SOURCE: gwv/goog/interfaces/wall_switch_device.proto

#ifndef GOOG_WALL_SWITCH_DEVICE_H_
#define GOOG_WALL_SWITCH_DEVICE_H_

#include "iota/trait/trait.h"

#include "iota/trait/gen/goog_device.h"

#include "iota/trait/gen/goog_brightness.h"
#include "iota/trait/gen/goog_device.h"
#include "iota/trait/gen/goog_on_off.h"

#ifdef __cplusplus
extern "C" {
#endif

static const uint32_t kGoogWallSwitchDevice_Id = 0x00018004;

typedef struct GoogWallSwitchDevice_ GoogWallSwitchDevice;

// Definitions for optional components.
#define GoogWallSwitchDevice_WITHOUT_OPTIONAL_COMPONENTS 0
#define GoogWallSwitchDevice_WITH_DIMMER (1 << 0)
#define GoogWallSwitchDevice_WITH_ALL_COMPONENTS (~0)

/**
 * Create a new GoogWallSwitchDevice interface.
 *
 * Optional components can be enabled by or'ing together the defines above and
 * passing the result as the optional_components parameter.
 */
GoogWallSwitchDevice* GoogWallSwitchDevice_create(uint32_t optional_components,
                                                  void* user_data);

/**
 * Free the memory used by this interface object.
 *
 * If the component traits are still owned by the interface, they will be
 * destroyed as well.
 */
void GoogWallSwitchDevice_destroy(GoogWallSwitchDevice* self);

/**
 * Returns the number of traits enabled on this interface.
 */
uint16_t GoogWallSwitchDevice_get_trait_count(GoogWallSwitchDevice* self);

/**
 * Copy this interface's component traits into the given IotaTrait array.
 *
 * Callers must allocate the array before calling this function.  Use
 * iota_interface_get_trait_count to determine an appropriate size.
 */
void GoogWallSwitchDevice_get_traits(GoogWallSwitchDevice* self,
                                     IotaTrait** traits,
                                     uint16_t expected_trait_count);

/**
 * Releases ownership of the component traits, so that they are not freed by
 * GoogWallSwitchDevice_destroy.
 *
 * Call this function after calling create_trait_array in order to become the
 * owner of the component traits.  After this call, the interface will NULL out
 * its pointers to the component traits.  It'll be useless except for the fact
 * that the caller still needs to invoke GoogWallSwitchDevice_destroy to free
 * the interface object itself.
 */
void GoogWallSwitchDevice_release_traits(GoogWallSwitchDevice* self);

/**
 * Returns a pointer to the device component from this interface.
 *
 * May return NULL if the traits have been released.
 */
GoogDevice* GoogWallSwitchDevice_get_device(GoogWallSwitchDevice* self);

/**
 * Returns a pointer to the power_switch component from this interface.
 *
 * May return NULL if the traits have been released.
 */
GoogOnOff* GoogWallSwitchDevice_get_power_switch(GoogWallSwitchDevice* self);

/**
 * Returns a pointer to the dimmer component from this interface.
 *
 * May return NULL if this optional component is not enabled, or if the traits
 * have been released.
 */
GoogBrightness* GoogWallSwitchDevice_get_dimmer(GoogWallSwitchDevice* self);

#ifdef __cplusplus
}
#endif

#endif  // GOOG_WALL_SWITCH_DEVICE_H_
