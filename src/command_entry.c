#include "iota/command_entry.h"
#include "iota/on_off_trait.h"
#include "iota/brightness_trait.h"

#include <stdio.h>
#include <string.h>

#define COMMAND_TABLE_SIZE_ 2

// Statically defined set of recognized commands
const CommandEntry COMMAND_TABLE_[COMMAND_TABLE_SIZE_] = {
    {ON_OFF_TRAIT, ON_OFF_TRAIT_SET_CONIG,
     iota_onOff_parse_parameters_},
    {BRIGHTNESS_TRAIT, BRIGHTNESS_TRAIT_SET_CONIG,
     iota_brightness_parse_parameters_}};

const CommandEntry* get_command_entry_(const IotaConstBuffer* trait,
                                       const IotaConstBuffer* command) {
  for (int i = 0; i < COMMAND_TABLE_SIZE_; i++) {
    const CommandEntry* entry = &COMMAND_TABLE_[i];
    if ((memcmp(trait->bytes, entry->trait, trait->length) == 0) &&
        (memcmp(command->bytes, entry->command, command->length) == 0)) {
      return entry;
    }
  }

  printf("Could not find an entry for command %.*s in trait %.*s\n",
         command->length, command->bytes, trait->length, trait->bytes);

  return NULL;
}
