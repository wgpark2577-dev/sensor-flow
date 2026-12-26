#include <gtest/gtest.h>

#include "sensor.h"

TEST(FakeSensorTest, StaysInRange) {
  FakeSensor sensor(42);
  for (int i = 0; i < 1000; ++i) {
    const Reading r = sensor.next();
    EXPECT_GE(r.temperature, 18.0);
    EXPECT_LE(r.temperature, 50.0);  // 최대 30 + 이상값 20
    EXPECT_GE(r.humidity, 30.0);
    EXPECT_LE(r.humidity, 70.0);
  }
}

TEST(FakeSensorTest, SameSeedGivesSameValues) {
  FakeSensor a(42);
  FakeSensor b(42);
  for (int i = 0; i < 100; ++i) {
    const Reading ra = a.next();
    const Reading rb = b.next();
    EXPECT_EQ(ra.temperature, rb.temperature);
    EXPECT_EQ(ra.humidity, rb.humidity);
  }
}

TEST(FakeSensorTest, SometimesSpikes) {
  FakeSensor sensor(42);
  int spikes = 0;
  for (int i = 0; i < 1000; ++i) {
    if (sensor.next().temperature > 30.0) ++spikes;
  }
  EXPECT_GT(spikes, 0);
  EXPECT_LT(spikes, 200);
}
