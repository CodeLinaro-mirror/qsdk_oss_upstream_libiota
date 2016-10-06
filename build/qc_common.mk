#
# Copyright 2016 Google Inc.
#
# Licensed under the Apache License, Version 2.0 (the "License");
# you may not use this file except in compliance with the License.
# You may obtain a copy of the License at
#
#      http://www.apache.org/licenses/LICENSE-2.0
#
# Unless required by applicable law or agreed to in writing, software
# distributed under the License is distributed on an "AS IS" BASIS,
# WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
# See the License for the specific language governing permissions and
# limitations under the License.

HEAPCHECK ?= normal

# Compliation and cleanup tools
CC = xt-xcc
AR = xt-ar
RM = rm -f
RMDIR = rm -rf

# Output directory variables
ARCH ?= qc4010

IOTA_ROOT := $(abspath $(DEPTH))
OUT_DIR := $(IOTA_ROOT)/out
ARCH_OUT_DIR := $(OUT_DIR)/$(ARCH)

LIBIOTA_LIB = $(LIBDIR)/libiota.a

# TODO(borthakur): Investigate c99 flag option.
IOTA_COPTS := -g3
IOTA_COPTS += -Os
IOTA_COPTS += -Wall
IOTA_COPTS += -Wpointer-arith
IOTA_COPTS += -Wundef
IOTA_COPTS += -Werror
IOTA_COPTS += -Wl,-EL
IOTA_COPTS += -fno-inline-functions
IOTA_COPTS += -mlongcalls
IOTA_COPTS += -ffunction-sections
IOTA_COPTS += -std=gnu99

# IOTA_BUILD_TIME gets its own := variable so it's not expanded each time
# IOTA_DEFINES is referenced.
IOTA_BUILD_TIME := $(shell date +%s)

# TODO(borthakur): Cleanup defines not necessary for libiota.
IOTA_DEFINES := -DJSMN_PARENT_LINKS
IOTA_DEFINES += -DJSMN_SHORT_TOKENS
IOTA_DEFINES += -D__QCOM_IOTA_PLATFORM
IOTA_DEFINES += -D__TIMETYPE_H__
IOTA_DEFINES += -D__have_longlong64
IOTA_DEFINES += -DAR6K
IOTA_DEFINES += -DAR6002
IOTA_DEFINES += -TARG:unaligned_loads=1
IOTA_DEFINES += -DIOT_BUILD_FLAG
IOTA_DEFINES += -DAR6002_REV7
IOTA_DEFINES += -include $(INTERNALDIR)/include/fwconfig_AR6006.h
IOTA_DEFINES += -Wno-return-type
IOTA_DEFINES += -DATHOS
IOTA_DEFINES += -DP2P_ENABLED
IOTA_DEFINES += -DSWAT_WMICONFIG_P2P
IOTA_DEFINES += -DAPP_P2P_SUPPORT
IOTA_DEFINES += -DATH_TARGET
IOTA_DEFINES += -DSWAT_WMICONFIG_MISC_EXT
IOTA_DEFINES += -DSWAT_SSL
IOTA_DEFINES += -DSWAT_I2C
IOTA_DEFINES += -DSWAT_I2S
IOTA_DEFINES += -DSWAT_WMICONFIG_SNTP
IOTA_DEFINES += -DSWAT_OTA
IOTA_DEFINES += -DENABLE_HTTP_CLIENT
IOTA_DEFINES += -DENABLE_HTTP_SERVER
IOTA_DEFINES += -DSWAT_DNS_ENABLED
IOTA_DEFINES += -DHTTP_ENABLED
IOTA_DEFINES += -DDNS_ENABLED
IOTA_DEFINES += -DBRIDGE_ENABLED
IOTA_DEFINES += -DCONFIG_HOSTLESS
IOTA_DEFINES += -DSSL_ENABLED
IOTA_DEFINES += -DSWAT_CRYPTO
IOTA_DEFINES += -DSWAT_BENCH_RAW
IOTA_DEFINES += -DSSDP_ENABL
IOTA_DEFINES += -DIOTA_BUILD_TIME=$(IOTA_BUILD_TIME)

ifeq ($(AR6002_REV7_VER), 5)
  IOTA_DEFINES += -DNUM_OF_VDEVS=2
  IOTA_DEFINES += -DAR6002_REV75
endif

ifeq ($(AR6002_REV7_VER), 6)
  IOTA_DEFINES += -DNUM_OF_VDEVS=2
  IOTA_DEFINES += -DAR6002_REV76
endif

ifeq ($(FPGA_FLAG),1)
  IOTA_DEFINES += -DFPGA
endif

IOTA_INCLUDES := -I$(FW)/include/AR6002/hw/include
IOTA_INCLUDES += -I$(IOTA_ROOT)/platform/qc4010
IOTA_INCLUDES += -I$(IOTA_ROOT)/platform/qc4010/system
IOTA_INCLUDES += -I$(IOTA_ROOT)/include
IOTA_INCLUDES += -I$(IOTA_ROOT)
IOTA_INCLUDES += -I$(IOTA_ROOT)/third_party/jsmn
IOTA_INCLUDES += -I$(FW)/include/qcom
IOTA_INCLUDES += -I$(FW)/include
IOTA_INCLUDES += -I$(FW)/include/AR6002/
IOTA_INCLUDES += -I$(FW)/include/AR6K/
IOTA_INCLUDES += -I$(THREADXDIR)/include/
IOTA_INCLUDES += -I$(INTERNALDIR)/include
IOTA_INCLUDES += -I$(INTERNALDIR)/include/os
IOTA_INCLUDES += -I$(INTERNALDIR)/include/wh

# Generic compilation behaviors
CFLAGS = $(IOTA_COPTS) $(EXTRA_COMMON_FLAGS) $(IOTA_DEFINES) $(IOTA_INCLUDES)
COMPILE.cc = $(CC) $(CFLAGS) -MD -MF $(patsubst %.o,%.d,$@) -c $< -o $@
LINK.a = $(AR) r $@ $^

$(LIBDIR):
	@mkdir -p $@

include $(DEPTH)/src/cloud/common.mk
include $(DEPTH)/src/schema/common.mk
include $(DEPTH)/src/provider/common.mk
