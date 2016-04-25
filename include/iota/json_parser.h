#ifndef LIBIOTA_IOTA_JSON_PARSER_H_
#define LIBIOTA_IOTA_JSON_PARSER_H_

#include "iota/status.h"
#include "iota/const_buffer.h"

#include "third_party/jsmn/jsmn.h"

#ifdef __cplusplus
extern "C" {
#endif

#define MAX_TOKENS 256

typedef struct {
  const IotaConstBuffer* json;
  jsmntok_t tokens[MAX_TOKENS];
  int token_count;
} IotaJsonContext;

typedef struct {
  const char* name;
  int value;
} EnumConversion;

// TODO(jmccullough): Remove INTEGER/FLOAT/etc.
typedef enum {
  UNKNOWN = 0,
  kIotaFieldTypeUnknown = 0,
  INTEGER,
  kIotaFieldTypeInteger = 1,
  FLOAT,
  kIotaFieldTypeFloat = 2,
  BYTE_ARRAY,
  kIotaFieldTypeByteArray = 3,
  INDEX,
  kIotaFieldTypeIndex = 4,
  ENUM,
  kIotaFieldTypeEnum = 5,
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

IotaStatus iota_tokenize_json(IotaJsonContext* json_context,
                              const IotaConstBuffer* command_json);

IotaStatus iota_scan_json(const IotaJsonContext* cmd_ctx,
                          const IotaField* field_table,
                          size_t table_size,
                          size_t parent_id);

static inline size_t iota_field_count(size_t size) {
  return size / sizeof(IotaField);
}

#ifdef __cplusplus
}
#endif

#endif  // LIBIOTA_IOTA_JSON_PARSER_H_
