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

// GENERATED FILE, DO NOT EDIT.
// SOURCE: gwv/test/basic_arrays.proto

#include "test/schema/include/traits/test_simple_arrays.h"

#include "iota/alloc.h"
#include "iota/const_buffer.h"
#include "iota/json_encoder.h"
#include "iota/json_parser.h"
#include "iota/status.h"
#include "jsmn.h"

#include <assert.h>
#include <float.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>

#include "src/log.h"
#include "src/schema/trait.h"
#include "src/schema/command_context.h"

/** Root struct for the TestSimpleArrays trait. */
struct TestSimpleArrays_ {
  IotaTrait base;
  TestSimpleArrays_State state;
  TestSimpleArrays_Handlers handlers;
};

/** TestSimpleArrays specific dispatch method. */
IotaStatus TestSimpleArrays_NestedParams_dispatch_(
    TestSimpleArrays* self,
    IotaTraitCommandContext* command,
    IotaBuffer* result_buffer) {
  if (self->handlers.nested_params == NULL) {
    IOTA_LOG_WARN("No handler for command: %s", "nested_params");
    return kIotaStatusTraitNoHandlerForCommand;
  }

  TestSimpleArrays_NestedParams_Params params = {};
  TestSimpleArrays_NestedParams_Params_init(&params, NULL, NULL);
  TestSimpleArrays_NestedParams_Results results = {};
  TestSimpleArrays_NestedParams_Results_init(&results, NULL, NULL);
  TestSimpleArrays_Errors error = 0;

  IotaStatus status = TestSimpleArrays_NestedParams_Params_json_decode_callback(
      (const IotaJsonContext*)command, command->parameter_index, &params);
  if (is_iota_status_success(status)) {
    IotaTraitCallbackStatus callback_status = self->handlers.nested_params(
        self, &params, &results, &error,
        iota_trait_get_user_data((IotaTrait*)self));

    if (callback_status == kIotaTraitCallbackStatusSuccess) {
      // No results map defined for TestSimpleArrays_NestedParams, nothing to
      // encode.
    } else {
      IotaJsonObjectPair values[] = {
          iota_json_object_pair(
              "code",
              iota_json_string(TestSimpleArrays_Errors_value_to_str(error))),
      };

      IotaJsonObject object =
          iota_json_object(values, iota_json_object_pair_count(sizeof(values)));

      if (!iota_json_encode_object(&object, result_buffer)) {
        status = kIotaStatusTraitErrorEncodingFailure;
      } else {
        status = kIotaStatusTraitCallbackFailure;
      }
    }
  }

  TestSimpleArrays_NestedParams_Params_deinit(&params);
  TestSimpleArrays_NestedParams_Results_deinit(&results);

  return status;
}

/** Generic destroy callback for the IotaTrait vtable. */
static void TestSimpleArrays_destroy_(IotaTrait* self) {
  TestSimpleArrays_destroy((TestSimpleArrays*)self);
}

/** Generic dispatch callback for the IotaTrait vtable. */
static IotaStatus TestSimpleArrays_dispatch_(IotaTrait* self,
                                             IotaTraitCommandContext* command,
                                             IotaBuffer* result) {
  return TestSimpleArrays_dispatch((TestSimpleArrays*)self, command, result);
}

/** Generic encode_state callback for the IotaTrait vtable. */
static bool TestSimpleArrays_encode_state_(const IotaTrait* self,
                                           IotaJsonValue* state) {
  TestSimpleArrays* trait = (TestSimpleArrays*)self;
  *state = iota_json_object_callback(
      TestSimpleArrays_State_json_encode_callback, (void*)(&trait->state));
  return true;
}

static void TestSimpleArrays_on_state_change_(TestSimpleArrays_State* state,
                                              void* data) {
  TestSimpleArrays* self = (TestSimpleArrays*)data;
  iota_trait_notify_state_change((IotaTrait*)self);
}

/** IotaTrait vtable for the TestSimpleArrays trait. */
static const IotaTraitVtable kTestSimpleArrays_vtable = {
    .destroy = TestSimpleArrays_destroy_,
    .dispatch = TestSimpleArrays_dispatch_,
    .encode_state = TestSimpleArrays_encode_state_,
};

/** TestSimpleArrays specific create method. */
TestSimpleArrays* TestSimpleArrays_create(const char* name) {
  TestSimpleArrays* self =
      (TestSimpleArrays*)IOTA_ALLOC(sizeof(TestSimpleArrays));
  assert(self != NULL);

  *self = (TestSimpleArrays){
      .base = iota_trait_create(&kTestSimpleArrays_vtable, kTestSimpleArrays_Id,
                                kTestSimpleArrays_Name, name,
                                iota_json_raw(kTestSimpleArrays_JsonSchema))};

  TestSimpleArrays_State_init(&self->state, TestSimpleArrays_on_state_change_,
                              self);

  return self;
}

/** TestSimpleArrays specific destroy method. */
void TestSimpleArrays_destroy(TestSimpleArrays* self) {
  TestSimpleArrays_State_deinit(&self->state);
  IOTA_FREE(self);
}

/** TestSimpleArrays specific callback setter. */
void TestSimpleArrays_set_callbacks(TestSimpleArrays* self,
                                    void* user_data,
                                    TestSimpleArrays_Handlers handlers) {
  self->handlers = handlers;
  iota_trait_set_user_data((IotaTrait*)self, user_data);
}

TestSimpleArrays_State* TestSimpleArrays_get_state(TestSimpleArrays* self) {
  return &self->state;
}

/** TestSimpleArrays specific dispatch method. */
IotaStatus TestSimpleArrays_dispatch(TestSimpleArrays* self,
                                     IotaTraitCommandContext* command,
                                     IotaBuffer* result) {
  if (iota_const_buffer_strcmp(&command->component_name, self->base.name) !=
      0) {
    return kIotaStatusTraitComponentNotFound;
  }

  if (iota_const_buffer_strcmp(&command->command_name,
                               "_simpleArrays.nestedParams") == 0) {
    return TestSimpleArrays_NestedParams_dispatch_(self, command, result);
  }
  return kIotaStatusTraitCommandNotFound;
}

const char kTestSimpleArrays_JsonSchema[] =
    "{\"commands\": {\"nestedParams\": {\"parameters\": {\"oneData\": "
    "{\"type\": \"object\", \"additionalProperties\": false, \"properties\": "
    "{\"oneNestedData\": {\"type\": \"object\", \"additionalProperties\": "
    "false, \"properties\": {\"oneNestedInt\": {\"type\": \"integer\"}, "
    "\"oneNestedString\": {\"type\": \"string\"}}}, \"nestedDataList\": "
    "{\"type\": \"array\", \"items\": {\"type\": \"object\", "
    "\"additionalProperties\": false, \"properties\": {\"oneNestedInt\": "
    "{\"type\": \"integer\"}, \"oneNestedString\": {\"type\": "
    "\"string\"}}}}}}, \"dataList\": {\"type\": \"array\", \"items\": "
    "{\"type\": \"object\", \"additionalProperties\": false, \"properties\": "
    "{\"oneNestedData\": {\"type\": \"object\", \"additionalProperties\": "
    "false, \"properties\": {\"oneNestedInt\": {\"type\": \"integer\"}, "
    "\"oneNestedString\": {\"type\": \"string\"}}}, \"nestedDataList\": "
    "{\"type\": \"array\", \"items\": {\"type\": \"object\", "
    "\"additionalProperties\": false, \"properties\": {\"oneNestedInt\": "
    "{\"type\": \"integer\"}, \"oneNestedString\": {\"type\": "
    "\"string\"}}}}}}}}}}, \"state\": {\"oneData\": {\"type\": \"object\", "
    "\"additionalProperties\": false, \"properties\": {\"oneNestedData\": "
    "{\"type\": \"object\", \"additionalProperties\": false, \"properties\": "
    "{\"oneNestedInt\": {\"type\": \"integer\"}, \"oneNestedString\": "
    "{\"type\": \"string\"}}}, \"nestedDataList\": {\"type\": \"array\", "
    "\"items\": {\"type\": \"object\", \"additionalProperties\": false, "
    "\"properties\": {\"oneNestedInt\": {\"type\": \"integer\"}, "
    "\"oneNestedString\": {\"type\": \"string\"}}}}}}, \"dataList\": "
    "{\"type\": \"array\", \"items\": {\"type\": \"object\", "
    "\"additionalProperties\": false, \"properties\": {\"oneNestedData\": "
    "{\"type\": \"object\", \"additionalProperties\": false, \"properties\": "
    "{\"oneNestedInt\": {\"type\": \"integer\"}, \"oneNestedString\": "
    "{\"type\": \"string\"}}}, \"nestedDataList\": {\"type\": \"array\", "
    "\"items\": {\"type\": \"object\", \"additionalProperties\": false, "
    "\"properties\": {\"oneNestedInt\": {\"type\": \"integer\"}, "
    "\"oneNestedString\": {\"type\": \"string\"}}}}}}}}}";
