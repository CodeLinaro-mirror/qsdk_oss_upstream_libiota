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

LIBIOTA_TRAIT_GEN_OUT_DIR := $(ARCH_OUT_DIR)/libiota/trait/gen
LIBIOTA_TRAIT_GEN_SRC_DIR := $(IOTA_ROOT)/src/trait/gen

LIBIOTA_TRAIT_GEN_SOURCES := $(wildcard $(LIBIOTA_TRAIT_GEN_SRC_DIR)/*.c)
LIBIOTA_TRAIT_GEN_OBJECTS := $(addprefix $(LIBIOTA_TRAIT_GEN_OUT_DIR)/,$(notdir $(LIBIOTA_TRAIT_GEN_SOURCES:.c=.o)))

LIBIOTA_TRAIT_GEN_STATIC_LIB := $(LIBIOTA_TRAIT_GEN_OUT_DIR)/libiota.a

$(LIBIOTA_TRAIT_GEN_OUT_DIR):
	mkdir -p $(LIBIOTA_TRAIT_GEN_OUT_DIR)

$(LIBIOTA_TRAIT_GEN_STATIC_LIB): $(LIBIOTA_TRAIT_GEN_OBJECTS) $(JSMN_OBJECTS) | $(LIBIOTA_TRAIT_GEN_OUT_DIR)
	$(LINK.a)

$(LIBIOTA_TRAIT_GEN_OUT_DIR)/%.o: $(LIBIOTA_TRAIT_GEN_SRC_DIR)/%.c | $(LIBIOTA_TRAIT_GEN_OUT_DIR)
	$(COMPILE.cc)

-include $(LIBIOTA_TRAIT_GEN_OBJECTS:.o=.d)
