set(TARGET "Arduino" CACHE STRING "Driver target to build")
set(TARGET_CHIP "Atmega328p" CACHE STRING "AVR chip to build")

add_executable(target_test_blinky
    Blinky.c
)

target_link_libraries(target_test_blinky PRIVATE
    CMSIS
    DRIVER
)

add_executable(target_test_uart
    usart_test.c
)

target_link_libraries(target_test_uart PRIVATE
    CMSIS
    DRIVER
)

set_target_properties(target_test_blinky PROPERTIES
    SUFFIX ".elf"
)

function(add_firmware_output_targets firmware_target)
    set(firmware_file "$<TARGET_FILE:${firmware_target}>")
    set(firmware_hex "${CMAKE_CURRENT_BINARY_DIR}/${firmware_target}.hex")
    set(firmware_eeprom "${CMAKE_CURRENT_BINARY_DIR}/${firmware_target}.eeprom")

    target_link_options("${firmware_target}" PRIVATE
        "LINKER:-Map,${CMAKE_CURRENT_BINARY_DIR}/${firmware_target}.map"
    )

    add_custom_target("${firmware_target}_strip"
        COMMAND "${CMAKE_STRIP}" "${firmware_file}"
        DEPENDS "${firmware_target}"
        VERBATIM
    )

    add_custom_target("${firmware_target}_hex"
        COMMAND "${CMAKE_OBJCOPY}" -R .eeprom -O ihex
            "${firmware_file}"
            "${firmware_hex}"
        DEPENDS "${firmware_target}_strip"
        BYPRODUCTS "${firmware_hex}"
        VERBATIM
    )

    add_custom_target("${firmware_target}_eeprom"
        COMMAND "${CMAKE_OBJCOPY}" -j .eeprom --change-section-lma .eeprom=0 -O ihex
            "${firmware_file}"
            "${firmware_eeprom}"
        DEPENDS "${firmware_target}_strip"
        BYPRODUCTS "${firmware_eeprom}"
        VERBATIM
    )
endfunction()

add_firmware_output_targets(target_test_blinky)
add_firmware_output_targets(target_test_uart)
