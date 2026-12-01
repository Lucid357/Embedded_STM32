#include "systick.h"

// SysTick with /8 prescaler approach
// At 72MHz with /8 prescaler: 72MHz / 8 = 9MHz

void delay_1milliSecond(uint32_t milliseconds)
{
    // At 9MHz (72MHz / 8): 1ms = 9,000 ticks (fits in 24-bit)
    for (uint32_t ms = 0; ms < milliseconds; ms++)
    {
        // Disable SysTick
        SYSTICK->STK_CTRL = 0;
        
        // Load value for 1ms at 9MHz
        SYSTICK->STK_LOAD = 9000 - 1;
        
        // Clear current value
        SYSTICK->STK_VAL = 0;
        
        // Enable with /8 prescaler: bit0=enable, bit2=0
        SYSTICK->STK_CTRL = 0x1;
        
        // Wait for COUNTFLAG (bit 16)
        while ((SYSTICK->STK_CTRL & 0x10000) == 0);
        
        // Disable SysTick
        SYSTICK->STK_CTRL = 0;
    }
}

// SysTick delay using blocking method with /8 prescaler
void delay_1Second(uint32_t seconds)
{
    // Simply call 1000ms delay for each second
    for (uint32_t s = 0; s < seconds; s++)
    {
        delay_1milliSecond(1000);  // 1 second = 1000 milliseconds
    }
}
