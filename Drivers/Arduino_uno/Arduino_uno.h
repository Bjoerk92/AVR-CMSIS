/**
 * @file Arduino_uno.h
 * @author Anders Bjørk (anders.bjoerk.unf@gmail.com)
 * @brief This file contains the definitions for the Arduino_uno board.
 * @version 0.1
 * @date 2026-12-04
 * 
 * @copyright Copyright (c) 2026
 * 
 */
#pragma once

/**
 * @brief Pin number for the build in LED
 */
#define LED_BUILDIN     ((uint8_t)13)

#ifndef F_CPU
    #define F_CPU 16000000U
#endif