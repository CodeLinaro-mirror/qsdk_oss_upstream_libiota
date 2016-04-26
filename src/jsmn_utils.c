#include "src/jsmn_utils.h"

#include "iota/status.h"
#include "third_party/jsmn/jsmn.h"

#include <ctype.h>
#include <stdio.h>
#include <string.h>

bool iota_json_strcmp(const IotaConstBuffer* json,
                      const jsmntok_t* token,
                      const char* str) {
  if (token->type != JSMN_STRING) {
    return false;
  }

  size_t length = token->end - token->start;

  IotaConstBuffer slice = iota_const_buffer_slice(json, token->start, length);
  return iota_const_buffer_strcmp(&slice, str) == 0;
}

IotaStatus iota_json_copy(const IotaConstBuffer* json,
                          const jsmntok_t* token,
                          char* dst,
                          size_t dst_len) {
  IotaConstBuffer sub =
      iota_const_buffer_slice(json, token->start, token->end - token->start);
  return iota_const_buffer_copy(&sub, dst, dst_len);
}

void print_token_(const char* json, const jsmntok_t* token) {
  printf("Token [[");
  print_token_value_(json, token);
  printf("]] (type = %d) (parent = %d) (size = %d)\n", token->type,
         token->parent, token->size);
}

void print_token_value_(const char* json_bytes, const jsmntok_t* token) {
  for (int j = token->start; j < token->end; ++j) {
    char c = json_bytes[j];
    if (isprint(c)) {
      putchar(c);
    } else {
      printf("\\x%02x", c);
    }
  }
}
