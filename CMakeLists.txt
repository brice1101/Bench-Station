cmake_minimum_required(VERSION 4.4)
project(bench_station C)

set(CMAKE_C_STANDARD 11)

add_executable(bench_station
        main.c
        uart.h
        uart.c
        lib/ring_buffer.c
        lib/ring_buffer.h
        lib/time_util.c
        lib/time_util.h
        hal_timer.c
        hal_timer.h
        lib/format.c
        lib/format.h
        test/test_format.c)

target_include_directories(bench_station PRIVATE lib)
