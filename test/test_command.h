// Copyright 2016 The Weave Authors. All rights reserved.
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef LIBIOTA_TEST_TEST_COMMAND_H_
#define LIBIOTA_TEST_TEST_COMMAND_H_

#include <string>
#include <vector>

namespace iota {
namespace testing {

/** A fake on-off command generator. */
class TestCommand {
 public:
  TestCommand(std::string id,
              std::string on_off_state,
              std::string command_state)
      : id_(std::move(id)),
        on_off_state_(std::move(on_off_state)),
        command_state_(std::move(command_state)) {}

  TestCommand(std::string id, std::string onOffState)
      : TestCommand(std::move(id), std::move(onOffState), "queued") {}

  TestCommand(std::string id) : TestCommand(std::move(id), "on") {}

  std::string ToString() const;

  std::string GetUrl() const;

 private:
  std::string id_;
  std::string on_off_state_;
  std::string command_state_;
};

/** A fake command queue. */
class TestCommandQueue {
 public:
  TestCommandQueue() {}

  TestCommandQueue(std::vector<TestCommand> commands)
      : commands_(std::move(commands)) {}

  std::string ToString() const;

 private:
  std::vector<TestCommand> commands_;
};

}  // namespace testing
}  // namespace iota

#endif  // LIBIOTA_TEST_TEST_COMMAND_H_
