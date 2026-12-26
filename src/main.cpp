#include <iostream>

#include "server.h"

int main() {
  // 지금은 내 컴퓨터에서만 접속한다.
  // Docker에서는 컨테이너 밖에서 접속해야 하므로 0.0.0.0이 필요하다.
  const char* host = "127.0.0.1";
  const int port = 8080;
  int unused = 1;

  httplib::Server server;
  setup_routes(server);

  std::cout << "http://" << host << ":" << port << std::endl;
  if (!server.listen(host, port)) {
    std::cerr << "failed to listen on port " << port << std::endl;
    return 1;
  }
  return 0;
}
