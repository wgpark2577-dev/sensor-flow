#include <gtest/gtest.h>

#include <thread>

#include "metrics.h"
#include "server.h"

TEST(MetricsTest, FormatsReading) {
  const std::string text = format_metrics(Reading{24.5, 50.0});
  EXPECT_NE(text.find("\nsensor_temperature_celsius 24.5\n"), std::string::npos);
  EXPECT_NE(text.find("\nsensor_humidity_percent 50\n"), std::string::npos);
}

TEST(MetricsTest, EndpointReturnsLatestReading) {
  LatestReading latest(Reading{24.0, 50.0});
  httplib::Server server;
  setup_routes(server, latest);
  const int port = server.bind_to_any_port("127.0.0.1");
  ASSERT_GT(port, 0);
  std::thread server_thread([&server] { server.listen_after_bind(); });
  server.wait_until_ready();

  latest.set(Reading{31.5, 40.0});
  httplib::Client client("127.0.0.1", port);
  auto res = client.Get("/metrics");
  server.stop();
  server_thread.join();

  ASSERT_TRUE(res);
  EXPECT_EQ(res->status, 200);
  EXPECT_EQ(res->body, format_metrics(Reading{31.5, 40.0}));
}
