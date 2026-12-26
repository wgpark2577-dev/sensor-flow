#include <atomic>
#include <chrono>
#include <iostream>
#include <random>
#include <thread>

#include "server.h"

int main() {
  // 지금은 내 컴퓨터에서만 접속한다.
  // Docker에서는 컨테이너 밖에서 접속해야 하므로 0.0.0.0이 필요하다.
  const char* host = "127.0.0.1";
  const int port = 8080;

  FakeSensor sensor(std::random_device{}());
  LatestReading latest(sensor.next());

  // 1초마다 새 값을 만들어 보관함에 넣는다.
  std::atomic<bool> running{true};
  std::thread sampler([&] {
    while (running) {
      std::this_thread::sleep_for(std::chrono::seconds(1));
      latest.set(sensor.next());
    }
  });

  httplib::Server server;
  setup_routes(server, latest);

  std::cout << "http://" << host << ":" << port << std::endl;
  const bool ok = server.listen(host, port);

  running = false;
  sampler.join();

  if (!ok) {
    std::cerr << "failed to listen on port " << port << std::endl;
    return 1;
  }
  return 0;
}
