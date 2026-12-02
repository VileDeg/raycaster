cmake_minimum_required(VERSION 3.22)

set(EXEC templ)
set(SRC_DIR ${CMAKE_CURRENT_SOURCE_DIR})

add_executable(${EXEC} 
    ${SRC_DIR}/main.c 
)

# --- HARDENING & WARNINGS ---
if(MSVC)
    target_compile_options(${EXEC} PRIVATE 
        /W4     # High warning level
        /WX     # Treat warnings as errors
        /wd4100 # Unreferenced formal parameter (common in window/input callbacks)
        /wd4201 # Nonstandard extension used: nameless struct/union (common in math types)
        /wd4244 # Allow implicit conversion loss of data
        /wd4459 # Hides global declaration
        /wd4189 # Variable unused
    )
else()
    target_compile_options(${EXEC} PRIVATE 
        -Wall 
        -Wextra 
        -Werror                 # Treat warnings as errors
        -Wno-unused-parameter   # Ignored because window/input callbacks often require unused arguments
    )
endif()


target_include_directories(
    ${EXEC} PRIVATE 
    ${SRC_DIR}
    ${UTILS_DIR}/types/include
    ${UTILS_DIR}/common/include
)
