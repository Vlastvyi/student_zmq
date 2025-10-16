cmake_minimum_required(VERSION 3.14)
project(student_zmq LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(PkgConfig REQUIRED)
pkg_check_modules(ZMQ REQUIRED libzmq)

add_executable(server src/main_server.cpp src/parser.cpp)
target_link_libraries(server ${ZMQ_LIBRARIES})
target_include_directories(server PRIVATE ${ZMQ_INCLUDE_DIRS})

add_executable(client src/main_client.cpp)
target_link_libraries(client ${ZMQ_LIBRARIES})
target_include_directories(client PRIVATE ${ZMQ_INCLUDE_DIRS})