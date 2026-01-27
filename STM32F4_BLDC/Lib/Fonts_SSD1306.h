/**
 * @file Fonts_SSD1306.h
 * @author Nguy?n Tru?ng Giang
 * @brief Declare different font sizes for SSD1306 Driver
 * @version 0.1
 * @date 2025-12-07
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

