#ifndef LIBIOTA_SRC_ENCODING_JSON_COMMAND_ENTRY_H_
#define LIBIOTA_SRC_ENCODING_JSON_COMMAND_ENTRY_H_

#ifdef __cplusplus
extern "C" {
#endif

#include "iota/const_buffer.h"
#include "third_party/jsmn/jsmn.h"

typedef void* (*ParameterParser)(const IotaConstBuffer* json,
                                 jsmntok_t* tokens,
                                 size_t start,
                                 size_t end);

struct CommandEntry_ {
  const char* trait;
  const char* command;
  ParameterParser parameterParser;
};

typedef struct CommandEntry_ CommandEntry;

const CommandEntry* get_command_entry_(const IotaConstBuffer* trait,
                                       const IotaConstBuffer* command);

#ifdef __cplusplus
}
#endif

#endif  // LIBIOTA_SRC_ENCODING_JSON_COMMAND_ENTRY_H_
