#ifndef __LCD_H__
#define __LCD_H__

#include "../../HAL/Systick/systick.h"
#include "../../HAL/GPIO/gpio.h"

// LCD configuration structure (4-bit mode)
typedef struct
{
    ST_PORT_PIN D7;  // Data pin 7 (MSB)
    ST_PORT_PIN D6;  // Data pin 6
    ST_PORT_PIN D5;  // Data pin 5
    ST_PORT_PIN D4;  // Data pin 4 (LSB)
    ST_PORT_PIN EN;  // Enable pin
    ST_PORT_PIN RS;  // Register Select (0=Command, 1=Data)
} LCD_st;

// LCD Commands
#define LCD_CLEAR_DISPLAY   0x01
#define LCD_RETURN_HOME     0x02
#define LCD_ENTRY_MODE      0x06
#define LCD_DISPLAY_OFF     0x08
#define LCD_DISPLAY_ON      0x0C
#define LCD_FUNCTION_SET    0x28  // 4-bit, 2 lines, 5x8 font
#define LCD_SET_CURSOR      0x80
#define LCD_LINE2_START     0xC0

// Function prototypes
void LCD_init(LCD_st LCD);
void LCD_setNibble(LCD_st LCD, uint8_t data);
void LCD_sendNibble(LCD_st LCD, uint8_t data);
void LCD_sendByte(LCD_st LCD, uint8_t byte);
void LCD_sendCMD(LCD_st LCD, uint8_t data);
void LCD_sendChar(LCD_st LCD, char x);
void LCD_writeText(LCD_st LCD, char* x);
void LCD_setCursor(LCD_st LCD, uint8_t row, uint8_t col);
void LCD_clear(LCD_st LCD);

#endif /* __LCD_H__ */