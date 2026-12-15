#pragma once

#include "stm32f1xx.h"
#include <stdbool.h>

extern volatile uint32_t sysTick_ms;
extern volatile bool button_mode_change;
extern volatile uint32_t* periodT;
extern uint32_t random_state;

void SystemClock_Config(void);
void SysTick_Handler(void);
void delay_ms(uint32_t ms);
void button_Init(void);
bool period_timer(uint32_t *t, uint32_t now, uint32_t per);
uint32_t xorshift32(void);