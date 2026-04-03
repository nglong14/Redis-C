#include "../include/RedisServer.h"
#include <iostream>
#include <thread>
#include <chrono>

using namespace std;

int main(int argc, char *argv[]){
    int port = 6379;
    if (argc >= 2) port = stoi(argv[1]);    // Set server in specific port

    RedisServer server(port);

    //  Background persistance: dump the database every 300 seconds (save to disk)
    thread persistanceThread([](){
        while (true){
            this_thread::sleep_for(chrono::seconds(300));
            //  Dump the databse
        }
    });
    persistanceThread.detach(); //  Detach for concurrency

    server.run();
    return 0;
}