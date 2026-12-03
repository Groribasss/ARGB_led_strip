#pragma once

#include "stm32f1xx.h"

extern volatile uint32_t sysTick_ms;

void SystemClock_Config(void);
void SysTick_Handler(void);
void delay_ms(uint32_t ms);
