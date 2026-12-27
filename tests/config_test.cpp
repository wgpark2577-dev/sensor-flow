#include "config.h"

#include <gtest/gtest.h>

#include <cstdlib>

class ConfigTest : public ::testing::Test {
 protected:
  void SetUp() override { clear(); }
  void TearDown() override { clear(); }

  static void clear() {
    unsetenv("SENSOR_PORT");
    unsetenv("SENSOR_INTERVAL_SECONDS");
    unsetenv("SENSOR_TEMP_WARNING");
  }
};

TEST_F(ConfigTest, UsesDefaults) {
  const Config config = load_config();
  EXPECT_EQ(config.port, 8080);
  EXPECT_EQ(config.interval_seconds, 1);
  EXPECT_DOUBLE_EQ(config.temperature_warning, 35.0);
}

TEST_F(ConfigTest, ReadsEnvironment) {
  setenv("SENSOR_PORT", "9090", 1);
  setenv("SENSOR_INTERVAL_SECONDS", "5", 1);
  setenv("SENSOR_TEMP_WARNING", "30.5", 1);
  const Config config = load_config();
  EXPECT_EQ(config.port, 9090);
  EXPECT_EQ(config.interval_seconds, 5);
  EXPECT_DOUBLE_EQ(config.temperature_warning, 30.5);
}

TEST_F(ConfigTest, InvalidValuesFallBack) {
  setenv("SENSOR_PORT", "70000", 1);
  setenv("SENSOR_INTERVAL_SECONDS", "0", 1);
  setenv("SENSOR_TEMP_WARNING", "abc", 1);
  const Config config = load_config();
  EXPECT_EQ(config.port, 8080);
  EXPECT_EQ(config.interval_seconds, 1);
  EXPECT_DOUBLE_EQ(config.temperature_warning, 35.0);
}
