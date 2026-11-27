cmake_minimum_required(VERSION 3.20)

add_library(CMSIS STATIC)

target_include_directories(CMSIS PUBLIC
    "${CMAKE_CURRENT_LIST_DIR}/Core"
    "${CMAKE_CURRENT_LIST_DIR}/Driver"
    "${CMAKE_CURRENT_LIST_DIR}/Driver/Drivers"
)

if(TARGET_CHIP STREQUAL "Atmega328p")
    target_include_directories(CMSIS PUBLIC
        "${CMAKE_CURRENT_LIST_DIR}/Devices/Atmega328p"
    )

    set(CMSIS_STARTUP_SOURCE
        "${CMAKE_CURRENT_LIST_DIR}/Devices/Atmega328p/Atmega328p.S"
    )

    target_compile_options(CMSIS PUBLIC
        "-mmcu=atmega328p"
        "-DF_CPU=16000000UL"
        "-Wno-misspelled-isr"
    )
    target_link_options(CMSIS INTERFACE
        "-mmcu=atmega328p"
        "-nostartfiles"
        "-Wl,-u,__vectors"
    )

elseif(TARGET_CHIP STREQUAL "Atmega2560")
    target_include_directories(CMSIS PUBLIC
        "${CMAKE_CURRENT_LIST_DIR}/Devices/Atmega2560"
    )

    set(CMSIS_STARTUP_SOURCE
        "${CMAKE_CURRENT_LIST_DIR}/Devices/Atmega2560/Atmega2560.S"
    )

    target_compile_options(CMSIS PUBLIC
        "-mmcu=atmega2560"
    )
    target_link_options(CMSIS INTERFACE
        "-mmcu=atmega2560"
        "-nostartfiles"
        "-Wl,-u,__vectors"
    )
else()
    message(FATAL_ERROR "Unsupported TARGET_CHIP: ${TARGET_CHIP}")
endif()

target_sources(CMSIS PRIVATE "${CMSIS_STARTUP_SOURCE}")