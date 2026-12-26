#pragma once

#include <random>

struct Reading {
  double temperature;  // 섭씨
  double humidity;     // %
};

class FakeSensor {
 public:
  explicit FakeSensor(unsigned int seed);
  Reading next();

 private:
  std::mt19937 rng_;
  double temperature_ = 24.0;
  double humidity_ = 50.0;
};
