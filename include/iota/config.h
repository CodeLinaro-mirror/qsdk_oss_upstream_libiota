// Copyright 2015 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef LIBIOTA_INCLUDE_IOTA_CONFIG_H_
#define LIBIOTA_INCLUDE_IOTA_CONFIG_H_

#ifdef __cplusplus
extern "C" {
#endif

/**
 * IOTA_LOG_LEVEL is used to configure the verbosity of logging.
 * Set this to a number between 0 and 4.  Zero turns off logging.  One through
 * four enables logging for ERROR, WARN, INFO, and DEBUG level logs,
 * respectively.
 */
#ifndef IOTA_LOG_LEVEL
#ifdef NDEBUG
// By default, no logging in production builds.
#define IOTA_LOG_LEVEL 0
#else
// Info level logging in debug builds.
#define IOTA_LOG_LEVEL 3
#endif
#endif

#ifdef __cplusplus
}
#endif

#endif  // LIBIOTA_INCLUDE_IOTA_CONFIG_H_
