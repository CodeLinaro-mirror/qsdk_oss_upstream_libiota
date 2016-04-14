#include "iota/on_off_trait.h"
#include "iota/command.h"
#include "third_party/jsmn/jsmn.h"
#include "jsmn_utils.h"

#include <stdio.h>
#include <stdlib.h>

// Returns a pointer to the parsed commands which is owned by the
// caller or NULL if there was an error.
// TODO(dkhawk): these should already be parsed in the parent
void *onOff_parse_parameters(const char *json, int len) {
  int i;
  int r;
  jsmn_parser p;
  jsmntok_t t[kMaxParameterTokens];

  jsmn_init(&p);
  r = jsmn_parse(&p, json, len, t, sizeof(t) / sizeof(t[0]));

  if (r < 0) {
    printf("Failed to parse parameters: %d\n", r);
    return NULL;
  }

  // TODO(dkhawk): remove this malloc
  OnOff_SetConfig *config = (OnOff_SetConfig *)malloc(sizeof(OnOff_SetConfig));
  config->state = INVALID;

  for (i = 1; i < r; i++) {
    printToken_(json, &t[i]);
    printToken_(json, &t[i + 1]);

    // We could probably create a structure to make this code generic
    // struct { "parameter", "type", value_mapping_functor } --> including a set
    // of generic functors for value mapping
    if (jsoneq_(json, &t[i], "state") == 0) {
      if (jsoneq_(json, &t[i + 1], "on") == 0) {
        config->state = ON;
      } else if (jsoneq_(json, &t[i + 1], "off") == 0) {
        config->state = OFF;
      } else {
        printf("Unknown state value %.*s\n", t[i + 1].end - t[i + 1].start,
               json + t[i + 1].start);
      }
      i++;
    } else {
      // drop the key and value
      i++;
    }
  }
  return config;
}
