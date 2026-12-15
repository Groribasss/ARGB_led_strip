#include "stm32f1xx.h"
#include "User.h"
#include "PWM.h"
#include "DMA.h"
#include "ARGB.h"

#include <stdbool.h>
#include <string.h>

uint16_t ledBitsFirst[DATA_BITS + RESET_BITS];
uint16_t ledBitsSecond[DATA_BITS + RESET_BITS];
volatile bool button_mode_change = false;
ARGB twinkleARGB[50];

uint16_t* workBuf = ledBitsFirst;
uint16_t* prepBuf = ledBitsSecond;
uint16_t* tempBuf;

void EXTI0_IRQHandler(void) {
	static uint32_t last_press_time = 0;
	if (EXTI->PR & EXTI_PR_PR0) {
		EXTI->PR = EXTI_PR_PR0;

		if (period_timer(&last_press_time, sysTick_ms, 50)) {
			button_mode_change = true;
		}
	}
}

void prep_frame_shift(uint16_t* dst, uint16_t* src) {
	memcpy(dst, src, sizeof(ledBitsFirst));
	led_shift(dst);
}

void prep_frame_twinkle(uint16_t* dst, uint16_t* src) {
	memcpy(dst, src, sizeof(ledBitsFirst));
	twinkle_update(twinkleARGB);
	fill_led_arr_bits(twinkleARGB, dst);
}

int main(void) {
	SystemClock_Config(); // now its making 72 MHz
	SysTick_Config(SystemCoreClock / 1000U);
	pwm_config_tim2_ch2(0, 89, 0); // TIM2 CH2 PWM Init
	button_Init();

	uint16_t* workBuf = ledBitsFirst;
	uint16_t* prepBuf = ledBitsSecond;
	uint16_t* tempBuf;
	uint8_t presetColorChoice = 1;

	//fill_led_arr_bits(argbCommetArray[0], prepBuf);
	fill_led_arr_bits(argbCommetArray[0], prepBuf);

	DMA_TIM2_CH2_Init(prepBuf, DATA_BITS + RESET_BITS);
	PWM_Start();

	//prep_frame_shift(workBuf, prepBuf);

	while (!(DMA1->ISR & DMA_ISR_TCIF7)) {}

	delay_ms(1);

	PWM_Stop();

	while(1) {
		// if (button_mode_change) {
		// 	if (presetColorChoice > 2) presetColorChoice = 0;
		// 	fill_led_arr_bits(argbCommetArray[presetColorChoice++], workBuf); 
		// 	button_mode_change = false;
		// }

		// delay_ms(80);

		// DMA_TIM2_CH2_Init(workBuf, 1440);

		// PWM_Start();

		// prep_frame_shift(prepBuf, workBuf);

		// while (!(DMA1->ISR & DMA_ISR_TCIF7)) {}
		// delay_ms(1);
		// PWM_Stop();

		// tempBuf = workBuf;
		// workBuf = prepBuf;
		// prepBuf = tempBuf;

		//TEST

		delay_ms(20);

		DMA_TIM2_CH2_Init(workBuf, 1440);

		PWM_Start();

		prep_frame_twinkle(prepBuf, workBuf);

		while (!(DMA1->ISR & DMA_ISR_TCIF7)) {}
		delay_ms(1);
		PWM_Stop();

		tempBuf = workBuf;
		workBuf = prepBuf;
		prepBuf = tempBuf;
	}
}
