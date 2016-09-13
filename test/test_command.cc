/*
 * Copyright 2016 Google Inc.
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *      http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include "test/test_command.h"

#include "gtest/gtest.h"
#include "iota/json_parser.h"
#include "test/buffer_util.h"
#include "test/string_util.h"

namespace iota {
namespace testing {

bool TestCommand::IsTerminated() const {
  return command_state_ == "done" || command_state_ == "aborted";
}

std::string TestCommand::ToString() const {
  std::string parameters;
  bool first_param_done = false;
  for (const auto& param : parameters_) {
    if (first_param_done) {
      parameters.append(",");
    }
    parameters.append("\"");
    parameters.append(param.first);
    parameters.append("\": \"");
    parameters.append(param.second);
    parameters.append("\"");
  }

  static const char fmt[] = R"'({
      "id": "%s",
      "deviceId": "TEST_DEVICE_ID",
      "component": "%s",
      "name": "%s",
      "parameters": {%s},
      "state": "%s",
      })'";
  return StringPrintf(fmt, id_.c_str(), component_.c_str(), name_.c_str(),
                      parameters.c_str(), command_state_.c_str());
}

std::string TestCommand::GetUrl() const {
  return StringPrintf("https://www.googleapis.com/weave/v1/commands/%s",
                      id_.c_str());
}

void TestCommand::set_command_state(std::string command_state) {
  command_state_ = std::move(command_state);
}

TestCommandQueue TestCommandQueue::BuildWithSize(int count) {
  std::vector<TestCommand> commands;
  for (int i = 0; i < count; ++i) {
    commands.emplace_back(TestCommand::BuildOnOff(StringPrintf("cmd_%02d", i)));
  }
  return TestCommandQueue(std::move(commands));
}

TestCommandQueue::TestCommandQueue() {}

TestCommandQueue::TestCommandQueue(std::vector<TestCommand> commands)
    : commands_(std::move(commands)) {}

std::string TestCommandQueue::ToString() const {
  if (CountActiveCommands() == 0) {
    return "{}";
  }

  std::string cmdq = R"'({"commands": [)'";

  bool first = true;
  for (const TestCommand& cmd : commands_) {
    if (cmd.IsTerminated()) {
      continue;
    }
    if (!first) {
      cmdq.append(", ");
    }
    first = false;
    cmdq.append(cmd.ToString());
  }
  cmdq.append("]}");
  return cmdq;
}

void TestCommandQueue::SetStateForId(const std::string& id,
                                     std::string command_state) {
  for (TestCommand& cmd : commands_) {
    if (cmd.id() == id) {
      cmd.set_command_state(std::move(command_state));
      return;
    }
  }
  ASSERT_FALSE(true) << "Command " << id << " not found";
}

void TestCommandQueue::SetStateFromUpdate(const std::string& state_json) {
  IotaJsonContext json_context = {};
  TestBuffer state_buf(state_json);
  IotaStatus status = iota_tokenize_json(&json_context, &state_buf.const_buf());
  ASSERT_EQ(kIotaStatusSuccess, status);

  // Parse out the id and state.
  IotaConstBuffer id = {};
  IotaConstBuffer state = {};
  IotaField fields[] = {
      iota_field_byte_array("id", &id, kIotaFieldRequired),
      iota_field_byte_array("state", &state, kIotaFieldRequired),
  };

  status = iota_scan_json(&json_context, fields,
                          iota_field_count(sizeof(fields)), 0);
  ASSERT_EQ(kIotaStatusSuccess, status);

  printf("%s: Command id %s state:%s patch: %s\n", __func__,
         iota::testing::ToString(id).c_str(),
         iota::testing::ToString(state).c_str(), state_json.c_str());

  SetStateForId(iota::testing::ToString(id), iota::testing::ToString(state));
}

size_t TestCommandQueue::CountActiveCommands() const {
  size_t non_terminal_count = 0;
  for (const TestCommand& cmd : commands_) {
    if (cmd.IsTerminated()) {
      continue;
    }
    ++non_terminal_count;
  }
  return non_terminal_count;
}

}  // namespace testing
}  // namespace iota
