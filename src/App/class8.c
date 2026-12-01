/*#include "class8.h"

ST_LED led = {{EN_PORTA, 2}, LED_SWITCH_NORMAL};

void APP_Init(void)
{    
    LED_init(led);
    
}   

void APP_Loop(void)
{ 
  LED_on(led);
  delay_1Second(1);
  LED_off(led);
  delay_1Second(1);

}

void APP_Start(void)
{
    // Initialize once
    APP_Init();
    
    // Run forever
    while (1) {
        APP_Loop();
    }
}*/
