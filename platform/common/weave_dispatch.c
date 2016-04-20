// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "platform/common/weave_dispatch.h"

#include <string.h>

#include "third_party/jsmn/jsmn.h"
#include "src/log.h"

#define MAX_TOKENS 256

typedef struct {
  const IotaConstBuffer* json;
  jsmntok_t tokens[MAX_TOKENS];
  int token_count;
} CommandContext_;

// TODO(jmccullough): Move to common json code.
static bool json_strcmp_(const IotaConstBuffer* json,
                         const jsmntok_t* tok,
                         const char* str) {
  if (tok->type != JSMN_STRING) {
    return false;
  }

  size_t len = tok->end - tok->start;

  IotaConstBuffer slice = iota_const_buffer_slice(json, tok->start, len);
  return iota_const_buffer_strcmp(&slice, str);
}

static IotaStatus get_component_name_(const CommandContext_* ctx,
                                      IotaConstBuffer* component_name) {
  *component_name = iota_const_buffer(NULL, 0);
  int componentTokenIndex = -1;
  for (int i = 0; i < ctx->token_count; ++i) {
    // Only compare top-level tokens.
    if ((ctx->tokens[i].parent == 0) &&
        (json_strcmp_(ctx->json, &ctx->tokens[i], "component") == 0)) {
      componentTokenIndex = i;
    }

    if ((componentTokenIndex > 0) &&
        (ctx->tokens[i].parent == componentTokenIndex) &&
        (ctx->tokens[i].type == JSMN_STRING)) {
      *component_name =
          iota_const_buffer_slice(ctx->json, ctx->tokens[i].start,
                                  ctx->tokens[i].end - ctx->tokens[i].start);
      break;
    }
  }
  if (iota_const_buffer_is_null(component_name)) {
    return kIotaStatusCommandParseFailure;
  }
  return kIotaStatusSuccess;
}

IotaStatus iota_weave_dispatch(IotaDevice* device,
                               IotaConstBuffer* command_json) {
  // TODO(jmccullough): Move parsing to common json code.
  CommandContext_ cmd_ctx = {.json = command_json};

  jsmn_parser parser;
  jsmn_init(&parser);

  const uint8_t* json;
  size_t json_len;
  iota_const_buffer_get_bytes(command_json, &json, &json_len);

  cmd_ctx.token_count =
      jsmn_parse(&parser, (const char*)json, json_len, cmd_ctx.tokens,
                 sizeof(cmd_ctx.tokens) / sizeof(cmd_ctx.tokens[0]));
  if (cmd_ctx.token_count <= 0) {
    IOTA_LOG_ERROR("Failed to parse command json\n");
    return kIotaStatusCommandParseFailure;
  }

  if (cmd_ctx.tokens[0].type != JSMN_OBJECT) {
    IOTA_LOG_ERROR("Expecting top-level object\n");
    return kIotaStatusCommandParseFailure;
  }

  IotaConstBuffer component_name;
  IotaStatus name_status = get_component_name_(&cmd_ctx, &component_name);
  if (!iota_status_is_success(name_status)) {
    return name_status;
  }

  const size_t trait_count = iota_device_get_trait_count(device);
  for (size_t i = 0; i < trait_count; ++i) {
    IotaTrait* trait = iota_device_get_trait(device, i);
    if (iota_const_buffer_strcmp(&component_name, iota_trait_get_name(trait)) ==
        0) {
      return kIotaStatusSuccess;
      // TODO(jmccullough): Disptach into trait.
    }
  }
  return kIotaStatusCommandComponentNotFound;
}
