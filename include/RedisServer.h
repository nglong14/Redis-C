// Header file - interface/blueprint for RedisServer class
#ifndef REDIS_SERVER_H
#define REDIS_SERVER_H

#include <string>
#include <atomic>

using namespace std;

class RedisServer{
    public:
        RedisServer(int port);
        void run();
        void shutdown();

    private:
        int port;
        int server_socket;
        atomic<bool> running;   // Thread-safe checking
};
#endif