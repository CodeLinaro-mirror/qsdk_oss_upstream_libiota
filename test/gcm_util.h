// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef LIBIOTA_TEST_GCM_UTIL_H_
#define LIBIOTA_TEST_GCM_UTIL_H_

#include <string>

#include "iota/config.h"
#include "test/string_util.h"

namespace iota {
namespace testing {

static const char kGcmAckUrl[] = IOTA_GCM_URL "/ack";
static const char kGcmBindUrl[] = IOTA_GCM_URL "/bind";
static const char kGcmSubscribeUrl[] = IOTA_GCM_URL "/subscribe";

/** Builds the GCM connect URL for the given registration ID. */
std::string BuildGcmConnectUrl(const std::string& id);

/**
 * Builds a chunk of data that GCM would deliver over its /bind endpoint.
 * Encloses the given payload in surrounding brackets and computes the length of
 * the result.
 */
std::string BuildGcmChunk(const std::string& gcm_payload);

/**
 * Encodes an unescaped json payload into a Gcm.
 */
std::string BuildGcmCommandChunk(const std::string& json_command,
                                 const std::string& msg_id);

/**
 * Returns a standard gcm ack payload.
 */
std::string GcmAckPayload(const std::string& id);

}  // namespace testing
}  // namespace iota

#endif  // LIBIOTA_TEST_GCM_UTIL_H_
