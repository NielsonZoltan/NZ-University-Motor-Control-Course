#include "stm32l4xx.h"

#define DEAD_TIME_DTG 8U

/* Call once after the generated clock setup. TIM1 must have a 16 MHz clock. */
static void complementary_pwm_start(void)
{
    RCC->AHB2ENR |= RCC_AHB2ENR_GPIOAEN;
    (void)RCC->AHB2ENR;  /* Allow the peripheral clock enable to take effect. */
    RCC->APB2ENR |= RCC_APB2ENR_TIM1EN;
    (void)RCC->APB2ENR;
    RCC->APB2RSTR |= RCC_APB2RSTR_TIM1RST;
    RCC->APB2RSTR &= ~RCC_APB2RSTR_TIM1RST;

    /* PA7/A6 is CH1N. PA8/D9 is CH1. Both use AF1, push-pull. */
    GPIOA->AFR[0] = (GPIOA->AFR[0] & ~GPIO_AFRL_AFSEL7) | GPIO_AFRL_AFSEL7_0;
    GPIOA->AFR[1] = (GPIOA->AFR[1] & ~GPIO_AFRH_AFSEL8) | GPIO_AFRH_AFSEL8_0;
    GPIOA->OTYPER &= ~(GPIO_OTYPER_OT7 | GPIO_OTYPER_OT8);
    GPIOA->PUPDR &= ~(GPIO_PUPDR_PUPD7 | GPIO_PUPDR_PUPD8);
    GPIOA->OSPEEDR = (GPIOA->OSPEEDR & ~(GPIO_OSPEEDR_OSPEED7 | GPIO_OSPEEDR_OSPEED8))
                   | GPIO_OSPEEDR_OSPEED7_0 | GPIO_OSPEEDR_OSPEED8_0;
    GPIOA->MODER = (GPIOA->MODER & ~(GPIO_MODER_MODE7 | GPIO_MODER_MODE8))
                 | GPIO_MODER_MODE7_1 | GPIO_MODER_MODE8_1;

    /* Edge-aligned up-counting, CKD = 00, with ARR and CCR1 preloaded. */
    TIM1->CR1 = TIM_CR1_ARPE;
    TIM1->PSC = 0U;
    TIM1->ARR = 799U;  /* 16 MHz / 800 = 20 kHz. */
    TIM1->CCR1 = 240U; /* 240 / 800 = 30% internal reference duty. */
    TIM1->CCMR1 = TIM_CCMR1_OC1M_2 | TIM_CCMR1_OC1M_1 | TIM_CCMR1_OC1PE;
    TIM1->EGR = TIM_EGR_UG; /* Load PSC, ARR and CCR1 before enabling outputs. */
    TIM1->SR = 0U;

    /* PWM mode 1 drives both active-high outputs from the same compare. */
    TIM1->CCER = TIM_CCER_CC1E | TIM_CCER_CC1NE;
    TIM1->BDTR = TIM_BDTR_MOE | DEAD_TIME_DTG; /* One DTG step is 62.5 ns. */
    TIM1->CR1 |= TIM_CR1_CEN;
}
