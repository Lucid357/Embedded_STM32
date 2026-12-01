//pwm.h

#ifndef __PWM_H__
#define __PWM_H__

#include "../../HAL/register.h"
#include <stdint.h>
#include "../../HAL/Systick/systick.h"

typedef struct {
    TIM_Typedef* timer;     // TIM1, TIM2, TIM3, TIM4
    uint8_t channel;        // Channel (1–4)
    uint32_t frequency;     // PWM frequency in Hz
    float dutyCycle;        // Duty cycle (0–100%)
} PWM_Config_t;

/* ===== PWM Measurement ===== */
#define PWM_MEASURE_AVG_WINDOW 8u

typedef struct {
    TIM_Typedef* timer;
    uint8_t channel;
    volatile uint8_t hasFirstCapture;
    volatile uint32_t lastCapture;
    volatile uint32_t lastExtended;
    volatile uint32_t prevCapture;
    volatile uint32_t lastDiff;
    volatile uint32_t frequency;
    volatile uint8_t captureReady;
    volatile uint32_t timeoutCounter;
    volatile uint32_t overflowCount;
    volatile uint32_t diffBuffer[PWM_MEASURE_AVG_WINDOW];
    volatile uint8_t diffIndex;
    volatile uint8_t diffCount;
    volatile uint64_t diffSum;
} PWM_Measure_t;

/* ===== PWM OUTPUT ===== */
void PWM_Init(PWM_Config_t* config);
void PWM_SetDutyCycle(TIM_Typedef* TIMx, uint8_t channel, float dutyCycle);
void PWM_SetFrequency(TIM_Typedef* TIMx, uint32_t frequency);
void PWM_Start(TIM_Typedef* TIMx);
void PWM_Stop(TIM_Typedef* TIMx);

/* ===== PWM INPUT CAPTURE ===== */
void PWM_Measure_Init(PWM_Measure_t* measure);
void PWM_Measure_Update(PWM_Measure_t* measure);
void PWM_Measure_Deinit(PWM_Measure_t* measure);
uint32_t PWM_Measure_GetFrequency(PWM_Measure_t* measure);

#endif