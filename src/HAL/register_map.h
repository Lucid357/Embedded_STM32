//register_map.h

#ifndef _REGISTER_MAP_H
#define _REGISTER_MAP_H

// Register map definitions go here

#define PERIPH_BASE       0x40000000UL 
#define CORE_PERIPH_BASE  0xE0000000UL

/*#define SYSTICK_OFFSET    (0x10)
#define SYSTICK_BASE      (CORE_PERIPH_BASE + SYSTICK_OFFSET)*/

//added code
#define SCS_OFFSET         0x0000E000UL
#define SYSTICK_OFFSET     0x00000010UL

#define SYSTICK_BASE  (CORE_PERIPH_BASE + SCS_OFFSET + SYSTICK_OFFSET)
//end added code

#define NVIC_OFFSET        0x0000E100UL
#define NVIC_BASE          (CORE_PERIPH_BASE + NVIC_OFFSET)

#define GPIO_A_OFFSET      (0x10800UL)
#define GPIO_A_BASE        (PERIPH_BASE + GPIO_A_OFFSET)

#define GPIO_B_OFFSET      (0x10C00UL)
#define GPIO_B_BASE        (PERIPH_BASE + GPIO_B_OFFSET)

#define GPIO_C_OFFSET      (0x11000UL)
#define GPIO_C_BASE        (PERIPH_BASE + GPIO_C_OFFSET)

#define GPIO_D_OFFSET      (0x11400UL)
#define GPIO_D_BASE        (PERIPH_BASE + GPIO_D_OFFSET)

#define RCC_OFFSET         (0x21000UL)
#define RCC_BASE           (PERIPH_BASE + RCC_OFFSET)

#define ADC_OFFSET         (0x12400UL)
#define ADC_BASE           (PERIPH_BASE + ADC_OFFSET)

#define AFIO_OFFSET        (0x10000UL)
#define AFIO_BASE          (PERIPH_BASE + AFIO_OFFSET)

#define USART1_OFFSET      (0x13800UL)
#define USART1_BASE        (PERIPH_BASE + USART1_OFFSET)

#define USART2_OFFSET      (0x4400UL)
#define USART2_BASE        (PERIPH_BASE + USART2_OFFSET)

#define USART3_OFFSET      (0x4800UL)
#define USART3_BASE        (PERIPH_BASE + USART3_OFFSET)

#define TIM1_OFFSET        (0x12C00UL)
#define TIM1_BASE          (PERIPH_BASE + TIM1_OFFSET)

#define TIM2_OFFSET        (0x0000UL)
#define TIM2_BASE          (PERIPH_BASE + TIM2_OFFSET)

#define TIM3_OFFSET        (0x0400UL)
#define TIM3_BASE          (PERIPH_BASE + TIM3_OFFSET)

#define TIM4_OFFSET        (0x0800UL)
#define TIM4_BASE          (PERIPH_BASE + TIM4_OFFSET)

#endif // _REGISTER_MAP_H