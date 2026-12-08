#include "DMA.h"

void DMA_TIM2_CH2_Init(uint16_t *DMA_PWM_buffer, uint16_t length) {
    RCC->AHBENR |= RCC_AHBENR_DMA1EN;

    TIM2->CR1 &= ~TIM_CR1_CEN;
    TIM2->CCER &= ~TIM_CCER_CC2E;
    TIM2->DIER &= ~(TIM_DIER_UDE | TIM_DIER_CC2DE);

    GPIOA->CRL &= ~(GPIO_CRL_MODE1 | GPIO_CRL_CNF1);
    GPIOA->CRL |= GPIO_CRL_MODE1_1;

    GPIOA->BRR = (1U << 1);

    DMA1_Channel7->CCR &= ~DMA_CCR_EN;

    while (DMA1_Channel7->CCR & DMA_CCR_EN) {}

    DMA1->IFCR = DMA_IFCR_CGIF7;

    TIM2->CCMR1 |= TIM_CCMR1_OC2PE;
    TIM2->CR1 |= TIM_CR1_ARPE;

    TIM2->CCR2 = DMA_PWM_buffer[0];

    TIM2->EGR |= TIM_EGR_UG;
    TIM2->SR = 0;
    TIM2->CNT = TIM2->ARR;

    DMA1_Channel7->CPAR = (uint32_t)&TIM2->CCR2;
    DMA1_Channel7->CMAR = (uint32_t)&DMA_PWM_buffer[1];
    DMA1_Channel7->CNDTR = length - 1U;

    DMA1_Channel7->CCR = DMA_CCR_DIR | DMA_CCR_MINC | DMA_CCR_PSIZE_0 | DMA_CCR_MSIZE_0 | DMA_CCR_PL_0 | DMA_CCR_PL_1;

    TIM2->DIER = TIM_DIER_CC2DE;

    GPIOA->CRL &= ~(GPIO_CRL_MODE1 | GPIO_CRL_CNF1);
    GPIOA->CRL |= GPIO_CRL_MODE1_0 | GPIO_CRL_CNF1_1;

    TIM2->CCER |= TIM_CCER_CC2E;

    DMA1_Channel7->CCR |= DMA_CCR_EN;
}
