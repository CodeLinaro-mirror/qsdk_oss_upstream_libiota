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

  const std::string& id() const { return id_; }
  const std::string& on_off_state() const { return on_off_state_; }
  const std::string& command_state() const { return command_state_; }

  bool IsTerminated() const;

  std::string ToString() const;

  std::string GetUrl() const;

  void set_command_state(std::string command_state);

 private:
  std::string id_;
  std::string on_off_state_;
  std::string command_state_;
};

/** A fake command queue. */
class TestCommandQueue {
 public:
  // Returns a command queue with `size' commands in it.
  static TestCommandQueue BuildWithSize(int size);

  TestCommandQueue();

  TestCommandQueue(std::vector<TestCommand> commands);

  const std::vector<TestCommand>& commands() const { return commands_; }

  // Returns a string with all active commands.
  std::string ToString() const;

  // Set the state for command with the specified id to command_state.
  // Asserts if the id is not present in the queue.
  void SetStateForId(const std::string& id, std::string command_state);

  void SetStateFromUpdate(const std::string& state_json);

  size_t CountActiveCommands() const;

 private:
  std::vector<TestCommand> commands_;
};

}  // namespace testing
}  // namespace iota

#endif  // LIBIOTA_TEST_TEST_COMMAND_H_
