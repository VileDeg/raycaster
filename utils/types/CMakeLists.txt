cmake_minimum_required(VERSION 3.22)

set(MYLIB types)
set(SRC_DIR ${CMAKE_CURRENT_SOURCE_DIR})

add_library(${MYLIB} STATIC
    ${SRC_DIR}/stringt.c 
)

# --- HARDENING & WARNINGS ---
if(MSVC)
    target_compile_options(${MYLIB} PRIVATE 
        /W4     # High warning level
        /WX     # Treat warnings as errors
        /wd4100 # Unreferenced formal parameter (common in window/input callbacks)
        /wd4201 # Nonstandard extension used: nameless struct/union (common in math types)
        /wd4244 # Allow implicit conversion loss of data
        /wd4459 # Hides global declaration
        /wd4189 # Variable unused
    )
else()
    target_compile_options(${MYLIB} PRIVATE 
        -Wall 
        -Wextra 
        -Werror                 # Treat warnings as errors
        -Wno-unused-parameter   # Ignored because window/input callbacks often require unused arguments
    )
endif()


target_include_directories(
    ${MYLIB} PRIVATE 
    ${SRC_DIR}
    ${SRC_DIR}/include
    ${UTILS_DIR}/common/include
)
