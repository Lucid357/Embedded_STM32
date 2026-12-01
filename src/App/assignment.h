/*
 * Application Header
 */

#ifndef __ASSIGNMENT_H__
#define __ASSIGNMENT_H__
#include "../HAL/GPIO/gpio.h"
#include "../Middleware/SEVEN_SEGMENT/seven_segment.h"

// Function prototypes
void APP_Init(void);
void APP_Loop(void);
void APP_Start(void);

void turnOffAllSegments(void);
void displayDigit(uint8_t, uint8_t);
void displayNumber(uint16_t);
void displayFloatSmart(float);



#endif /* __ASSIGNMENT_H__ */
