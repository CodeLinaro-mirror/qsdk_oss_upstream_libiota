#ifndef LIBIOTA_IOTA_ON_OFF_TRAIT_H_
#define LIBIOTA_IOTA_ON_OFF_TRAIT_H_

#include "iota/command.h"

#ifdef __cplusplus
extern "C" {
#endif

// TODO(dkhawk): merge with include/iota/trait/onoff.h
typedef enum { ON_OFF_STATE_OFF = 0, ON_OFF_STATE_ON } OnOffStateValues;

extern const size_t kOnOffStateTableSize;
extern EnumConversion kOnOffStateTable[];

typedef struct { int state; } OnOff_SetConfig;

#define ON_OFF_TRAIT "onOff"
#define ON_OFF_TRAIT_SET_CONIG "setConfig"

#ifdef __cplusplus
}
#endif

#endif  // LIBIOTA_IOTA_ON_OFF_TRAIT_H_
