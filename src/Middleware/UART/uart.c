#include "uart.h"
#include "../../HAL/register.h"

// USART Control Register 1 (CR1) bits
#define USART_CR1_UE        (1 << 13)  // USART Enable
#define USART_CR1_TE        (1 << 3)   // Transmitter Enable
#define USART_CR1_RE        (1 << 2)   // Receiver Enable

// USART Status Register (SR) bits
#define USART_SR_TXE        (1 << 7)   // Transmit data register empty
#define USART_SR_RXNE       (1 << 5)   // Read data register not empty
#define USART_SR_TC         (1 << 6)   // Transmission complete

// Helper function to get USART peripheral based on TX pin
static USART_Typedef* get_usart_peripheral(ST_PORT_PIN tx_pin)
{
    // USART1: TX=PA9, RX=PA10
    if (tx_pin.port == EN_PORTA && tx_pin.pin == 9)
        return USART1;
    
    // USART2: TX=PA2, RX=PA3
    if (tx_pin.port == EN_PORTA && tx_pin.pin == 2)
        return USART2;
    
    // USART3: TX=PB10, RX=PB11
    if (tx_pin.port == EN_PORTB && tx_pin.pin == 10)
        return USART3;
    
    return USART1; // Default to USART1
}

// Helper function to enable USART clock
static void enable_usart_clock(USART_Typedef* usart)
{
    if (usart == USART1)
    {
        // USART1 clock enable (APB2, bit 14)
        SET_BIT(RCC->RCC_APB2ENR, 14);
    }
    else if (usart == USART2)
    {
        // USART2 clock enable (APB1, bit 17)
        SET_BIT(RCC->RCC_APB1ENR, 17);
    }
    else if (usart == USART3)
    {
        // USART3 clock enable (APB1, bit 18)
        SET_BIT(RCC->RCC_APB1ENR, 18);
    }
}

void UART_Init(UART_st uartConfig)
{
    USART_Typedef* usart = get_usart_peripheral(uartConfig.TX_Pin);
    
    // Enable USART clock
    enable_usart_clock(usart);
    
    // Configure TX pin as alternate function push-pull output
    ST_PORT_PIN_CONF tx_config = {OUTPUT, ALT_FUNC_PUSH, OUT_SPEED_50MHZ};
    CONF_GPIO(uartConfig.TX_Pin, tx_config);
    
    // Configure RX pin as input floating
    ST_PORT_PIN_CONF rx_config = {INPUT, INPUT_FLOATING, OUT_SPEED_2MHZ};
    CONF_GPIO(uartConfig.RX_Pin, rx_config);
    
    // Calculate baud rate divisor
    // For USART1 on APB2 @ 72MHz (if RCC configured): BRR = 72000000 / BaudRate
    // For USART2/3 on APB1 @ 36MHz (if RCC configured): BRR = 36000000 / BaudRate
    // Default (no RCC config): All at 8MHz
    uint32_t pclk;
    
    if (usart == USART1)
        pclk = 72000000;  // APB2 clock (when PLL configured)
    else
        pclk = 36000000;  // APB1 clock (when PLL configured)
    
    uint32_t brr_value = pclk / uartConfig.BaudRate;
    usart->BRR = brr_value;

    
    // Enable USART, TX, and RX
    usart->CR1 = USART_CR1_UE | USART_CR1_TE | USART_CR1_RE;
}

void UART_SendByte(UART_st uartConfig, uint8_t byte)
{
    USART_Typedef* usart = get_usart_peripheral(uartConfig.TX_Pin);
    
    // Wait until transmit data register is empty
    while ((usart->SR & USART_SR_TXE) == 0);
    
    // Write data to transmit
    usart->DR = byte;
    
    // Wait until transmission is complete
    while ((usart->SR & USART_SR_TC) == 0);
}

uint8_t UART_ReceiveByte(UART_st uartConfig)
{
    USART_Typedef* usart = get_usart_peripheral(uartConfig.TX_Pin);
    
    // Wait until data is received
    while ((usart->SR & USART_SR_RXNE) == 0);
    
    // Read and return received data
    return (uint8_t)(usart->DR & 0xFF);
}

void UART_SendString(UART_st uartConfig, const char* str)
{
    while (*str)
    {
        UART_SendByte(uartConfig, *str);
        str++;
    }
}
