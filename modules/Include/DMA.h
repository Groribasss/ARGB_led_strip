#pragma once

#include "stm32f1xx.h"

// uint16_t DMA_PWM_buffer[] = {
//     1,
//     150,
//     300,
//     450,
//     599
// };

void DMA_TIM2_CH2_Init(uint16_t *DMA_PWM_buffer, uint16_t length);