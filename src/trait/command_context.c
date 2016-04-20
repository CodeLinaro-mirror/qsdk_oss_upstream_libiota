// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "src/trait/command_context.h"

#include "src/log.h"

// XXX
#include <stdio.h>

// TODO(jmccullough): Move to common json code.
static bool json_strcmp_(const IotaConstBuffer* json,
                         const jsmntok_t* tok,
                         const char* str) {
  if (tok->type != JSMN_STRING) {
    return -1;
  }

  size_t len = tok->end - tok->start;

  IotaConstBuffer slice = iota_const_buffer_slice(json, tok->start, len);
  return iota_const_buffer_strcmp(&slice, str);
}

static IotaStatus get_names_(IotaTraitCommandContext* ctx) {
  int component_token_index = -1;
  int name_token_index = -1;
  for (int i = 0; i < ctx->token_count; ++i) {
    // Only compare top-level tokens.
    if ((ctx->tokens[i].parent == 0) &&
        (json_strcmp_(ctx->json, &ctx->tokens[i], "component") == 0)) {
      component_token_index = i;
    }
    if ((ctx->tokens[i].parent == 0) &&
        (json_strcmp_(ctx->json, &ctx->tokens[i], "name") == 0)) {
      name_token_index = i;
    }

    if ((component_token_index > 0) &&
        (ctx->tokens[i].parent == component_token_index) &&
        (ctx->tokens[i].type == JSMN_STRING)) {
      ctx->component_name =
          iota_const_buffer_slice(ctx->json, ctx->tokens[i].start,
                                  ctx->tokens[i].end - ctx->tokens[i].start);
    }
    if ((name_token_index > 0) && (ctx->tokens[i].parent == name_token_index) &&
        (ctx->tokens[i].type == JSMN_STRING)) {
      ctx->command_name =
          iota_const_buffer_slice(ctx->json, ctx->tokens[i].start,
                                  ctx->tokens[i].end - ctx->tokens[i].start);
    }
  }
  if (iota_const_buffer_is_null(&ctx->component_name) ||
      iota_const_buffer_is_null(&ctx->command_name)) {
    return kIotaStatusCommandParseFailure;
  }
  return kIotaStatusSuccess;
}

IotaStatus iota_trait_command_context_parse_json(
    IotaTraitCommandContext* command_context,
    const IotaConstBuffer* command_json) {
  *command_context = (IotaTraitCommandContext){.json = command_json};

  // TODO(jmccullough): Move parsing to common json code.
  jsmn_parser parser;
  jsmn_init(&parser);

  const uint8_t* json;
  size_t json_len;
  iota_const_buffer_get_bytes(command_json, &json, &json_len);

  command_context->token_count = jsmn_parse(
      &parser, (const char*)json, json_len, command_context->tokens,
      sizeof(command_context->tokens) / sizeof(command_context->tokens[0]));
  if (command_context->token_count <= 0) {
    IOTA_LOG_ERROR("Failed to parse command json\n");
    return kIotaStatusCommandParseFailure;
  }

  if (command_context->tokens[0].type != JSMN_OBJECT) {
    IOTA_LOG_ERROR("Expecting top-level object\n");
    return kIotaStatusCommandParseFailure;
  }

  return get_names_(command_context);
}
