#include "buzzer.h"

EN_IO_STAT_t BUZZER_init(ST_BUZZER buzzer)
{   
    return CONF_GPIO(buzzer.PortPin, (ST_PORT_PIN_CONF){OUTPUT, GEN_OUT_PUSH, OUT_SPEED_10MHZ});
}

EN_IO_STAT_t BUZZER_on(ST_BUZZER buzzer)
{
    if (buzzer.Inv == BUZZER_SWITCH_NORMAL) {
        return GPIO_OUTPUT_LEVEL(buzzer.PortPin, HIGH);
    }
    return GPIO_OUTPUT_LEVEL(buzzer.PortPin, LOW);
}

EN_IO_STAT_t BUZZER_off(ST_BUZZER buzzer)
{
    if (buzzer.Inv == BUZZER_SWITCH_NORMAL) {
        return GPIO_OUTPUT_LEVEL(buzzer.PortPin, LOW);
    }
    return GPIO_OUTPUT_LEVEL(buzzer.PortPin, HIGH);
}

EN_IO_STAT_t BUZZER_togg(ST_BUZZER buzzer)
{
    GPIO_OUTPUT_TOGG(buzzer.PortPin);
}