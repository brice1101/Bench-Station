cmake_minimum_required(VERSION 4.4)
project(bench_station C)

set(CMAKE_C_STANDARD 11)

add_executable(bench_station
        main.c
        uart.h
        uart.c
        lib/ring_buffer.c
        lib/ring_buffer.h)

target_include_directories(bench_station PRIVATE lib)