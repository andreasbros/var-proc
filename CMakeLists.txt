cmake_minimum_required(VERSION 3.15)
project(var_proc CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Threads REQUIRED)

add_executable(risk src/var_proc.cpp)
target_link_libraries(risk PRIVATE Threads::Threads)
