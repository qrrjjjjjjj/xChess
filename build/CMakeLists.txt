cmake_minimum_required(VERSION 3.16)
project(lycivchess CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(MSVC)
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} /O2 /arch:AVX2 /W4")
else()
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -O3 -march=native -mtune=native -flto -funroll-loops -fomit-frame-pointer -Wall -Wextra")
    set(CMAKE_CXX_FLAGS_DEBUG "-g")
endif()

add_executable(lycivchess
    src/main.cpp
    src/util.cpp
    src/zobrist.cpp
    src/bitboard.cpp
    src/movegen.cpp
    src/eval.cpp
    src/tt.cpp
    src/search.cpp
    src/uci.cpp
)

target_include_directories(lycivchess PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)
