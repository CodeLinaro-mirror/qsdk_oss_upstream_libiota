// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "examples/host/provider/linux_storage.h"

//#include <assert.h>

#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>

// For host/linux implementation the alignment is 4 bytes TODO check this
// assumption
static const uint16_t kLinuxAlignmentSize = 4;

// TODO check with the team whether a relative path like this is fine.
static const char kLinuxStorageProviderDirectory[] = {"./iota_store/"};
static const char kLinuxStorageProvderSettingsFileName[] = {"settings"};
// static const char kLinuxStorageProvderNameKeysFileName[] = { "name_keys" };
// static const char kLinuxStorageProvderCountersFileName[] = { "counters" };

typedef struct { IotaStorageProvider iota_provider; } LinuxStorageProvider;

bool iota_linux_storage_init_() {
  if (mkdir(kLinuxStorageProviderDirectory, S_IRWXU | S_IRWXG | S_IRWXO) == 0 ||
      errno == EEXIST) {
    return true;
  }

  // error in opening file TODO logs here
  return false;
}

IotaStatus iota_linux_storage_get_(IotaStorageFileName name, uint8_t buf[],
                                   size_t buf_len, size_t* result_len) {
  return kIotaStatusSuccess;
}

char* get_filename(IotaStorageFileName name, char* filename, size_t size) {
  // todo check space exist for file name

  strcpy(filename, kLinuxStorageProviderDirectory);
  switch (name) {
    case kIotaStorageFileNameSettings:
      strcat(filename, kLinuxStorageProviderDirectory);

    // TODO add other cases
    default:
      strcat(filename, "unknown");
  }

  return filename;
}

IotaStatus iota_linux_storage_put_(IotaStorageFileName name, uint8_t buf[],
                                   size_t buf_len) {
  char filename[100];  // TODO move the hard coded size to a const define in
                       // some config file
  FILE* fp = fopen(get_filename(name, filename, 100), "wb");
  if (fp == NULL) {
    return kIotaStatusStorageError;
  }

  return kIotaStatusSuccess;
}

size_t iota_linux_storage_size_align_(size_t size) {
  return kLinuxAlignmentSize;
}

IotaStorageProvider* linux_iota_storage_provider_create() {
  LinuxStorageProvider* provider =
      (LinuxStorageProvider*)malloc(sizeof(LinuxStorageProvider));

  *provider = (LinuxStorageProvider){
      .iota_provider =
          (IotaStorageProvider){
              .init = &iota_linux_storage_init_,
              .put = &iota_linux_storage_put_,
              .get = &iota_linux_storage_get_,
              .align_size = &iota_linux_storage_size_align_,
          },
  };

  return (IotaStorageProvider*)provider;
}
