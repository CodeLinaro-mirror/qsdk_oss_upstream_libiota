#ifndef LIBIOTA_IOTA_ON_OFF_TRAIT_H_
#define LIBIOTA_IOTA_ON_OFF_TRAIT_H_

#ifdef __cplusplus
extern "C" {
#endif

// TODO(dkhawk): merge with include/iota/trait/onoff.h

typedef enum { INVALID = -1, OFF = 0, ON } OnOffStateValues;

typedef struct { OnOffStateValues state; } OnOff_SetConfig;

void* onOff_parse_parameters(const char* json, int len);

#define ON_OFF_TRAIT "onOff"
#define ON_OFF_TRAIT_SET_CONIG "setConfig"

#ifdef __cplusplus
}
#endif

#endif  // LIBIOTA_IOTA_ON_OFF_TRAIT_H_
