#include "iota/command_entry.h"
#include "iota/on_off_trait.h"

#include <stdio.h>
#include <string.h>

const int COMMAND_TABLE_SIZE_ = 1;

// Statically defined set of recognized commands
const CommandEntry COMMAND_TABLE_[] = {
    {ON_OFF_TRAIT, ON_OFF_TRAIT_SET_CONIG, onOff_parse_parameters}};

const CommandEntry* get_command_entry_(const IotaConstBuffer* trait,
                                     const IotaConstBuffer* command) {
  for (int i = 0; i < COMMAND_TABLE_SIZE_; i++) {
    const CommandEntry* entry = &COMMAND_TABLE_[i];
    if ((memcmp(trait->bytes, entry->trait, trait->length) == 0) &&
        (memcmp(command->bytes, entry->command, command->length) == 0)) {
      return entry;
    }
  }

  printf("Could not find an entry for command %s in trait %s\n", command,
         trait);

  return NULL;
}
