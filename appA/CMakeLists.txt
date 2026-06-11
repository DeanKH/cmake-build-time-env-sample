cmake_minimum_required(VERSION 3.14)
project(appA LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

list(APPEND CMAKE_PREFIX_PATH "${CMAKE_CURRENT_SOURCE_DIR}/../install")

find_package(libA REQUIRED)

add_executable(appA main.cpp)
target_compile_definitions(appA PRIVATE "TARGET_IP_ADDRESS=\"0.0.0.0\"")
target_link_libraries(appA PRIVATE libA::libA)
