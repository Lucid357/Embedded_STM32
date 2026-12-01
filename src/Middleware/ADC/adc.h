#ifndef __ADC_H__
#define __ADC_H__
#include "../../HAL/GPIO/gpio.h"
#include "../../HAL/register.h"

// ADC configuration structure

typedef struct
{
    ST_PORT_PIN ADC_Pin;  // ADC Pin
} ADC_st;

// Function prototypes

void ADC_Init(ADC_st adcConfig);
uint32_t ADC_Read(ADC_st adcConfig);

#endif // __ADC_H__