#ifndef LIBIOTA_SRC_ENCODING_JSON_JSMN_UTILS_H_
#define LIBIOTA_SRC_ENCODING_JSON_JSMN_UTILS_H_

#ifdef __cplusplus
extern "C" {
#endif

#include "third_party/jsmn/jsmn.h"
#include "iota/const_buffer.h"

// TODO(dkhawk) replace with iota_buffer_cmp...
int jsoneq_(const IotaConstBuffer* json, jsmntok_t* tok, const char* s);
void printToken_(const char* json, const jsmntok_t* token);
void print_token_value_(const char* json_bytes, const jsmntok_t* token);

#ifdef __cplusplus
}
#endif

#endif  // LIBIOTA_SRC_ENCODING_JSON_JSMN_UTILS_H_
