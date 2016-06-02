// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "test/gcm_util.h"

namespace iota {
namespace testing {

const std::string BuildGcmConnectUrl(const std::string& id) {
  std::string format(kGcmBindUrl);
  format += "?token=%s";
  return StringPrintf(format.c_str(), id.c_str());
}

const std::string BuildGcmChunk(const std::string& gcm_payload) {
  return StringPrintf(
      "%d\n[[0,[%s]]]",
      (int)gcm_payload.length() + 8,  // for the surrounding brackets, etc.
      gcm_payload.c_str());
}

}  // namespace testing
}  // namespace iota
