/**
 * @file usart_test.c
 * @author Anders Bjørk (anders.bjoerk.unf@gmail.com)
 * @brief This test 
 * @version 0.1
 * @date 2026-11-29
 * 
 * @copyright Copyright (c) 2026
 * 
 */
#include "Arduino_uno.h"
#include "Uart.h"
#include "Pins.h"

static uint8_t uart_ready_message[] = "UART ready\r\n";

int main(void)
{
    uart_config_t config = 
    {
        .id = USART0,
        .enable = USART_ENABLE_ALL,
        .baudrate = 115200UL,
        .polarity = Rising_edge,
        .parity = Disabled,
        .mode = Asynchronous_double,
        .stop_bits = STOPBIT_1,
        .irq_mask = UART_RX_COMPLETE_IRQ,
        .bitsize = bitsize_8
    };

    Pin_set_direction(LED_BUILDIN, PIN_DIR_OUTPUT);

    uart_init(&config);
    Pin_write(LED_BUILDIN, PIN_LOW);
    uart_write(uart_ready_message, sizeof(uart_ready_message) - 1);

    __enable_IRQ();
    while(1)
    {
        // wait for interrupt
    }
}


__IRQ void USART_RX_IRQ()
{
    uint8_t data;
    uart_read(&data, 1);
    uart_write(&data, 1);
    Pin_Toggle(LED_BUILDIN);
}