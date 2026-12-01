// Define the functions: comm_int, comm_on, comm_off
// Define the functions: seg_int, seg_on, seg_off




#ifndef __SEVEN_SEGMENT_H__
#define __SEVEN_SEGMENT_H__

#include "../../HAL/GPIO/gpio.h"

typedef enum {
    COM1,
    COM2,
    COM3,
} EN_COMMON_t;

typedef enum {
    SEG_A,
    SEG_B,
    SEG_C,
    SEG_D,
    SEG_E,
    SEG_F,
    SEG_G,
    SEG_DP
} EN_SEGMENT_t;

extern ST_PORT_PIN common[3];
extern ST_PORT_PIN segments[8];


void initializeCom(void);
void turnOnCom(EN_COMMON_t com);
void turnOffCom(EN_COMMON_t com);
void initializeSegment(void);
void turnOnSegment(EN_SEGMENT_t seg);
void turnOffSegment(EN_SEGMENT_t seg);

#endif /* __SEVEN_SEGMENT_H__ */