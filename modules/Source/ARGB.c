#include "ARGB.h"

ARGB argbRedLimeBlue[50] = {
	red,	lime,	blue,	red,	lime,
	blue,	red,	lime,	blue,	red,
	lime,	blue,	red,	lime,	blue,
	red,	lime,	blue,	red,	lime,
	blue,	red,	lime,	blue,	red,
	lime,	blue,	red,	lime,	blue,
	red,	lime,	blue,	red,	lime,
	blue,	red,	lime,	blue,	red,
	lime,	blue,	red,	lime,	blue,
	red,	lime,	blue,	red,	lime
};

ARGB argbFuchsiaRedYellowLimeBlue[50] = {
	fuchsia, red, yellow, lime, blue,
	fuchsia, red, yellow, lime, blue,
	fuchsia, red, yellow, lime, blue,
	fuchsia, red, yellow, lime, blue,
	fuchsia, red, yellow, lime, blue,
	fuchsia, red, yellow, lime, blue,
	fuchsia, red, yellow, lime, blue,
	fuchsia, red, yellow, lime, blue,
	fuchsia, red, yellow, lime, blue,
	fuchsia, red, yellow, lime, blue
};

ARGB argbCometFire[50] = {
	/*khaki, */light_yellow, orange_dark, orange_light, orange,
	red_orange, red_warm, red_pure, red_dark, red_end,
};

ARGB argbCometIce[50] = {
	/*white_ice, */blue_light, blue_sky_light, blue_pure, azure_saturated,
	blue_navy, navy_light, navy_deep, navy_dark, navy_end,
};

ARGB argbCometNeon[50] = {
	/*white_neon, */pink_light, fuxia_saturated, crimson, purple_red,
	purple_light, prple, purple_dark, indigo, purple_end,
};

ARGB argbCometEmerald[50] = {
	/*white_mint, */turquoise_light, turquoise_green_light, emerald_turquoise, emerald_saturated,
	green_light, green_pure, green_grass, green_dark, green_end,
};

static void byte_to_bits(uint8_t byte, uint16_t* res) {
	for (int i = 0; i < 8; i++) {
		uint8_t temp = byte & (1 << (7 - i));
		if (temp) res[i] = 50;
		else res[i] = 25;
	}
}

void fill_led_arr_bits(const ARGB* ledArrBytes, uint16_t* ledArrBits) {
	for (int i = 0; i < 50; i++) {
		for (int j = 0; j < 3; j++) {
			byte_to_bits(ledArrBytes[i][j], &ledArrBits[(24 * i) + (8 * j)]);
		}
	}

	for (int i = DATA_BITS; i < (DATA_BITS + RESET_BITS); i++) {
		ledArrBits[i] = 0;
	}
}

void led_shift(uint16_t *ledArrBits) {
	uint16_t tempFut[24];
	uint16_t tempPrev[24];

	memcpy(tempPrev, &ledArrBits[1 * 24], 48);
	memcpy(&ledArrBits[1 * 24], &ledArrBits[0 * 24], 48);

	for (int i = 2; i < LEDS; i += 2) {
		memcpy(tempFut, &ledArrBits[(i + 1) * 24], 48);
		memcpy(&ledArrBits[(i + 1) * 24], &ledArrBits[i * 24], 48);
		memcpy(&ledArrBits[i * 24], tempPrev, 48);
		memcpy(tempPrev, tempFut, 48);
	}

	memcpy(&ledArrBits[0 * 24], tempPrev, 48);
}
