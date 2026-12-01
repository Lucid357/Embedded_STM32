#ifndef __UART_H__
#define __UART_H__

#include "../../HAL/GPIO/gpio.h"

typedef struct
{
    ST_PORT_PIN TX_Pin;  // UART TX Pin
    ST_PORT_PIN RX_Pin;  // UART RX Pin
    uint32_t BaudRate;   // Baud Rate
} UART_st;

void UART_Init(UART_st uartConfig);
void UART_SendByte(UART_st uartConfig, uint8_t byte);
uint8_t UART_ReceiveByte(UART_st uartConfig);
void UART_SendString(UART_st uartConfig, const char* str);
#endif /* __UART_H__ */