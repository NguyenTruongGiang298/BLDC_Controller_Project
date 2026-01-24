/**
 * @file hall_sensor.c
 * @author Nguyễn Trường Giang
 * @brief Define functions to read and calculate speed from Hall Sensor
 * @version 0.1
 * @date 2025-12-07
 *
 * @copyright Copyright (c) 2025
 *
 */
#include "hall_sensor.h"
#include <stdint.h>
#include "stm32f4xx_hal.h"

uint8_t Read_Hall_Sensor(void)
{
    uint8_t step = ((GPIOA->IDR) >> 3) & 0x07;
    return (step == 0 || step == 7) ? ERROR_STEP : step;
}
uint16_t Calculate_Vel_RPM(const uint32_t ticks)
{
    int16_t res;
    if(ticks <=0)
    {
        res = VELOCITY_ERROR;
    }
        else
        {
            res = (uint16_t)(MAX_TICKS*60)/(ticks*PULSE_PER_ROUND);
        }
    return res;
}
float Calculate_Vel_Rads(const uint32_t ticks)
{
    float res;
    if(0.0 == ticks)
    {
        res = VELOCITY_ERROR;
    }
    else
    {
        res = (float)(MAX_TICKS*2.0f*PI)/((float)ticks*PULSE_PER_ROUND);
    }
    return res;
}
