#include <gtest/gtest.h>

#include <thread>

#include "server.h"

TEST(HealthTest, ReturnsOk) {
  // 준비: 비어 있는 포트에 서버를 띄운다.
  httplib::Server server;
  LatestReading latest(Reading{24.0, 50.0});
  setup_routes(server, latest);
  const int port = server.bind_to_any_port("127.0.0.1");
  ASSERT_GT(port, 0);
  std::thread server_thread([&server] { server.listen_after_bind(); });
  server.wait_until_ready();

  // 실행: /health를 요청하고 서버를 끈다.
  httplib::Client client("127.0.0.1", port);
  auto res = client.Get("/health");
  server.stop();
  server_thread.join();

  // 확인: 응답이 기대한 값과 같은지 본다.
  ASSERT_TRUE(res);
  EXPECT_EQ(res->status, 200);
  EXPECT_EQ(res->body, "{\"status\":\"ok\"}");
}
