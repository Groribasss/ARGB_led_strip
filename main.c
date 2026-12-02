#include "stm32f1xx.h"
#include "User.h"
#include "PWM.h"
#include "DMA.h"

#define LEDS 50
#define RESET_BITS 240
#define DATA_BITS (LEDS * 24)

static volatile uint32_t sysTick_ms = 0;

void SysTick_Handler(void)
{
    sysTick_ms++;
}

void delay_ms(uint32_t ms) {
	uint32_t ticks = sysTick_ms + ms;
	while (sysTick_ms < ticks) (void)0;
}

typedef uint8_t ARGB[3]; // 0 - Green, 1 - Red, 2 - Blue

typedef bool grbByte[8];

ARGB ledArrBytes[50] = {
	{255, 0, 0},
	{0, 255, 0},
	{0, 0, 255},
	{255, 0, 0},
	{0, 255, 0},
	{0, 0, 255},
	{255, 0, 0},
	{0, 255, 0},
	{0, 0, 255},
	{255, 0, 0},
	{0, 255, 0},
	{0, 0, 255},
	{255, 0, 0},
	{0, 255, 0},
	{0, 0, 255},
	{255, 0, 0},
	{0, 255, 0},
	{0, 0, 255},
	{255, 0, 0},
	{0, 255, 0},
	{0, 0, 255},
	{255, 0, 0},
	{0, 255, 0},
	{0, 0, 255},
	{255, 0, 0},
	{0, 255, 0},
	{0, 0, 255},
	{255, 0, 0},
	{0, 255, 0},
	{0, 0, 255},
	{255, 0, 0},
	{0, 255, 0},
	{0, 0, 255},
	{255, 0, 0},
	{0, 255, 0},
	{0, 0, 255},
	{255, 0, 0},
	{0, 255, 0},
	{0, 0, 255},
	{255, 0, 0},
	{0, 255, 0},
	{0, 0, 255},
	{255, 0, 0},
	{0, 255, 0},
	{0, 0, 255},
	{255, 0, 0},
	{0, 255, 0},
	{0, 0, 255},
	{255, 0, 0},
	{0, 255, 0}
};

uint16_t ledArrBits[DATA_BITS + RESET_BITS];

void byte_to_bits(uint8_t byte, uint16_t* res) {
	for (int i = 0; i < 8; i++) {
		uint8_t temp = byte & (1 << (7 - i));
		if (temp) res[i] = 50;
		else res[i] = 25;
	}
}

int main(void) {
	SystemClock_Config(); // now its making 72 MHz
	SysTick_Config(SystemCoreClock / 1000U);

	delay_ms(500);

	pwm_config_tim2_ch2(0, 89, 0); // TIM2 CH2 PWM Init

	for (int i = 0; i < 50; i++) {
		for (int j = 0; j < 3; j++) {
			byte_to_bits(ledArrBytes[i][j], &ledArrBits[(24 * i) + (8 * j)]);
		}
	}
	for (int i = DATA_BITS; i < RESET_BITS; i++) {
		ledArrBits[i] = 0;
	}

	DMA_TIM2_CH2_Init(ledArrBits, 1200);
	PWM_Start();
	delay_ms(500);
	PWM_Stop();

	while(1) {
		
	}
}
