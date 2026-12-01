#include "adc.h"

typedef struct
{
    ST_PORT_PIN ADC_Pin;  // ADC Pin
} ADC_;

void ADC_Init(ADC_st adcConfig)
{
    CONF_GPIO(adcConfig.ADC_Pin, (ST_PORT_PIN_CONF){INPUT, INPUT_ANALOG});

    SET_BIT(RCC->RCC_APB2ENR, 9);
    
    //Reset ADC1 configuration
    ADC1->ADC_CR1 = 0;
    ADC1->ADC_CR2 = 0;
    
    //Set sampling time for channel (239.5 cycles)
    ADC1->ADC_SMPR2 |= (0x7 << (adcConfig.ADC_Pin.pin * 3));
    
    //Set regular sequence length to 1 conversion
    ADC1->ADC_SQR1 = 0;  //L[3:0] = 0 means 1 conversion
    
    //Set channel in sequence register
    ADC1->ADC_SQR3 = adcConfig.ADC_Pin.pin;  //first conversion in regular sequence
    
    SET_BIT(ADC1->ADC_CR2, 0);     //Enable ADC (ADON bit in CR2)
    
    for(volatile int i = 0; i < 10000; i++);     //Wait for ADC to stabilize 
    
    SET_BIT(ADC1->ADC_CR2, 3);  //Start calibration
    while(READ_BIT(ADC1->ADC_CR2, 3));  //Wait for calibration to complete
}

uint32_t ADC_Read(ADC_st adcConfig)
{
    ADC1->ADC_SQR3 = adcConfig.ADC_Pin.pin;     //Set the channel to read
    
    //Start conversion (ADON bit - second write starts conversion)
    SET_BIT(ADC1->ADC_CR2, 0);
    
    //Wait for conversion to complete (EOC bit in SR)
    while(!READ_BIT(ADC1->ADC_SR, 1));
    
    //Read and return the converted value
    return (uint16_t)(ADC1->ADC_DR & 0xFFF);  //12-bit value
}