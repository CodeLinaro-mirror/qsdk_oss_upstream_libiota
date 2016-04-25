#include "iota/command.h"
#include "iota/status.h"
#include "third_party/jsmn/jsmn.h"
#include "src/jsmn_utils.h"
#include "src/log.h"
#include "src/trait/command_context.h"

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

IotaStatus iota_set_trait_and_command(IotaJsonCommand_* iota_command) {
  return iota_parse_trait_command_name_(&iota_command->trait_command_,
                                        &iota_command->trait_,
                                        &iota_command->command_);
}

