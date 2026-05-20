cmake_minimum_required(VERSION 3.15)
project(ChessOn)

set(CMAKE_CXX_STANDARD 20)

set(SFML_DIR "" CACHE PATH "Path to SFML")

find_package(SFML 3 COMPONENTS graphics window system network REQUIRED)

add_executable(ChessOn main.cpp)

target_link_libraries(ChessOn sfml-graphics sfml-window sfml-system sfml-network)