#include "metrics.h"

#include <sstream>

std::string format_metrics(const Reading& reading) {
  std::ostringstream out;
  out << "# HELP sensor_temperature_celsius Current temperature.\n"
      << "# TYPE sensor_temperature_celsius gauge\n"
      << "sensor_temperature_celsius " << reading.temperature << "\n"
      << "# HELP sensor_humidity_percent Current relative humidity.\n"
      << "# TYPE sensor_humidity_percent gauge\n"
      << "sensor_humidity_percent " << reading.humidity << "\n";
  return out.str();
}
