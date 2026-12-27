#include "sensor.h"

#include <algorithm>

FakeSensor::FakeSensor(unsigned int seed) : rng_(seed) {}

Reading FakeSensor::next() {
  std::uniform_real_distribution<double> temperature_step(-0.3, 0.3);
  std::uniform_real_distribution<double> humidity_step(-1.0, 1.0);
  std::bernoulli_distribution spike(0.05);

  temperature_ = std::clamp(temperature_ + temperature_step(rng_), 18.0, 30.0);
  humidity_ = std::clamp(humidity_ + humidity_step(rng_), 30.0, 70.0);

  Reading reading{temperature_, humidity_};
  if (spike(rng_)) {
    reading.temperature += 20.0;  // 이상값: 이번 한 번만 튄다
  }
  return reading;
}
double broken_average(int sum, int count) { return sum / count; }
