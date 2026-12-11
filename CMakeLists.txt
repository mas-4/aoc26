cmake_minimum_required(VERSION 4.5)
project(aoc26 C)

SET(SRC_FILES
        src/01.c
        src/02.c
        src/03.c
        src/04.c
        src/05.c
        src/06.c
        src/main.c)

include_directories(src)

add_executable(aoc26 ${SRC_FILES})
target_compile_options(aoc26 PRIVATE -std=c2y -Wall -Wextra)
target_link_libraries(aoc26 m)
