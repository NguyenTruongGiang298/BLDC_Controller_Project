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

int8_t Read_Hall_Sensor(void)
{
    int8_t step=0;
    step = HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_3);
    step |= HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_4) <<1;
    step |= HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_5) <<2;
    if(step >= 7 || step <1 )
    {
        return ERROR_STEP;
    }
    return (step & 0x07);
}
int16_t Calculate_Vel_RPM(const uint32_t ticks)
{
    int16_t res;
    if(ticks <=0)
    {
        res = VELOCITY_ERROR;
    }
		else
		{
		    res = (int16_t)(MAX_TICKS*60)/(ticks*MOTOR_POLE_PAIRS);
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
		    res = (float)(MAX_TICKS*2.0f*PI)/((float)ticks*MOTOR_POLE_PAIRS);
		}
   
    return res;
}

