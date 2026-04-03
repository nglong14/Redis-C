#include "include/RedisServer.h"

#include <iostream>
#include <sys/socket.h>
#include <unistd.h>
#include <netinet/in.h>
#include <vector>
#include <thread>
#include <cstring>
#include <signal.h>
using namespace std;

//  Track server instance
static RedisServer* globalServer = nullptr;

//  Construct server
RedisServer::RedisServer(int port) : port(port), server_socket(-1), running(true){
    globalServer = this;
}

//  Shutdown RedisServer
void RedisServer::shutdown(){
    running = false;
    if (server_socket != -1){
        close(server_socket);
    }

    cout << "Server Shutdown Completely";
}

void RedisServer::run(){
    server_socket = socket(AF_INET, SOCK_STREAM, 0);    //  IPv4, TCP
    if (server_socket < 0){
        cerr << "Error Creating Server Socket \n";
        return;
    }

    int opt = 1;    //  Sets socket option to reuse address (allow quick start)
    setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    //  Binds socket to specified port and address
    sockaddr_in serverAddr{};
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(port);
    serverAddr.sin_addr.s_addr = INADDR_ANY;

    //  Starts listening
    if (bind(server_socket, (struct sockaddr*)&serverAddr, sizeof(serverAddr)) < 0) {
        std::cerr << "Error Binding Server Socket\n";
    return;
    }

    if (listen(server_socket, 10) < 0) {
        std::cerr << "Error Listening On Server Socket\n";
        return;
    } 

    std::cout << "Redis Server Listening On Port " << port << "\n";
}