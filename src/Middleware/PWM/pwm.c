#include "pwm.h"

#define TIM4_IRQN 30u

#define MEASURE_TIMER_PSC 7u      // 72 MHz / (7+1) = 9 MHz capture clock
#define MEASURE_TIMER_HZ  9000000u
#define MEASURE_TIMEOUT_TICKS 500u // ~0.5 s with 1 ms app loop pacing

static PWM_Measure_t* activeMeasure = 0;

static void PWM_EnableTimerClock(TIM_Typedef* TIMx)
{
    if (TIMx == TIM1)      SET_BIT(RCC->RCC_APB2ENR, 11);
    else if (TIMx == TIM2) SET_BIT(RCC->RCC_APB1ENR, 0);
    else if (TIMx == TIM3) SET_BIT(RCC->RCC_APB1ENR, 1);
    else if (TIMx == TIM4) SET_BIT(RCC->RCC_APB1ENR, 2);
}

/* ================= PWM CHANNEL CONFIG ================= */

static void PWM_ConfigureChannel(TIM_Typedef* TIMx, uint8_t channel)
{
    switch (channel)
    {
        case 1:
            TIMx->CCMR1 &= ~(0xFF);
            TIMx->CCMR1 |= (0x6 << 4) | (1 << 3); // PWM mode 1 + preload
            TIMx->CCER |= (1 << 0);
            break;
        case 2:
            TIMx->CCMR1 &= ~(0xFF << 8);
            TIMx->CCMR1 |= (0x6 << 12) | (1 << 11);
            TIMx->CCER |= (1 << 4);
            break;
        case 3:
            TIMx->CCMR2 &= ~(0xFF);
            TIMx->CCMR2 |= (0x6 << 4) | (1 << 3);
            TIMx->CCER |= (1 << 8);
            break;
        case 4:
            TIMx->CCMR2 &= ~(0xFF << 8);
            TIMx->CCMR2 |= (0x6 << 12) | (1 << 11);
            TIMx->CCER |= (1 << 12);
            break;
    }
}

/* ================= PWM INIT ================= */

void PWM_Init(PWM_Config_t* config)
{
    TIM_Typedef* TIMx = config->timer;
    uint32_t timerClock = 72000000; // Base system clock

    PWM_EnableTimerClock(TIMx);

    TIMx->CR1 = 0;
    TIMx->CNT = 0;

    // Choose prescaler/ARR dynamically to hit the requested frequency
    uint64_t totalTicks = (config->frequency > 0) ? (uint64_t)timerClock / config->frequency : 0;
    if (totalTicks < 1) totalTicks = 1; // Avoid zero

    uint32_t psc = (uint32_t)((totalTicks - 1) / 65536ULL); // Ensure ARR fits in 16 bits
    if (psc > 0xFFFF) psc = 0xFFFF;

    uint64_t arr64 = totalTicks / (psc + 1ULL);
    if (arr64 < 1) arr64 = 1;
    uint32_t arr = (uint32_t)(arr64 - 1ULL);
    if (arr > 0xFFFF) arr = 0xFFFF;

    TIMx->PSC = psc;
    TIMx->ARR = arr;

    PWM_ConfigureChannel(TIMx, config->channel);
    PWM_SetDutyCycle(TIMx, config->channel, config->dutyCycle);

    TIMx->CR1 |= (1 << 7);  // ARPE
    TIMx->EGR |= (1 << 0);  // UG

    if (TIMx == TIM1)
        TIMx->BDTR |= (1 << 15); // MOE
}

/* ================= PWM CONTROL ================= */

void PWM_SetDutyCycle(TIM_Typedef* TIMx, uint8_t channel, float duty)
{
    if (duty > 100.0f) duty = 100.0f;
    if (duty < 0.0f)   duty = 0.0f;

    uint32_t ccr = (uint32_t)((duty / 100.0f) * (TIMx->ARR + 1));

    switch (channel)
    {
        case 1: TIMx->CCR1 = ccr; break;
        case 2: TIMx->CCR2 = ccr; break;
        case 3: TIMx->CCR3 = ccr; break;
        case 4: TIMx->CCR4 = ccr; break;
    }
}

void PWM_SetFrequency(TIM_Typedef* TIMx, uint32_t freq)
{
    uint32_t timerClock = 72000000;
    uint32_t arr, psc;

    uint32_t oldARR = TIMx->ARR;
    float duty1 = (oldARR > 0) ? (100.0f * TIMx->CCR1 / (oldARR + 1)) : 0;
    float duty2 = (oldARR > 0) ? (100.0f * TIMx->CCR2 / (oldARR + 1)) : 0;
    float duty3 = (oldARR > 0) ? (100.0f * TIMx->CCR3 / (oldARR + 1)) : 0;
    float duty4 = (oldARR > 0) ? (100.0f * TIMx->CCR4 / (oldARR + 1)) : 0;

    uint64_t totalTicks = (freq > 0) ? (uint64_t)timerClock / freq : 0;
    if (totalTicks < 1) totalTicks = 1;

    psc = (uint32_t)((totalTicks - 1) / 65536ULL);
    if (psc > 0xFFFF) psc = 0xFFFF;

    uint64_t arr64 = totalTicks / (psc + 1ULL);
    if (arr64 < 1) arr64 = 1;
    arr = (uint32_t)(arr64 - 1ULL);
    if (arr > 0xFFFF) arr = 0xFFFF;

    TIMx->PSC = psc;
    TIMx->ARR = arr;

    TIMx->CCR1 = (uint32_t)((duty1 / 100.0f) * (arr + 1));
    TIMx->CCR2 = (uint32_t)((duty2 / 100.0f) * (arr + 1));
    TIMx->CCR3 = (uint32_t)((duty3 / 100.0f) * (arr + 1));
    TIMx->CCR4 = (uint32_t)((duty4 / 100.0f) * (arr + 1));

    TIMx->EGR |= (1 << 0);
}

void PWM_Start(TIM_Typedef* TIMx)
{
    TIMx->CR1 |= (1 << 0);
}

void PWM_Stop(TIM_Typedef* TIMx)
{
    TIMx->CR1 &= ~(1 << 0);
}

/* ================= INPUT CAPTURE ================= */

static void PWM_ConfigureCapture(TIM_Typedef* TIMx, uint8_t channel)
{
    switch (channel)
    {
        case 1:
            TIMx->CCMR1 &= ~(0xFF);              // Clear all bits
            TIMx->CCMR1 |= 0x1;                  // CC1S = 01: IC1 mapped to TI1
            TIMx->CCMR1 |= (0x3 << 4);           // IC1F = 0011: fCK/2, N=8 samples to filter glitches
            TIMx->CCER &= ~(0x2);                // CC1P = 0: Rising edge
            TIMx->CCER |= (1 << 0);              // CC1E = 1: Capture enabled
            break;
        case 2:
            TIMx->CCMR1 &= ~(0xFF << 8);
            TIMx->CCMR1 |= (0x1 << 8);           // CC2S = 01
            TIMx->CCMR1 |= (0x3 << 12);          // IC2F = 0011
            TIMx->CCER &= ~(0x2 << 4);
            TIMx->CCER |= (1 << 4);
            break;
        case 3:
            TIMx->CCMR2 &= ~(0xFF);
            TIMx->CCMR2 |= 0x1;                  // CC3S = 01
            TIMx->CCMR2 |= (0x3 << 4);           // IC3F = 0011
            TIMx->CCER &= ~(0x2 << 8);
            TIMx->CCER |= (1 << 8);
            break;
        case 4:
            TIMx->CCMR2 &= ~(0xFF << 8);
            TIMx->CCMR2 |= (0x1 << 8);           // CC4S = 01
            TIMx->CCMR2 |= (0x3 << 12);          // IC4F = 0011
            TIMx->CCER &= ~(0x2 << 12);
            TIMx->CCER |= (1 << 12);
            break;
    }
}

void PWM_Measure_Init(PWM_Measure_t* m)
{
    PWM_EnableTimerClock(m->timer);

    m->timer->CR1 = 0;          // Stop timer
    m->timer->CNT = 0;          // Reset counter
    m->timer->PSC = MEASURE_TIMER_PSC;
    m->timer->ARR = 0xFFFF;     // Max period for capture

    PWM_ConfigureCapture(m->timer, m->channel);

    m->hasFirstCapture = 0;
    m->frequency = 0;
    m->timeoutCounter = 0;
    m->lastCapture = 0;
    m->lastExtended = 0;
    m->prevCapture = 0;
    m->lastDiff = 0;
    m->captureReady = 0;
    m->overflowCount = 0;
    m->diffIndex = 0;
    m->diffCount = 0;
    m->diffSum = 0;
    for (uint8_t i = 0; i < PWM_MEASURE_AVG_WINDOW; i++) m->diffBuffer[i] = 0;

    // Clear any pending capture flags
    m->timer->SR = 0;

    // Enable update and capture interrupt for the selected channel
    uint16_t cc_flag = (1 << m->channel);
    m->timer->DIER |= cc_flag;
    m->timer->DIER |= 0x1; // UIE

    // Only TIM4 is used for measurement in this project
    activeMeasure = m;
    if (m->timer == TIM4) {
        NVIC->ICPR[0] = (1u << TIM4_IRQN);
        NVIC->ISER[0] |= (1u << TIM4_IRQN);
    }

    m->timer->CR1 |= (1 << 0);  // Enable timer
}

void PWM_Measure_Update(PWM_Measure_t* m)
{
    m->captureReady = 0; // clear flag; ISR sets when fresh data arrives

    if (++m->timeoutCounter > MEASURE_TIMEOUT_TICKS) {
        m->frequency = 0;
        m->hasFirstCapture = 0;
        m->lastDiff = 0;
        m->timeoutCounter = 0;
        m->overflowCount = 0;
        m->lastCapture = 0;
        m->lastExtended = 0;
        m->prevCapture = 0;
        m->diffIndex = 0;
        m->diffCount = 0;
        m->diffSum = 0;
        for (uint8_t i = 0; i < PWM_MEASURE_AVG_WINDOW; i++) m->diffBuffer[i] = 0;
    }
}

void PWM_Measure_Deinit(PWM_Measure_t* m)
{
    if (!m || !m->timer) return;

    uint16_t cc_flag = (1 << m->channel);
    m->timer->DIER &= ~cc_flag;
    m->timer->SR &= ~cc_flag;
    m->timer->DIER &= ~0x1; // UIE
    m->timer->CR1 &= ~(1 << 0);

    if (m->timer == TIM4) {
        NVIC->ICER[0] |= (1u << TIM4_IRQN);
        NVIC->ICPR[0] = (1u << TIM4_IRQN);
    }

    activeMeasure = 0;
}

uint32_t PWM_Measure_GetFrequency(PWM_Measure_t* m)
{
    return m->frequency;
}

// libopencm3 expects lowercase ISR names
void tim4_isr(void)
{
    PWM_Measure_t* m = activeMeasure;
    if (!m) return;

    uint16_t cc_flag = (1 << m->channel);

    if (m->timer->SR & 0x1) {
        // Update event (overflow)
        m->overflowCount++;
        m->timer->SR &= ~0x1;
    }

    if (m->timer->SR & cc_flag)
    {
        uint32_t cap;

        switch (m->channel)
        {
            case 1: cap = m->timer->CCR1; break;
            case 2: cap = m->timer->CCR2; break;
            case 3: cap = m->timer->CCR3; break;
            case 4: cap = m->timer->CCR4; break;
            default: return;
        }

        // Clear CCx interrupt flag
        m->timer->SR &= ~cc_flag;

        if (!m->hasFirstCapture)
        {
            m->lastCapture = cap;
            m->lastExtended = (m->overflowCount << 16) | cap;
            m->hasFirstCapture = 1;
            m->captureReady = 0;
            m->timeoutCounter = 0;
            return;
        }

        uint32_t prevCap = m->lastCapture;
        uint32_t prevExt = m->lastExtended;

        uint32_t extended = (m->overflowCount << 16) | cap;

        m->lastCapture = cap;
        m->lastExtended = extended;

        uint32_t diff = extended - prevExt;

        if (diff > 0)
        {
            m->prevCapture = prevCap;
            m->lastDiff = diff;
            // Moving average to reduce display flicker while keeping resolution
            if (m->diffCount < PWM_MEASURE_AVG_WINDOW) {
                m->diffSum += diff;
                m->diffBuffer[m->diffIndex++] = diff;
                m->diffCount++;
                if (m->diffIndex == PWM_MEASURE_AVG_WINDOW) m->diffIndex = 0;
            } else {
                m->diffSum -= m->diffBuffer[m->diffIndex];
                m->diffBuffer[m->diffIndex++] = diff;
                if (m->diffIndex == PWM_MEASURE_AVG_WINDOW) m->diffIndex = 0;
                m->diffSum += diff;
            }

            uint32_t avgDiff = (uint32_t)(m->diffSum / m->diffCount);
            if (avgDiff == 0) avgDiff = diff;
            m->frequency = MEASURE_TIMER_HZ / avgDiff;
            m->captureReady = 1;
        }

        m->timeoutCounter = 0;
    }
}