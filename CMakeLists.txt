cmake_minimum_required(VERSION 3.11)
project(memory_pool)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_executable(memory_pool main.cpp
        MemoryPool.h)
