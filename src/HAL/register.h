//register.h

#ifndef _REGISTER_H_
#define _REGISTER_H_

#include "register_map.h"
#include "../Common/bitop.h"

typedef struct {
    __IO uint32_t GPIO_CRL;
    __IO uint32_t GPIO_CRH;
    __IO uint32_t GPIO_IDR;
    __IO uint32_t GPIO_ODR;
    __IO uint32_t GPIO_BSRR;
    __IO uint32_t GPIO_BRR;
    __IO uint32_t GPIO_LCKR;
} GPIO_Typedef;

typedef struct {
    __IO uint32_t RCC_CR;
    __IO uint32_t RCC_CFGR;
    __IO uint32_t RCC_CIR;
    __IO uint32_t RCC_APB2RSTR;
    __IO uint32_t RCC_APB1RSTR;
    __IO uint32_t RCC_AHBENR;
    __IO uint32_t RCC_APB2ENR;
    __IO uint32_t RCC_APB1ENR;
    __IO uint32_t RCC_BDCR;
    __IO uint32_t RCC_CSR;
    __IO uint32_t RCC_AHBSTR;
    __IO uint32_t RCC_CFGR2;
} RCC_Typedef;

typedef struct
{
    __IO uint32_t STK_CTRL;  
    __IO uint32_t STK_LOAD;
    __IO uint32_t STK_VAL;
    __IO uint32_t STK_CALIB;
} SYSTICK_Typedef;

typedef struct
{
    __IO uint32_t ISER[2];
    uint32_t RESERVED0[30];
    __IO uint32_t ICER[2];
    uint32_t RESERVED1[30];
    __IO uint32_t ISPR[2];
    uint32_t RESERVED2[30];
    __IO uint32_t ICPR[2];
    uint32_t RESERVED3[30];
    __IO uint32_t IABR[2];
    uint32_t RESERVED4[62];
    __IO uint8_t IP[240];
    uint32_t RESERVED5[644];
    __IO uint32_t STIR;
} NVIC_Typedef;

// AFIO Register Definition Structure
typedef struct
{
    __IO uint32_t EVCR;
    __IO uint32_t MAPR;
    __IO uint32_t EXTICR[4];
    uint32_t RESERVED0;
    __IO uint32_t MAPR2;
} AFIO_Typedef;

// ADC Register Definition Structure
typedef struct
{
    __IO uint32_t ADC_SR;      // Status register
    __IO uint32_t ADC_CR1;     // Control register 1
    __IO uint32_t ADC_CR2;     // Control register 2
    __IO uint32_t ADC_SMPR1;   // Sample time register 1
    __IO uint32_t ADC_SMPR2;   // Sample time register 2
    __IO uint32_t ADC_JOFR1;   // Injected channel data offset register 1
    __IO uint32_t ADC_JOFR2;   // Injected channel data offset register 2
    __IO uint32_t ADC_JOFR3;   // Injected channel data offset register 3
    __IO uint32_t ADC_JOFR4;   // Injected channel data offset register 4
    __IO uint32_t ADC_HTR;     // Watchdog high threshold register
    __IO uint32_t ADC_LTR;     // Watchdog low threshold register
    __IO uint32_t ADC_SQR1;    // Regular sequence register 1
    __IO uint32_t ADC_SQR2;    // Regular sequence register 2
    __IO uint32_t ADC_SQR3;    // Regular sequence register 3
    __IO uint32_t ADC_JSQR;    // Injected sequence register
    __IO uint32_t ADC_JDR1;    // Injected data register 1
    __IO uint32_t ADC_JDR2;    // Injected data register 2
    __IO uint32_t ADC_JDR3;    // Injected data register 3
    __IO uint32_t ADC_JDR4;    // Injected data register 4
    __IO uint32_t ADC_DR;      // Regular data register
} ADC_Typedef;

// USART Register Definition Structure
typedef struct
{
    __IO uint32_t SR;    // Status register
    __IO uint32_t DR;    // Data register
    __IO uint32_t BRR;   // Baud rate register
    __IO uint32_t CR1;   // Control register 1
    __IO uint32_t CR2;   // Control register 2
    __IO uint32_t CR3;   // Control register 3
    __IO uint32_t GTPR;  // Guard time and prescaler register
} USART_Typedef;

// Timer Register Definition Structure
typedef struct
{
    __IO uint32_t CR1;   // Control register 1
    __IO uint32_t CR2;   // Control register 2
    __IO uint32_t SMCR;  // Slave mode control register
    __IO uint32_t DIER;  // DMA/Interrupt enable register
    __IO uint32_t SR;    // Status register
    __IO uint32_t EGR;   // Event generation register
    __IO uint32_t CCMR1; // Capture/Compare mode register 1
    __IO uint32_t CCMR2; // Capture/Compare mode register 2
    __IO uint32_t CCER;  // Capture/Compare enable register
    __IO uint32_t CNT;   // Counter
    __IO uint32_t PSC;   // Prescaler
    __IO uint32_t ARR;   // Auto-reload register
    __IO uint32_t RCR;   // Repetition counter register (TIM1 only)
    __IO uint32_t CCR1;  // Capture/Compare register 1
    __IO uint32_t CCR2;  // Capture/Compare register 2
    __IO uint32_t CCR3;  // Capture/Compare register 3
    __IO uint32_t CCR4;  // Capture/Compare register 4
    __IO uint32_t BDTR;  // Break and dead-time register (TIM1 only)
    __IO uint32_t DCR;   // DMA control register
    __IO uint32_t DMAR;  // DMA address for full transfer
} TIM_Typedef;

//-------------------------------- Peripheral Declarations ------------------------------//

#define PORTA   ((GPIO_Typedef *) GPIO_A_BASE)
#define PORTB   ((GPIO_Typedef *) GPIO_B_BASE)      
#define PORTC   ((GPIO_Typedef *) GPIO_C_BASE)
#define PORTD   ((GPIO_Typedef *) GPIO_D_BASE)

#define RCC     ((RCC_Typedef *) RCC_BASE)

#define SYSTICK ((SYSTICK_Typedef *) SYSTICK_BASE)
#define NVIC ((NVIC_Typedef *) NVIC_BASE)

#define AFIO ((AFIO_Typedef *) AFIO_BASE)

#define ADC1 ((ADC_Typedef *) ADC_BASE)

#define USART1 ((USART_Typedef *) USART1_BASE)
#define USART2 ((USART_Typedef *) USART2_BASE)
#define USART3 ((USART_Typedef *) USART3_BASE)

#define TIM1 ((TIM_Typedef *) TIM1_BASE)
#define TIM2 ((TIM_Typedef *) TIM2_BASE)
#define TIM3 ((TIM_Typedef *) TIM3_BASE)
#define TIM4 ((TIM_Typedef *) TIM4_BASE)

#endif /* _REGISTER_H_ */