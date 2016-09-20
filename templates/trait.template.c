/*
 * Copyright {{year}} Google Inc.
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

%% do set_dest_file(env.src_dir, c_source(trait))

// GENERATED FILE, DO NOT EDIT.
// SOURCE: {{trait.source_file}}

#include "iota/trait/gen/{{ c_header(trait) }}"

#include "iota/alloc.h"
#include "iota/const_buffer.h"
#include "iota/json_parser.h"
#include "iota/status.h"

#include <assert.h>
#include <float.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>

#include "src/json_encoder.h"
#include "src/log.h"
#include "src/trait/command_context.h"
#include "src/trait/trait.h"
#include "third_party/jsmn/jsmn.h"

## START MACROS
%% macro encode_struct(struct_name, field_list)
bool {{ struct_name }}_json_encode_callback_(
    IotaJsonObjectCallbackContext* context,
    const void* data) {

%% if not field_list
  // No fields.
%% else

  // The struct we're trying to encode.
  const {{ struct_name }}* obj = (const {{ struct_name }}*) data;
  IotaJsonObjectPair pair = {};

%%   for field in field_list
  pair = iota_json_object_pair(
      {{ quote(field.camel_name) }},
%%     if is_field(field, 'STRUCT')
      iota_json_object_callback(
          {{ c_type(field, 'json_encode_callback_') }},
          &obj->{{field.name}})
%% elif is_field(field, 'ENUM')
      iota_json_string({{ c_type(field, 'value_to_str') }}(obj->{{field.name}}))
%% elif c_type(field) == 'char'
      iota_json_string(obj->{{field.name}})
%% elif c_type(field) == 'bool'
      iota_json_boolean(obj->{{field.name}})
%% elif c_type(field) == 'uint16_t'
      iota_json_uint16(obj->{{field.name}})
%% elif c_type(field) == 'int16_t'
      iota_json_int16(obj->{{field.name}})
%% elif c_type(field) == 'uint32_t'
      iota_json_uint32(obj->{{field.name}})
%% elif c_type(field) == 'int32_t'
      iota_json_int32(obj->{{field.name}})
%% elif c_type(field) == 'uint64_t'
      iota_json_uint64(obj->{{field.name}})
%% elif c_type(field) == 'int64_t'
      iota_json_int64(obj->{{field.name}})
%% elif c_type(field) == 'float'
      iota_json_float(obj->{{field.name}})
%% elif c_type(field) == 'double'
      iota_json_double(obj->{{field.name}})
%%     else
      {{ error('Unknown c_type: ' + c_type(field)) }}
%%     endif
  );
  if (!iota_json_object_callback_append(context, &pair)) {
    return false;
  }

%%   endfor

%% endif
## end "if not fields"

  return true;
}
%% endmacro

%% macro decode_struct(struct_name, field_lists)
IotaStatus {{ struct_name }}_jsmn_decode_(
    const IotaJsonContext* json_context,
    size_t parent_token,
    {{ struct_name }}* obj) {

%% if not field_lists
  // No fields.
  return kIotaStatusSuccess;
%% else

  IotaField config_params_table[] = {
%%  for field in field_lists
%%    if is_field(field, 'STRUCT')
        // TODO(rginda): Decode nested struct {{ field.name }} as
        // {{ c_type(field) }}.

%%    elif is_field(field, 'ENUM')
        iota_field_enum(
          {{ quote(field.camel_name) }}, (int*)(&obj->{{ field.name }}),
            kIotaFieldRequired,
            (EnumParserCallback){{ c_type(field, 'str_to_value') }}),
%%    elif c_type(field) == 'float'
        iota_field_float(
          {{ quote(field.camel_name) }}, &obj->{{ field.name }},
          kIotaFieldRequired,
          {{ field.metadata.min_value if field.metadata.min_value != None
                else '-FLT_MAX' }},
          {{ field.metadata.max_value if field.metadata.max_value != None
                else 'FLT_MAX' }}),
%%    elif c_type(field) == 'char'
        iota_field_string(
          {{ quote(field.camel_name) }}, obj->{{ field.name }},
          kIotaFieldRequired,
          sizeof(obj->{{ field.name }})),
%%    elif c_type(field) == 'int32_t'
        iota_field_integer(
          {{ quote(field.camel_name) }}, &obj->{{ field.name }},
          kIotaFieldRequired,
          {{ field.metadata.min_value if field.metadata.min_value != None
                else 'INT32_MIN' }},
          {{ field.metadata.max_value if field.metadata.max_value != None
                else 'INT32_MAX' }}),
%%    elif c_type(field) == 'uint32_t'
{{ error('TODO(rginda): Implement iota_field_uinteger32.') }}
%%    elif c_type(field) == 'int64_t'
        iota_field_integer64(
          {{ quote(field.camel_name) }}, &obj->{{ field.name }},
          kIotaFieldRequired,
          {{ field.metadata.min_value if field.metadata.min_value != None
                else 'INT64_MIN' }},
          {{ field.metadata.max_value if field.metadata.max_value != None
                else 'INT64_MAX' }}),
%%    elif c_type(field) == 'uint64_t'
{{ error('TODO(rginda): Implement iota_field_uinteger64.') }}
%%    elif c_type(field) == 'bool'
        iota_field_boolean(
          {{ quote(field.camel_name) }}, &obj->{{ field.name }},
          kIotaFieldRequired),
%%    else
{{ error('Unknown c_type: ' + c_type(field)) }}
%%    endif
%%  endfor
  };

  return iota_scan_json(json_context, config_params_table,
                        iota_field_count(sizeof(config_params_table)),
                        parent_token);
%% endif
}
%% endmacro

%% macro declare_enum(enum_name, pair_list)
/** Convert a {{ enum_name }} enum value to a string. */
const char* {{ c_type(enum_name, 'value_to_str') }}(
    {{ enum_name }} value) {
  switch (value) {
%% for enum_pair in pair_list
%%   if enum_pair.number > 0
    case {{ enum_pair.number }}:
      return {{ quote(enum_pair.camel_name) }};
%%   endif
%% endfor
    default:
      return "unknown";
  }
}

/** Convert a {{ enum_name }} enum string to a value. */
{{ enum_name }} {{ c_type(enum_name, 'str_to_value') }}(
    const IotaConstBuffer* buffer) {
%% for enum_pair in pair_list
%%   if enum_pair.number > 0
    if (iota_const_buffer_strcmp(
            buffer, {{ quote(enum_pair.camel_name) }}) == 0) {
      return {{ c_type(enum_pair) }};
    }
%%   endif
%% endfor

  return ({{ enum_name }})0;
}
%% endmacro

## END MACROS

/** Root struct for the {{ c_type(trait) }} trait. */
struct {{ c_type(trait) }}_ {
  IotaTrait base;
  {{ c_type(trait, 'State') }} state;
  {{ c_type(trait, 'Handlers') }} handlers;
};

%% if trait.command_list
{{ declare_enum(c_type(trait.error_list), trait.error_list) }}
%% endif

%% for enum in trait.enum_list
{{ declare_enum(c_type(enum), enum.pair_list) }}
%% endfor

## START OBJECTS
%% for struct in trait.struct_list
/**
 * Iota JSON Encoder callback for the {{ c_type(struct) }} object.
 */
{{ encode_struct(c_type(struct), struct.field_list) }}

/**
 * Decode a {{ c_type(struct) }} object from a tokenized JSON buffer.
 */
{{ decode_struct(c_type(struct), struct.field_list) }}
%% endfor
## END OBJECTS

## START COMMANDS
%% for command in trait.command_list
{#
/** Iota JSON Encoder callback for {{ c_type(command.parameter_list) }}. */
{{ encode_struct(c_type(command.parameter_list)) }}
#}

/**
 * Decode a {{ c_type(command.parameter_list) }} object from a tokenized JSON
 * buffer.
 */
{{ decode_struct(c_type(command.parameter_list), command.parameter_list) }}

%% if command.result_list
/** Iota JSON Encoder callback for {{ c_type(command.result_list) }}. */
{{ encode_struct(c_type(command.result_list), command.result_list) }}
%% endif

/** {{ c_type(trait) }} specific dispatch method. */
IotaStatus {{ c_type(command, 'dispatch_') }}(
    {{ c_type(trait) }}* self,
    IotaTraitCommandContext *command,
    IotaBuffer* result_buffer) {
  {{ c_type(command.parameter_list) }} params = {};
  {{ c_type(command.result_list) }} results = {};
  {{ c_type(trait.error_list) }} error;
  if (self->handlers.{{ command.underscore_name }} != NULL) {
    IotaStatus status = {{ c_type(command.parameter_list, 'jsmn_decode_')}}(
        (const IotaJsonContext*)command, command->parameter_index, &params);
    if (!is_iota_status_success(status)) {
      return status;
    }

    IotaTraitCallbackStatus callback_status =
          self->handlers.{{ command.underscore_name }}(
        self,
        &params,
        &results,
        &error,
        iota_trait_get_user_data((IotaTrait*)self));

    if (callback_status != kIotaTraitCallbackStatusSuccess) {
      IotaJsonObjectPair values[] = {
        iota_json_object_pair(
            "code", iota_json_string(
                {{ c_type(trait.error_list, 'value_to_str') }}(error))),
      };

      IotaJsonObject object =
          iota_json_object(values, iota_json_object_pair_count(sizeof(values)));

      if (!iota_json_encode_object(&object, result_buffer)) {
        return kIotaStatusTraitErrorEncodingFailure;
      }
      return kIotaStatusTraitCallbackFailure;
    } else {
%% if command.result_list
      IotaJsonValue value =
          iota_json_object_callback(
              {{ c_type(command, 'Results', 'json_encode_callback_') }},
              (void*)self);

      if (!iota_json_encode_value(&value, result_buffer)) {
        return kIotaStatusTraitErrorEncodingFailure;
      }
%% else
          // No results
%% endif
    }
  } else {
    IOTA_LOG_WARN("No handler for command: %s",
                  {{ quote(command.underscore_name) }});
    return kIotaStatusTraitNoHandlerForCommand;
  }

  return kIotaStatusSuccess;
}
%% endfor
## END COMMANDS

/** Iota JSON Encoder callback for {{ c_type(trait.state_list) }}. */
{{ encode_struct(c_type(trait.state_list), trait.state_list) }}

/**
 * Decode a {{ c_type(trait.state_list) }} object from a tokenized JSON buffer.
 */
{{ decode_struct(c_type(trait, 'State'), trait.state_list) }}

/** Generic destroy callback for the IotaTrait vtable. */
static void {{ c_type(trait, 'destroy_') }}(
    IotaTrait* self) {
  {{ c_type(trait, 'destroy') }}(({{ c_type(trait) }}*)self);
}

/** Generic dispatch callback for the IotaTrait vtable. */
static IotaStatus {{ c_type(trait, 'dispatch_') }}(
    IotaTrait* self,
    IotaTraitCommandContext* command,
    IotaBuffer* result) {
  return {{ c_type(trait, 'dispatch') }}(
      ({{c_type(trait)}}*)self, command, result);
}

/** Generic encode_state callback for the IotaTrait vtable. */
static bool {{ c_type(trait, 'encode_state_') }}(
    const IotaTrait* self,
    IotaJsonObjectCallbackContext* context) {
  {{ c_type(trait) }}* trait = ({{ c_type(trait) }}*)self;
  return {{ c_type(trait.state_list, 'json_encode_callback_') }}(
      context, (void*)(&trait->state));
}

/** IotaTrait vtable for the {{ c_type(trait) }} trait. */
static const IotaTraitVtable {{ c_const(trait, 'vtable') }} = {
    .destroy = {{ c_type(trait, 'destroy_') }},
    .dispatch = {{ c_type(trait, 'dispatch_') }},
    .encode_state = {{ c_type(trait, 'encode_state_') }},
};

/** {{ c_type(trait) }} specific create method. */
{{ c_type(trait) }}* {{ c_type(trait, 'create') }}(
    const char* name,
    void* user_data) {
  {{ c_type(trait) }}* self = ({{ c_type(trait) }}*)IOTA_ALLOC(
      sizeof({{ c_type(trait) }}));
  assert(self != NULL);

  *self = ({{ c_type(trait) }}){
    .base = iota_trait_create(&{{ c_const(trait, 'vtable') }},
                              {{ c_const(trait, 'Id') }},
                              {{ c_const(trait, 'Name') }},
                              name,
                              iota_json_raw({{ c_const(trait, 'JsonSchema') }}),
                              user_data)
  };

  return self;
}

/** {{ c_type(trait) }} specific destroy method. */
void {{ c_type(trait, 'destroy') }}({{ c_type(trait) }}* self) {
  IOTA_FREE(self);
}

/** {{ c_type(trait) }} specific callback setter. */
void {{ c_type(trait, 'set_callbacks') }}({{ c_type(trait) }}* self,
    {{ c_type(trait, 'Handlers') }} handlers) {
  self->handlers = handlers;
}

%% if trait.struct_list
%% for struct in trait.struct_list
/** State change detector for {{ c_type(struct) }}. */
static bool {{ c_type(struct, 'eq_') }}(
    const {{ c_type(struct) }}* a,
    const {{ c_type(struct) }}* b) {
%% for field in struct.field_list
%%   if c_type(field) == 'char'
      if (strcmp(a->{{field.name}}, b->{{field.name}}) != 0) {
        return false;
      }
%%   elif is_field(field, 'STRUCT')
      if (!{{ c_type(field, 'eq_') }}(
              &a->{{field.name}}, &b->{{field.name}})) {
        return false;
      }
%%   else
      if (a->{{field.name}} != b->{{field.name}}) {
        return false;
      }
%%   endif
%% endfor
  return true;
}
%% endfor
%% endif

/** State change detector. */
static bool state_eq_(const {{ c_type(trait.state_list) }}* a,
                      const {{ c_type(trait.state_list) }}* b) {
%% if trait.state_list
%%   for field in trait.state_list
%%     if c_type(field) == 'char'
      if (strcmp(a->{{field.name}}, b->{{field.name}}) != 0) {
        return false;
      }
%%     elif not is_field(field, 'STRUCT')
      if (a->{{field.name}} != b->{{field.name}}) {
        return false;
      }
%%     else
      if (!{{ c_type(field, 'eq_') }}(
              &a->{{field.name}}, &b->{{field.name}})) {
        return false;
      }
%%     endif
%%   endfor
%% else
     // No state fields.
%% endif
    return true;
}

void {{ c_type(trait, 'set_state') }}(
    {{ c_type(trait) }}* self,
    const {{ c_type(trait.state_list) }}* state) {
  if (!state_eq_(&self->state, state)) {
    self->state = *state;
    iota_trait_notify_state_change(&self->base);
  }
}

void {{ c_type(trait, 'get_state') }}(
    {{ c_type(trait) }}* self,
    {{ c_type(trait.state_list) }}* state) {
  *state = self->state;
}

/** {{ c_type(trait) }} specific dispatch method. */
IotaStatus {{ c_type(trait, 'dispatch') }}(
    {{ c_type(trait) }}* self,
    IotaTraitCommandContext *command,
    IotaBuffer* result) {
  if (iota_const_buffer_strcmp(&command->component_name,
                               self->base.name) != 0) {
    return kIotaStatusTraitComponentNotFound;
  }

%% for command in trait.command_list
  if (iota_const_buffer_strcmp(
      &command->command_name,
      {{ quote(trait.camel_name + '.' + command.camel_name) }}) == 0) {
    return {{ c_type(command, 'dispatch_') }}(
        self, command, result);
  }
%% endfor
  return kIotaStatusTraitCommandNotFound;
}

const char {{ c_const(trait, 'JsonSchema') }}[] =
{{ quote(json_schema(trait)) }};
