/**
 * @file Uart.h
 * @author Anders Bjørk (anders.bjoerk.unf@gmail.com)
 * @brief 
 * @version 0.1
 * @date 2026-11-27
 * 
 * @copyright Copyright (c) 2026
 * 
 */
#pragma once

#include "Driver.h"


typedef struct uart_config_ttag
{
    USART_id_e      id;
    USART_bitsize_e bitsize;
    USART_parity_e  Parity;
    USART_mode_e    Mode;

}uart_config_t, *ptr_uart_config_t;

/**
 * @brief Uart function to initialize a uart. 
 * 
 * @param config pointer to the configuration for the uart
 * @return drv_status_e Driver status.
 */
drv_status_e uart_init(ptr_uart_config_t config);

/**
 * @brief Uart function to read data from the uart's fifo
 * 
 * @param dst       pointer to read destination.
 * @param byte_num  number of bytes to read.
 * @return drv_status_e Driver status
 */
drv_status_e uart_read(uint8_t* dst, uint16_t byte_num);

/**
 * @brief Uart function to write data via the uart
 *  
 * @param src       pointer to the data source 
 * @param byte_num  number of byte to write.
 * @return drv_status_e Driver status
 */
drv_status_e uart_write(uint8_t* src, uint16_t byte_num);