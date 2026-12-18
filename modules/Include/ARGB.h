#pragma once

#include "stm32f1xx.h"
#include <stdbool.h>
#include <string.h>
#include <math.h>
#include <stdint.h>

#define LEDS 50
#define RESET_BITS 240
#define DATA_BITS (LEDS * 24)
#define TWINKLE_BRIGHTNESS_INCREASE_RATE		20

#define PI 3.14159265f

typedef uint8_t ARGB[3];	// 0 - Green, 1 - Red, 2 - Blue
typedef uint8_t grbByte[8];

typedef struct {
	uint8_t brightness;
	bool direction;
	uint8_t peak;
	double col_green;
	double col_red;
	double col_blue;
}twinkleStruct;
extern twinkleStruct twinkle[LEDS];
typedef enum {
	GREEN, RED, BLUE, COLOR_PRIOR_COUNT
}colorPrior;


// Формат: {G, R, B}

// Main colors
#define black       {0,   0,   0}
#define gray        {128, 128, 128}
#define silver      {192, 192, 192}
#define white       {255, 255, 255}

#define fuchsia     {0,   255, 255}
#define purple      {0,   128, 128}
#define red         {0,   255, 0}
#define maroon      {0,   128, 0}

#define yellow      {255, 255, 0}
#define olive       {128, 128, 0}
#define lime        {255, 0,   0}
#define green       {128, 0,   0}

#define aqua        {255, 0,   255}
#define teal        {128, 0,   128}
#define blue        {0,   0,   255}
#define navy        {0,   0,   128}

// Own
#define khaki               	{230, 240, 140}
#define light_yellow        	{180, 255, 30}
#define orange_dark       		{140, 255, 0}
#define orange_light      		{75,  215, 0}
#define orange            		{42, 180, 0}
#define red_orange				{20, 140, 0}
#define red_warm          		{7, 100, 0}
#define red_pure				{0, 65, 0}
#define red_dark				{0, 35, 0}
#define red_end					{0, 14, 0}

#define white_ice				{245, 220, 255}
#define blue_light				{210, 110, 255}
#define blue_sky_light			{170, 30, 245}
#define blue_pure				{125, 0, 225}
#define azure_saturated			{85, 0, 195}
#define blue_navy				{50, 0, 160}
#define navy_light				{25, 0, 120}
#define navy_deep				{10, 0, 80}
#define navy_dark				{0, 0, 45}
#define navy_end				{0, 0, 18}

#define white_neon				{180, 255, 240}
#define pink_light				{80, 255, 210}
#define fuxia_saturated			{20, 235, 190}
#define crimson					{0, 195, 180}
#define purple_red				{0, 145, 170}
#define purple_light			{0, 100, 155}
#define prple					{0, 65, 130}
#define purple_dark				{0, 38, 95}
#define indigo					{0, 18, 55}
#define purple_end				{0, 8, 25}

#define white_mint				{255, 210, 230}
#define turquoise_light			{255, 90, 160}
#define turquoise_green_light	{240, 20, 110}
#define emerald_turquoise		{215, 0, 70}
#define emerald_saturated		{180, 0, 40}
#define green_light				{140, 0, 18}
#define green_pure				{180, 0, 5}
#define green_grass				{65, 0, 0}
#define green_dark				{35, 0, 0}
#define green_end				{14, 0, 0}


extern ARGB argbRedLimeBlue[50];
extern ARGB argbFuchsiaRedYellowLimeBlue[50];
extern ARGB argbCometFire[50];
extern ARGB argbCometIce[50];
extern ARGB argbCometNeon[50];
extern ARGB argbCometEmerald[50];
extern ARGB argbAurora[50];

extern ARGB *argbCommetArray[4];

void fill_led_arr_bits(const ARGB* ledArrBytes, uint16_t* ledArrBits);
void led_shift(uint16_t *ledArrBits);
void twinkle_update(ARGB leds[LEDS], colorPrior pri);
void aurora_update(ARGB argb[LEDS], uint32_t time);
