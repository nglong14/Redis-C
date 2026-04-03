#include "../include/RedisServer.h"
#include <iostream>

using namespace std;

int main(int argc, char *argv[]){
    int port = 6379;
    if (argc >= 2) port = stoi(argv[1]);    // Set server in specific port

    RedisServer server(port);

    return 0;
}