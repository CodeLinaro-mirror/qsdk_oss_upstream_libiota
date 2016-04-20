#include "iota/command.h"
#include "iota/command_entry.h"
#include "iota/status.h"
#include "third_party/jsmn/jsmn.h"
#include "jsmn_utils.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// The maximum number of parameter tokens we can handle
const int kMaxParameterTokens = 64;
const int kMaxCommandTokens = 64;

void iota_json_command_init_(IotaJsonCommand_* command) {
  iota_const_buffer_init(&command->component_, NULL, 0);
  iota_const_buffer_init(&command->trait_, NULL, 0);
  iota_const_buffer_init(&command->command_, NULL, 0);
  command->parameters = NULL;
}

void iota_json_command_destroy_(IotaJsonCommand_* command) {
  free(command->parameters);
}

bool iota_parse_trait_command_name_(const IotaConstBuffer* trait_command,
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
          return false;
        }
        iota_const_buffer_init(command, (uint8_t*)(dot + 1), command_len);
        return true;
      }
    }
  }

  return false;
}

void* iota_parse_parameters_buffer_(const IotaConstBuffer* params,
                                    ParameterParser param_parser) {
  jsmn_parser parser;
  jsmntok_t t[kMaxParameterTokens];

  jsmn_init(&parser);

  int num_tokens = jsmn_parse(&parser, (const char*)params->bytes,
                              (int)params->length, t, sizeof(t) / sizeof(t[0]));

  if (num_tokens < 0) {
    printf("Failed to parse parameters: %d\n", num_tokens);
    return NULL;
  }

  return param_parser(params, t, 1, num_tokens);
}

IotaStatus iota_parse_json_command_(const IotaConstBuffer* json_buf,
                                    IotaJsonCommand_* iotaCommand) {
  int r;
  jsmn_parser parser;
  jsmntok_t tokens[kMaxCommandTokens];

  iota_json_command_init_(iotaCommand);

  jsmn_init(&parser);
  r = jsmn_parse(&parser, (const char*)json_buf->bytes, json_buf->length,
                 tokens, sizeof(tokens) / sizeof(tokens[0]));
  if (r < 0) {
    printf("Failed to parse JSON: %d\n", r);
    return kIotaStatusJsonParserFailed;
  }

  /* Assume the top-level element is an object */
  if (r < 1 || tokens[0].type != JSMN_OBJECT) {
    printf("Object expected\n");
    return kIotaStatusJsonParserFailed;
  }

  int parameterTokenIndex = -1;

  /* Loop over all keys of the root object */
  for (int i = 1; i < r; i++) {
    // TODO(dkhawk): check if if this is the top-level element
    if (jsoneq_(json_buf, &tokens[i], "component") == 0) {
      iota_const_buffer_init(
          &iotaCommand->component_,
          (const uint8_t*)(json_buf->bytes + tokens[i + 1].start),
          (size_t)(tokens[i + 1].end - tokens[i + 1].start));
      i++;
    } else if (jsoneq_(json_buf, &tokens[i], "name") == 0) {
      IotaConstBuffer trait_command;
      iota_const_buffer_init(
          &trait_command,
          (const uint8_t*)(json_buf->bytes + tokens[i + 1].start),
          (size_t)(tokens[i + 1].end - tokens[i + 1].start));

      iota_parse_trait_command_name_(&trait_command, &iotaCommand->trait_,
                                     &iotaCommand->command_);

      i++;
    } else if (jsoneq_(json_buf, &tokens[i], "parameters") == 0) {
      parameterTokenIndex = i + 2;
      i++;
    } else {
      // drop the key and value
      i++;
    }
  }

  if (parameterTokenIndex > 0) {
    const CommandEntry* commandEntry =
        get_command_entry_(&iotaCommand->trait_, &iotaCommand->command_);

    if (commandEntry == NULL) {
      printf("Invalid command\n");
      iota_json_command_destroy_(iotaCommand);
      return kIotaStatusJsonParserInvalidCommand;
    }

    iotaCommand->parameters = commandEntry->parameterParser(
        json_buf, tokens, parameterTokenIndex,
        parameterTokenIndex + tokens[parameterTokenIndex].size);
  }

  return kIotaStatusSuccess;
}
