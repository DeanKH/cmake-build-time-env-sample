cmake_minimum_required(VERSION 3.14)
project(appB LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

list(APPEND CMAKE_PREFIX_PATH "${CMAKE_CURRENT_SOURCE_DIR}/../install")

find_package(libA REQUIRED)

add_executable(appB main.cpp)
target_link_libraries(appB PRIVATE libA::libA)
