cmake_minimum_required(VERSION 3.14)

set(TARGET_CHIP "Atmega328p" CACHE STRING "AVR chip to build for")

add_library(DRIVER
    Pins.c
    Timers.c
    Uart.c
)

target_include_directories(DRIVER
    PUBLIC
        ${CMAKE_CURRENT_LIST_DIR}
)

target_link_libraries(DRIVER PUBLIC
    CMSIS
)

target_compile_options(DRIVER PUBLIC
    "-Wno-misspelled-isr"
)