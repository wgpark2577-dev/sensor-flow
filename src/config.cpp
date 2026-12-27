#include "config.h"

#include <charconv>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <system_error>

namespace {

template <typename T>
T read_number(const char* name, T fallback, T min, T max) {
  const char* text = std::getenv(name);
  if (text == nullptr) {
    return fallback;
  }

  T value{};
  const char* end = text + std::strlen(text);
  const auto result = std::from_chars(text, end, value);
  const bool is_number = result.ec == std::errc{} && result.ptr == end;
  if (is_number && value >= min && value <= max) {
    return value;
  }

  std::cerr << "WARN invalid " << name << "=" << text
            << ", using default " << fallback << std::endl;
  return fallback;
}

}  // namespace

Config load_config() {
  Config config;
  config.port = read_number("SENSOR_PORT", config.port, 1, 65535);
  config.interval_seconds =
      read_number("SENSOR_INTERVAL_SECONDS", config.interval_seconds, 1, 3600);
  config.temperature_warning =
      read_number("SENSOR_TEMP_WARNING", config.temperature_warning, -40.0, 125.0);
  return config;
}
