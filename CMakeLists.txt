cmake_minimum_required(VERSION 3.20)

if(NOT CMAKE_TOOLCHAIN_FILE)
    set(CMAKE_TOOLCHAIN_FILE
        "${CMAKE_CURRENT_SOURCE_DIR}/toolchain/avr-toolchain.cmake"
        CACHE FILEPATH "AVR GCC toolchain file")
endif()

project(AVR-CMSIS LANGUAGES C CXX ASM)

add_subdirectory(Drivers)
add_subdirectory(CMSIS)
add_subdirectory(Test)
