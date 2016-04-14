#include "gtest/gtest.h"
#include "iota/device.h"

TEST(DeviceTest, Constructor) {
  IotaProviders providers = {};
  IotaDevice* device = iota_device_create(providers);
  iota_device_destroy(device);
}
