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

#ifndef {{trait.macro_name}}_H_
#define {{trait.macro_name}}_H_

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#include "iota/buffer.h"
#include "iota/const_buffer.h"
#include "iota/status.h"
#include "src/trait/trait.h"

%% for subtrait_type in trait.local_subtrait_types
#include "{{ trait_header(subtrait_type) }}"
%% endfor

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
%% macro define_struct(name, fields)
%% for field in fields
%%   if field.c_type == 'char'
{{ define_default(name + '_SIZEOF_' + field.macro_name, 256) }}
%%-   endif
%% endfor

typedef struct {
%% if not fields
   char _empty;  // No fields.
%% else
%%   for field in fields
%%     if field.c_type == 'char'
  char {{ field.name }}[{{ name + '_SIZEOF_' + field.macro_name }}];
%%     else
  {{ field.c_type }} {{ field.name }};
%%     endif
%%   endfor
%% endif
} {{ name }};
%% endmacro
## END MACROS

// Forward declaration of main trait struct.
typedef struct {{ trait_type() }}_ {{ trait_type() }};

## START ENUMS
%% for enum in trait.enums
typedef enum {
%%   for value in enum['values']
  {{ trait_type(value.name) }} = {{ value.number }},
%%   endfor
} {{ trait_type(enum) }};

%% endfor
## END ENUMS

## START OBJECTS
%% for obj in trait.objects
/** {{ obj.name }} object for the {{ trait_type() }} trait. */
{{ define_struct(trait_type(obj), obj.fields) }}
%% endfor
## END OBJECTS

/** State data for the {{ trait_type() }} trait. */
{{ define_struct(trait_type('State'), trait.state) }}

## START COMMANDS
%% for command in trait.commands
/** Parameters struct for the {{ command.name }} command. */
{{ define_struct(trait_type(command, 'Params'), command.parameters) }}

/** Results struct for the {{ command.name }} command. */
{{ define_struct(trait_type(command, 'Results'), command.results) }}

/** Callback for the {{ command.name }} command. */
typedef IotaTraitCallbackStatus (*{{ trait_type(command, 'Handler') }})(
        {{ trait_type() }}* self,
        {{ trait_type(command, 'Params') }}* params,
        {{ trait_type(command, 'Results') }}* result,
        {{ trait_type('Errors') }}* errors,
        void* user_data);

%% endfor
## END COMMANDS

## START OF TRAIT CORE
/** Command handlers for the {{ trait_type() }} trait. */
typedef struct {
%% if trait.commands
%%   for command in trait.commands
  {{ trait_type(command, 'Handler') }} {{ command.underscore_name }};
%%   endfor
%% else
  char _empty;
%% endif
} {{ trait_type('Handlers') }};

/** Nested traits for the {{ trait_type() }} trait. */
typedef struct {
%% if trait.subtraits
%%   for subtrait in trait.subtraits
  {{ trait_type(subtrait) }}* {{ subtrait.name }};
%%   endfor
%% else
  char _empty;
%% endif
} {{ trait_type('Subtraits') }};


/** Allocate and initialize a new {{ trait_type() }} trait. */
{{ trait_type() }}* {{ trait_type('create') }}(const char* name,
                                               void* user_data);

/**
 * Copies the callback handlers to this trait.
 */
void {{ trait_type('set_callbacks') }}(
    {{ trait_type() }}* self,
    {{ trait_type('Handlers') }} handlers);

/** Teardown and deallocate a {{ trait_type() }} trait. */
void {{ trait_type('destroy') }}({{ trait_type() }}* self);

/** Dispatch a command targeted at this {{ trait_type() }} trait. */
IotaStatus {{ trait_type('dispatch') }}(
  {{ trait_type() }}* self,
  IotaTraitCommandContext* command_context,
  IotaBuffer* result);

/** Set the current state of this {{ trait_type() }} trait. */
void {{trait_type('set_state')}}(
    {{trait_type()}} * self,
    const {{trait_type('State')}} * state);

/**
 * Copies the current state of this {{ trait_type() }} trait into the
 * given pointer.
 */
void {{ trait_type('get_state') }}(
    {{ trait_type() }}* self,
    {{ trait_type('State') }}* state);

/** JSON Schema descriptor for the {{ trait_type() }} trait. */
extern const char {{ trait_const('JsonSchema') }}[];

#ifdef __cplusplus
}
#endif
## END OF TRAIT CORE

#endif  // {{trait.macro_name}}_H_
