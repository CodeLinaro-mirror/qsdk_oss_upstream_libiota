#ifndef LIBIOTA_IOTA_COMMAND_H_
#define LIBIOTA_IOTA_COMMAND_H_

#include "iota/const_buffer.h"
#include "iota/status.h"
#include "iota/trait/command_context.h"
#include "iota/json_parser.h"

#include "third_party/jsmn/jsmn.h"

#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

extern const int kMaxParameterTokens;

typedef struct {
  IotaConstBuffer component_;
  IotaConstBuffer trait_command_;
  IotaConstBuffer trait_;
  IotaConstBuffer command_;

  int parameters_index;
} IotaJsonCommand_;

IotaStatus iota_parse_trait_command_name_(const IotaConstBuffer* trait_command,
                                          IotaConstBuffer* trait,
                                          IotaConstBuffer* command);

/**
 * Sets the trait name and command based on the value of trait_command
 * which is expected to be in the form of "<trait>.<command>".
 */
IotaStatus iota_set_trait_and_command(IotaJsonCommand_* iota_command);

#ifdef __cplusplus
}
#endif

#endif  // LIBIOTA_IOTA_COMMAND_H_
