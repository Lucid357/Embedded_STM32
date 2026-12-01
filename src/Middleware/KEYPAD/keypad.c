#include "keypad.h"
#include "../../HAL/Systick/systick.h"

//4x4 keypad layout
static const char keypad_map[4][4] = {
    {'0', '1', '2', '3'},
    {'4', '5', '6', '7'},
    {'8', '9', 'A', 'B'},
    {'C', 'D', 'E', 'F'}
};


void KEYPAD_init(KEYPAD_st keypad)
{
    uint8_t i;
    
    // Configure row pins as outputs (push-pull, 2MHz)

    
    for (i = 0; i < 4; i++)
    {
        CONF_GPIO(keypad.rowPins[i], (ST_PORT_PIN_CONF){OUTPUT, GEN_OUT_PUSH, OUT_SPEED_2MHZ});

        // Set all rows to HIGH initially
        GPIO_OUTPUT_LEVEL(keypad.rowPins[i], HIGH);
    }
    
    // Configure column pins as inputs with pull-up
    
    for (i = 0; i < 4; i++)
    {
        CONF_GPIO(keypad.colPins[i], (ST_PORT_PIN_CONF){INPUT, INPUT_PULLUP, 0});
    }
}


char KEYPAD_getKey(KEYPAD_st keypad)
{
    uint8_t row, col;
    
    // Scan each row
    for (row = 0; row < 4; row++)
    {
        // Set current row LOW, others HIGH
        for (uint8_t i = 0; i < 4; i++)
        {
            if (i == row)
                GPIO_OUTPUT_LEVEL(keypad.rowPins[i], LOW);
            else
                GPIO_OUTPUT_LEVEL(keypad.rowPins[i], HIGH);
        }
        
        // Small delay to allow signals to settle
        for (volatile uint16_t d = 0; d < 100; d++);  // ~1us delay
        
        // Check each column
        for (col = 0; col < 4; col++)
        {
            // If column is LOW, key is pressed (pull-up makes it HIGH normally)
            if (GPIO_INPUT_READ(keypad.colPins[col]) == LOW)
            {
                // Set all rows back to HIGH before returning
                for (uint8_t i = 0; i < 4; i++)
                {
                    GPIO_OUTPUT_LEVEL(keypad.rowPins[i], HIGH);
                }
                return keypad_map[row][col];
            }
        }
    }
    
    // Set all rows back to HIGH
    for (uint8_t i = 0; i < 4; i++)
    {
        GPIO_OUTPUT_LEVEL(keypad.rowPins[i], HIGH);
    }
    
    return '\0';  // No key pressed
}


char KEYPAD_getKeyPressed(KEYPAD_st keypad)
{
    RCC_Config_72MHz();
    char key = '\0';
    
    // Wait for a key to be pressed
    while (key == '\0')
    {
        key = KEYPAD_getKey(keypad);
    }
    
    // Debounce delay
    delay_1milliSecond(20);
    
    // Confirm key is still pressed after debounce
    if (KEYPAD_getKey(keypad) != key)
    {
        return KEYPAD_getKeyPressed(keypad);  // False trigger, try again
    }
    
    // Wait for key to be released
    while (KEYPAD_getKey(keypad) != '\0')
    {
        delay_1milliSecond(10);
    }
    
    // Debounce delay after release
    delay_1milliSecond(20);
    
    return key;
}
