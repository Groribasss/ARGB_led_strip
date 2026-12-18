#include "User.h"

volatile uint32_t sysTick_ms = 0;

volatile uint32_t* periodT = 0;

uint32_t random_state = 0xA341316CU;

void SystemClock_Config() {
	RCC->CR |= RCC_CR_HSEON;
	while (!(RCC->CR & RCC_CR_HSERDY));

	FLASH->ACR &= ~(FLASH_ACR_LATENCY  | FLASH_ACR_PRFTBE);
	FLASH->ACR |= FLASH_ACR_LATENCY_1 | FLASH_ACR_PRFTBE;

	RCC->CFGR &= ~(RCC_CFGR_HPRE | RCC_CFGR_PPRE1 | RCC_CFGR_PPRE2);
	RCC->CFGR |= RCC_CFGR_HPRE_DIV1 | RCC_CFGR_PPRE1_DIV2 | RCC_CFGR_PPRE2_DIV1;

	RCC->CFGR &= ~(RCC_CFGR_PLLXTPRE | RCC_CFGR_PLLMULL);
	RCC->CFGR |= RCC_CFGR_PLLMULL9 | RCC_CFGR_PLLSRC;

	RCC->CR |= RCC_CR_PLLON;
	while (!(RCC->CR & RCC_CR_PLLRDY));

	RCC->CFGR |= RCC_CFGR_SW_PLL;
	while ((RCC->CFGR & RCC_CFGR_SWS) != RCC_CFGR_SWS_PLL);

	SystemCoreClockUpdate();
}

void SysTick_Handler(void) {
    sysTick_ms++;
}

void delay_ms(uint32_t ms) {
	uint32_t ticks = sysTick_ms + ms;
	while (sysTick_ms < ticks) (void)0;
}

void button_Init() {
	RCC->APB2ENR |= RCC_APB2ENR_IOPAEN | RCC_APB2ENR_AFIOEN;
	GPIOA->CRL &= ~(GPIO_CRL_MODE0 | GPIO_CRL_CNF0);
	GPIOA->CRL |= GPIO_CRL_CNF0_1;
	GPIOA->ODR |= GPIO_ODR_ODR0;

	AFIO->EXTICR[0] &= ~AFIO_EXTICR1_EXTI0;

	EXTI->FTSR |= EXTI_FTSR_TR0;
	EXTI->RTSR &= EXTI_RTSR_TR0;
	EXTI->PR = EXTI_PR_PR0;
	EXTI->IMR |= EXTI_IMR_MR0;

	NVIC_SetPriority(EXTI0_IRQn, 2);
	NVIC_EnableIRQ(EXTI0_IRQn);
}

bool period_timer(uint32_t *t, uint32_t now, uint32_t per, bool first_state) {
	if (now + per < *t) *t = 0;
	if (*t == 0) {*t = now + per; return first_state;}
	if (now < *t) return false;
	*t = (now > *t + per) ? (now + per) : *t + per;
	return true;
}

uint32_t xorshift32() {
	random_state ^= random_state << 13;
	random_state ^= random_state >> 17;
	random_state ^= random_state << 5;
	return random_state;
}
