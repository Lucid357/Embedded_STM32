#include "assignment1.h"


LCD_st myLCD = {
    {EN_PORTB, 12},  // D7
    {EN_PORTB, 13},  // D6
    {EN_PORTB, 14},  // D5
    {EN_PORTB, 15},  // D4
    {EN_PORTA, 8},  // EN
    {EN_PORTA, 11}   // RS
};

ADC_st myADC = {
    {EN_PORTA, 0}  // ADC Pin
};

ST_LED myLED = {
    {EN_PORTA, 2}, // LED Pin
    LED_SWITCH_NORMAL
};

ST_LED myLED2 = {
    {EN_PORTC, 14}, // LED Pin
    LED_SWITCH_NORMAL
};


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

void displayNumber(float number) {
    char str[5];

    uint32_t num = (uint32_t)(number * 1000);

    LCD_setCursor(myLCD, 0, 10);  

    if (number > 3.31) {
        // If number is out of range, display error
        LCD_writeText(myLCD, "Err  ");
        return;
    }

    uint32_t digit1 = (num / 1000) % 10;  // Thousands (ones place)
    uint32_t digit2 = (num / 100) % 10;   // Hundreds (first decimal)
    uint32_t digit3 = (num / 10) % 10;    // Tens (second decimal)
    //uint32_t digit4 = num % 10;           // Ones (third decimal)

    // Manually convert to string with decimal point
    if (number >= 1.0) {
        str[0] = '0' + digit1;
        str[1] = '.';
        str[2] = '0' + digit2;
        str[3] = '0' + digit3;
        str[4] = '\0';
    }
    else {
        str[0] = '0';
        str[1] = '.';
        str[2] = '0' + digit2;
        str[3] = '0' + digit3;
        str[4] = '\0';
    }

    // Display the string on LCD
    LCD_writeText(myLCD, str); 
}

void APP_Init(void)
{    
    SET_BIT(RCC->RCC_APB2ENR, 0);  // AFIO clock enable (bit 0)

    RCC->RCC_APB2ENR |= (1 << 0);           // Enable AFIO clock
    AFIO->MAPR &= ~(0x7 << 24);             // Clear SWJ_CFG bits
    AFIO->MAPR |= (0x2 << 24);              // Set to 010 (JTAG-DP Disabled, SW-DP Enabled)
    //-------------------------------------------------------------------------------------
    LCD_init(myLCD);             // Initialize LCD
    ADC_Init(myADC);             // Initialize ADC
    LED_init(myLED);            // Initialize LED
    LED_init(myLED2);            // Initialize LED2
    LCD_setCursor(myLCD, 0, 0);  
    LCD_writeText(myLCD, "ADC Value:    V");
    LCD_setCursor(myLCD, 1, 0);  
    LCD_writeText(myLCD, "LA: ");
    LCD_setCursor(myLCD, 1, 8);  
    LCD_writeText(myLCD, "HA: ");
}   

void APP_Loop(void)
{ 
    uint32_t adcValue = ADC_Read(myADC);
    LCD_setCursor(myLCD, 0, 0);   // Reset cursor to start
    
    if ((adcValue / 4033.0 * 3.3) < 1.8) {  // Set limit
        LCD_setCursor(myLCD, 1, 3);  
        LCD_writeText(myLCD, "ON ");
        LCD_setCursor(myLCD, 1, 11);  
        LCD_writeText(myLCD, "OFF");
        LED_off(myLED2);
        LED_on(myLED);
        delay_1ms_local(400);
        LED_off(myLED);
        delay_1ms_local(200);
    } else if ((adcValue / 4033.0 * 3.3) > 2.5){
        LCD_setCursor(myLCD, 1, 11);  
        LCD_writeText(myLCD, "ON ");
        LCD_setCursor(myLCD, 1, 3);  
        LCD_writeText(myLCD, "OFF");
        LED_off(myLED);
        LED_on(myLED2);
        delay_1ms_local(400);
        LED_off(myLED2);
        delay_1ms_local(200);
    } 
    else{
        LCD_setCursor(myLCD, 1, 3);  
        LCD_writeText(myLCD, "OFF");
        LCD_setCursor(myLCD, 1, 11);  
        LCD_writeText(myLCD, "OFF");
        LED_off(myLED);
        LED_off(myLED2);
    }
    
    displayNumber(adcValue / 4033.0 * 3.3);  // Assuming 0-3.3V range for ADC
    
    // Small delay for readability
    delay_1ms_local(20);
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