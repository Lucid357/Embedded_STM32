# Embedded_STM32

Embedded C firmware for the STM32F103C8 ("Blue Pill"): a layered driver stack (HAL → Middleware → App) and a keypad-controlled **PWM function generator + frequency meter**.

## Main project: PWM generator + frequency meter
Code: [`src/App/project.c`](src/App/project.c)

The device is controlled with a 4x4 keypad and a 16x2 LCD menu, and has two modes:

- **PWM generator:** outputs a PWM signal on PA0 (TIM2 channel 1). Pick one of 18 presets: 1, 2, 5, 10, 15 or 20 kHz, each at 25%, 50% or 75% duty cycle.
- **PWM measurement:** measures the frequency of a PWM signal on PB6 (TIM4 channel 1) and shows it on the LCD. Connect PA0 to PB6 with a jumper wire to measure the generated signal.

Status is also sent over UART at 115200 baud: the frequency and duty cycle in generator mode, and the measured frequency in measurement mode.

The measured value is filtered before it is displayed: a 3-sample median filter, a debounce before "No Signal" is shown, a 10 Hz change threshold, and a limited LCD refresh rate to avoid flicker.

### Controls
| Screen | Key | Action |
| --- | --- | --- |
| Main menu | `0` | Open PWM generator |
| Main menu | `1` | Open PWM measurement |
| Main menu | `#` | Stop the PWM output |
| Generator | `0` / `1` | Next / previous preset |
| Generator | `2` | Apply the selected preset and start the output |
| Generator | `3` | Back to menu (PWM keeps running) |
| Generator | `#` | Stop PWM and go back to menu |
| Measurement | `3` | Back to menu |

## Hardware
- STM32F103C8 board and ST-Link programmer
- 16x2 character LCD (4-bit mode) and 4x4 matrix keypad
- Jumper wire (PA0 to PB6) for the measurement mode
- Optional: USB-to-serial adapter to read the UART output

| Function | Pins |
| --- | --- |
| PWM output (TIM2 CH1) | PA0 |
| PWM input (TIM4 CH1) | PB6 |
| UART TX / RX | PA9 / PA10 |
| LCD D4, D5, D6, D7 | PB15, PB14, PB13, PB12 |
| LCD RS / EN | PA11 / PA8 |
| Keypad rows | PA4, PA5, PA6, PA7 |
| Keypad columns | PB11, PB10, PB1, PB0 |

## Code structure
```
src/
├── App/          main project (project.c) plus exercises
├── Middleware/   ADC, PWM, UART, LCD, keypad, buzzer, LED, seven-segment drivers
├── HAL/          GPIO, RCC (72 MHz clock setup) and SysTick drivers, peripheral register definitions
└── Common/       bit-manipulation helpers
```

## Build and flash
Requires VS Code with the PlatformIO extension.
1. Open this folder in VS Code and connect the board through an ST-Link.
2. Run **PlatformIO: Upload**.

`platformio.ini` selects the `genericSTM32F103C8` board, the `libopencm3` framework and ST-Link upload. The practice exercises (`assignment*.c`, `assignment1*.c`, `assignment2*.c`, `class8.c`) are excluded from the build through `build_src_filter`.
