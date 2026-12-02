cmake_minimum_required(VERSION 3.22)

set(MYEXEC rayc)
set(SOURCES 
    ./main.c 
    # ${EXTERNAL_DIR}/glad.c 
    ./vec2.h 
    ./texture_buffer.h 
    ./game_map.h
)

add_executable(${MYEXEC} ${SOURCES})

# --- HARDENING & WARNINGS ---
if(MSVC)
    target_compile_options(${MYEXEC} PRIVATE 
        /W4     # High warning level
        /WX     # Treat warnings as errors
        /wd4100 # Unreferenced formal parameter (common in window/input callbacks)
        /wd4201 # Nonstandard extension used: nameless struct/union (common in math types)
        /wd4244 # Allow implicit conversion loss of data
		    /wd4459 # Hides global declaration
        /wd4189 # Variable unused
    )
else()
    target_compile_options(${MYEXEC} PRIVATE 
        -Wall 
        -Wextra 
        -Werror                 # Treat warnings as errors
        -Wno-unused-parameter   # Ignored because window/input callbacks often require unused arguments
    )
endif()


target_include_directories(${MYEXEC} PRIVATE .)
target_include_directories(${MYEXEC} PRIVATE ${EXTERNAL_DIR}/include)


target_link_libraries(${MYEXEC} PRIVATE glfw)

find_package(OpenGL REQUIRED)

target_link_libraries(${MYEXEC} PRIVATE OpenGL::GL)