#include "ARGB.h"
#include "User.h"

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

static const uint8_t argb_aurora_palette[4][3] =
{
    {180, 0,   20},   // Green
    {100, 0,  180},   // Cyan
    { 20, 20, 180},   // Blue
    { 10, 100, 150}    // Purple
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

ARGB *argbCommetArray[4] = {
	argbCometFire, argbCometIce, argbCometNeon, argbCometEmerald
};

//Twinkle
twinkleStruct twinkle[LEDS];

void twinkle_update(ARGB leds[LEDS], colorPrior pri) {
	for (int i = 0; i < LEDS; i++) {
		if (twinkle[i].brightness == 0) {
			if (xorshift32() % 500 == 0) {
				twinkle[i].peak = 100U + (xorshift32() % 136);
				twinkle[i].brightness += 24U;
				twinkle[i].direction = true;
				twinkle[i].col_green = (pri == GREEN) ? 10.0 : (double)(xorshift32() % 4);
				twinkle[i].col_red = (pri == RED) ? 10.0 : (double)(xorshift32() % 4);
				twinkle[i].col_blue = (pri == BLUE) ? 10.0 : (double)(xorshift32() % 4);
			}
		}
		else {
			uint8_t next = (twinkle[i].direction) ? (twinkle[i].brightness + 24U) : (twinkle[i].brightness - 3U);
			if (next >= twinkle[i].peak) {twinkle[i].brightness = twinkle[i].peak; twinkle[i].direction = false;}
			else if (twinkle[i].brightness <= 6U) twinkle[i].brightness = 0;
			else twinkle[i].brightness = next;
		}
		leds[i][0] = (uint8_t)((double)twinkle[i].brightness * (twinkle[i].col_green * 0.1));
		leds[i][1] = (uint8_t)((double)twinkle[i].brightness * (twinkle[i].col_red * 0.1));
		leds[i][2] = (uint8_t)((double)twinkle[i].brightness * (twinkle[i].col_blue * 0.1));
	}
}

static uint8_t lerp8(uint8_t low, uint8_t high, uint8_t proportion) {
	return low + (high - low) * proportion / 255;
}

static void aurora_get_color(uint16_t position, uint8_t *color)
{
    uint8_t segment = position / 256;
    uint8_t share = share % 256;
    for (int i = 0; i < 3; i++) {
    	color[i] = lerp8(argb_aurora_palette[segment][i], argb_aurora_palette[segment + 1][i], share);
    }
}

void aurora_update(ARGB argb[LEDS], uint32_t time) {
	for (int i = 0; i < LEDS; i++) {
		float x = (float)i;
		float w1, w2, w3;
		w1 = sinf(x * 0.23f - time * 0.025f);
		w1 = (w1 < 0) ? 0 : w1;
		w1 *= w1;
		w2 = sinf(x * 0.32f - time * 0.018f + 1.5f);
		w2 = (w2 < 0) ? 0 : w2;
		w2 *= w2;
		w3 = sinf(x * 0.12f - time * 0.012f + 3.0f);
		w3 = (w3 < 0) ? 0 : w3;
		w3 *= w3;

		float waveSum = 0.55 * w1 + 0.30 * w2 + 0.15  * w3;
		waveSum = 0.08 + 0.92 * waveSum;
		uint8_t brightness = (uint8_t)(waveSum * 255.0);

		uint16_t colorFrame = (i * 12U + time * 2U) % 768;
		uint8_t color[3];
		aurora_get_color(colorFrame, color);

		argb[i][0] = ((uint16_t)color[0] * brightness) / 255U;
		argb[i][1] = ((uint16_t)color[1] * brightness) / 255U;
		argb[i][2] = ((uint16_t)color[2] * brightness) / 255U;
	}
}
