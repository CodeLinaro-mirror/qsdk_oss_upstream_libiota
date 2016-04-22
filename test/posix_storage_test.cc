// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "platform/host/posix_storage.h"
#include "gtest/gtest.h"

static const char* kTestDirName = {"./iota_store"};

class PosixStorageTest : public ::testing::Test {
 protected:
  virtual void SetUp() {
    storage_provider = posix_iota_storage_provider_create(kTestDirName);
    ASSERT_TRUE(storage_provider != NULL);
  }
  virtual void TearDown() {
    remove_test_dir();
    posix_iota_storage_provider_destroy(storage_provider);
  }

  IotaStorageProvider* storage_provider;

  void remove_test_dir() {
    storage_provider->clear(storage_provider);
    if (rmdir(kTestDirName) == -1)
      printf("Error removing directory %s", kTestDirName);
  }
};

TEST_F(PosixStorageTest, CreateFailure) {
  // Recursive directory creation fails on posix.
  IotaStorageProvider* error_storage_provider =
      posix_iota_storage_provider_create("./xyz/abc");
  EXPECT_EQ(NULL, error_storage_provider);
}

void test_put_get(IotaStorageFileName file_name,
                  IotaStorageProvider* storage_provider) {
  uint8_t buffer[] = {'A', 'B', 'z'};
  EXPECT_EQ(kIotaStatusSuccess,
            storage_provider->put(storage_provider, file_name, buffer,
                                  sizeof(buffer)));

  const size_t buf_len = 20;
  uint8_t out_buffer[buf_len];
  size_t out_result_len = 0;

  // Get size of buffer required by passing 0 buffer length.
  EXPECT_EQ(kIotaStatusStorageBufferTooSmall,
            storage_provider->get(storage_provider, file_name, out_buffer, 0,
                                  &out_result_len));
  EXPECT_EQ(sizeof(buffer), out_result_len);

  EXPECT_EQ(kIotaStatusSuccess,
            storage_provider->get(storage_provider, file_name, out_buffer,
                                  buf_len, &out_result_len));
  EXPECT_EQ(sizeof(buffer), out_result_len);
  EXPECT_EQ(buffer[1], out_buffer[1]);
}

TEST_F(PosixStorageTest, PutGet) {
  test_put_get(kIotaStorageFileNameSettings, storage_provider);
  test_put_get(kIotaStorageFileNameKeys, storage_provider);
  test_put_get(kIotaStorageFileNameCounters, storage_provider);
}

TEST_F(PosixStorageTest, GetError) {
  size_t out_result_len = 0;
  EXPECT_EQ(
      kIotaStatusStorageError,
      storage_provider->get(storage_provider, kIotaStorageFileNameSettings,
                            NULL, 0, &out_result_len));
  EXPECT_EQ(
      kIotaStatusStorageUnsupportedType,
      storage_provider->get(storage_provider, kIotaStorageFileNameVendorStart,
                            NULL, 0, &out_result_len));
}

TEST_F(PosixStorageTest, Clear) {
  // test for removing non existent files
  EXPECT_EQ(kIotaStatusSuccess, storage_provider->clear(storage_provider));

  // test for removing files which are created after puts/gets
  test_put_get(kIotaStorageFileNameCounters, storage_provider);
  EXPECT_EQ(kIotaStatusSuccess, storage_provider->clear(storage_provider));
}
// TODO(borthakur): Add more tests for error scenarios like put error and more
// get errors.
