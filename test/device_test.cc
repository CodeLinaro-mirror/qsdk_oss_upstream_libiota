#include "gtest/gtest.h"
#include "iota/device.h"

TEST(DeviceTest, Constructor) {
  IotaDevice* device = iota_device_create(NULL, 0);
  iota_device_destroy(device);
}
