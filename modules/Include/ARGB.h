#pragma once

#include "stm32f1xx.h"
#include <string.h>

#define LEDS 50
#define RESET_BITS 240
#define DATA_BITS (LEDS * 24)

typedef uint8_t ARGB[3];	// 0 - Green, 1 - Red, 2 - Blue
typedef uint8_t grbByte[8];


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


// Red tones
#define indian_red       {92,  205, 92}
#define light_coral      {128, 240, 128}
#define salmon            {128, 250, 114}
#define dark_salmon       {150, 233, 122}
#define light_salmon      {160, 255, 122}
#define fire_brick        {34,  178, 34}



// Pink tones
#define pink              {192, 255, 203}
#define light_pink        {153, 255, 238}
#define hot_pink          {105, 255, 180}
#define deep_pink         {20,  255, 147}
#define medium_violet_red {21,  199, 133}
#define pale_violet_red   {112, 219, 147}


// Orange tones
#define coral             {127, 255, 80}
#define tomato            {99,  255, 71}
#define dark_orange       {140, 255, 0}


// Yellow tones
#define gold                  {215, 255, 0}
#define lemon_chiffon          {250, 255, 205}
#define light_goldenrod_yellow {250, 250, 210}
#define papaya_whip            {239, 255, 213}
#define moccasin               {228, 255, 181}
#define peach_puff             {218, 255, 185}
#define pale_goldenrod         {232, 238, 170}
#define khaki                  {230, 240, 140}
#define dark_khaki             {183, 189, 107}


// Purple tones
#define lavender          {230, 230, 250}
#define thistle           {191, 216, 216}
#define plum              {160, 221, 221}
#define violet            {130, 238, 238}
#define orchid            {112, 218, 214}
#define medium_orchid     {85,  186, 211}
#define medium_purple     {112, 147, 219}
#define blue_violet       {43,  138, 226}
#define dark_violet       {0,   148, 211}
#define dark_orchid       {50,  153, 204}
#define dark_magenta      {0,   139, 139}
#define indigo            {0,   75,  130}
#define slate_blue        {90,  106, 205}
#define dark_slate_blue   {61,  72,  139}


// Brown tones
#define cornsilk          {248, 255, 220}
#define blanched_almond   {235, 255, 205}
#define bisque            {228, 255, 196}
#define navajo_white      {222, 255, 173}
#define wheat             {222, 245, 179}
#define burly_wood        {184, 222, 135}
#define tan               {180, 210, 140}
#define rosy_brown        {143, 188, 143}
#define sandy_brown       {164, 244, 96}
#define goldenrod         {165, 218, 32}
#define dark_goldenrod    {134, 184, 11}
#define peru              {133, 205, 63}
#define chocolate         {105, 210, 30}
#define saddle_brown      {69,  139, 19}
#define sienna            {82,  160, 45}
#define brown             {42,  165, 42}


// Green tones
#define green_yellow      {255, 173, 47}
#define chartreuse        {255, 127, 0}
#define lawn_green        {252, 124, 0}
#define lime_green        {205, 50,  50}
#define pale_green        {251, 152, 152}
#define light_green       {238, 144, 144}
#define medium_spring_green {250, 0, 154}
#define spring_green      {255, 0,   127}
#define medium_sea_green  {179, 60,  113}
#define sea_green         {139, 46,  87}
#define forest_green      {139, 34,  34}
#define dark_green        {100, 0,   0}
#define yellow_green      {205, 154, 50}
#define olive_drab        {142, 107, 35}
#define dark_olive_green  {107, 85,  47}
#define medium_aquamarine {205, 102, 170}
#define dark_sea_green    {188, 143, 143}
#define light_sea_green   {178, 32,  170}
#define dark_cyan         {139, 0,   139}


// Blue / cyan tones
#define cyan              {255, 0,   255}
#define light_cyan        {255, 224, 255}
#define pale_turquoise    {238, 175, 238}
#define aquamarine        {255, 127, 212}
#define turquoise         {224, 64,  208}
#define medium_turquoise  {209, 72,  204}
#define dark_turquoise    {206, 0,   209}
#define cadet_blue        {158, 95,  160}
#define steel_blue        {130, 70,  180}
#define light_steel_blue  {196, 176, 222}
#define powder_blue       {224, 176, 230}
#define light_blue        {216, 173, 230}
#define sky_blue           {206, 135, 235}
#define light_sky_blue     {218, 135, 250}
#define deep_sky_blue      {191, 0,   255}
#define dodger_blue        {144, 30,  255}
#define cornflower_blue    {149, 100, 237}
#define medium_slate_blue  {104, 123, 238}
#define royal_blue         {105, 65,  225}
#define medium_blue        {0,   0,   205}
#define dark_blue          {0,   0,   139}
#define midnight_blue      {25,  25,  112}

// Own
#define crimson				{0, 212, 255}
#define light_yellow        {180, 255, 30}
#define orange_red        	{75,  215, 0}
#define orange            	{42, 180, 0}
#define red_orange			{20, 140, 0}
#define red_warm          	{7, 100, 0}
#define red_pure			{0, 65, 0}
#define red_dark			{0, 35, 0}
#define red_end				{0, 14, 0}


extern ARGB argbRedLimeBlue[50];
extern ARGB argbFuchsiaRedYellowLimeBlue[50];
extern ARGB argbCometFire[50];
extern ARGB argbCometNeon[50];

void fill_led_arr_bits(const ARGB* ledArrBytes, uint16_t* ledArrBits);
void led_shift(uint16_t *ledArrBits);
