# Copyright 2016 The Weave Authors. All rights reserved.
# Use of this source code is governed by a BSD-style license that can be
# found in the LICENSE file.

IMAGEDIR := $(SRC_IOE)/image

LIBIOTA_LIB := $(LIBDIR)/libiota.a

CC = xt-xcc
AR = xt-ar
RM = rm -f

# TODO(borthakur): Remove unncessary libraries once
# providers are in place.
LIBS := $(LIBIOTA_LIB)
LIBS += $(LIBDIR)/libsdk_shell.a
LIBS += $(LIBDIR)/libadc.a
LIBS += $(LIBDIR)/libramcust.a
LIBS += $(LIBDIR)/libserport.a
LIBS += $(LIBDIR)/libuartserp.a
LIBS += $(LIBDIR)/libconsole.a
LIBS += $(LIBDIR)/libpatches_iot.a
LIBS += $(LIBDIR)/libpatches.a
LIBS += $(LIBDIR)/libhost_dset_api.a
LIBS += $(LIBDIR)/libhttppatches.a
LIBS += $(LIBDIR)/libsntppatches.a
LIBS += $(LIBDIR)/libdnspatches.a
LIBS += $(LIBDIR)/libotapatches.a
LIBS += $(LIBDIR)/libstrrclpatches.a
LIBS += $(LIBDIR)/libipv6patches.a
LIBS += $(LIBDIR)/libsslpatches.a
LIBS += $(LIBDIR)/libqcomcrypto.a
LIBS += $(LIBDIR)/libcryptopatches.a
LIBS += $(LIBDIR)/libcrypto_mgmt.a
LIBS += $(LIBDIR)/libcrypto_aes.a
LIBS += $(LIBDIR)/libcrypto_chacha20_poly1305.a
LIBS += $(LIBDIR)/libcrypto_des.a
LIBS += $(LIBDIR)/libcrypto_srp.a
LIBS += $(LIBDIR)/libcrypto_hmacsha384.a
LIBS += $(LIBDIR)/libcrypto_hmacsha256.a
LIBS += $(LIBDIR)/libcrypto_hmacsha1.a
LIBS += $(LIBDIR)/libwhalpatches.a
LIBS += $(LIBDIR)/libjson.a
LIBS += $(LIBDIR)/lib_ezxml.a
LIBS += $(LIBDIR)/libssdp.a

LDFLAGS := -g
LDFLAGS += -nostdlib
LDFLAGS += -Wl,-EL
LDFLAGS += -Wl,--gc-sections
LDFLAGS += -L$(IMAGEDIR)
LDFLAGS += -L.
LDFLAGS += -Tiota.ld
LDFLAGS += -u app_start
LDFLAGS += -Wl,-static
LDFLAGS += -Wl,--start-group
LDFLAGS += $(LIBS)
LDFLAGS += -Wl,--end-group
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

.PHONY: $(LIBIOTA_LIB)
