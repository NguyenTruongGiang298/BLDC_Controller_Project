/**
 * @file ssd1306.c
 * @author Nguyên Trường Giang
 * @brief Define functions to use 1306 oled driver
 * @version 0.1
 * @date 2025-12-08
 *
 * @copyright Copyright (c) 2025
 *
 */
#include "ssd1306.h"
#include <string.h>
#include "stm32f4xx_hal.h"

/* I2C peripherial */
static I2C_HandleTypeDef *hi2c;

/* ScreenBuffer */
static uint8_t SSD1306_Buffer[SSD1306_PIXEL_PER_PAGE];

/* Screen object */
static SSD1306_t SSD1306;

/* Set current i2c Peripheral */
void set_I2C_Peripheral(I2C_HandleTypeDef *i2c)
{
    hi2c = i2c;
}

/* Send command */
static void ssd1306_Write_Command(uint8_t byte)
{
    HAL_I2C_Mem_Write(hi2c, SSD1306_I2C_ADDR, COMMAND_CONTROL_BYTE, 1, &byte, 1, HAL_MAX_DELAY);
}

/* Send data */
static void ssd1306_Write_Data(uint8_t* buffer, size_t buff_size)
{
    HAL_I2C_Mem_Write(hi2c, SSD1306_I2C_ADDR, DATA_CONTROL_BYTE, 1, buffer, buff_size, HAL_MAX_DELAY);
}

/* Set contrast */
void ssd1306_Set_Contrast(const uint8_t value)
{
    ssd1306_Write_Command(SET_CONTRAST_ADDR); /* Set contrast control register */
    ssd1306_Write_Command(value);
}

void ssd1306_Set_Display_On(const uint8_t on)
{
    if(on)
    {
        ssd1306_Write_Command(DISPLAY_ON);
        SSD1306.DisplayOn = 1;
    }
    else
    {
        ssd1306_Write_Command(DISPLAY_OFF);
        SSD1306.DisplayOn = 0;
    }
}

/* Position the cursor */
void ssd1306_Set_Cursor(uint8_t x, uint8_t y)
{
    SSD1306.X_Axis = x;
    SSD1306.Y_Axis = y;
}

/* Draw row y, column x*/
static void ssd1306_Draw_Pixel(uint8_t x, uint8_t y, SSD1306_Color_t color)
{
    if(x >= SSD1306_WIDTH || y >= SSD1306_HEIGHT)
    {
        return;
    }
    if(color == White)
    {
        SSD1306_Buffer[x + (y / 8)*SSD1306_WIDTH] |= 1<<(y % 8);
    }
    else
    {
        SSD1306_Buffer[x + (y / 8)*SSD1306_WIDTH] &=~(1<<(y % 8));
    }
}

void ssd1306_New_Line_Feed (SSD1306_Font_t Font)
{
    SSD1306.X_Axis = 0;
    SSD1306.Y_Axis += Font.height;
}

char ssd1306_Write_Char(char ch, SSD1306_Font_t Font, SSD1306_Color_t color)
{
    uint32_t line;
    SSD1306_Error_t res = SSD1306_ERROR;
    // Check if character is valid
    if (ch < 32 || ch > 126)
    {
        return res;
    }
    if (SSD1306_WIDTH < (SSD1306.X_Axis + Font.width) || SSD1306_HEIGHT < (SSD1306.Y_Axis + Font.height))
    {
        return res;
    }
    for(int i = 0; i < Font.height; i++)
    {
        line = Font.data[(ch - 32) * Font.height + i]; /* get 1 elements 16 bit*/
        for(int j = 0; j < Font.width; j++)
        {
            if((line << j) & 0x8000) /* 1000 0000 0000 0000 */
            {
                ssd1306_Draw_Pixel(SSD1306.X_Axis + j, SSD1306.Y_Axis + i, (SSD1306_Color_t) color);
            }
            else
            {
                ssd1306_Draw_Pixel(SSD1306.X_Axis + j, SSD1306.Y_Axis + i, (SSD1306_Color_t)!color);
            }
        }
    }
    SSD1306.X_Axis += Font.width; /* gap between 2 character */
    return ch;
}

char ssd1306_Write_String(char* str, SSD1306_Font_t Font, SSD1306_Color_t color)
{
    while (*str)
    {
        if (ssd1306_Write_Char(*str, Font, color) != *str) {
            return *str;
        }
        str++;
    }
    return *str;
}

void ssd1306_Fill(SSD1306_Color_t color)
{
    memset(SSD1306_Buffer, (color == Black) ? 0x00 : 0xFF, sizeof(SSD1306_Buffer));
}

/* Clear screenbuffer */
void ssd1306_Clear(void)
{
    memset(SSD1306_Buffer, 0x00, sizeof(SSD1306_Buffer));
}

/* Write the 8 page screenbuffer to the screen */
void ssd1306_Update_Screen(void)
{
    for(uint8_t i = 0; i < PAGES; i++)
    {
        ssd1306_Write_Command(0xB0 + i); /* page i */
        /* placed in SEG0 */
        ssd1306_Write_Command(0x00);
        ssd1306_Write_Command(0x10);
        ssd1306_Write_Data(&SSD1306_Buffer[SSD1306_WIDTH*i],SSD1306_WIDTH);
    }
}

/* Initialize SSD1306 */
void ssd1306_Init(void)
{
    /* Turn off to setup */
    ssd1306_Set_Display_On(0);

    /* Set Multiplex ratio(1 to 64/32) */
    ssd1306_Write_Command(MULTIPLEX_RATIO_ADDR);
    ssd1306_Write_Command(0x3F); 		         /* Multiplex ratio= 0x3F:00111111 = 64COM*/

    /* Set display offset */
    ssd1306_Write_Command(DISPLAY_OFFSET_ADDR);
    ssd1306_Write_Command(0x00); 		/* No offset */

    /* Set start line*/
    ssd1306_Write_Command(DISPLAY_START_LINE_ADDR);

    /* Set Segment re-map*/
    ssd1306_Write_Command(0xA0);

    /* Set COM Output Scan Direction */
    ssd1306_Write_Command(COM_OUTPUT_SCAN_DIR_ADDR);    /* Bottom To Top */

    /* Set COM pins hardware configuration */
    ssd1306_Write_Command(COM_PINS_HARDWARE_CONFIG_ADDR);
    ssd1306_Write_Command(0x02);			/* A4=0: Sequential COM pin configuration */
                                        /* A5=0: disable COM L-R remap */
    /* Set contrast */
    ssd1306_Set_Contrast(0x7F);          /* degree of contrast: 127/255 * 100uA */

    /* Set entire Display ON */
    ssd1306_Write_Command(ENTIRE_DISPLAY_ON_ADDR); 		/* 0xa4: Output follows RAM content */

    /* Set normal display */
    ssd1306_Write_Command(NORMAL_DISPLAY_ADDR);

    /* Set clock frequency + clock divide ratio*/
    ssd1306_Write_Command(DISPLAY_CLK_ADDR);//Set Display Clock Divide Ratio/ Oscillator Frequency
    ssd1306_Write_Command(0x80); 		/* Display Clock Divide Ratio D=1: 0000 */
                                        /* Oscillator Frequency Focs= 1000 */
    /*  Set pre-charge period */
    ssd1306_Write_Command(PRECHARGE_PERIOD_ADDR);
    ssd1306_Write_Command(0x22); 		/* Phase1=2 DCLK, Phase2= 2 DCLK */

    /* Set Vcomh Deselect level*/
    ssd1306_Write_Command(VCOMH_DESELECT_LEVEL);
    ssd1306_Write_Command(0x20); 		/* 0.77xVcc (RESET) */

    /* Address setting */
    ssd1306_Write_Command(MEMORY_ADDRESSING_MODE_ADDR); 		/* Set Memory Addressing Mode */
    ssd1306_Write_Command(0x02); 		                    /* Mode: Horizontal Addressing Mode */

    ssd1306_Write_Command(0xB0); 		/* B0 - B7, Set Page Start Address=0: PAGE 0 */
    ssd1306_Write_Command(0x00); 		/* 00h-0Fh, Set lower start column address= */
    ssd1306_Write_Command(0x10); 		/* 10h-1Fh, Set higher start column address */


    /* Enable charge pump */
    ssd1306_Write_Command(CHARGE_PUMP_SETTING_ADDR);
    ssd1306_Write_Command(0x14);

    /* Turn on */
    ssd1306_Set_Display_On(1);

    /* Clear screen */
    ssd1306_Clear();

    /* Set default values for screen object */
    SSD1306.X_Axis = 0;
    SSD1306.Y_Axis = 0;
    SSD1306.Initialized = 1;
}
