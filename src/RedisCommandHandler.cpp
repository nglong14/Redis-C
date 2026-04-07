#include "RedisCommandHandler.h"

#include <vector>
#include <sstream>
#include <algorithm>

// RESP wire format example:
// *2\r\n$4\r\nPING\r\n$4\r\nTEST\r\n
//   *2   → array of 2 elements
//   $4   → next bulk string is 4 bytes
//   PING
//   TEST

static std::vector<std::string> parseRespCommand(const std::string& input) {
    std::vector<std::string> tokens;
    if (input.empty()) return tokens;

    // If it doesnt strart with '*', fallback to splitting by whitespace.
    if (input[0] != '*') { 
        std::istringstream iss(input);
        std::string token;
        while (iss >> token) 
            tokens.push_back(token);
        return tokens;
    }

    size_t pos = 1; // skip '*'

    // crlf = Carriage Return (\r), Line Feed (\n)
    size_t crlf = input.find("\r\n", pos);
    if (crlf == std::string::npos) return tokens;

    int numElements = std::stoi(input.substr(pos, crlf - pos));
    pos = crlf + 2;

    for (int i = 0; i < numElements; i++) {
        if (pos >= input.size() || input[pos] != '$') break;
        pos++; // skip '$'

        crlf = input.find("\r\n", pos);
        if (crlf == std::string::npos) break;
        int len = std::stoi(input.substr(pos, crlf - pos));
        pos = crlf + 2;

        if (pos + len > input.size()) break;
        tokens.push_back(input.substr(pos, len));
        pos += len + 2; // skip token + \r\n
    }
    return tokens;
}

static std::string respSimpleString(const std::string& s) {
    return "+" + s + "\r\n";
}

static std::string respBulkString(const std::string& s) {
    return "$" + std::to_string(s.size()) + "\r\n" + s + "\r\n";
}

static std::string respError(const std::string& msg) {
    return "-ERR " + msg + "\r\n";
}

static std::string respNullBulk() {
    return "$-1\r\n";
}

RedisCommandHandler::RedisCommandHandler() {}

std::string RedisCommandHandler::processCommand(const std::string& commandLine) {
    auto tokens = parseRespCommand(commandLine);
    if (tokens.empty()) return respError("empty command");

    std::string cmd = tokens[0];
    std::transform(cmd.begin(), cmd.end(), cmd.begin(), ::toupper);

    if (cmd == "PING") {
        if (tokens.size() >= 2)
            return respBulkString(tokens[1]);
        return respSimpleString("PONG");
    }

    if (cmd == "ECHO") {
        if (tokens.size() < 2)
            return respError("wrong number of arguments for 'echo' command");
        return respBulkString(tokens[1]);
    }

    // redis-cli sends COMMAND DOCS on connect — reply with an empty array
    if (cmd == "COMMAND") {
        return "*0\r\n";
    }

    return respError("unknown command '" + tokens[0] + "'");
}
