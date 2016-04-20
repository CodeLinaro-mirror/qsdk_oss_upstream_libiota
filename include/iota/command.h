#ifndef LIBIOTA_IOTA_COMMAND_H_
#define LIBIOTA_IOTA_COMMAND_H_

#include "iota/const_buffer.h"
#include "iota/status.h"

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

#define MAX_TOKENS 256

typedef struct {
  const IotaConstBuffer* json;
  jsmntok_t tokens[MAX_TOKENS];
  int token_count;
} CommandContext_;

typedef struct {
  const char* name;
  int value;
} EnumConversion;

typedef enum {
  UNKNOWN = 0,
  INTEGER,
  FLOAT,
  BYTE_ARRAY,
  INDEX,
  ENUM
} IotaFieldType;

typedef union {
  void* unknown_value;
  int* integer_value;
  float* float_value;
  IotaConstBuffer* buffer_value;
} IotaFieldPointer;

typedef struct {
  const char* tag;

  IotaFieldType type;

  union {
    int integer_value;
    float float_value;
  } minimum;

  union {
    int integer_value;
    float float_value;
  } maximum;

  bool is_required;

  const EnumConversion* conversion_table;
  const size_t conversion_table_size;

  IotaFieldPointer field_pointer;
} IotaField;

IotaStatus iota_parse_trait_command_name_(const IotaConstBuffer* trait_command,
                                          IotaConstBuffer* trait,
                                          IotaConstBuffer* command);

IotaStatus iota_scan_json(const CommandContext_* cmd_ctx,
                          const IotaField* field_table,
                          size_t table_size,
                          size_t parent_id);

IotaStatus iota_tokenize_json(CommandContext_* cmd_ctx);

/**
 * Sets the trait name and command based on the value of trait_command
 * which is expected to be in the form of "<trait>.<command>".
 */
IotaStatus iota_set_trait_and_command(IotaJsonCommand_* iota_command);

IotaField iota_create_byte_array_field(const char* tag,
                                       IotaConstBuffer* buffer);

IotaField iota_create_float_field(const char* tag,
                                  float* output_ptr,
                                  bool is_required,
                                  float min,
                                  float max);

IotaField iota_create_enum_field(const char* tag,
                                 int* output_ptr,
                                 bool is_required,
                                 const EnumConversion* conversion_table,
                                 size_t conversion_table_size);

/**
 * Saves the index for the given tag to the output_ptr.
 */
IotaField iota_create_index_field(const char* tag, int* output_ptr);

#if 0
#define kIotaCommandFieldTableSize 3
extern const IotaField kIotaCommandFieldTable[kIotaCommandFieldTableSize];
#endif

#ifdef __cplusplus
}
#endif

#endif  // LIBIOTA_IOTA_COMMAND_H_
