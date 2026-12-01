//project.c

#include "project.h"
#include <stdio.h>
#include <string.h>

/* ===================== SYSTEM MODES ===================== */
typedef enum {
    MODE_MENU,
    MODE_PWM_GEN,
    MODE_PWM_MEASURE
} SystemMode_t;

static SystemMode_t currentMode = MODE_MENU;

/* ===================== PWM PRESETS ===================== */
typedef struct {
    uint32_t frequency;
    uint32_t dutyCycle;
    char name[20];
} PWM_Preset_t;

static PWM_Preset_t presets[] = {
    {1000, 25, "1kHz 25%"},
    {1000, 50, "1kHz 50%"},
    {1000, 75, "1kHz 75%"},
    {2000, 25, "2kHz 25%"},
    {2000, 50, "2kHz 50%"},
    {2000, 75, "2kHz 75%"},
    {5000, 25, "5kHz 25%"},
    {5000, 50, "5kHz 50%"},
    {5000, 75, "5kHz 75%"},
    {10000, 25, "10kHz 25%"},
    {10000, 50, "10kHz 50%"},
    {10000, 75, "10kHz 75%"},
    {15000, 25, "15kHz 25%"},
    {15000, 50, "15kHz 50%"},
    {15000, 75, "15kHz 75%"},
    {20000, 25, "20kHz 25%"},
    {20000, 50, "20kHz 50%"},
    {20000, 75, "20kHz 75%"}
};

static uint8_t selectedPreset = 0;
static const uint8_t totalPresets = sizeof(presets) / sizeof(PWM_Preset_t);

static uint32_t median3(uint32_t a, uint32_t b, uint32_t c)
{
    if ((a >= b && a <= c) || (a <= b && a >= c)) return a;
    if ((b >= a && b <= c) || (b <= a && b >= c)) return b;
    return c;
}

/* ===================== UART ===================== */
UART_st uart = {
    .TX_Pin = {EN_PORTA, 9},
    .RX_Pin = {EN_PORTA, 10},
    .BaudRate = 115200
};

/* ===================== PWM GENERATION ===================== */
PWM_Config_t pwmConfig = {
    .timer = TIM2,
    .channel = 1,
    .frequency = 2000,
    .dutyCycle = 50.0f
};

/* ===================== PWM MEASUREMENT ===================== */
PWM_Measure_t pwmMeasure = {
    .timer = TIM4,
    .channel = 1,
};

/* ===================== LCD ===================== */
LCD_st lcd = {
    .D7 = {EN_PORTB, 12},
    .D6 = {EN_PORTB, 13},
    .D5 = {EN_PORTB, 14},
    .D4 = {EN_PORTB, 15},
    .EN = {EN_PORTA, 8},
    .RS = {EN_PORTA, 11}
};

/* ===================== KEYPAD ===================== */
KEYPAD_st keypad = {
    .rowPins = {
        {EN_PORTA, 4},
        {EN_PORTA, 5},
        {EN_PORTA, 6},
        {EN_PORTA, 7}
    },
    .colPins = {
        {EN_PORTB, 11},
        {EN_PORTB, 10},
        {EN_PORTB, 1},
        {EN_PORTB, 0}
    }
};

/* ===================== LOCAL TIMERS ===================== */
static uint32_t uartTimerGen = 0;
static uint32_t uartTimerMeasure = 0;
static uint32_t lcdUpdateTimer = 0;
static uint32_t dispF1 = 0;
static uint32_t dispF2 = 0;
static uint32_t dispF3 = 0;
static uint32_t lastDisplayFreq = 0xFFFFFFFF;
static uint8_t lastDisplayHasSignal = 0xFF;
static uint8_t noSignalCount = 0;
static uint32_t lastGoodFreq = 0;

#define UART_GEN_INTERVAL   1000u  // ~1s at 1ms loop delay
#define UART_MEAS_INTERVAL    250u  // Target ~50-200ms depending on loop cost
#define LCD_MEAS_MIN_INTERVAL 200u  // minimum LCD refresh spacing to reduce flicker

/* ===================== UI FUNCTIONS ===================== */
static void ShowMenu(void)
{
    LCD_clear(lcd);
    LCD_setCursor(lcd, 0, 0);
    LCD_writeText(lcd, "0:Gen 1:Measure");
    LCD_setCursor(lcd, 1, 0);
    LCD_writeText(lcd, "#:Stop PWM");
}

static void ShowPresetMenu(void)
{
    char buffer[20];
    LCD_clear(lcd);
    LCD_setCursor(lcd, 0, 0);
    LCD_writeText(lcd, "Select Preset");
    LCD_setCursor(lcd, 1, 0);
    sprintf(buffer, "%d:%s", selectedPreset + 1, presets[selectedPreset].name);
    LCD_writeText(lcd, buffer);
}

static void ShowPWMGenMode(void)
{
    char buffer[20];
    LCD_clear(lcd);
    LCD_setCursor(lcd, 0, 0);
    LCD_writeText(lcd, "PWM GEN MODE");
    LCD_setCursor(lcd, 1, 0);
    sprintf(buffer, "%luHz %lu%%",
            pwmConfig.frequency,
            (uint32_t)pwmConfig.dutyCycle);
    LCD_writeText(lcd, buffer);
}

static void SendPWMGenUART(uint8_t initial)
{
    char buf[64];
    if (initial) UART_SendString(uart, "\r\nPWM Generator Mode\r\n");
    sprintf(buf, "Frequency: %lu Hz\r\n", pwmConfig.frequency);
    UART_SendString(uart, buf);
    sprintf(buf, "Duty Cycle: %lu%%\r\n", (uint32_t)pwmConfig.dutyCycle);
    UART_SendString(uart, buf);
}

static void SendPWMMeasureUART(uint32_t freq, uint8_t initial)
{
    char buf[64];
    if (initial) UART_SendString(uart, "\r\nPWM Measurement Mode\r\n");
    if (freq) sprintf(buf, "Measured Frequency: %lu Hz\r\n", freq);
    else strcpy(buf, "Measured Frequency: No Signal\r\n");
    UART_SendString(uart, buf);
}

/* ===================== INIT ===================== */
void APP_Init(void)
{
    RCC_Config_72MHz();

    RCC->RCC_APB2ENR |= (1 << 0);   // AFIO
    AFIO->MAPR &= ~(0x7 << 24);
    AFIO->MAPR |=  (0x2 << 24);    // Disable JTAG, keep SWD
    AFIO->MAPR &= ~(0x3 << 12);    // TIM3 no remap

    UART_Init(uart);
    LCD_init(lcd);
    KEYPAD_init(keypad);

    // TIM2_CH1 output on PA0 (PWM generation)
    ST_PORT_PIN pwmOut = {EN_PORTA, 0};
    CONF_GPIO(pwmOut, (ST_PORT_PIN_CONF){OUTPUT, ALT_FUNC_PUSH, OUT_SPEED_50MHZ});

    // TIM4_CH1 input on PB6 (PWM measurement) - No conflict with keypad!
    // **IMPORTANT: Connect PA0 to PB6 with a jumper wire to measure the generated PWM!**
    ST_PORT_PIN pwmIn = {EN_PORTB, 6};
    CONF_GPIO(pwmIn, (ST_PORT_PIN_CONF){INPUT, INPUT_PULLDOWN, 0});

    LCD_clear(lcd);
    LCD_writeText(lcd, "PWM System Ready");
    UART_SendString(uart, "System Initialized\r\n");

    delay_1Second(1);
}

/* ===================== MAIN LOOP ===================== */
void APP_Loop(void)
{
    char key = KEYPAD_getKey(keypad);

    if (key)
    {
        while (KEYPAD_getKey(keypad)); // wait release

        switch (currentMode)
        {
        case MODE_MENU:
            if (key == '0') {
                currentMode = MODE_PWM_GEN;
                uartTimerGen = 0;
                SendPWMGenUART(1);
                ShowPresetMenu();
            }
            else if (key == '1') {
                currentMode = MODE_PWM_MEASURE;
                uartTimerMeasure = 0;
                PWM_Measure_Init(&pwmMeasure);
                delay_1milliSecond(10);  // Give timer time to stabilize
                uint32_t freq = PWM_Measure_GetFrequency(&pwmMeasure);
                SendPWMMeasureUART(freq, 1);
                LCD_clear(lcd);
                LCD_writeText(lcd, "PWM MEASURE");
            }
            else if (key == '#') {
                // Stop PWM from menu
                PWM_Stop(pwmConfig.timer);
                LCD_clear(lcd);
                LCD_writeText(lcd, "PWM Stopped");
                delay_1Second(1);
                ShowMenu();
            }
            break;

        case MODE_PWM_GEN:
            if (key == '0') {
                selectedPreset = (selectedPreset + 1) % totalPresets;
                ShowPresetMenu();
            }
            else if (key == '1') {
                selectedPreset = (selectedPreset == 0) ? totalPresets - 1 : selectedPreset - 1;
                ShowPresetMenu();
            }
            else if (key == '2') {
                pwmConfig.frequency = presets[selectedPreset].frequency;
                pwmConfig.dutyCycle = presets[selectedPreset].dutyCycle;
                PWM_Init(&pwmConfig);
                PWM_Start(pwmConfig.timer);
                ShowPWMGenMode();
            }
            else if (key == '3') {
                // Keep PWM running when returning to menu
                currentMode = MODE_MENU;
                ShowMenu();
            }
            else if (key == '#') {
                // Press '#' to stop PWM completely
                PWM_Stop(pwmConfig.timer);
                currentMode = MODE_MENU;
                ShowMenu();
            }
            break;

        case MODE_PWM_MEASURE:
            if (key == '3') {
                PWM_Measure_Deinit(&pwmMeasure);
                currentMode = MODE_MENU;
                ShowMenu();
            }
            break;
        }
    }

    /* ===== PWM GEN UART ===== */
    if (currentMode == MODE_PWM_GEN && ++uartTimerGen >= UART_GEN_INTERVAL) {
        SendPWMGenUART(0);
        uartTimerGen = 0;
    }

    /* ===== PWM MEASURE ===== */
    if (currentMode == MODE_PWM_MEASURE) {
        PWM_Measure_Update(&pwmMeasure);
        lcdUpdateTimer++;

        uint32_t freq = PWM_Measure_GetFrequency(&pwmMeasure);
        uint8_t hasSignal = (freq != 0);

        if (!hasSignal) {
            // Debounce no-signal: require 2 consecutive zeros before declaring
            if (noSignalCount < 2) noSignalCount++;
            if (noSignalCount >= 2) {
                dispF1 = dispF2 = dispF3 = 0;
                lastGoodFreq = 0;
                lastDisplayFreq = 0xFFFFFFFF;
            }
        } else {
            noSignalCount = 0;
            lastGoodFreq = freq;

            if (dispF1 == 0 && dispF2 == 0 && dispF3 == 0) {
                dispF1 = dispF2 = dispF3 = freq;
            } else {
                dispF1 = dispF2;
                dispF2 = dispF3;
                dispF3 = freq;
            }
        }

        uint8_t displayHasSignal = (noSignalCount < 2);
        uint32_t filteredFreq = (displayHasSignal) ? median3(dispF1, dispF2, dispF3) : 0;
        if (displayHasSignal && filteredFreq == 0 && lastGoodFreq != 0) {
            // Avoid flashing 0 Hz; hold last known good value
            filteredFreq = lastGoodFreq;
        }

        uint8_t needUpdate = (displayHasSignal != lastDisplayHasSignal);
        if (!needUpdate && lastDisplayFreq != 0xFFFFFFFF) {
            uint32_t diff = (filteredFreq > lastDisplayFreq) ? (filteredFreq - lastDisplayFreq) : (lastDisplayFreq - filteredFreq);
            if (diff > 10u) needUpdate = 1; // narrower hysteresis per request
        } else {
            needUpdate = 1;
        }

        if (needUpdate && lcdUpdateTimer >= LCD_MEAS_MIN_INTERVAL) {
            char buf[17];
            if (displayHasSignal) {
                int n = sprintf(buf, "Freq:%lu Hz", filteredFreq);
                if (n < 0) n = 0;
                for (; n < 16; n++) buf[n] = ' ';
                buf[16] = '\0';
            } else {
                strcpy(buf, "No Signal       ");
            }

            LCD_setCursor(lcd, 1, 0);
            LCD_writeText(lcd, buf);
            lastDisplayFreq = filteredFreq;
            lastDisplayHasSignal = displayHasSignal;
            lcdUpdateTimer = 0;
        }

        if (++uartTimerMeasure >= UART_MEAS_INTERVAL) {
            SendPWMMeasureUART(freq, 0);
            uartTimerMeasure = 0;
        }
    }

    // Pace loop at ~1 kHz so UART periodic prints align to ~1s
    delay_1milliSecond(1);
    
}

/* ===================== START ===================== */
void APP_Start(void)
{
    APP_Init();
    ShowMenu();
    while (1) APP_Loop();
}