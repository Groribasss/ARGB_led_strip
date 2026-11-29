#include "DMA.h"

void DMA_TIM2_CH2_Init() {
    RCC->AHBENR |= RCC_AHBENR_DMA1EN;

    TIM2->CR1 &= ~TIM_CR1_CEN;
    TIM2->DIER &= ~TIM_DIER_UDE;

    DMA1_Channel2->CCR &= ~DMA_CCR_EN;

    DMA1->IFCR &= ~(DMA_IFCR_CGIF2 | DMA_IFCR_CTCIF2 | DMA_IFCR_CHTIF2 | DMA_IFCR_CTEIF2);

    DMA1_Channel2->CCR |= DMA_CCR_TCIE | DMA_CCR_DIR | DMA_CCR_CIRC | DMA_CCR_MINC | DMA_CCR_PSIZE_0 | DMA_CCR_MSIZE_0 | DMA_CCR_PL_0 | DMA_CCR_PL_1;

    TIM2->CCMR1 |= TIM_CCMR1_OC2PE;
    TIM2->CR1 |= TIM_CR1_ARPE;

    DMA1_Channel2->CPAR = (uint32_t)&TIM2->CCR2;
    DMA1_Channel2->CMAR = (uint32_t)DMA_PWM_buffer;
    DMA1_Channel2->CNDTR = sizeof(DMA_PWM_buffer) / sizeof(DMA_PWM_buffer[0]);

    TIM2->EGR |= TIM_EGR_UG;
    TIM2->SR = 0;
    TIM2->DIER = TIM_DIER_UDE;

    DMA1_Channel2->CCR |= DMA_CCR_EN;
}