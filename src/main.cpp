#include <atomic>
#include <chrono>
#include <iostream>
#include <random>
#include <thread>

#include "config.h"
#include "server.h"

namespace {

void warn_if_hot(const Reading& reading, double limit) {
  if (reading.temperature > limit) {
    std::cerr << "WARN temperature=" << reading.temperature
              << " limit=" << limit << '\n';
  }
}

}  // namespace

int main() {
  // 지금은 내 컴퓨터에서만 접속한다.
  // Docker에서는 컨테이너 밖에서 접속해야 하므로 0.0.0.0이 필요하다.
  const char* host = "127.0.0.1";
  const Config config = load_config();

  FakeSensor sensor(std::random_device{}());
  const Reading first = sensor.next();
  warn_if_hot(first, config.temperature_warning);
  LatestReading latest(first);

  httplib::Server server;
  setup_routes(server, latest);

  // 포트를 먼저 확보한다. 실패하면 측정을 시작하지 않고 바로 끝낸다.
  if (!server.bind_to_port(host, config.port)) {
    std::cerr << "failed to listen on port " << config.port << '\n';
    return 1;
  }

  // 정해진 주기마다 새 값을 만들어 보관함에 넣는다.
  std::atomic<bool> running{true};
  std::thread sampler([&] {
    while (running) {
      std::this_thread::sleep_for(std::chrono::seconds(config.interval_seconds));
      const Reading reading = sensor.next();
      warn_if_hot(reading, config.temperature_warning);
      latest.set(reading);
    }
  });

  // 출력을 파일로 보낼 때도 주소가 바로 보이도록 flush한다.
  std::cout << "http://" << host << ":" << config.port << '\n' << std::flush;
  const bool ok = server.listen_after_bind();

  running = false;
  sampler.join();
  return ok ? 0 : 1;
}
