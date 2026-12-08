#include "stm32f1xx.h"
#include "User.h"
#include "PWM.h"
#include "DMA.h"
#include "ARGB.h"

uint16_t ledBits[DATA_BITS + RESET_BITS];

int main(void) {
	SystemClock_Config(); // now its making 72 MHz
	SysTick_Config(SystemCoreClock / 1000U);

	pwm_config_tim2_ch2(0, 89, 0); // TIM2 CH2 PWM Init

	fill_led_arr_bits(argbRedLimeBlue, ledBits);

	DMA_TIM2_CH2_Init(ledBits, DATA_BITS + RESET_BITS);
	PWM_Start();

	while (!(DMA1->ISR & DMA_ISR_TCIF7)) {}

	delay_ms(1);

	PWM_Stop();

	while(1) {
		// delay_ms(2000);
		// fill_led_arr_bits(argbFuchsiaRedYellowLimeBlue, ledBits);

		// DMA_TIM2_CH2_Init(ledBits, 1440);

		// PWM_Start();
		// while (!(DMA1->ISR & DMA_ISR_TCIF7)) {}
		// delay_ms(1);
		// PWM_Stop();


		// delay_ms(500);
		// led_shift(ledBits);

		// DMA_TIM2_CH2_Init(ledBits, 1440);

		// PWM_Start();
		// while (!(DMA1->ISR & DMA_ISR_TCIF7)) {}
		// delay_ms(1);
		// PWM_Stop();
	}
}
