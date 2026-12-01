#ifndef __RCC_H__
#define __RCC_H__

#include "../register.h"

// System clock frequencies after configuration
#define SYSCLK_FREQ_72MHz  72000000UL
#define HCLK_FREQ_72MHz    72000000UL
#define PCLK1_FREQ_36MHz   36000000UL
#define PCLK2_FREQ_72MHz   72000000UL

// Function to configure system clock to 72MHz using HSE and PLL
void RCC_Config_72MHz(void);

// Function to get current system clock frequency
uint32_t RCC_GetSysClockFreq(void);

#endif /* __RCC_H__ */
