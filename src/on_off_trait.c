#include "iota/on_off_trait.h"
#include "iota/command.h"
#include "third_party/jsmn/jsmn.h"
#include "jsmn_utils.h"

#include <stdio.h>
#include <stdlib.h>

EnumConversion kOnOffStateTable[] = {
  { "on", ON_OFF_STATE_ON },
  { "off", ON_OFF_STATE_OFF },
};

const size_t kOnOffStateTableSize = sizeof(kOnOffStateTable) / sizeof(EnumConversion);
