// Copyright 2015 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef LIBIOTA_SRC_MACRO_H_
#define LIBIOTA_SRC_MACRO_H_

#ifdef __cplusplus
extern "C" {
#endif

#define IOTA_MACRO_BEGIN do {
#define IOTA_MACRO_END \
  }                    \
  while (0)

#ifdef __cplusplus
}
#endif

#endif  // LIBIOTA_SRC_MACRO_H_
