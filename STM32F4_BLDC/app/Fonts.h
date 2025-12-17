/**
 * @file Fonts.h
 * @author Nguyễn Trường Giang
 * @brief Declare somes Fonts Template to use on Oled
 * @version 0.1
 * @date 2025-12-12
 *
 * @copyright Copyright (c) 2025
 *
 */
#ifndef FONTS_H
#define FONTS_H

#include "ssd1306.h"


#ifdef SSD1306_INCLUDE_FONT_7x10
extern const SSD1306_Font_t Font_7x10;
#endif

#ifdef SSD1306_INCLUDE_FONT_11x18
extern const SSD1306_Font_t Font_11x18;
#endif

#endif

