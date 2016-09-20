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

%% do set_dest_file(env.include_dir, c_header(trait))

// GENERATED FILE, DO NOT EDIT.
// SOURCE: {{trait.source_file}}

#ifndef LIBIOTA_INCLUDE_IOTA_{{ c_macro(trait, '_H_') }}
#define LIBIOTA_INCLUDE_IOTA_{{ c_macro(trait, '_H_') }}

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#include "iota/buffer.h"
#include "iota/const_buffer.h"
#include "iota/status.h"
#include "iota/trait/trait.h"

#ifdef __cplusplus
extern "C" {
#endif

## START MACROS
%% macro define_default(name, default)
#ifndef {{ name }}
#define {{ name }} {{ default }}
#endif
%% endmacro

## Declare a struct and all of its default sizeof defines.
%% macro define_struct(name, field_list)
%% for field in field_list
%%   if c_type(field) == 'char'
{{ define_default(name + '_SIZEOF_' + field.macro_name, 256) }}
%%-   endif
%% endfor

typedef struct {
%% if not field_list
  char _empty;  // No fields.
%% else
%%   for field in field_list
%%     if c_type(field) == 'char'
  char {{ field.name }}[{{ name + '_SIZEOF_' + field.macro_name }}];
%%     else
  {{ c_type(field) }} {{ field.name }};
%%     endif
%%   endfor
%% endif
} {{ name }};
%% endmacro

%% macro define_enum(name, pair_list)
typedef enum {
%% for enum_pair in pair_list
  {{ c_type(enum_pair) }} = {{ enum_pair.number }},
%%   endfor
} {{ name }};

%% endmacro
## END MACROS

static const uint32_t {{ c_const(trait, 'Id') }} = {{ full_id(trait) }};
static const char {{ c_const(trait, 'Name') }}[] = {{
  quote(trait.camel_name) }};

// Forward declaration of main trait struct.
typedef struct {{ c_type(trait) }}_ {{ c_type(trait) }};

## START ENUMS
%% if trait.command_list
{{ define_enum(c_type(trait.error_list), trait.error_list) }}
%% endif

%% for enum in trait.enum_list
{{ define_enum(c_type(enum), enum.pair_list) }}
%% endfor
## END ENUMS

## START STRUCTS
%% for struct in trait.struct_list
/** {{ struct.name }} struct for the {{ c_type(trait) }} trait. */
{{ define_struct(c_type(struct), struct.field_list) }}
%% endfor
## END STRUCTS

/** State data for the {{ c_type(trait) }} trait. */
{{ define_struct(c_type(trait.state_list), trait.state_list) }}

## START COMMANDS
%% for command in trait.command_list
/** Parameters struct for the {{ command.name }} command. */
{{ define_struct(c_type(command, 'Params'), command.parameter_list) }}

/** Results struct for the {{ command.name }} command. */
{{ define_struct(c_type(command, 'Results'), command.result_list) }}

/** Callback for the {{ command.name }} command. */
typedef IotaTraitCallbackStatus (*{{ c_type(command, 'Handler') }})(
        {{ c_type(trait) }}* self,
        {{ c_type(command.parameter_list) }}* params,
        {{ c_type(command.result_list) }}* result,
        {{ c_type(trait.error_list) }}* errors,
        void* user_data);

%% endfor
## END COMMANDS

## START OF TRAIT CORE
/** Command handlers for the {{ c_type(trait) }} trait. */
typedef struct {
%% if trait.command_list
%%   for command in trait.command_list
  {{ c_type(command, 'Handler') }} {{ command.underscore_name }};
%%   endfor
%% else
  char _empty;
%% endif
} {{ c_type(trait, 'Handlers') }};

/** Allocate and initialize a new {{ c_type(trait) }} trait. */
{{ c_type(trait) }}* {{ c_type(trait, 'create') }}(const char* name,
                                                   void* user_data);

/**
 * Copies the callback handlers to this trait.
 */
void {{ c_type(trait, 'set_callbacks') }}(
    {{ c_type(trait) }}* self,
    {{ c_type(trait, 'Handlers') }} handlers);

/** Teardown and deallocate a {{ c_type(trait) }} trait. */
void {{ c_type(trait, 'destroy') }}({{ c_type(trait) }}* self);

/** Dispatch a command targeted at this {{ c_type(trait) }} trait. */
IotaStatus {{ c_type(trait, 'dispatch') }}(
  {{ c_type(trait) }}* self,
  IotaTraitCommandContext* command_context,
  IotaBuffer* result);

/** Set the current state of this {{ c_type(trait) }} trait. */
void {{c_type(trait, 'set_state')}}(
    {{c_type(trait)}} * self,
    const {{c_type(trait.state_list)}} * state);

/**
 * Copies the current state of this {{ c_type(trait) }} trait into the
 * given pointer.
 */
void {{ c_type(trait, 'get_state') }}(
    {{ c_type(trait) }}* self,
    {{ c_type(trait.state_list) }}* state);

/** JSON Schema descriptor for the {{ c_type(trait) }} trait. */
extern const char {{ c_const(trait, 'JsonSchema') }}[];

#ifdef __cplusplus
}
#endif
## END OF TRAIT CORE

#endif  // LIBIOTA_INCLUDE_IOTA_{{ c_macro(trait, '_H_') }}
