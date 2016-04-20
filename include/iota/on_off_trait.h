#ifndef LIBIOTA_IOTA_ON_OFF_TRAIT_H_
#define LIBIOTA_IOTA_ON_OFF_TRAIT_H_

#include "third_party/jsmn/jsmn.h"
#include "iota/const_buffer.h"

#ifdef __cplusplus
extern "C" {
#endif

// TODO(dkhawk): merge with include/iota/trait/onoff.h

typedef enum { INVALID = -1, OFF = 0, ON } OnOffStateValues;

typedef struct { OnOffStateValues state; } OnOff_SetConfig;

void* onOff_parse_parameters_using_tokens_(const IotaConstBuffer* json,
                                           jsmntok_t* tokens,
                                           size_t start,
                                           size_t end);

#define ON_OFF_TRAIT "onOff"
#define ON_OFF_TRAIT_SET_CONIG "setConfig"

#ifdef __cplusplus
}
#endif

#endif  // LIBIOTA_IOTA_ON_OFF_TRAIT_H_
