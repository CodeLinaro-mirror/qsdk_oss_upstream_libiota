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

%% do set_dest_file(env.include_dir, c_header(trait, 'enums'))

// GENERATED FILE, DO NOT EDIT.
// SOURCE: {{ trait.source_file }}

#ifndef LIBIOTA_INCLUDE_IOTA_{{ c_macro(trait, 'ENUMS_H_') }}
#define LIBIOTA_INCLUDE_IOTA_{{ c_macro(trait, 'ENUMS_H_') }}

#ifdef __cplusplus
extern "C" {
#endif

%% macro define_enum(name, pair_list)
typedef enum {
%% for enum_pair in pair_list
  {{ c_type(enum_pair) }} = {{ enum_pair.number }},
%%   endfor
} {{ name }};
%% endmacro

%% if trait.command_list
{{ define_enum(c_type(trait.error_list), trait.error_list) }}
%% endif

%% for enum in trait.enum_list
{{ define_enum(c_type(enum), enum.pair_list) }}
%% endfor

#ifdef __cplusplus
}
#endif

#endif  // LIBIOTA_INCLUDE_IOTA_{{ c_macro(trait, 'ENUMS_H_') }}
