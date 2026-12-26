#pragma once

#include <mutex>

#include "sensor.h"

// 가장 최근 측정값 보관함. 여러 스레드가 함께 써도 안전하다.
class LatestReading {
 public:
  explicit LatestReading(Reading reading) : reading_(reading) {}

  void set(Reading reading) {
    std::lock_guard<std::mutex> lock(mutex_);
    reading_ = reading;
  }

  Reading get() const {
    std::lock_guard<std::mutex> lock(mutex_);
    return reading_;
  }

 private:
  mutable std::mutex mutex_;
  Reading reading_;
};
