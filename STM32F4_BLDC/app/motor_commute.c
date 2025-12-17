/**
 * @file motor_commute.c
 * @author Nguyên Trường Giang
 * @brief Define functions to control Motor Commutation
 * @version 0.1
 * @date 2025-12-08
 *
 * @copyright Copyright (c) 2025
 *
 */
#include "motor_commute.h"
#include "stm32f4xx_hal.h"
#include "stm32f4xx_hal_tim.h"
#include <stdint.h>

static volatile BLDC_direct_t dir=NONE;

static inline void Phase_High_On(TIM_HandleTypeDef *htim, uint32_t channel, uint16_t duty)
{
    __HAL_TIM_SET_COMPARE(htim, channel, duty);
    HAL_TIMEx_PWMN_Start(htim, channel);
    HAL_TIM_PWM_Start(htim, channel);
}

static inline void Phase_Low_On(TIM_HandleTypeDef *htim, uint32_t channel)
{
    HAL_TIM_PWM_Stop(htim, channel);
    __HAL_TIM_SET_COMPARE(htim, channel, 0);
    HAL_TIMEx_PWMN_Start(htim, channel);
}

static inline void Phase_Float(TIM_HandleTypeDef *htim, uint32_t channel)
{
    HAL_TIM_PWM_Stop(htim, channel);
    HAL_TIMEx_PWMN_Stop(htim, channel);
}

static void Bldc_Motor_CW_Commutate(TIM_HandleTypeDef *htim ,const uint8_t step, const uint16_t duty)
{
    switch(step)
    {
        case 5:
            Phase_High_On(htim,TIM_CHANNEL_1,duty);//HO1
            Phase_Low_On(htim,TIM_CHANNEL_2);//LO2
            Phase_Float(htim,TIM_CHANNEL_3);
            break;
        case 4:
            Phase_High_On(htim,TIM_CHANNEL_3,duty);//HO3
            Phase_Low_On(htim,TIM_CHANNEL_2);//LO2
            Phase_Float(htim,TIM_CHANNEL_1);
            break;
        case 6:
            Phase_High_On(htim,TIM_CHANNEL_3,duty);//HO3
            Phase_Low_On(htim,TIM_CHANNEL_1);//LO1
            Phase_Float(htim,TIM_CHANNEL_2);
            break;
        case 2:
            Phase_High_On(htim,TIM_CHANNEL_2,duty);//HO2
            Phase_Low_On(htim,TIM_CHANNEL_1);//LO1
            Phase_Float(htim,TIM_CHANNEL_3);
            break;
        case 3:
            Phase_High_On(htim,TIM_CHANNEL_2,duty);//HO2
            Phase_Low_On(htim,TIM_CHANNEL_3);//LO3
            Phase_Float(htim,TIM_CHANNEL_1);
            break;
        case 1:
            Phase_High_On(htim,TIM_CHANNEL_1,duty);//HO1
            Phase_Low_On(htim,TIM_CHANNEL_3);//LO3
            Phase_Float(htim,TIM_CHANNEL_2);
            break;
        default:
            break;
    }
}
static void Bldc_Motor_CCW_Commutate(TIM_HandleTypeDef *htim ,const uint8_t step,const uint16_t duty)
{
    switch(step)
    {
        case 5:
            Phase_High_On(htim,TIM_CHANNEL_2,duty);//HO2
            Phase_Low_On(htim,TIM_CHANNEL_1);//LO1
            Phase_Float(htim,TIM_CHANNEL_3);
            break;
        case 4:
            Phase_High_On(htim,TIM_CHANNEL_2,duty);//HO2
            Phase_Low_On(htim,TIM_CHANNEL_3);//LO3
            Phase_Float(htim,TIM_CHANNEL_1);
            break;
        case 6:
            Phase_High_On(htim,TIM_CHANNEL_1,duty);//HO1
            Phase_Low_On(htim,TIM_CHANNEL_3);//LO3
            Phase_Float(htim,TIM_CHANNEL_2);
            break;
        case 2:
            Phase_High_On(htim,TIM_CHANNEL_1,duty);//HO1
            Phase_Low_On(htim,TIM_CHANNEL_2);//LO2
            Phase_Float(htim,TIM_CHANNEL_3);
            break;
        case 3:
            Phase_High_On(htim,TIM_CHANNEL_3,duty);//HO3
            Phase_Low_On(htim,TIM_CHANNEL_2);//LO2
            Phase_Float(htim,TIM_CHANNEL_1);
            break;
        case 1:
            Phase_High_On(htim,TIM_CHANNEL_3,duty);//HO3
            Phase_Low_On(htim,TIM_CHANNEL_1);//LO1
            Phase_Float(htim,TIM_CHANNEL_2);
            break;
        default:
            break;
    }
}
void Bldc_Motor_Stop(TIM_HandleTypeDef *htim)
{
    Phase_Float(htim,TIM_CHANNEL_1);
    Phase_Float(htim,TIM_CHANNEL_2);
    Phase_Float(htim,TIM_CHANNEL_3);
}

void Bldc_Motor_Commutate(TIM_HandleTypeDef *htim, const uint8_t step,const uint16_t duty)
{
    if(dir == MOTOR_CW)
    {
        Bldc_Motor_CW_Commutate(htim,step,duty);
    }
    else
    {
        Bldc_Motor_CCW_Commutate(htim,step,duty);
    }
}
void Bldc_Motor_Set_Dir(const BLDC_direct_t direction)
{
    if(direction == MOTOR_CCW || direction == MOTOR_CW)
    {
        dir = direction;
    }
    else
    {
       dir = NONE;
    }
}
// void BLDC_PreAlign(TIM_HandleTypeDef *htim)
// {
//     Bldc_Motor_Commutate(htim, 1, 150);
//     HAL_Delay(300);
// }