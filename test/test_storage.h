// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef LIBIOTA_TEST_TEST_STORAGE_H_
#define LIBIOTA_TEST_TEST_STORAGE_H_

#include <string>
#include <unordered_map>

#include "iota/provider/storage.h"

namespace iota {
namespace testing {

struct IotaStorageFileNameHash {
  std::size_t operator()(const IotaStorageFileName& v) const {
    return std::hash<int>()(static_cast<int>(v));
  }
};

class TestStorageProvider {
 public:
  struct ProviderHeader {
    IotaStorageProvider storage;
    TestStorageProvider* self;
  };

  TestStorageProvider();

  IotaStorageProvider* provider() {
    return reinterpret_cast<IotaStorageProvider*>(&provider_);
  }

  void Put(IotaStorageFileName name, std::string value);

  std::string Get(IotaStorageFileName name);

  void Clear();

 private:
  ProviderHeader provider_;
  std::unordered_map<IotaStorageFileName, std::string, IotaStorageFileNameHash>
      data_;
};

}  // namespace testing
}  // namespace iota

#endif  // LIBIOTA_TEST_TEST_STORAGE_H_
