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
