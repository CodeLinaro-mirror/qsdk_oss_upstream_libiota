// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "iota/json_parser.h"
#include "src/jsmn_utils.h"
#include "src/trait/command_context.h"

#include "src/log.h"

static IotaStatus get_names_(IotaTraitCommandContext* ctx) {
  int component_token_index = -1;
  int name_token_index = -1;
  for (int i = 0; i < ctx->token_count; ++i) {
    // Only compare top-level tokens.
    if ((ctx->tokens[i].parent == 0) &&
        (iota_json_strcmp(ctx->json, &ctx->tokens[i], "component"))) {
      component_token_index = i;
    }
    if ((ctx->tokens[i].parent == 0) &&
        (iota_json_strcmp(ctx->json, &ctx->tokens[i], "name"))) {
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

  IotaJsonContext* json_context = (IotaJsonContext*)command_context;
  IotaStatus status = iota_tokenize_json(json_context, command_json);

  if (!iota_status_is_success(status)) {
    return status;
  }

  return get_names_(command_context);
}
