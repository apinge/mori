// Copyright © Advanced Micro Devices, Inc. All rights reserved.
//
// MIT License
//
// Permission is hereby granted, free of charge, to any person obtaining a copy
// of this software and associated documentation files (the "Software"), to deal
// in the Software without restriction, including without limitation the rights
// to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
// copies of the Software, and to permit persons to whom the Software is
// furnished to do so, subject to the following conditions:
//
// The above copyright notice and this permission notice shall be included in all
// copies or substantial portions of the Software.
//
// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
// IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
// FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
// AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
// LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
// OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
// SOFTWARE.

#include <gtest/gtest.h>

#include "mori/application/topology/net.hpp"

namespace {

using mori::application::ParseBusIdFromSysfs;
using mori::application::PciBusId;

// A NIC's sysfs path names the PCI function it sits on, below the bridges above it.
TEST(ParseBusIdFromSysfs, TakesTheNearestBdfAboveTheDevice) {
  EXPECT_EQ(ParseBusIdFromSysfs("/sys/devices/pci0000:00/0000:00:01.0/0000:8c:00.0/infiniband/"
                                "mlx5_0")
                .packed,
            PciBusId("0000:8c:00.0").packed);
}

// A virtual device (soft-RoCE, a vendor's virtual NIC) has no BDF anywhere on its
// path. The walk stops at "/", which is its own parent, instead of spinning there.
TEST(ParseBusIdFromSysfs, AVirtualDeviceHasNone) {
  EXPECT_EQ(ParseBusIdFromSysfs("/sys/devices/virtual/infiniband/rxe0").packed, 0u);
  EXPECT_EQ(ParseBusIdFromSysfs("/").packed, 0u);
  EXPECT_EQ(ParseBusIdFromSysfs("infiniband/rxe0").packed, 0u);
  EXPECT_EQ(ParseBusIdFromSysfs("").packed, 0u);
}

}  // namespace
