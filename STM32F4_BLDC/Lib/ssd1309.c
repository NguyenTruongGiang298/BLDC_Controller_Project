/**
 * @file ssd1309.c
 * @author Nguyễn Trường Giang
 * @brief Define functions to use Driver Oled SSD1309
 * @version 0.1
 * @date 2025-12-12
 * @copyright Copyright (c) 2025
 *
 */
#include "ssd1309.h"
#include <string.h>
#include "stm32f4xx_hal.h"

/* I2C peripherial */
static I2C_HandleTypeDef *hi2c;

/* ScreenBuffer */
static uint8_t SSD1309_Buffer[SSD1309_PIXEL_PER_PAGE];

/* Screen object */
static SSD1309_t SSD1309;

/* Set current i2c Peripheral */
void set_I2C_Peripheral(I2C_HandleTypeDef *i2c)
{
	hi2c = i2c;
}

/* Send command */
static void SSD1309_Write_Command(uint8_t byte)
{
    HAL_I2C_Mem_Write(hi2c, SSD1309_I2C_ADDR, COMMAND_CONTROL_BYTE, 1, &byte, 1, HAL_MAX_DELAY);
}

/* Send data */
static void SSD1309_Write_Data(uint8_t* buffer, size_t buff_size)
{
    HAL_I2C_Mem_Write(hi2c, SSD1309_I2C_ADDR, DATA_CONTROL_BYTE, 1, buffer, buff_size, HAL_MAX_DELAY);
}

/* Set contrast */
void SSD1309_Set_Contrast(const uint8_t value)
{
    SSD1309_Write_Command(SET_CONTRAST_ADDR); /* Set contrast control register */
    SSD1309_Write_Command(value);
}

void SSD1309_Set_Display_On(const uint8_t on)
{
    if(on)
	{
        SSD1309_Write_Command(DISPLAY_ON);
        SSD1309.DisplayOn = 1;
    }
    else
    {
        SSD1309_Write_Command(DISPLAY_OFF);
        SSD1309.DisplayOn = 0;
    }
}

/* Position the cursor */
void SSD1309_Set_Cursor(uint8_t x, uint8_t y)
{
    SSD1309.X_Axis = x;
    SSD1309.Y_Axis = y;
}

/* Draw row y, column x*/
static void SSD1309_Draw_Pixel(uint8_t x, uint8_t y, SSD1309_Color_t color)
{
    if(x >= SSD1309_WIDTH || y >= SSD1309_HEIGHT)
    {
        return;
    }
    if(color == White)
	{
        SSD1309_Buffer[x + (y / 8)*SSD1309_WIDTH] |= 1<<(y % 8);
    }
	else
    {
        SSD1309_Buffer[x + (y / 8)*SSD1309_WIDTH] &=~(1<<(y % 8));
    }
}

void SSD1309_New_Line_Feed (SSD1309_Font_t Font)
{
	SSD1309.X_Axis = 0;
	SSD1309.Y_Axis += Font.height;
}

char SSD1309_Write_Char(char ch, SSD1309_Font_t Font, SSD1309_Color_t color)
{
    uint32_t line;
    SSD1309_Error_t res = SSD1309_ERROR;
    // Check if character is valid
    if (ch < 32 || ch > 126)
    {
        return res;
    }
    if (SSD1309_WIDTH < (SSD1309.X_Axis + Font.width) || SSD1309_HEIGHT < (SSD1309.Y_Axis + Font.height))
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
                SSD1309_Draw_Pixel(SSD1309.X_Axis + j, SSD1309.Y_Axis + i, (SSD1309_Color_t) color);
            }
            else
            {
                SSD1309_Draw_Pixel(SSD1309.X_Axis + j, SSD1309.Y_Axis + i, (SSD1309_Color_t)!color);
            }
        }
    }
    SSD1309.X_Axis += Font.width; /* gap between 2 character */
    return ch;
}

char SSD1309_Write_String(char* str, SSD1309_Font_t Font, SSD1309_Color_t color)
{
    while (*str)
	{
        if (SSD1309_Write_Char(*str, Font, color) != *str) {
            return *str;
        }
        str++;
    }
    return *str;
}

void SSD1309_Fill(SSD1309_Color_t color)
{
    memset(SSD1309_Buffer, (color == Black) ? 0x00 : 0xFF, sizeof(SSD1309_Buffer));
}

/* Clear screenbuffer */
void SSD1309_Clear(void)
{
    memset(SSD1309_Buffer, 0x00, sizeof(SSD1309_Buffer));
}

/* Write the 8 page screenbuffer to the screen */
void SSD1309_Update_Screen(void)
{
    for(uint8_t i = 0; i < PAGES; i++)
    {
        SSD1309_Write_Command(0xB0 + i); /* page i */
        /* placed in SEG0 */
        SSD1309_Write_Command(0x00);
        SSD1309_Write_Command(0x10);
        SSD1309_Write_Data(&SSD1309_Buffer[SSD1309_WIDTH*i],SSD1309_WIDTH);
    }
}

/* Initialize SSD1309 */
void SSD1309_Init(void)
{
    /* Turn off to setup */
    SSD1309_Set_Display_On(0);

    /* Set Multiplex ratio(1 to 64/32) */
    SSD1309_Write_Command(MULTIPLEX_RATIO_ADDR);
    SSD1309_Write_Command(0x3F); 		                     /* Multiplex ratio= 0x3F:00111111 = 64COM*/

    /* Set display offset */
    SSD1309_Write_Command(DISPLAY_OFFSET_ADDR);
    SSD1309_Write_Command(0x00); 		                     /* No offset */

    /* Set GPIO*/
    SSD1309_Write_Command(SET_GPIO_ADDR);
    SSD1309_Write_Command(0x00);                             /* GPIO Disable*/

    /* Set start line*/
    SSD1309_Write_Command(DISPLAY_START_LINE_ADDR);

    /* Set Segment re-map*/
    SSD1309_Write_Command(SEGMENT_RE_MAP_ADDR);

    /* Set COM Output Scan Direction */
    SSD1309_Write_Command(COM_OUTPUT_SCAN_DIR_ADDR);         /* Bottom To Top */

    /* Set COM pins hardware configuration */
    SSD1309_Write_Command(COM_PINS_HARDWARE_CONFIG_ADDR);
    SSD1309_Write_Command(0x02);			                 /* A4=0: Sequential COM pin configuration */
                                                             /* A5=0: disable COM L-R remap */
    /* Set contrast */
    SSD1309_Set_Contrast(0x7F);                              /* degree of contrast: 127/255 * 100uA */

    /* Set entire Display ON */
    SSD1309_Write_Command(ENTIRE_DISPLAY_ON_ADDR); 		     /* 0xa4: Output follows RAM content */

    /* Set normal display */
    SSD1309_Write_Command(NORMAL_DISPLAY_ADDR);

    /* Set clock frequency + clock divide ratio*/
    SSD1309_Write_Command(DISPLAY_CLK_ADDR);                /* Set Display Clock Divide Ratio/ Oscillator Frequency */
    SSD1309_Write_Command(0x80); 		                    /* Display Clock Divide Ratio D=1: 0000 */
                                                            /* Oscillator Frequency Focs= 1000 */
    /*  Set pre-charge period */
    SSD1309_Write_Command(PRECHARGE_PERIOD_ADDR);
    SSD1309_Write_Command(0x22); 		                    /* Phase1=2 DCLK, Phase2= 2 DCLK */

    /* Set Vcomh Deselect level*/
    SSD1309_Write_Command(VCOMH_DESELECT_LEVEL);
    SSD1309_Write_Command(0x20); 		                    /* 0.77xVcc (RESET) */

    /* Address setting */
	SSD1309_Write_Command(MEMORY_ADDRESSING_MODE_ADDR); 	/* Set Memory Addressing Mode */
	SSD1309_Write_Command(0x02); 		                    /* Mode: Horizontal Addressing Mode */

    SSD1309_Write_Command(0xB0); 		                    /* B0 - B7, Set Page Start Address=0: PAGE 0 */
    SSD1309_Write_Command(0x00); 		                    /* 00h-0Fh, Set lower start column address= */
    SSD1309_Write_Command(0x10); 		                    /* 10h-1Fh, Set higher start column address */


    /* Enable charge pump */
    SSD1309_Write_Command(CHARGE_PUMP_SETTING_ADDR);
    SSD1309_Write_Command(0x14);

	/* Turn on */
    SSD1309_Set_Display_On(1);

    /* Clear screen */
    SSD1309_Clear();

    /* Set default values for screen object */
    SSD1309.X_Axis = 0;
    SSD1309.Y_Axis = 0;
    SSD1309.Initialized = 1;
}
