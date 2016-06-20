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

// GENERATED FILE, DO NOT EDIT.
// SOURCE: {{trait.proto_filename}}

#include "{{ trait_header() }}"

#include "iota/alloc.h"
#include "iota/const_buffer.h"
#include "iota/json_parser.h"
#include "iota/status.h"

#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>

#include "src/json_encoder.h"
#include "src/log.h"
#include "src/trait/command_context.h"
#include "third_party/jsmn/jsmn.h"

## START MACROS
%% macro encode_struct(struct_name, fields)
bool {{ struct_name }}_json_encode_callback_(
    IotaJsonObjectCallbackContext* context,
    const void* data) {

%% if not fields
  // No fields.
%% else

  // The struct we're trying to encode.
  const {{ struct_name }}* obj = (const {{ struct_name }}*) data;
  IotaJsonObjectPair pair = {};

%%   for field in fields
  pair = iota_json_object_pair(
      {{ quote(field.camel_name) }},
%%     if field.is_object
      iota_json_object_callback(
          {{ field.c_type + '_json_encode_callback_' }},
          &obj->{{field.name}})
%% elif field.is_enum
      iota_json_string({{ field.c_type }}_value_to_str(obj->{{field.name}}))
%% elif field.c_type == 'char'
      iota_json_string(obj->{{field.name}})
%% elif field.c_type == 'bool'
      iota_json_boolean(obj->{{field.name}})
%% elif field.c_type == 'uint16_t'
      iota_json_uint16(obj->{{field.name}})
%% elif field.c_type == 'int16_t'
      iota_json_int16(obj->{{field.name}})
%% elif field.c_type == 'uint32_t'
      iota_json_uint32(obj->{{field.name}})
%% elif field.c_type == 'int32_t'
      iota_json_int32(obj->{{field.name}})
%% elif field.c_type == 'uint64_t'
      iota_json_uint64(obj->{{field.name}})
%% elif field.c_type == 'int64_t'
      iota_json_int64(obj->{{field.name}})
%% elif field.c_type == 'float'
      iota_json_float(obj->{{field.name}})
%% elif field.c_type == 'double'
      iota_json_double(obj->{{field.name}})
%%     else
      {{ error('Unknown c_type: ' + field.c_type) }}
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

%% macro decode_struct(struct_name, fields)
IotaStatus {{ struct_name}}_jsmn_decode_(
    const IotaJsonContext* json_context,
    size_t parent_token,
    {{struct_name}}* obj) {

%% if not fields
  // No fields.
  return kIotaStatusSuccess;
%% else

  IotaField config_params_table[] = {
%%  for field in fields
%%    if field.is_enum
        iota_field_enum(
          {{ quote(field.camel_name) }}, (int*)(&obj->{{ field.name }}),
            kIotaFieldRequired,
            (EnumParserCallback){{ (field.c_type + '_str_to_value') }}),
%%    elif field.c_type == 'float'
        iota_field_float(
          {{ quote(field.camel_name) }}, &obj->{{ field.name }}, kIotaFieldRequired, 0, 1),
%%    elif field.c_type == 'char'
        iota_field_string(
          {{ quote(field.camel_name) }}, obj->{{ field.name }}, kIotaFieldRequired,
          sizeof(obj->{{ field.name }})),
%%    elif field.c_type == 'int32_t'
        iota_field_integer(
          {{ quote(field.camel_name) }}, &obj->{{ field.name }}, kIotaFieldRequired,
          INT32_MIN, INT32_MAX),
%%    elif field.c_type == 'int64_t'
        iota_field_integer64(
          {{ quote(field.camel_name) }}, &obj->{{ field.name }}, kIotaFieldRequired,
          INT64_MIN, INT64_MAX),
%%    elif field.c_type == 'bool'
        iota_field_boolean(
          {{ quote(field.camel_name) }}, &obj->{{ field.name }}, kIotaFieldRequired),
%%     else
## TODO(dkhawk): Handle remaining types
##      {{ error('Unknown c_type: ' + field.c_type) }}
## #error "Unhandled c_type: " {{ field.c_type }}
%%    endif
%%  endfor
  };

  return iota_scan_json(json_context, config_params_table,
                        iota_field_count(sizeof(config_params_table)),
                        parent_token);
%% endif
}
%% endmacro
## END MACROS

/** Root struct for the {{ trait_type() }} trait. */
struct {{ trait_type() }}_ {
  IotaTrait base;
  {{ trait_type('State') }} state;
  {{ trait_type('Handlers') }} handlers;
  {{ trait_type('Subtraits') }} subtraits;
};

## START ENUMS
%% for enum in trait.enums
/** Convert a {{ trait_type(enum) }} enum value to a string. */
const char* {{ trait_type(enum, 'value_to_str') }}(
    {{ trait_type(enum) }} value) {
  switch (value) {
%% for value in enum['values']
%%   if value.number > 0
    case {{ value.number }}:
      return {{ quote(value.json_name) }};
%%   endif
%% endfor
    default:
      return {{ quote(enum['values'][0].json_name) }};
  }
}

/** Convert a {{ trait_type(enum) }} enum string to a value. */
{{ trait_type(enum) }} {{ trait_type(enum, 'str_to_value') }}(
    const IotaConstBuffer* buffer) {
%% for value in enum['values']
%%   if value.number > 0
    if (iota_const_buffer_strcmp(buffer, {{ quote(value.json_name) }}) == 0) {
      return {{ trait_type(value.name) }};
    }
%%   endif
%% endfor

  return ({{ trait_type(enum) }})0;
}

%% endfor
## END ENUMS

## START OBJECTS
%% for obj in trait.objects
/**
 * Iota JSON Encoder callback for the {{ trait_type(obj) }} object.
 */
{{ encode_struct(trait_type(obj), obj.fields) }}

/**
 * Decode a {{ trait_type(obj) }} object from a tokenized JSON buffer.
 */
{{ decode_struct(trait_type(obj), obj.fields) }}
%% endfor
## END OBJECTS

## START COMMANDS
%% for command in trait.commands
{#
/** Iota JSON Encoder callback for {{ trait_type(command, 'Params') }}. */
{{ encode_struct(trait_type(command, 'Params'), command.parameters) }}
#}

/**
 * Decode a {{ trait_type(command, 'Params') }} object from a tokenized JSON
 * buffer.
 */
{{ decode_struct(trait_type(command, 'Params'), command.parameters) }}

%% if command.results
/** Iota JSON Encoder callback for {{ trait_type(command, 'Results') }}. */
{{ encode_struct(trait_type(command, 'Results'), command.results) }}
%% endif

{# Ignore unused.
/**
 * Decode a {{ trait_type(command, 'Results') }} object from a tokenized JSON
 * buffer.
 */
{{ decode_struct(trait_type(command, 'Results'), command.results) }}
#}

/** {{ trait_type() }} specific dispatch method. */
IotaStatus {{ trait_type(command, 'dispatch_') }}(
    {{ trait_type() }}* self,
    IotaTraitCommandContext *command,
    IotaBuffer* result_buffer) {
  {{ trait_type(command, 'Params') }} params = {};
  {{ trait_type(command, 'Results') }} results = {};
  {{ trait_type('Errors') }} error;
  if (self->handlers.{{ command.underscore_name }} != NULL) {
    IotaStatus status = {{trait_type(command, 'Params', 'jsmn', 'decode_')}}(
        (const IotaJsonContext*)command, command->parameter_index, &params);
    if (!is_iota_status_success(status)) {
      return status;
    }

    IotaTraitCallbackStatus callback_status = self->handlers.{{ command.underscore_name }}(
        self,
        &params,
        &results,
        &error,
        iota_trait_get_user_data((IotaTrait*)self));

    if (callback_status != kIotaTraitCallbackStatusSuccess) {
      IotaJsonObjectPair values[] = {
        iota_json_object_pair(
            "code", iota_json_string({{ trait_type('Errors', 'value_to_str') }}(error))),
      };

      IotaJsonObject object =
          iota_json_object(values, iota_json_object_pair_count(sizeof(values)));

      if (!iota_json_encode_object(&object, result_buffer)) {
        return kIotaStatusTraitErrorEncodingFailure;
      }
      return kIotaStatusTraitCallbackFailure;
    } else {
%% if command.results
      IotaJsonValue value =
          iota_json_object_callback(
              {{trait_type(command, 'Results')}}_json_encode_callback_, (void*)self);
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

/** Iota JSON Encoder callback for {{ trait_type('State') }}. */
{{ encode_struct(trait_type('State'), trait.state) }}

/**
 * Decode a {{ trait_type('State') }} object from a tokenized JSON buffer.
 */
{{ decode_struct(trait_type('State'), trait.state) }}

/** Generic destroy callback for the IotaTrait vtable. */
static void {{ trait_type('destroy_') }}(
    IotaTrait* self) {
  {{ trait_type('destroy') }}(({{ trait_type() }}*)self);
}

/** Generic dispatch callback for the IotaTrait vtable. */
static IotaStatus {{ trait_type('dispatch_') }}(
    IotaTrait* self,
    IotaTraitCommandContext* command,
    IotaBuffer* result) {
  return {{ trait_type('dispatch') }}(({{trait_type()}}*)self, command, result);
}

/** Generic encode_state callback for the IotaTrait vtable. */
static bool {{ trait_type('encode_state_') }}(
    const IotaTrait* self,
    IotaJsonObjectCallbackContext* context) {
  {{ trait_type() }}* trait = ({{ trait_type() }}*)self;
  return {{ trait_type('State', 'json_encode_callback_') }}(
      context, (void*)(&trait->state));
}

/** Generic get_subtrait callback for the IotaTrait vtable. */
static IotaTrait* {{ trait_type('get_subtrait_') }}(
    const IotaTrait* self,
    size_t index) {
%% if trait.subtraits
  {{ trait_type() }}* trait = ({{ trait_type() }}*)self;
  switch (index) {
%%   for subtrait in trait.subtraits
    case {{ subtrait.index }}:
      return (IotaTrait*)trait->subtraits.{{ subtrait.name }};
%%   endfor
    default:
      return NULL;
  }
%% else
  return NULL;
%% endif
}

/** IotaTrait vtable for the {{ trait_type() }} trait. */
static const IotaTraitVtable {{ trait_const('vtable') }} = {
    .destroy = {{ trait_type('destroy_') }},
    .dispatch = {{ trait_type('dispatch_') }},
    .get_subtrait = {{ trait_type('get_subtrait_') }},
    .encode_state = {{ trait_type('encode_state_') }},
};

/** {{ trait_type() }} specific create method. */
{{ trait_type() }}* {{ trait_type('create') }}(
    const char* name,
    void* user_data) {
  {{ trait_type() }}* self = ({{ trait_type() }}*)IOTA_ALLOC(
      sizeof({{ trait_type() }}));
  assert(self != NULL);

%% for subtrait in trait.subtraits
  self->subtraits.{{ subtrait.name }} = {{ trait_type(subtrait, 'create') }}(
    {{ quote(subtrait.name) }}, user_data);
%% endfor

  *self = ({{ trait_type() }}){
    .base = iota_trait_create(&{{ trait_const('vtable') }}, name,
                              {{ quote(trait.camel_name) }},
                              iota_json_raw({{ trait_const('JsonSchema') }}),
                              user_data)
  };

  return self;
}

/** {{ trait_type() }} specific destroy method. */
void {{ trait_type('destroy') }}({{ trait_type() }}* self) {
%% for subtrait in trait.subtraits
  {{ trait_type(subtrait, 'destroy') }}(self->subtraits.{{ subtrait.name }});
%% endfor

  IOTA_FREE(self);
}

/** {{ trait_type() }} specific callback setter. */
void {{ trait_type('set_callbacks') }}({{ trait_type() }}* self,
    {{ trait_type('Handlers') }} handlers) {
  self->handlers = handlers;
}

%% if trait.objects
%% for obj in trait.objects
/** State change detector for {{ trait_type(obj) }}. */
static bool {{ trait_type(obj) }}_eq_(
    const {{ trait_type(obj) }}* a,
    const {{ trait_type(obj) }}* b) {
%% for field in obj.fields
%%   if field.c_type == 'char'
      if (strcmp(a->{{field.name}}, b->{{field.name}}) != 0) {
        return false;
      }
%%   elif field.is_object
      if (!{{ trait_type(field) }}_eq_(&a->{{field.name}},
                                       &b->{{field.name}})) {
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
static bool state_eq_(const {{ trait_type('State') }}* a,
                      const {{ trait_type('State') }}* b) {
%% if trait.state
%%   for field in trait.state
%%     if field.c_type == 'char'
      if (strcmp(a->{{field.name}}, b->{{field.name}}) != 0) {
        return false;
      }
%%     elif not field.is_object
      if (a->{{field.name}} != b->{{field.name}}) {
        return false;
      }
%%     else
      if (!{{ field.c_type }}_eq_(&a->{{field.name}},
                                  &b->{{field.name}})) {
        return false;
      }
%%     endif
%%   endfor
%% else
     // No state fields.
%% endif
    return true;
}

void {{trait_type('set_state')}}(
    {{trait_type()}} * self,
    const {{trait_type('State')}} * state) {
  if (!state_eq_(&self->state, state)) {
    self->state = *state;
    iota_trait_notify_state_change(&self->base);
  }
}

void {{ trait_type('get_state') }}(
    {{ trait_type() }}* self,
    {{ trait_type('State') }}* state) {
  *state = self->state;
}

/** {{ trait_type() }} specific dispatch method. */
IotaStatus {{ trait_type('dispatch') }}(
    {{ trait_type() }}* self,
    IotaTraitCommandContext *command,
    IotaBuffer* result) {
  if (iota_const_buffer_strcmp(&command->component_name,
                               self->base.name) != 0) {
%% for subtrait in trait.subtraits
    if (iota_const_buffer_strcmp(
            &command->component_name,
            iota_trait_get_name(
                (IotaTrait*)self->subtraits.{{ subtrait.name }})) == 0) {
      return {{ trait_type(subtrait, 'dispatch') }}(
        self->subtraits.{{ subtrait.name }}, command, result);
    }
%% endfor
    return kIotaStatusTraitComponentNotFound;
  }

%% for command in trait.commands
  if (iota_const_buffer_strcmp(
      &command->command_name,
      {{ quote(trait.camel_name + '.' + command.camel_name) }}) == 0) {
    return {{ trait_type(command, 'dispatch_') }}(
        self, command, result);
  }
%% endfor
  return kIotaStatusTraitCommandNotFound;
}

const char {{ trait_const('JsonSchema') }}[] =
{{ quote(trait.json_schema) }};
