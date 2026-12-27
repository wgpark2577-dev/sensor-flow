#pragma once

struct Config {
  int port = 8080;
  int interval_seconds = 1;
  double temperature_warning = 35.0;  // 섭씨
};

// 환경변수를 읽는다. 없거나 잘못된 값이면 기본값을 쓴다.
Config load_config();
