/**
 * @file Uart.c
 * @author Anders Bjørk (anders.bjoerk.unf@gmail.com)
 * @brief 
 * @version 0.1
 * @date 2026-11-29
 * 
 * @copyright Copyright (c) 2026
 * 
 */
#include <stddef.h>

#include "Uart.h"
#include "Pins.h"

#define PIN_RX ((uint8_t)0)
#define PIN_TX ((uint8_t)1)

/**
 * @ref Uart.h
 */
drv_status_e uart_init(uart_config_t *config)
{
    volatile UART_t* ptr_uart = (UART_t*)USART_BASE_ADDRESS;
    drv_status_e status = DRV_OK;
    // Atmega328p only have 1 uart, so we dont guard against it..

    if (config == NULL || config->enable == 0)
    {
        status = DRV_ERROR_PARAM;
    }
    else
    {
        ptr_uart->UBRR.raw = baud_to_ubrr(config->baudrate, config->mode);

        if (config->enable & USART_ENABLE_ALL)
        {
            ptr_uart->UCSR0B.b.TXEN = 1;
            ptr_uart->UCSR0B.b.RXEN = 1;
        }
        else if (config->enable & USART_ENABLE_TX)
        {
            ptr_uart->UCSR0B.b.TXEN = 1;
            ptr_uart->UCSR0B.b.RXEN = 0;
        }
        else if (config->enable & USART_ENABLE_RX)
        {
            ptr_uart->UCSR0B.b.TXEN = 0;
            ptr_uart->UCSR0B.b.RXEN = 1;
        }

        ptr_uart->UCSR0C.b.UCPOL = config->polarity;

        ptr_uart->UCSR0C.b.UCSZ = config->bitsize & 0x03;
        ptr_uart->UCSR0B.b.UCSZn2 = (config->bitsize >> 2) & 0x01;

        ptr_uart->UCSR0C.b.UPM = config->parity;
        ptr_uart->UCSR0C.b.USBS = config->stop_bits;
        ptr_uart->UCSR0C.b.UMSEL = config->mode;

        if (config->mode == Asynchronous_double)
        {
            ptr_uart->UCSR0A.b.U2X = 1;
        }
        else
        {
            ptr_uart->UCSR0A.b.U2X = 0;
        }

        ptr_uart->UCSR0B.b.TXEN = (config->enable & USART_ENABLE_TX) != 0;
        ptr_uart->UCSR0B.b.RXEN = (config->enable & USART_ENABLE_RX) != 0;

        ptr_uart->UCSR0B.b.UDRIE =
            (config->irq_mask & USART_DATA_EMPTY_IRQ) != 0;
        ptr_uart->UCSR0B.b.TXCIE =
            (config->irq_mask & UART_TX_COMPLETE_IRQ) != 0;
        ptr_uart->UCSR0B.b.RXCIE =
            (config->irq_mask & UART_RX_COMPLETE_IRQ) != 0;

        Pin_set_direction(PIN_RX, PIN_DIR_INPUT);
        Pin_set_direction(PIN_TX, PIN_DIR_OUTPUT);
        

    }

    return status;
}

/**
 * @ref Uart.h
 */
drv_status_e uart_read(uint8_t* dst, uint16_t byte_num)
{
    volatile UART_t* ptr_uart = (UART_t*)USART_BASE_ADDRESS;
    drv_status_e status = DRV_OK;

    if (dst == NULL || byte_num == 0)
    {
        status = DRV_ERROR_PARAM;
    }
    else
    {
        for (uint16_t i = 0; i < byte_num; i++)
        {
            while (!ptr_uart->UCSR0A.b.RXC) {}
            dst[i] = ptr_uart->UDR;
        }
    }

    return status;
}

/**
 * @ref Uart.h
 */
drv_status_e uart_write(uint8_t* src, uint16_t byte_num)
{
    volatile UART_t* ptr_uart = (UART_t*)USART_BASE_ADDRESS;
    drv_status_e status = DRV_OK;

    if (src == NULL || byte_num == 0)
    {
        status = DRV_ERROR_PARAM;
    }
    else
    {
        for (uint16_t i = 0; i < byte_num; i++)
        {
            while (!ptr_uart->UCSR0A.b.UDRE) {}
            ptr_uart->UDR = src[i];
        }
    }

    return status;
}

/**
 * @brief Uart function to read data from the uart's fifo
 * @note These function is declared as weak, so the user can implement their own version of the function.
 *  
 */
__WEAK_IRQ void USART_RX_IRQ() {}
__WEAK_IRQ void USART_UDRE_IRQ(){}
__WEAK_IRQ void USART_TX_IRQ() {}