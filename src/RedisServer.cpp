#include "RedisServer.h"

#include <iostream>
#include <cstring>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <signal.h>

static RedisServer* globalServer = nullptr;

//  Construct server
static void signalHandler(int) {
    if (globalServer) globalServer->shutdown();
}

RedisServer::RedisServer(int port)
    : port(port), server_socket(-1), running(true) {
    globalServer = this;
}

//  Shutdown RedisServer
void RedisServer::shutdown(){
    running = false;
    if (server_socket != -1){
        close(server_socket);
        server_socket = -1;
    }
    std::cout << "Server shutdown complete\n";
}

void RedisServer::run() {
    signal(SIGINT, signalHandler);  //  Handle Ctrl+C
    signal(SIGTERM, signalHandler); //  Handle termination signal

    server_socket = socket(AF_INET, SOCK_STREAM, 0); //  IPv4, TCP, 0 for default protocol
    if (server_socket < 0) {
        std::cerr << "Error creating socket\n";
        return;
    }

    int opt = 1;    //  Sets socket option to reuse address (allow quick start)
    setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    //  Binds socket to specified port and address
    sockaddr_in serverAddr{};
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(port);
    serverAddr.sin_addr.s_addr = INADDR_ANY;

    if (bind(server_socket, reinterpret_cast<sockaddr*>(&addr), sizeof(addr)) < 0) {
        std::cerr << "Error binding socket\n";
        return;
    }

    if (listen(server_socket, 10) < 0) {
        std::cerr << "Error listening\n";
        return;
    }

    std::cout << "Redis server listening on port " << port << "\n";

    // Accept loop: one client at a time (Level 1 — blocking, sequential)
    while (running) {
        sockaddr_in clientAddr{};
        socklen_t clientLen = sizeof(clientAddr);
        int client_fd = accept(server_socket,
                               reinterpret_cast<sockaddr*>(&clientAddr),
                               &clientLen);
        if (client_fd < 0) {
            if (!running) break; // shutdown was called
            std::cerr << "Error accepting connection\n";
            continue;
        }

        handleClient(client_fd);
    }
}

void RedisServer::handleClient(int client_fd) {
    char buf[4096];

    while (running) {
        ssize_t n = read(client_fd, buf, sizeof(buf) - 1);
        if (n <= 0) break; // client disconnected or error

        buf[n] = '\0';
        std::string request(buf, n);
        std::string response = handler.processCommand(request);

        ssize_t total = 0;
        while (total < static_cast<ssize_t>(response.size())) {
            ssize_t written = write(client_fd,
                                    response.data() + total,
                                    response.size() - total);
            if (written <= 0) break;
            total += written;
        }
    }

    close(client_fd);
}
