/**
 * @file ssd1309.h
 * @author Nguyễn Trường Giang
 * @brief Declare functions to use Driver Oled SSD1309
 * @version 0.1
 * @date 2025-12-12
 *
 * @copyright Copyright (c) 2025
 *
 */
#ifndef SSD1309_H
#define SSD1309_H

#include <stdio.h>
#include <stdint.h>
#include "stm32f1xx_hal.h"

#define SSD1309_I2C_ADDR                  (0x3C << 1)
#define DATA_CONTROL_BYTE                 (0x40)
#define COMMAND_CONTROL_BYTE              (0x00)

#define DISPLAY_ON                        (0xAF)
#define DISPLAY_OFF                       (0xAE)
#define MULTIPLEX_RATIO_ADDR              (0xA8)
#define DISPLAY_OFFSET_ADDR               (0xD3)
#define DISPLAY_START_LINE_ADDR           (0x40)
#define SEGMENT_RE_MAP_ADDR               (0xA0)
#define COM_OUTPUT_SCAN_DIR_ADDR          (0xC0)
#define COM_PINS_HARDWARE_CONFIG_ADDR     (0xC0)
#define SET_CONTRAST_ADDR                 (0x81)
#define ENTIRE_DISPLAY_ON_ADDR            (0xA4)
#define ENTIRE_DISPLAY_ON_FORCE_ADDR      (0xA5) /* white screen */
#define NORMAL_DISPLAY_ADDR               (0xA6)
#define DISPLAY_CLK_ADDR                  (0xD5)
#define PRECHARGE_PERIOD_ADDR             (0xD9)
#define VCOMH_DESELECT_LEVEL              (0xDB)
#define CHARGE_PUMP_SETTING_ADDR          (0x8D)
#define MEMORY_ADDRESSING_MODE_ADDR       (0x20)
#define SCREEN_TEST_ADDR                  (0xA5)
#define CLOCK_DRIVER_SSD1309_ADDR         (0xFD)
#define SET_GPIO_ADDR                     (0xDC)

/* SSD1309 OLED height in pixels */
#define SSD1309_HEIGHT          64

/* SSD1309 width in pixels */
#define SSD1309_WIDTH           128

#define PAGES 8

/* Buffer for 1 Page */
#define SSD1309_PIXEL_PER_PAGE   SSD1309_WIDTH * SSD1309_HEIGHT/8

/* Font */
#define SSD1309_INCLUDE_FONT_7x10
#define SSD1309_INCLUDE_FONT_11x18
typedef struct {
	const uint8_t 	width;                /* Font width in pixels */
	const uint8_t 	height;               /* Font height in pixels */
	const uint16_t 	*const data;          /* Pointer to font data array */
    const uint8_t 	*const char_width;    /* Proportional character width in pixels */
} SSD1309_Font_t;

typedef struct {
    uint16_t 	X_Axis;
    uint16_t 	Y_Axis;
    uint8_t 	Initialized;
    uint8_t 	DisplayOn;
} SSD1309_t;

/* Enumeration for screen colors */
typedef enum {
    Black = 0,
    White
}SSD1309_Color_t;

/* Check error */
typedef enum {
    SSD1309_OK = 0x00,
    SSD1309_ERROR = 0x01  /* Generic error */
} SSD1309_Error_t;

/* Fill in white or black */
void SSD1309_Fill(SSD1309_Color_t color);

/* Set current i2c PeripheraL */
void set_I2C_Peripheral(I2C_HandleTypeDef *i2c);

/* Set contrast */
void SSD1309_Set_Contrast(const uint8_t value);

/* Turn on Screen */
void SSD1309_Set_Display_On(const uint8_t on);

/* Position the cursor */
void SSD1309_Set_Cursor(uint8_t x, uint8_t y);

/* Line Feed */
void SSD1309_New_Line_Feed (SSD1309_Font_t Font);

/* Write a Char */
char SSD1309_Write_Char(char ch, SSD1309_Font_t Font, SSD1309_Color_t color);

/* Write a string */
char SSD1309_Write_String(char* str, SSD1309_Font_t Font, SSD1309_Color_t color);

/* Clear Screen */
void SSD1309_Clear(void);

/* Write the screenbuffer with changed to the screen */
void SSD1309_Update_Screen(void);

/* Initialize SSD1309 */
void SSD1309_Init(void);




#endif
