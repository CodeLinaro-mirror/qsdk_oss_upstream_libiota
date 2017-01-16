/*
 * Copyright 2017 Google Inc.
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

#ifndef LIBIOTA_EXAMPLES_COMMON_DEVICES_TELEVISION_TRAITS_H_
#define LIBIOTA_EXAMPLES_COMMON_DEVICES_TELEVISION_TRAITS_H_

#ifdef __cplusplus
extern "C" {
#endif

#include "iota/schema/interfaces/goog_television_device.h"

IotaTraitCallbackStatus television_device_trait_setconfig(
    GoogDevice* self,
    GoogDevice_SetConfig_Params* params,
    GoogDevice_SetConfig_Results* result,
    GoogDevice_Errors* errors,
    void* user_data);

IotaTraitCallbackStatus television_on_off_trait_setconfig(
    GoogOnOff* self,
    GoogOnOff_SetConfig_Params* params,
    GoogOnOff_SetConfig_Results* result,
    GoogOnOff_Errors* errors,
    void* user_data);

IotaTraitCallbackStatus television_volume_setting_trait_setconfig(
    GoogVolumeSetting* self,
    GoogVolumeSetting_SetConfig_Params* params,
    GoogVolumeSetting_SetConfig_Results* result,
    GoogVolumeSetting_Errors* error,
    void* user_data);

IotaTraitCallbackStatus television_video_inputs_trait_setconfig(
    GoogVideoInputs* self,
    GoogVideoInputs_SetConfig_Params* params,
    GoogVideoInputs_SetConfig_Results* result,
    GoogVideoInputs_Errors* error,
    void* user_data);

#ifdef __cplusplus
}
#endif

#endif  // LIBIOTA_EXAMPLES_COMMON_DEVICES_TELEVISION_TRAITS_H_
