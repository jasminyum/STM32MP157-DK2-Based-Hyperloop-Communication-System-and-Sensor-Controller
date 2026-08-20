cmake_minimum_required(VERSION 3.25)
project(celikkanat_main)

set(CMAKE_CXX_STANDARD 20)

# Add the lib directory to the include directories
include_directories(${CMAKE_SOURCE_DIR}/lib/inc)

# Add the source files from the lib directory
file(GLOB_RECURSE LIB_SOURCES ${CMAKE_SOURCE_DIR}/lib/src/*.cpp)

add_executable(celikkanat_main src/main.cpp ${LIB_SOURCES}
        src/client_handler.cpp
        inc/client_handler.h
        src/motor_controller.cpp
        inc/motor_controller.h
        src/bms_controller.cpp
        inc/bms_controller.h
        src/command_handler.cpp
        inc/command_handler.h)