//project.h

#ifndef __PROJECT_H__
#define __PROJECT_H__

#include "../HAL/GPIO/gpio.h"
#include "../HAL/RCC/rcc.h"
#include "../Middleware/UART/uart.h"
#include "../Middleware/PWM/pwm.h"
#include "../HAL/Systick/systick.h"
#include "../Middleware/LCD/lcd.h"
#include "../Middleware/KEYPAD/keypad.h"

void APP_Init(void);
void APP_Loop(void);
void APP_Start(void);

#endif
//__PROJECT_H__