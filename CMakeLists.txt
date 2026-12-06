cmake_minimum_required(VERSION 3.20)

option(BUILD_TARGET_TEST "Build target test firmware" OFF)

if(BUILD_TARGET_TEST)
    set(TARGET "Arduino" CACHE STRING "Driver target to build")
endif()


add_subdirectory(Drivers)
add_subdirectory(CMSIS)

if(BUILD_TARGET_TEST)
    add_subdirectory(Test)
endif()
