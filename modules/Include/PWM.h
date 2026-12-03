#pragma once

#include "stm32f1xx.h"

void pwm_config_tim2_ch2(uint16_t psc, uint16_t arr, uint16_t ccr);
void PWM_Start(void);
void PWM_Stop(void);
