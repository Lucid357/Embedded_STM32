#ifndef __BUZZER_H__
#define __BUZZER_H__

#include "../../HAL/GPIO/gpio.h"

typedef enum
{
    BUZZER_SWITCH_INVERTED,
    BUZZER_SWITCH_NORMAL
} EN_BUZZER_SWITCH_INV;

typedef struct
{
    ST_PORT_PIN PortPin;
    EN_BUZZER_SWITCH_INV Inv;
} ST_BUZZER;

EN_IO_STAT_t BUZZER_init(ST_BUZZER buzzer);
EN_IO_STAT_t BUZZER_on(ST_BUZZER buzzer);
EN_IO_STAT_t BUZZER_off(ST_BUZZER buzzer);
EN_IO_STAT_t BUZZER_togg(ST_BUZZER buzzer);

#endif