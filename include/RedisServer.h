// Header file - interface/blueprint for RedisServer class
#ifndef REDIS_SERVER_H
#define REDIS_SERVER_H

#include "RedisCommandHandler.h"
#include <atomic>

class RedisServer {
public:
    RedisServer(int port);
    void run();
    void shutdown();

private:
    void handleClient(int client_fd);

    int port;
    int server_socket;
    std::atomic<bool> running;
    RedisCommandHandler handler;
};

#endif
