#include "server.h"

#include "metrics.h"

void setup_routes(httplib::Server& server, const LatestReading& latest) {
  server.Get("/health", [](const httplib::Request&, httplib::Response& res) {
    res.set_content("{\"status\":\"ok\"}", "application/json");
  });
  server.Get("/metrics",
             [&latest](const httplib::Request&, httplib::Response& res) {
               res.set_content(format_metrics(latest.get()),
                               "text/plain; version=0.0.4; charset=utf-8");
             });
}
