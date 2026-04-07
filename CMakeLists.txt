cmake_minimum_required(VERSION 3.20)
project(redis_cpp LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_executable(redis-server
    src/main.cpp
    src/RedisServer.cpp
    src/RedisCommandHandler.cpp
)

target_include_directories(redis-server PRIVATE include)
