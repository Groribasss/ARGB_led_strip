#include "stm32f1xx.h"
#include "User.h"
#include "PWM.h"
#include "DMA.h"

int main(void) {
	SystemClock_Config(); // now its making 12 MHz
	pwm_config_tim2(); // TIM2 CH2 PWM Init
	DMA_TIM2_CH2_Init();
	PWM_Start();

	while(1) {

	}
}
