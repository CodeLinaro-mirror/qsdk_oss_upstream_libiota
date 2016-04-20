#include "src/jsmn_utils.h"
#include "third_party/jsmn/jsmn.h"

#include <ctype.h>
#include <stdio.h>
#include <string.h>

int jsoneq_(const IotaConstBuffer* json, jsmntok_t* tok, const char* s) {
  if (tok->type == JSMN_STRING && (int)strlen(s) == tok->end - tok->start &&
      strncmp((const char*)(json->bytes) + tok->start, s,
              tok->end - tok->start) == 0) {
    return 0;
  }
  return -1;
}

void printToken_(const char* json, const jsmntok_t* token) {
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
