# Copyright 2016 The Weave Authors. All rights reserved.
# Use of this source code is governed by a BSD-style license that can be
# found in the LICENSE file.

IMAGEDIR := $(SRC_IOE)/image

LIBIOTA_LIB := $(LIBDIR)/libiota.a
IOTA_DEVFW_LIB := $(LIBDIR)/iotadevfw.a

CC = xt-xcc
AR = xt-ar
RM = rm -f

# TODO(borthakur): Remove unncessary libraries once
# providers are in place.
COMMON_LIBS := $(IOTA_DEVFW_LIB)
COMMON_LIBS += $(LIBIOTA_LIB)
COMMON_LIBS += $(LIBDIR)/libsdk_shell.a
COMMON_LIBS += $(LIBDIR)/libadc.a
COMMON_LIBS += $(LIBDIR)/libramcust.a
COMMON_LIBS += $(LIBDIR)/libserport.a
COMMON_LIBS += $(LIBDIR)/libuartserp.a
COMMON_LIBS += $(LIBDIR)/libconsole.a
COMMON_LIBS += $(LIBDIR)/libpatches_iot.a
COMMON_LIBS += $(LIBDIR)/libpatches.a
COMMON_LIBS += $(LIBDIR)/libhost_dset_api.a
COMMON_LIBS += $(LIBDIR)/libhttppatches.a
COMMON_LIBS += $(LIBDIR)/libsntppatches.a
COMMON_LIBS += $(LIBDIR)/libdnspatches.a
COMMON_LIBS += $(LIBDIR)/libotapatches.a
COMMON_LIBS += $(LIBDIR)/libstrrclpatches.a
COMMON_LIBS += $(LIBDIR)/libipv6patches.a
COMMON_LIBS += $(LIBDIR)/libsslpatches.a
COMMON_LIBS += $(LIBDIR)/libqcomcrypto.a
COMMON_LIBS += $(LIBDIR)/libcryptopatches.a
COMMON_LIBS += $(LIBDIR)/libcrypto_mgmt.a
COMMON_LIBS += $(LIBDIR)/libcrypto_aes.a
COMMON_LIBS += $(LIBDIR)/libcrypto_chacha20_poly1305.a
COMMON_LIBS += $(LIBDIR)/libcrypto_des.a
COMMON_LIBS += $(LIBDIR)/libcrypto_srp.a
COMMON_LIBS += $(LIBDIR)/libcrypto_hmacsha384.a
COMMON_LIBS += $(LIBDIR)/libcrypto_hmacsha256.a
COMMON_LIBS += $(LIBDIR)/libcrypto_hmacsha1.a
COMMON_LIBS += $(LIBDIR)/libwhalpatches.a
COMMON_LIBS += $(LIBDIR)/libjson.a
COMMON_LIBS += $(LIBDIR)/lib_ezxml.a
COMMON_LIBS += $(LIBDIR)/libssdp.a

LDFLAGS += -g
LDFLAGS += -nostdlib
LDFLAGS += -Wl,-EL
LDFLAGS += -Wl,--gc-sections
LDFLAGS += -L$(IMAGEDIR)
LDFLAGS += -L.
LDFLAGS += -T$(LIBIOTA_ROOT_DIR)/examples/qc4010/common/iota.ld
LDFLAGS += -u app_start
LDFLAGS += -Wl,-static
LDFLAGS += $(IMAGEDIR)/rom.addrs.ld
LDFLAGS += -lgcc

ifneq ($(MAKECMDGOALS),clean)
ifneq ($(MAKECMDGOALS),mkdbg)
ifdef DEPS
-include $(DEPS)
endif
endif
endif

$(LIBIOTA_LIB):
	$(MAKE) -C $(LIBIOTA_ROOT_DIR)/platform/qc4010

$(IOTA_DEVFW_LIB):
	$(MAKE) -C $(LIBIOTA_ROOT_DIR)/examples/qc4010/common

iotalibs: $(LIBIOTA_LIB) $(IOTA_DEVFW_LIB)

.PHONY: iotalibs $(IOTA_DEVFW_LIB) $(LIBIOTA_LIB)
