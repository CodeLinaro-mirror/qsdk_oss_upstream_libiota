#include "src/jsmn_utils.h"
#include "third_party/jsmn/jsmn.h"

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

void printToken_(const char* json, jsmntok_t* token) {
  printf("Token [[%.*s]] (type = %d) (parent = %d) (size = %d)\n",
         token->end - token->start, json + token->start, token->type,
         token->parent, token->size);
}
