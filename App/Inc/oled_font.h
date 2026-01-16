#ifndef __OLED_FONT_H_
#define __OLED_FONT_H_

#include "stdint.h"

typedef struct
{
    uint8_t Index[3];
    uint8_t Data[32];
} OLED_Character_t;

extern const uint8_t oled_font_6x8[][6];
extern const uint8_t oled_font_7x12[][14];
extern const uint8_t oled_font_8x16[][16];

//extern const uint8_t oled_font_ipa_7x12[][14];

extern const OLED_Character_t oled_Cfont_12x12[];
extern const OLED_Character_t oled_Cfont_16x16[];

extern const uint8_t image_clock_time[11][100];

extern const uint8_t image_music_pre[];
extern const uint8_t image_music_next[];
extern const uint8_t image_music_pause[];
extern const uint8_t image_music_resume[];
extern const uint8_t image_music_order[];
extern const uint8_t image_music_volume[];
extern const uint8_t image_music_collect[];
extern const uint8_t image_battery[];
extern const uint8_t image_battery_charge[];
extern const uint8_t image_menu_back[];
extern const uint8_t image_menu_back2[];

#endif
