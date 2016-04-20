#include "iota/on_off_trait.h"
#include "iota/command.h"
#include "third_party/jsmn/jsmn.h"
#include "jsmn_utils.h"

#include <stdio.h>
#include <stdlib.h>

// Returns a pointer to the parsed commands which is owned by the
// caller or NULL if there was an error.
void* onOff_parse_parameters_using_tokens_(const IotaConstBuffer* json,
                                           jsmntok_t* tokens,
                                           size_t start,
                                           size_t end) {
  bool error = true;
  OnOffStateValues state = INVALID;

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
        printf("Unknown state value %.*s\n",
               tokens[i + 1].end - tokens[i + 1].start,
               json + tokens[i + 1].start);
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
