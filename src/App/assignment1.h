/*
 * Application Header
 */

#ifndef __ASSIGNMENT1_H__
#define __ASSIGNMENT1_H__
#include "../HAL/GPIO/gpio.h"
#include "../Middleware/LCD/lcd.h"
#include "../Middleware/ADC/adc.h"
#include "../Middleware/led/led.h"

// Function prototypes
void APP_Init(void);
void APP_Loop(void);
void APP_Start(void);
void displayNumber(float number);



#endif /* __ASSIGNMENT1_H__ */
