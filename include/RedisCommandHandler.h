#ifndef REDIS_COMMAND_HANDLER_H
#define REDIS_COMMAND_HANDLER_H

#include <string>

using namespace std;

class RedisCommandHandler{
    public:
        RedisCommandHandler();
        //  Process a command from a client and return RESP-formatted response
        string processCommand(const string& commandLines);
}
#endif