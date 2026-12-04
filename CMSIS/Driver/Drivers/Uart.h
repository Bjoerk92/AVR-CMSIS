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

typedef struct __PACKED uart_config
{
    USART_id_e id               : 4;
    USART_Enable_mask_e enable  : 2;
    USART_mode_e mode           : 3;
    USART_bitsize_e bitsize     : 3;
    USART_parity_e parity       : 2;
    USART_Stopbits_e stop_bits  : 1;
    USART_pol_e polarity        : 1;
    USART_IRQ_Mask_e irq_mask   : 3;
    uint32_t baudrate;
} uart_config_t;

#define SIZEOF_UART_CONFIG_T (sizeof(uart_config_t))

/**
 * @brief Uart function to initialize a uart. 
 * 
 * @param config pointer to the configuration for the uart
 * @return drv_status_e Driver status.
 */
drv_status_e uart_init(uart_config_t *config);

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
