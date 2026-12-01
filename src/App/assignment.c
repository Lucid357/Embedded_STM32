// define number pins (9 - 0b00111111)
// make number use seg_on for all required segments
// make logic to display 3 numbers together and one decimal point
#include "assignment.h"

float NUMBER = 0.0;


// Segment patterns for digits 0-9
// Bit mapping: [DP][G][F][E][D][C][B][A]
const uint8_t DIGIT_PATTERNS[10] = {
    0b00111111,  // 0: segments A,B,C,D,E,F
    0b00000110,  // 1: segments B,C
    0b01011011,  // 2: segments A,B,D,E,G
    0b01001111,  // 3: segments A,B,C,D,G
    0b01100110,  // 4: segments B,C,F,G
    0b01101101,  // 5: segments A,C,D,F,G
    0b01111101,  // 6: segments A,C,D,E,F,G
    0b00000111,  // 7: segments A,B,C
    0b01111111,  // 8: segments A,B,C,D,E,F,G
    0b01101111   // 9: segments A,B,C,D,F,G
};

void turnOffAllSegments(void)
{
    for (uint8_t i = 0; i < 8; i++)
    {
        turnOffSegment(i);
    }
}

static void delay_1ms_local(uint32_t ms)
{
    for (uint32_t s = 0; s < ms; s++)
    {
        for (volatile uint32_t i = 0; i < 1000; i++)
        {
            // Busy wait
        }
    }
}

void displayDigit(uint8_t digit, uint8_t showDecimal)
{
    if (digit > 9) return;
    
    uint8_t pattern = DIGIT_PATTERNS[digit];

    if (showDecimal)
    {
        pattern |= (1 << 7);  // Set bit 8 for DP segment
    }
    
    // Turn on/off each segment based on pattern bits
    for (uint8_t seg = 0; seg < 8; seg++)
    {
        if (pattern & (1 << seg))
        {
            turnOnSegment(seg);
        }
        else
        {
            turnOffSegment(seg);
        }
    }
}


// Display a multi-digit number (0-999)
void displayNumber(uint16_t number)
{
    if (number > 999) number = 999;  // Limit to 3 digits
    
    // Extract individual digits
    uint8_t digit1 = number / 100;        // Hundreds
    uint8_t digit2 = (number / 10) % 10;  // Tens
    uint8_t digit3 = number % 10;         // Ones
    
    // Display digit 1 (hundreds)
    if (digit1) {
        // Blank leading zero
        turnOnCom(COM1);
        displayDigit(digit1, 0);  // Assuming 10 means blank
        delay_1ms_local(1);  // Hold for 1ms
        turnOffAllSegments();
        turnOffCom(COM1);
    } 

    if (digit2 || digit1) {
        // Blank leading zero
        turnOnCom(COM2);
        displayDigit(digit2, 0);  // Assuming 10 means blank
        delay_1ms_local(1);
        turnOffAllSegments();
        turnOffCom(COM2);
    }

    // Both leading zeros blank
    turnOnCom(COM3);
    displayDigit(digit3, 0);
    delay_1ms_local(1);
    turnOffAllSegments();
    turnOffCom(COM3);
    return;
}

void displayFloatSmart(float value)
{
    if (value > 999) value = 999;
    if (value < 0) value = 0;
    
    uint8_t digit1 = 0, digit2 = 0, digit3 = 0;
    uint8_t dp1 = 0, dp2 = 0, dp3 = 0;  // Decimal point flags
    
    if (value >= 100.0)  // XXX format (100-999, no decimal shown)
    {
        uint16_t intValue = (uint16_t)value;
        digit1 = intValue / 100;
        digit2 = (intValue / 10) % 10;
        digit3 = intValue % 10;
        // No decimal points
    }
    else if (value >= 10.0)  // XX.X format (10.0-99.9)
    {
        uint16_t intValue = (uint16_t)(value * 10);
        digit1 = intValue / 100;        
        digit2 = (intValue / 10) % 10;
        digit3 = intValue % 10;         
        dp2 = 1;  // Decimal after digit 2
    }
    else if (value >= 1.0)  // X.XX format (1.00-9.99)
    {
        uint16_t intValue = (uint16_t)(value * 100);
        digit1 = intValue / 100;        
        digit2 = (intValue / 10) % 10;  
        digit3 = intValue % 10;         
        dp1 = 1;  // Decimal after digit 1
    }
    else  // 0.XX format (0.00-0.99)
    {
        uint16_t intValue = (uint16_t)(value * 100);
        digit1 = 0;                    
        digit2 = (intValue / 10) % 10;  
        digit3 = intValue % 10;        
        dp1 = 1;  // Decimal after digit 1
    }
    
    // Display with appropriate decimal points
    turnOnCom(COM1);
    displayDigit(digit1, dp1);
    delay_1ms_local(1);
    turnOffAllSegments();
    turnOffCom(COM1);

    turnOnCom(COM2);
    displayDigit(digit2, dp2);
    delay_1ms_local(1);
    turnOffAllSegments();
    turnOffCom(COM2);
    
    turnOnCom(COM3);
    displayDigit(digit3, dp3);
    delay_1ms_local(1);
    turnOffAllSegments();
    turnOffCom(COM3);
}

void APP_Init(void)
{
    SET_BIT(RCC->RCC_APB2ENR, 0);  // AFIO clock enable (bit 0)
    
    RCC->RCC_APB2ENR |= (1 << 0);           // Enable AFIO clock
    AFIO->MAPR &= ~(0x7 << 24);             // Clear SWJ_CFG bits
    AFIO->MAPR |= (0x2 << 24);              // Set to 010 (JTAG-DP Disabled, SW-DP Enabled)

    initializeCom();
    initializeSegment();

    
}   

void APP_Loop(void)
{    

    float value = NUMBER;       // USER INPUT ___ Use "NUMBER" for counter and uncomment "NUMBER += 0.5;"

    if (value != (int)value)  // True if has decimals
        displayFloatSmart(value);
    else
        displayNumber((uint16_t) value);

    NUMBER += 0.1;            // Uncomment to increment counter
}

void APP_Start(void)
{
    // Initialize once
    APP_Init();
    
    // Run forever
    while (1) {
        APP_Loop();
    }
}
