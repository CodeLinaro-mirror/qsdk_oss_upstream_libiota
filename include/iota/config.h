// Copyright 2016 The Weave Authors. All rights reserved.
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

#ifndef IOTA_OAUTH_URL
#define IOTA_OAUTH_URL "https://accounts.google.com/o/oauth2/token"
#endif

#ifndef IOTA_WEAVE_URL
#define IOTA_WEAVE_URL "https://www.googleapis.com/weave/v1"
#endif

#ifndef IOTA_GCM_URL
// TODO(mcolagrosso): STOPSHIP change URLs to prod versions when ready.
#define IOTA_GCM_URL "https://fcm.googleapis.com/staging/fcm/connect"
#endif

#ifndef IOTA_GCM_DISPATCH_COMMANDS_FROM_PAYLOAD
// When true, dispatch the command in the body of a GCM message. Otherwise, poll
// the command queue when receiveing a GCM message.
#define IOTA_GCM_DISPATCH_COMMANDS_FROM_PAYLOAD 1
#endif

#ifndef IOTA_WEAVE_COMMAND_ID_SIZE
// The current id strings are 72-bytes + 1 null terminating character.
#define IOTA_WEAVE_COMMAND_ID_SIZE 80
#endif

#ifndef IOTA_WEAVE_COMMAND_RESULT_SIZE
// Must be long enough to store results or error messages.
#define IOTA_WEAVE_COMMAND_RESULT_SIZE 32
#endif

#ifdef __cplusplus
}
#endif

#endif  // LIBIOTA_INCLUDE_IOTA_CONFIG_H_
