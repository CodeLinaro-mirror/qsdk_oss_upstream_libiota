#include "gtest/gtest.h"
#include "platform/host/daemon.h"

TEST(DaemonTest, Constructor) {
  IotaDaemon* daemon = iota_daemon_create(NULL, 0);
  iota_daemon_destroy(daemon);
}
