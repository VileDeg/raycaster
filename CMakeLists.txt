cmake_minimum_required(VERSION 3.22)

# Allow the user to override the build type if they want Release/RelWithDebInfo
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Debug)
endif()

project(Raycaster C)

# Enforce a modern C standard (C11)
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

set(UTILS_DIR ${CMAKE_CURRENT_SOURCE_DIR}/utils)
set(SRC_DIR ${CMAKE_CURRENT_SOURCE_DIR}/src)
set(EXTERNAL_DIR ${CMAKE_CURRENT_SOURCE_DIR}/external)

# GLFW configuration (must remain before add_subdirectory)
set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
add_subdirectory(${EXTERNAL_DIR}/glfw-3.3.8)

# add_subdirectory(${UTILS_DIR})
add_subdirectory(${SRC_DIR})

