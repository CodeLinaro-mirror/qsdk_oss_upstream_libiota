#ifndef LIBIOTA_IOTA_BRIGHTNESS_TRAIT_H_
#define LIBIOTA_IOTA_BRIGHTNESS_TRAIT_H_

#include "third_party/jsmn/jsmn.h"
#include "iota/const_buffer.h"

#ifdef __cplusplus
extern "C" {
#endif

// TODO(dkhawk): merge with include/iota/trait/brightness.h

typedef struct { float brightness; } Brightness_SetConfig;

void* brightness_parse_parameters_using_tokens_(const IotaConstBuffer* json,
                                                jsmntok_t* tokens,
                                                size_t start,
                                                size_t end);
#define BRIGHTNESS_TRAIT "brightness"
#define BRIGHTNESS_TRAIT_SET_CONIG "setConfig"

#ifdef __cplusplus
}
#endif

#endif  // LIBIOTA_IOTA_BRIGHTNESS_TRAIT_H_
