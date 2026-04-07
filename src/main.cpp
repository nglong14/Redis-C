#include "RedisServer.h"
#include <iostream>
#include <cstdlib>

int main(int argc, char* argv[]) {
    int port = 6379;
    if (argc >= 2) port = std::stoi(argv[1]);    // Set server in specific port

    RedisServer server(port);
    server.run();

    return 0;
}
