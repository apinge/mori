// Copyright © Advanced Micro Devices, Inc. All rights reserved.
//
// SPDX-License-Identifier: MIT

#include <gtest/gtest.h>

#include "mori/application/topology/net.hpp"

namespace mori::application {

TEST(SysfsBusId, ReturnsZeroWhenNoComponentIsABdf) {
  for (const char* path : {"/", "/sys/devices/virtual/infiniband/rxe0", "virtual/infiniband", ""}) {
    EXPECT_EQ(ParseBusIdFromSysfs(path).packed, 0u) << path;
  }
}

TEST(SysfsBusId, FindsNearestBdfInAbsoluteAndRelativePaths) {
  const PciBusId expected(0x0001, 0x09, 0x00, 1);
  EXPECT_EQ(ParseBusIdFromSysfs("/sys/devices/0001:07:01.0/0001:09:00.1/infiniband/nic0").packed,
            expected.packed);
  EXPECT_EQ(ParseBusIdFromSysfs("0001:09:00.1/infiniband/nic0").packed, expected.packed);
  EXPECT_EQ(ParseBusIdFromSysfs("0001:09:00.1").packed, expected.packed);
}

}  // namespace mori::application
