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
int16_t Calculate_Vel_RPM(const uint8_t VelCnt)
{
    if(VelCnt == 0)
    {
        return VELOCITY_ERROR;
    }
    return (int16_t)(VelCnt*60)/(MAX_CNT*SAMPLING_TIME);
}
double Calculate_Vel_Rads(const uint8_t VelCnt)
{
    if(VelCnt == 0)
    {
        return VELOCITY_ERROR;
    }
    return (int16_t)(VelCnt/MAX_CNT)/(2*PI/SAMPLING_TIME);
}

