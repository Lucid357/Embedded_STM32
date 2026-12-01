#include "LCD.h"

static void delay_1ms_local(uint32_t ms)
{
    for (uint32_t s = 0; s < ms; s++)
    {
        for (volatile uint32_t i = 0; i < 1000; i++)
        {
            // Busy wait
        }
    }
}

void LCD_init(LCD_st LCD)
{
    CONF_GPIO(LCD.D7, (ST_PORT_PIN_CONF){OUTPUT, GEN_OUT_PUSH, OUT_SPEED_10MHZ});
    CONF_GPIO(LCD.D6, (ST_PORT_PIN_CONF){OUTPUT, GEN_OUT_PUSH, OUT_SPEED_10MHZ});
    CONF_GPIO(LCD.D5, (ST_PORT_PIN_CONF){OUTPUT, GEN_OUT_PUSH, OUT_SPEED_10MHZ});
    CONF_GPIO(LCD.D4, (ST_PORT_PIN_CONF){OUTPUT, GEN_OUT_PUSH, OUT_SPEED_10MHZ});
    CONF_GPIO(LCD.EN, (ST_PORT_PIN_CONF){OUTPUT, GEN_OUT_PUSH, OUT_SPEED_10MHZ});
    CONF_GPIO(LCD.RS, (ST_PORT_PIN_CONF){OUTPUT, GEN_OUT_PUSH, OUT_SPEED_10MHZ});

    GPIO_OUTPUT_LEVEL(LCD.D7, LOW);
    GPIO_OUTPUT_LEVEL(LCD.D6, LOW);
    GPIO_OUTPUT_LEVEL(LCD.D5, LOW);
    GPIO_OUTPUT_LEVEL(LCD.D4, LOW);
    GPIO_OUTPUT_LEVEL(LCD.EN, LOW);
    GPIO_OUTPUT_LEVEL(LCD.RS, LOW);
    
    // Wait for LCD power-on (>40ms required)
    delay_1ms_local(50);
    
    // HD44780 4-bit initialization sequence
    LCD_sendNibble(LCD, 0x03);
    delay_1ms_local(5);
    LCD_sendNibble(LCD, 0x03);
    delay_1ms_local(1);
    LCD_sendNibble(LCD, 0x03);
    delay_1ms_local(1);
    LCD_sendNibble(LCD, 0x02);  // Switch to 4-bit mode
    delay_1ms_local(1);
    
    // Function set: 4-bit, 2 lines, 5x8 font
    LCD_sendCMD(LCD, LCD_FUNCTION_SET);
    // Display ON, cursor OFF
    LCD_sendCMD(LCD, LCD_DISPLAY_ON);
    // Clear display
    LCD_clear(LCD);
    // Entry mode: increment cursor
    LCD_sendCMD(LCD, LCD_ENTRY_MODE);
}

void LCD_setNibble(LCD_st LCD, uint8_t data)
{
    // Set 4 data pins based on nibble value
    GPIO_OUTPUT_LEVEL(LCD.D7, (data & 0x08) ? HIGH : LOW);
    GPIO_OUTPUT_LEVEL(LCD.D6, (data & 0x04) ? HIGH : LOW);
    GPIO_OUTPUT_LEVEL(LCD.D5, (data & 0x02) ? HIGH : LOW);
    GPIO_OUTPUT_LEVEL(LCD.D4, (data & 0x01) ? HIGH : LOW);
}

void LCD_sendNibble(LCD_st LCD, uint8_t data)
{
    GPIO_OUTPUT_LEVEL(LCD.EN, LOW);
    LCD_setNibble(LCD, data);
    GPIO_OUTPUT_LEVEL(LCD.EN, HIGH);
    delay_1ms_local(1);
    GPIO_OUTPUT_LEVEL(LCD.EN, LOW);
    delay_1ms_local(10);
}

void LCD_sendByte(LCD_st LCD, uint8_t byte)
{
    uint8_t higher_nibble = (byte >> 4) & 0x0F;  // Upper 4 bits
    uint8_t lower_nibble = byte & 0x0F;           // Lower 4 bits
    LCD_sendNibble(LCD, higher_nibble);           // Send HIGH nibble FIRST
    LCD_sendNibble(LCD, lower_nibble);            // Then LOW nibble
}

void LCD_sendCMD(LCD_st LCD, uint8_t data)
{
    GPIO_OUTPUT_LEVEL(LCD.RS, LOW);
    LCD_sendByte(LCD, data);
}

void LCD_sendChar(LCD_st LCD, char x) {
    GPIO_OUTPUT_LEVEL(LCD.RS, HIGH);
    LCD_sendByte(LCD, x);
}

void LCD_writeText(LCD_st LCD, char* x)
{
    // Send each character until null terminator
    while (*x)
    {
        LCD_sendChar(LCD, *x);
        x++;
    }
}

void LCD_setCursor(LCD_st LCD, uint8_t row, uint8_t col)
{
    // Set DDRAM address for cursor position
    uint8_t address;
    
    if (row == 0)
        address = 0x00 + col;  // First line starts at 0x00
    else
        address = 0x40 + col;  // Second line starts at 0x40
    
    LCD_sendCMD(LCD, LCD_SET_CURSOR | address);
}

void LCD_clear(LCD_st LCD)
{
    LCD_sendCMD(LCD, LCD_CLEAR_DISPLAY);
    delay_1ms_local(2);  // Clear command needs 1.52ms, wait 2ms (to be safe)
}