#include "iota/command.h"
#include "iota/status.h"
#include "third_party/jsmn/jsmn.h"
#include "jsmn_utils.h"
#include "src/log.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>

// The maximum number of parameter tokens we can handle
const int kMaxParameterTokens = 64;
const int kMaxCommandTokens = 64;

IotaStatus iota_parse_trait_command_name_(const IotaConstBuffer* trait_command,
                                          IotaConstBuffer* trait,
                                          IotaConstBuffer* command) {
  uint8_t* dot;
  if ((dot = memchr(trait_command->bytes, '.', trait_command->length)) !=
      NULL) {
    int trait_len = dot - trait_command->bytes;
    if (trait_len > 0) {
      iota_const_buffer_init(trait, (uint8_t*)(trait_command->bytes),
                             trait_len);
      int command_len = trait_command->length - (trait_len + 1);
      if (command_len > 0) {
        // Add one to skip over the '.'
        if (memchr(dot + 1, '.', command_len) != NULL) {
          // Illegal name; too many dots
          return kIotaStatusJsonParserInvalidCommand;
        }
        iota_const_buffer_init(command, (uint8_t*)(dot + 1), command_len);
        return kIotaStatusSuccess;
      }
    }
  }

  return kIotaStatusJsonParserInvalidCommand;
}

// TODO(dkhawk): Replace with common code
static bool json_strcmp_(const IotaConstBuffer* json,
                         const jsmntok_t* tok,
                         const char* str) {
  if (tok->type != JSMN_STRING) {
    return false;
  }

  size_t len = tok->end - tok->start;

  IotaConstBuffer slice = iota_const_buffer_slice(json, tok->start, len);
  return iota_const_buffer_strcmp(&slice, str) == 0;
}

int get_enum_value_for_string(IotaConstBuffer buffer,
                              const EnumConversion* conversion_table,
                              size_t conversion_table_size) {
  for (int i = 0; i < conversion_table_size; ++i) {
    if (iota_const_buffer_strcmp(&buffer, conversion_table[i].name) == 0) {
      return conversion_table[i].value;
    }
  }

  return -1;
}

static IotaStatus check_type(int expected_type,
                             int actual_type,
                             const char* name) {
  if (expected_type != actual_type) {
    printf(
        "Unexpected type for %s: (should be %d, but found %d "
        "instead)\n",
        name, expected_type, actual_type);
    return kIotaStatusJsonUnexpectedType;
  }
  return kIotaStatusSuccess;
}

IotaStatus iota_scan_json(const CommandContext_* cmd_ctx,
                          const IotaField* field_table,
                          size_t table_size,
                          size_t parent_id) {
  int required_parameters_count = 0;
  IotaStatus status;

  // Initialize the key index table
  int key_index_table[table_size];
  for (int j = 0; j < table_size; ++j) {
    key_index_table[j] = -1;
    if (field_table[j].is_required) {
      ++required_parameters_count;
    }
  }

  for (size_t i = 1; i < cmd_ctx->token_count; ++i) {
    const jsmntok_t* token = &cmd_ctx->tokens[i];
    size_t token_len = token->end - token->start;
    for (int j = 0; j < table_size; ++j) {
      if (token->parent == key_index_table[j]) {
        switch (field_table[j].type) {
          case INTEGER: {
            if (!iota_status_is_success(
                    status = check_type(JSMN_PRIMITIVE, token->type,
                                        field_table[j].tag))) {
              return status;
            }
            int value = strtol((const char*)cmd_ctx->json->bytes + token->start,
                               NULL, 10);
            if (value < field_table[j].minimum.integer_value ||
                value > field_table[j].maximum.integer_value) {
              printf("Range violation for %s: %d\n", field_table[j].tag, value);
              return kIotaStatusJsonParserRangeViolation;
            }
            *(field_table[j].field_pointer.integer_value) = value;
            break;
          }
          case FLOAT: {
            if (!iota_status_is_success(
                    status = check_type(JSMN_PRIMITIVE, token->type,
                                        field_table[j].tag))) {
              return status;
            }

            float value =
                strtof((const char*)cmd_ctx->json->bytes + token->start, NULL);
            if (value < field_table[j].minimum.float_value ||
                value > field_table[j].maximum.float_value) {
              printf("Range violation for %s: %f\n", field_table[j].tag, value);
              return kIotaStatusJsonParserRangeViolation;
            }

            *(field_table[j].field_pointer.float_value) = value;
            break;
          }
          case BYTE_ARRAY:
            *(field_table[j].field_pointer.buffer_value) =
                iota_const_buffer_slice(cmd_ctx->json, token->start, token_len);
            break;
          case ENUM: {
            if (!iota_status_is_success(status =
                                            check_type(JSMN_STRING, token->type,
                                                       field_table[j].tag))) {
              return status;
            }

            int value = get_enum_value_for_string(
                iota_const_buffer_slice(cmd_ctx->json, token->start, token_len),
                field_table[j].conversion_table,
                field_table[j].conversion_table_size);

            if (value < 0) {
              printf("Unexpected value for %s: ", field_table[j].tag);
              printToken_((const char*)cmd_ctx->json->bytes, token);
              return kIotaStatusJsonUnexpectedValue;
            }
            *(field_table[j].field_pointer.integer_value) = value;
            break;
          }
          case INDEX:
            // HACK, HACK, HACK
            *(field_table[j].field_pointer.integer_value) = token->parent + 1;
            break;
          default:
            printf("Invalid or unknown type %d\n", field_table[j].type);
            break;
        }
      }
    }

    if (cmd_ctx->tokens[i].parent != parent_id) {
      continue;
    }

    for (int j = 0; j < table_size; ++j) {
      if (json_strcmp_(cmd_ctx->json, &(cmd_ctx->tokens[i]),
                       field_table[j].tag)) {
        if (key_index_table[j] != -1) {
          printf("Duplicate key found %s\n", field_table[j].tag);
          return kIotaStatusDuplicateKeyFound;
        }
        key_index_table[j] = i;
        if (field_table[j].is_required) {
          --required_parameters_count;
        }
      }
    }
  }

  if (required_parameters_count != 0) {
    for (int j = 0; j < table_size; ++j) {
      if (key_index_table[j] == -1) {
        printf("Missing required key %s\n", field_table[j].tag);
      }
    }
    return kIotaStatusMissingRequiredKey;
  }

  return kIotaStatusSuccess;
}

IotaStatus iota_tokenize_json(CommandContext_* cmd_ctx) {
  jsmn_parser parser;
  jsmn_init(&parser);

  cmd_ctx->token_count =
      jsmn_parse(&parser, (const char*)cmd_ctx->json->bytes,
                 cmd_ctx->json->length, cmd_ctx->tokens, MAX_TOKENS);

  if (cmd_ctx->token_count <= 0) {
    IOTA_LOG_ERROR("Failed to parse command json\n");
    return kIotaStatusCommandParseFailure;
  }

  if (cmd_ctx->tokens[0].type != JSMN_OBJECT) {
    IOTA_LOG_ERROR("Expecting top-level object\n");
    return kIotaStatusCommandParseFailure;
  }

  return kIotaStatusSuccess;
}

IotaStatus iota_set_trait_and_command(IotaJsonCommand_* iota_command) {
  return iota_parse_trait_command_name_(&iota_command->trait_command_,
                                        &iota_command->trait_,
                                        &iota_command->command_);
}

IotaField iota_create_byte_array_field(const char* tag,
                                       IotaConstBuffer* buffer) {
  IotaField result = {
      .tag = tag, .type = BYTE_ARRAY, .field_pointer.buffer_value = buffer};
  return result;
}

IotaField iota_create_float_field(const char* tag,
                                  float* output_ptr,
                                  bool is_required,
                                  float min,
                                  float max) {
  IotaField result = {.tag = tag,
                      .type = FLOAT,
                      .field_pointer.float_value = output_ptr,
                      .minimum.float_value = min,
                      .maximum.float_value = max,
                      .is_required = true};
  return result;
}

IotaField iota_create_index_field(const char* tag, int* output_ptr) {
  IotaField result = {
      .tag = tag, .type = INDEX, .field_pointer.integer_value = output_ptr};
  return result;
}

IotaField iota_create_enum_field(const char* tag,
                                 int* output_ptr,
                                 bool is_required,
                                 const EnumConversion* conversion_table,
                                 size_t conversion_table_size) {
  IotaField result = {.tag = tag,
                      .type = ENUM,
                      .field_pointer.integer_value = output_ptr,
                      .is_required = is_required,
                      .conversion_table = conversion_table,
                      .conversion_table_size = conversion_table_size};
  return result;
}
