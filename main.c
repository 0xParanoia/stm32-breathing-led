#include <stdint.h>

#define RCC_AHB1ENR   (*(volatile uint32_t *)0x40023830U)
#define RCC_APB1ENR   (*(volatile uint32_t *)0x40023840U)

#define GPIOA_MODER   (*(volatile uint32_t *)0x40020000U)
#define GPIOA_AFRL    (*(volatile uint32_t *)0x40020020U)

#define TIM2_CR1      (*(volatile uint32_t *)0x40000000U)
#define TIM2_PSC      (*(volatile uint32_t *)0x40000028U)
#define TIM2_ARR      (*(volatile uint32_t *)0x4000002CU)
#define TIM2_CCR1     (*(volatile uint32_t *)0x40000034U)
#define TIM2_CCMR1    (*(volatile uint32_t *)0x40000018U)
#define TIM2_CCER     (*(volatile uint32_t *)0x40000020U)
#define TIM2_EGR      (*(volatile uint32_t *)0x40000014U)

#define STK_CTRL      (*(volatile uint32_t *)0xE000E010U)
#define STK_LOAD      (*(volatile uint32_t *)0xE000E014U)
#define STK_VAL       (*(volatile uint32_t *)0xE000E018U)

extern uint32_t _sbss;
extern uint32_t _ebss;

volatile uint32_t counter = 0;

void zero_bss(void)
{
    uint32_t *dest = &_sbss;
    while (dest < &_ebss) {
        *dest++ = 0;
    }
}

void Reset_Handler(void)
{
    zero_bss();

    RCC_AHB1ENR |= (1U << 0);
    (void)RCC_AHB1ENR;

    RCC_APB1ENR |= (1U << 0);
    (void)RCC_APB1ENR;

    GPIOA_MODER &= ~(3U << (5U * 2U));
    GPIOA_MODER |=  (2U << (5U * 2U));

    GPIOA_AFRL &=  ~(0xFU << 20U);
    GPIOA_AFRL |=   (1U << 20U);

    TIM2_PSC  = 15U;
    TIM2_ARR  = 999U;
    TIM2_CCR1 = 0U;

    TIM2_CCMR1 &= ~(0x7U << 0x4U);
    TIM2_CCMR1 |= (0x6U << 0x4U);
    TIM2_CCMR1 |= (0x1U << 0x3U);
    TIM2_CCER  |= 0x1U;

    TIM2_CR1 |= (0x1U << 0x7U);
    TIM2_EGR |= 0x1U;

    TIM2_CR1 |= 0x1U;

    STK_LOAD = 15999U;
    STK_VAL  = 0;

    STK_CTRL |= 0x1U | (0x1U << 0x1U) | (0x1U << 0x2U);

    uint32_t last_time = 0;
    uint32_t bright_lvl = 0;
    int change_direction  = 1;
    
    while (1) {
        if ((counter - last_time) >= 2) {
            last_time = counter;
            bright_lvl += change_direction;

            if (bright_lvl == 999)
                change_direction = -1;
            if (bright_lvl == 0)
                change_direction = 1;

            TIM2_CCR1 = (bright_lvl * bright_lvl) / 999U;

        }
        __asm__ __volatile__("wfi" :::"memory");
    }
}

void SysTick_Handler(void)
{
    counter++;   
}

__attribute__((section(".isr_vector")))
uint32_t * const vector_table[] = {
    (uint32_t *)0x20020000U,
    (uint32_t *)Reset_Handler,
    (uint32_t *)0, 
    (uint32_t *)0, 
    (uint32_t *)0, 
    (uint32_t *)0, 
    (uint32_t *)0, 
    (uint32_t *)0, 
    (uint32_t *)0, 
    (uint32_t *)0, 
    (uint32_t *)0, 
    (uint32_t *)0, 
    (uint32_t *)0, 
    (uint32_t *)0, 
    (uint32_t *)0,
    (uint32_t *)SysTick_Handler
};
