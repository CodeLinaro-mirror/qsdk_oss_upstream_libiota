#ifndef LIBIOTA_IOTA_COMMAND_H_
#define LIBIOTA_IOTA_COMMAND_H_

#include "iota/const_buffer.h"
#include "iota/command_entry.h"

#ifdef __cplusplus
extern "C" {
#endif

extern const int kMaxParameterTokens;

typedef struct {
  IotaConstBuffer component_;
  IotaConstBuffer trait_;
  IotaConstBuffer command_;

  // Pointer to a structure holding the parsed parameters
  // TODO(dkhawk): replace with a better structure
  void* parameters;
} IotaJsonCommand_;

void iota_json_command_init_(IotaJsonCommand_* command);

void iota_json_command_destroy_(IotaJsonCommand_* command);

bool iota_parse_trait_command_name_(const IotaConstBuffer* trait_command,
                                    IotaConstBuffer* trait,
                                    IotaConstBuffer* command);

int iota_parse_json_command_(const IotaConstBuffer* json_buf,
                             IotaJsonCommand_* iotaCommand);

void* iota_parse_parameters_buffer_(const IotaConstBuffer* params,
                                    ParameterParser param_parser);

#ifdef __cplusplus
}
#endif

#endif  // LIBIOTA_IOTA_COMMAND_H_
