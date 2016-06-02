// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "test/test_command.h"

#include "test/string_util.h"

namespace iota {
namespace testing {

std::string TestCommand::ToString() const {
  static const char fmt[] = R"'({
      "id": "%s",
      "deviceId": "TEST_DEVICE_ID",
      "component": "powerSwitch",
      "name": "onOff.setConfig",
      "parameters": {"state": "%s"},
      "state": "%s",
      })'";
  return StringPrintf(fmt, id_.c_str(), on_off_state_.c_str(),
                      command_state_.c_str());
}

std::string TestCommand::GetUrl() const {
  return StringPrintf("https://www.googleapis.com/weave/v1/commands/%s",
                      id_.c_str());
}

std::string TestCommandQueue::ToString() const {
  if (commands_.empty()) {
    return "{}";
  }

  std::string cmdq = R"'({"commands": [)'";

  for (size_t i = 0; i < commands_.size(); ++i) {
    if (i > 0) {
      cmdq.append(", ");
    }
    cmdq.append(commands_[i].ToString());
  }
  cmdq.append("]}");
  return cmdq;
}

}  // namespace testing
}  // namespace iota
