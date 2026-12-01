#ifndef __KEYPAD_H__
#define __KEYPAD_H__

#include "../../HAL/GPIO/gpio.h"
#include "../../HAL/Systick/systick.h"

typedef struct
{
    ST_PORT_PIN rowPins[4];  // Row pins (outputs)
    ST_PORT_PIN colPins[4];  // Column pins (inputs with pull-up)
} KEYPAD_st;

// Function prototypes
void KEYPAD_init(KEYPAD_st keypad);
char KEYPAD_getKey(KEYPAD_st keypad);
char KEYPAD_getKeyPressed(KEYPAD_st keypad);

#endif // __KEYPAD_H__