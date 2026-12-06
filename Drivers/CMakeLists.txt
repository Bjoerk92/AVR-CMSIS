cmake_minimum_required(VERSION 3.14)

Set(TARGET "Arduino_uno" CACHE STRING "Target board to build for")

if("${TARGET}" STREQUAL "Arduino_uno")
    add_subdirectory(Arduino_uno)
else()
    message(FATAL_ERROR "Unsupported TARGET: ${TARGET}")
endif()
