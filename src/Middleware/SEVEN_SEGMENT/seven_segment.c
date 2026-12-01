// Multiplexed seven-segment driver (common cathode)
#include "seven_segment.h"


ST_PORT_PIN common[3] = {
    {EN_PORTB, 8},
    {EN_PORTB, 9},
    {EN_PORTB, 3}
};
ST_PORT_PIN segments[8] = {
    {EN_PORTA, 11},
    {EN_PORTA, 8},
    {EN_PORTB, 15},
    {EN_PORTB, 14},
    {EN_PORTB, 13},
    {EN_PORTB, 12},
    {EN_PORTA, 12},
    {EN_PORTA, 15}
};



void initializeCom(void)
{
    for (int i = 0; i < 3; i++) {
        CONF_GPIO(common[i], (ST_PORT_PIN_CONF){OUTPUT, GEN_OUT_PUSH, OUT_SPEED_50MHZ});
        GPIO_OUTPUT_LEVEL(common[i], LOW);
    }    
}

void turnOnCom(EN_COMMON_t com)
{
    GPIO_OUTPUT_LEVEL(common[com], HIGH);
}

void turnOffCom(EN_COMMON_t com)
{
    GPIO_OUTPUT_LEVEL(common[com], LOW);
}

void initializeSegment(void)
{
    for (int i = 0; i < 8; i++) {
        CONF_GPIO(segments[i], (ST_PORT_PIN_CONF){OUTPUT, GEN_OUT_PUSH, OUT_SPEED_10MHZ});
        GPIO_OUTPUT_LEVEL(segments[i], LOW);
    }    
}

void turnOnSegment(EN_SEGMENT_t seg)
{
    GPIO_OUTPUT_LEVEL(segments[seg], HIGH);
}

void turnOffSegment(EN_SEGMENT_t seg)
{
    GPIO_OUTPUT_LEVEL(segments[seg], LOW);
}