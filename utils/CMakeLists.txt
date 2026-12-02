cmake_minimum_required(VERSION 3.22)

# Allow the user to override the build type if they want Release/RelWithDebInfo
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Debug)
endif()

project(Utils C)

# Enforce a modern C standard (C11)
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

set(UTILS_DIR ${CMAKE_CURRENT_SOURCE_DIR})

add_subdirectory(./templater)
add_subdirectory(./common)

