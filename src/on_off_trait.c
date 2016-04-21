#include "iota/on_off_trait.h"
#include "iota/command.h"
#include "third_party/jsmn/jsmn.h"
#include "jsmn_utils.h"

#include <stdio.h>
#include <stdlib.h>

// Returns a pointer to the parsed commands which is owned by the
// caller or NULL if there was an error.
void* iota_onOff_parse_parameters_(const IotaConstBuffer* json,
                                   jsmntok_t* tokens,
                                   size_t start,
                                   size_t end) {
  bool error = true;
  OnOffStateValues state = INVALID;

  const uint8_t* json_bytes;
  size_t json_len;
  iota_const_buffer_get_bytes(json, &json_bytes, &json_len);

  for (int i = start; i < end; i++) {
    // We could probably create a structure to make this code generic
    // struct { "parameter", "type", value_mapping_functor } --> including a set
    // of generic functors for value mapping
    if (jsoneq_(json, &tokens[i], "state") == 0) {
      if (jsoneq_(json, &tokens[i + 1], "on") == 0) {
        state = ON;
        error = false;
      } else if (jsoneq_(json, &tokens[i + 1], "off") == 0) {
        state = OFF;
        error = false;
      } else {
        printf("Unknown state value (");
        print_token_value_((const char*)json_bytes, &tokens[i + 1]);
        printf(")\n");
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
  OnOff_SetConfig* config = (OnOff_SetConfig*)malloc(sizeof(OnOff_SetConfig));
  config->state = state;

  return config;
}
