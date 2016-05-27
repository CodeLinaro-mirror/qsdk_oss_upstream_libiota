# Copyright 2016 The Weave Authors. All rights reserved.
# Use of this source code is governed by a BSD-style license that can be
# found in the LICENSE file.

LIBIOTA_OUT_DIR := $(ARCH_OUT_DIR)/libiota
LIBIOTA_SRC_DIR := $(IOTA_ROOT)/src

include $(IOTA_ROOT)/src/cloud/common.mk
include $(IOTA_ROOT)/src/provider/common.mk
include $(IOTA_ROOT)/src/trait/common.mk

# This is a 7KiB limit.
LIBIOTA_STACK_LIMIT := $$((0x1c00))

LIBIOTA_SOURCES := $(wildcard $(LIBIOTA_SRC_DIR)/*.c)
LIBIOTA_OBJECTS := $(addprefix $(LIBIOTA_OUT_DIR)/,$(notdir $(LIBIOTA_SOURCES:.c=.o)))

LIBIOTA_STATIC_LIB := $(LIBIOTA_OUT_DIR)/libiota.a

$(LIBIOTA_OUT_DIR):
	@mkdir -p $@

$(LIBIOTA_STATIC_LIB): \
  $(LIBIOTA_OBJECTS) \
  $(LIBIOTA_TRAIT_OBJECTS) \
  $(LIBIOTA_TRAIT_GEN_OBJECTS) \
  $(PROVIDER_COMMON_OBJECTS) \
  $(CLOUD_COMMON_OBJECTS) \
  $(JSMN_OBJECTS) \
  | $(LIBIOTA_OUT_DIR)
	$(LINK.a)

$(LIBIOTA_OUT_DIR)/%.o: CPPFLAGS += -Wstack-usage=$(LIBIOTA_STACK_LIMIT)
$(LIBIOTA_OUT_DIR)/%.o: $(LIBIOTA_SRC_DIR)/%.c | $(LIBIOTA_OUT_DIR)
	$(COMPILE.cc)

install:: $(LIBIOTA_STATIC_LIB)
	mkdir -p $(DESTDIR)$(LIBDIR)
	install -m 644 $(LIBIOTA_STATIC_LIB) $(DESTDIR)$(LIBDIR)

uninstall::
	rm -f $(DESTDIR)$(LIBDIR)/$(notdir $(LIBIOTA_STATIC_LIB))

-include $(LIBIOTA_OBJECTS:.o=.d)
