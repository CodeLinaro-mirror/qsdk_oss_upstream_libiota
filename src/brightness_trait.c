#include "iota/brightness_trait.h"
#include "iota/command.h"
#include "third_party/jsmn/jsmn.h"
#include "jsmn_utils.h"

#include <stdio.h>
#include <stdlib.h>

void* brightness_parse_parameters_using_tokens_(const IotaConstBuffer* json,
                                                jsmntok_t* tokens,
                                                size_t start,
                                                size_t end) {
  bool error = true;
  float brightness;

  for (int i = start; i < end; i++) {
    // We could probably create a structure to make this code generic
    // struct { "parameter", "type", value_mapping_functor } --> including a set
    // of generic functors for value mapping
    if (jsoneq_(json, &tokens[i], "brightness") == 0) {
      // TODO(dkhawk): error detection?
      brightness = strtod((const char*)json->bytes + tokens[i + 1].start, NULL);
      if (brightness <= 1 && brightness >= 0) {
        error = false;
      }
      i++;
    } else {
      // drop the key and value
      i++;
    }
  }

  if (error) {
    return NULL;
  }

  // TODO(dkhawk): remove this malloc
  Brightness_SetConfig* config =
      (Brightness_SetConfig*)malloc(sizeof(Brightness_SetConfig));

  config->brightness = brightness;

  return config;
}
