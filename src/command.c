#include "iota/command.h"
#include "iota/command_entry.h"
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

bool parse_trait_command_name_(const IotaConstBuffer* trait_command,
                               IotaConstBuffer* trait,
                               IotaConstBuffer* command) {
  uint8_t* dot;
  if ((dot = memchr(trait_command->bytes, '.', trait_command->length)) !=
      NULL) {
    int trait_len = dot - trait_command->bytes;
    if (trait_len > 0) {
      iota_const_buffer_init(trait, (uint8_t*)(trait_command->bytes), trait_len);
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

// Return 0 on success
int parse_json_command_(const char* json_str, IotaJsonCommand_* iotaCommand) {
  int r;
  jsmn_parser p;
  jsmntok_t t[kMaxCommandTokens];

  iota_json_command_init_(iotaCommand);

  jsmn_init(&p);
  r = jsmn_parse(&p, json_str, strlen(json_str), t, sizeof(t) / sizeof(t[0]));
  if (r < 0) {
    printf("Failed to parse JSON: %d\n", r);
    return 1;
  }

  /* Assume the top-level element is an object */
  if (r < 1 || t[0].type != JSMN_OBJECT) {
    printf("Object expected\n");
    return 1;
  }

  int parameterTokenIndex = -1;

  /* Loop over all keys of the root object */
  for (int i = 1; i < r; i++) {
    // TODO(dkhawk): check if if this is the top-level element
    if (jsoneq_(json_str, &t[i], "component") == 0) {
      iota_const_buffer_init(&iotaCommand->component_,
                             (const uint8_t*)(json_str + t[i + 1].start),
                             (size_t)(t[i + 1].end - t[i + 1].start));
      i++;
    } else if (jsoneq_(json_str, &t[i], "name") == 0) {
      IotaConstBuffer trait_command;
      iota_const_buffer_init(&trait_command,
                             (const uint8_t*)(json_str + t[i + 1].start),
                             (size_t)(t[i + 1].end - t[i + 1].start));

      parse_trait_command_name_(&trait_command, &iotaCommand->trait_,
                                &iotaCommand->command_);
      i++;
    } else if (jsoneq_(json_str, &t[i], "parameters") == 0) {
      parameterTokenIndex = i + 1;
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
      return 2;
    }

    iotaCommand->parameters = commandEntry->parameterParser(
        json_str + t[parameterTokenIndex].start,
        t[parameterTokenIndex].end - t[parameterTokenIndex].start);
  }

  return 0;
}
