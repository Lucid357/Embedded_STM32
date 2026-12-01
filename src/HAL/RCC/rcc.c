#include "rcc.h"

// RCC Register bit definitions
#define RCC_CR_HSEON        (1 << 16)
#define RCC_CR_HSERDY       (1 << 17)
#define RCC_CR_PLLON        (1 << 24)
#define RCC_CR_PLLRDY       (1 << 25)

#define RCC_CFGR_SW_PLL     (0x2 << 0)  // Switch SYSCLK to PLL
#define RCC_CFGR_SWS_MASK   (0x3 << 2)  // System clock status mask (bits 3:2)
#define RCC_CFGR_SWS_PLL    (0x2 << 2)  // PLL used as SYSCLK
#define RCC_CFGR_PLLSRC     (1 << 16)   // PLL source = HSE
#define RCC_CFGR_PLLMUL9    (0x7 << 18) // PLL multiplier = 9
#define RCC_CFGR_PPRE1_DIV2 (0x4 << 8)  // APB1 prescaler /2
#define RCC_CFGR_PPRE2_DIV1 (0x0 << 11) // APB2 prescaler /1

// Flash register
#define FLASH_ACR_LATENCY_2 (0x2)       // 2 wait states
#define FLASH_ACR_PRFTBE     (1 << 4)   // Prefetch enable

#define SYSCLK_FREQ_72MHZ    72000000U

void RCC_Config_72MHz(void)
{
    // 1. Enable HSE
    RCC->RCC_CR |= RCC_CR_HSEON;
    while (!(RCC->RCC_CR & RCC_CR_HSERDY)); // Wait for HSE ready

    // 2. Configure Flash: 2 wait states + prefetch buffer
    volatile uint32_t* FLASH_ACR = (volatile uint32_t*)0x40022000;
    *FLASH_ACR = FLASH_ACR_LATENCY_2 | FLASH_ACR_PRFTBE;

    // 3. Configure PLL and prescalers
    RCC->RCC_CFGR &= ~(RCC_CFGR_SW_PLL | RCC_CFGR_PLLMUL9 | (0x7 << 8) | (0x7 << 11)); // clear previous
    RCC->RCC_CFGR |= RCC_CFGR_PLLSRC | RCC_CFGR_PLLMUL9 | RCC_CFGR_PPRE1_DIV2 | RCC_CFGR_PPRE2_DIV1;

    // 4. Enable PLL
    RCC->RCC_CR |= RCC_CR_PLLON;
    while (!(RCC->RCC_CR & RCC_CR_PLLRDY)); // Wait for PLL ready

    // 5. Switch system clock to PLL
    RCC->RCC_CFGR &= ~0x3; // Clear SW bits
    RCC->RCC_CFGR |= RCC_CFGR_SW_PLL;
    while ((RCC->RCC_CFGR & RCC_CFGR_SWS_MASK) != RCC_CFGR_SWS_PLL); // Wait until PLL is SYSCLK

    // 6. Now system is running at 72 MHz
    // HCLK  = 72MHz (AHB)
    // PCLK1 = 36MHz (APB1)
    // PCLK2 = 72MHz (APB2)
}

uint32_t RCC_GetSysClockFreq(void)
{
    uint32_t sws = (RCC->RCC_CFGR & RCC_CFGR_SWS_MASK) >> 2;
    if (sws == 0x2)
        return SYSCLK_FREQ_72MHZ; // PLL
    else
        return 8000000; // HSI default
}
