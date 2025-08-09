cmake_minimum_required(VERSION 3.24)

project(bones C)

set(CMAKE_C_STANDARD 11)

add_library(bones
    src/memory.c
    src/memory.h
)

project(bones_testing)

add_executable(bones_testing testing/main.c)

target_link_libraries(bones_testing PRIVATE bones)
target_link_directories(bones_testing PRIVATE ${CMAKE_SOURCE_DIR}/src/)
