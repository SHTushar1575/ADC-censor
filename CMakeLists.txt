cmake_minimum_required(VERSION 4.2)
project(adc_project C)

set(CMAKE_C_STANDARD 11)

add_executable(adc_project main.c
        adc.c
        io.c
        stats.c
        adc.h
        io.h
        stats.h)
