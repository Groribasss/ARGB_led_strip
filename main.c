#include "stm32f1xx.h"
#include "User.h"
#include "PWM.h"
#include "DMA.h"
#include "ARGB.h"

#include <stdbool.h>
#include <string.h>

typedef enum {
	COMET, 
	TWINKLE,
	AURORA,
	ARGB_MODE_COUNT
}ARGBMode;
uint8_t ARGB_mode_delay[(uint8_t)ARGB_MODE_COUNT] = {80, 20, 40};

uint16_t ledBitsFirst[DATA_BITS + RESET_BITS];
uint16_t ledBitsSecond[DATA_BITS + RESET_BITS];
volatile bool button_mode_change = false;
volatile uint32_t last_hold_time = 0;
volatile uint32_t btn_press_time = 0;

ARGB twinkleARGB[50];
ARGB auroraARGB[50];

uint16_t* workBuf = ledBitsFirst;
uint16_t* prepBuf = ledBitsSecond;
uint16_t* tempBuf;

void EXTI0_IRQHandler(void) {
	static uint32_t last_press_time = 0;
	if (EXTI->PR & EXTI_PR_PR0) {
		EXTI->PR = EXTI_PR_PR0;

		if (period_timer(&last_press_time, sysTick_ms, 50)) {
			button_mode_change = true;
			last_hold_time = sysTick_ms;
		}
	}
}

void prep_frame_shift(uint16_t* dst, uint16_t* src) {
	memcpy(dst, src, sizeof(ledBitsFirst));
	led_shift(dst);
}

void prep_frame_twinkle(uint16_t* dst, uint16_t* src, colorPrior pri) {
	memcpy(dst, src, sizeof(ledBitsFirst));
	twinkle_update(twinkleARGB, pri);
	fill_led_arr_bits(twinkleARGB, dst);
}

void prep_frame_aurora(uint16_t* dst, uint16_t* src, uint32_t auroraTime) {
	memcpy(dst, src, sizeof(ledBitsFirst));
	aurora_update(auroraARGB, auroraTime);
	fill_led_arr_bits(auroraARGB, dst);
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
	uint8_t delayValue = 40;
	colorPrior colPri = GREEN;
	ARGBMode mode = AURORA;
	bool button_hold = false;
	uint32_t auroraFrame = 0;

	fill_led_arr_bits(auroraARGB, prepBuf);

	DMA_TIM2_CH2_Init(prepBuf, DATA_BITS + RESET_BITS);
	PWM_Start();

	while (!(DMA1->ISR & DMA_ISR_TCIF7)) {}

	delay_ms(1);

	PWM_Stop();

	while(1) {
		if (button_mode_change) {
			switch(mode) {
			case COMET:
				if (presetColorChoice > 2) presetColorChoice = 0;
				fill_led_arr_bits(argbCommetArray[presetColorChoice], workBuf);
				presetColorChoice++;
				prep_frame_shift(prepBuf, workBuf);
				break;
			case TWINKLE:
				if (colPri >= BLUE) colPri = GREEN;
				else colPri++;
				prep_frame_twinkle(prepBuf, workBuf, colPri);
				break;
			case AURORA:
				if (presetColorChoice > 2) presetColorChoice = 0;
				prep_frame_shift(prepBuf, workBuf);
				break;
			case ARGB_MODE_COUNT:
				if (presetColorChoice > 2) presetColorChoice = 0;
				prep_frame_shift(prepBuf, workBuf);
				break;
		}
			button_mode_change = false;
			button_hold = false;
		}
		if ((GPIOA->IDR & GPIO_IDR_IDR0) == 0) {
			if (!button_hold && (sysTick_ms - last_hold_time >= 1500)) {
				button_hold = true;
				if ((mode + 1) >= ARGB_MODE_COUNT) mode = COMET;
				else mode++;
				delayValue = ARGB_mode_delay[(uint8_t)mode];
				switch(mode) {
					case COMET:
						fill_led_arr_bits(argbCommetArray[presetColorChoice], workBuf);
						break;
					case TWINKLE:
						prep_frame_twinkle(prepBuf, workBuf, colPri);
						fill_led_arr_bits(argbCommetArray[presetColorChoice], workBuf);
						break;
					case AURORA:
						fill_led_arr_bits(argbCommetArray[presetColorChoice], workBuf);
						break;
					case ARGB_MODE_COUNT:
						fill_led_arr_bits(argbCommetArray[presetColorChoice], workBuf);
						prep_frame_shift(prepBuf, workBuf);
						break;
				}
			}
		}

		delay_ms(delayValue);

		DMA_TIM2_CH2_Init(workBuf, 1440);

		PWM_Start();
		switch(mode) {
			case COMET:
				prep_frame_shift(prepBuf, workBuf);
				break;
			case TWINKLE:
				prep_frame_twinkle(prepBuf, workBuf, colPri);
				break;
			case AURORA:
				prep_frame_aurora(prepBuf, workBuf, auroraFrame);
				break;
			case ARGB_MODE_COUNT:
				prep_frame_shift(prepBuf, workBuf);
				break;
		}

		while (!(DMA1->ISR & DMA_ISR_TCIF7)) {}
		delay_ms(1);
		PWM_Stop();

		tempBuf = workBuf;
		workBuf = prepBuf;
		prepBuf = tempBuf;
	}
}
