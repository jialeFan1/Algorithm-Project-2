cmake_minimum_required(VERSION 3.23)
project(AlgoProject2)

set(CMAKE_CXX_STANDARD 17)

add_executable(AlgoProject2 main.cpp MyGraph.cpp)
add_executable(Prog2Test prog2test.cpp MyGraph.cpp)