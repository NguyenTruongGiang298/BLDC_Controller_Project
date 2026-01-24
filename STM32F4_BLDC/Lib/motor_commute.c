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
#include "stm32f4xx_hal_gpio.h"
#include "stm32f4xx_hal_tim.h"
#include <stdint.h>

static volatile BLDC_direct_t dir=NONE;

static void Bldc_Motor_CW_Commutate(TIM_HandleTypeDef *htim ,const uint8_t step)
{
    switch(step)
    {
        case 5:
        {
            //HO1
            //LO2
            TIM1->CCER = TIM_CCER_CC1E| TIM_CCER_CC2NE | TIM_CCER_CC3E | TIM_CCER_CC3NE | TIM_CCER_CC3NP;
            TIM1->CCMR1=(PWM_MODE_1 << TIM_CCMR1_OC1M_Pos)|(0x1UL << TIM_CCMR1_OC1PE_Pos) |  (FORCE_ACTIVE << TIM_CCMR1_OC2M_Pos)| (0x1UL << TIM_CCMR1_OC2PE_Pos);
            TIM1->CCMR2=(FORCE_INACTIVE << TIM_CCMR2_OC3M_Pos)| (0x1UL << TIM_CCMR2_OC3PE_Pos);
            TIM1->EGR = TIM_EGR_COMG;
            break;
        }
        case 4:
        {
            //HO3
            //LO2
            TIM1->CCER =  TIM_CCER_CC2NE | TIM_CCER_CC3E | TIM_CCER_CC1E |TIM_CCER_CC1NE|TIM_CCER_CC1NP;
            TIM1->CCMR1 =(FORCE_INACTIVE << TIM_CCMR1_OC1M_Pos)| (0x1UL << TIM_CCMR1_OC1PE_Pos) | (FORCE_ACTIVE << TIM_CCMR1_OC2M_Pos)| (0x1UL << TIM_CCMR1_OC2PE_Pos);
            TIM1->CCMR2 =(PWM_MODE_1 << TIM_CCMR2_OC3M_Pos)| (0x1UL << TIM_CCMR2_OC3PE_Pos);
            TIM1->EGR = TIM_EGR_COMG;
            break;
        }
        case 6:
        {
            //HO3
            //LO1
            TIM1->CCER =  TIM_CCER_CC1NE | TIM_CCER_CC3E| TIM_CCER_CC2E | TIM_CCER_CC2NE | TIM_CCER_CC2NP;
            TIM1->CCMR1 =(FORCE_ACTIVE << TIM_CCMR1_OC1M_Pos)| (0x1UL << TIM_CCMR1_OC1PE_Pos) | (FORCE_INACTIVE << TIM_CCMR1_OC2M_Pos)| (0x1UL << TIM_CCMR1_OC2PE_Pos);
            TIM1->CCMR2 =(PWM_MODE_1 << TIM_CCMR2_OC3M_Pos)| (0x1UL << TIM_CCMR2_OC3PE_Pos);
            TIM1->EGR = TIM_EGR_COMG;
            break;
        }
        case 2:
        {
            //HO2
            //LO1
            TIM1->CCER = TIM_CCER_CC1NE | TIM_CCER_CC2E | TIM_CCER_CC3E |TIM_CCER_CC3NE | TIM_CCER_CC3NP;
            TIM1->CCMR1 =(FORCE_ACTIVE << TIM_CCMR1_OC1M_Pos)| (0x1UL << TIM_CCMR1_OC1PE_Pos)|(PWM_MODE_1 << TIM_CCMR1_OC2M_Pos)| (0x1UL << TIM_CCMR1_OC2PE_Pos);
            TIM1->CCMR2 =(FORCE_INACTIVE << TIM_CCMR2_OC3M_Pos)| (0x1UL << TIM_CCMR2_OC3PE_Pos);
            TIM1->EGR = TIM_EGR_COMG;
            break;
        }
        case 3:
        {
            //HO2
            //LO3
            TIM1->CCER =  TIM_CCER_CC2E | TIM_CCER_CC3NE | TIM_CCER_CC1E |TIM_CCER_CC1NE|TIM_CCER_CC1NP;
            TIM1->CCMR1 =(FORCE_INACTIVE << TIM_CCMR1_OC1M_Pos)| (0x1UL << TIM_CCMR1_OC1PE_Pos)| (PWM_MODE_1 << TIM_CCMR1_OC2M_Pos)| (0x1UL << TIM_CCMR1_OC2PE_Pos);
            TIM1->CCMR2 =(FORCE_ACTIVE << TIM_CCMR2_OC3M_Pos)| (0x1UL << TIM_CCMR2_OC3PE_Pos);
            TIM1->EGR = TIM_EGR_COMG;
            break;
        }
        case 1:
        {
            //HO1
            //LO3
            TIM1->CCER =  TIM_CCER_CC1E | TIM_CCER_CC3NE| TIM_CCER_CC2E |TIM_CCER_CC2NE|TIM_CCER_CC2NP;
            TIM1->CCMR1 =(PWM_MODE_1 << TIM_CCMR1_OC1M_Pos)| (0x1UL << TIM_CCMR1_OC1PE_Pos) | (FORCE_INACTIVE << TIM_CCMR1_OC2M_Pos)| (0x1UL << TIM_CCMR1_OC2PE_Pos);
            TIM1->CCMR2 =(FORCE_ACTIVE << TIM_CCMR2_OC3M_Pos)| (0x1UL << TIM_CCMR2_OC3PE_Pos);
            TIM1->EGR = TIM_EGR_COMG;
            break;
        }
        default:
        {
            break;
        }
    }
}
static void Bldc_Motor_CCW_Commutate(TIM_HandleTypeDef *htim ,const uint8_t step,const uint16_t duty)
{
    TIM1->CCER =0;
    switch(step)
    {
        case 5:
        {
            //HO2
            //LO1
            TIM1->CCER = TIM_CCER_CC1NE | TIM_CCER_CC2E | TIM_CCER_CC3E | TIM_CCER_CC3NE | TIM_CCER_CC3NP;
            TIM1->CCMR1=(FORCE_ACTIVE << TIM_CCMR1_OC1M_Pos)|(0x1UL << TIM_CCMR1_OC1PE_Pos) |  (PWM_MODE_1<< TIM_CCMR1_OC2M_Pos)| (0x1UL << TIM_CCMR1_OC2PE_Pos);
            TIM1->CCMR2=(FORCE_INACTIVE << TIM_CCMR2_OC3M_Pos)| (0x1UL << TIM_CCMR2_OC3PE_Pos);
            TIM1->EGR = TIM_EGR_COMG;
            break;
        }
        case 4:
        {
            //HO2
            //LO3
            TIM1->CCER =  TIM_CCER_CC2E | TIM_CCER_CC3NE | TIM_CCER_CC1E | TIM_CCER_CC1NE | TIM_CCER_CC1NP;
            TIM1->CCMR1 =(FORCE_INACTIVE << TIM_CCMR1_OC1M_Pos)| (0x1UL << TIM_CCMR1_OC1PE_Pos)| ( PWM_MODE_1<< TIM_CCMR1_OC2M_Pos)| (0x1UL << TIM_CCMR1_OC2PE_Pos);
            TIM1->CCMR2 =(FORCE_ACTIVE << TIM_CCMR2_OC3M_Pos)| (0x1UL << TIM_CCMR2_OC3PE_Pos);
            TIM1->EGR = TIM_EGR_COMG;
            break;
        }
        case 6:
        {
            //HO1
            //LO3
            TIM1->CCER =  TIM_CCER_CC1E | TIM_CCER_CC3NE | TIM_CCER_CC2E | TIM_CCER_CC2NE | TIM_CCER_CC2NP ;
            TIM1->CCMR1 =(PWM_MODE_1 << TIM_CCMR1_OC1M_Pos)| (0x1UL << TIM_CCMR1_OC1PE_Pos) | (FORCE_INACTIVE << TIM_CCMR1_OC2M_Pos)| (0x1UL << TIM_CCMR1_OC2PE_Pos);
            TIM1->CCMR2 =(FORCE_ACTIVE<< TIM_CCMR2_OC3M_Pos)| (0x1UL << TIM_CCMR2_OC3PE_Pos);
            TIM1->EGR = TIM_EGR_COMG;
            break;
        }
        case 2:
        {
            //HO1
            //LO2
            TIM1->CCER = TIM_CCER_CC1E | TIM_CCER_CC2NE | TIM_CCER_CC3E | TIM_CCER_CC3NE | TIM_CCER_CC3NP;
            TIM1->CCMR1 =(PWM_MODE_1 << TIM_CCMR1_OC1M_Pos)| (0x1UL << TIM_CCMR1_OC1PE_Pos)|(FORCE_ACTIVE<< TIM_CCMR1_OC2M_Pos)| (0x1UL << TIM_CCMR1_OC2PE_Pos);
            TIM1->CCMR2 =(FORCE_INACTIVE << TIM_CCMR2_OC3M_Pos)| (0x1UL << TIM_CCMR2_OC3PE_Pos);
            TIM1->EGR = TIM_EGR_COMG;
            break;
        }
        case 3:
        {
            //HO3
            //LO2
            TIM1->CCER =  TIM_CCER_CC2NE | TIM_CCER_CC3E | TIM_CCER_CC1E | TIM_CCER_CC1NE | TIM_CCER_CC1NP;
            TIM1->CCMR1 =(FORCE_INACTIVE << TIM_CCMR1_OC1M_Pos)| (0x1UL << TIM_CCMR1_OC1PE_Pos)| (FORCE_ACTIVE<< TIM_CCMR1_OC2M_Pos)| (0x1UL << TIM_CCMR1_OC2PE_Pos);
            TIM1->CCMR2 =(PWM_MODE_1<< TIM_CCMR2_OC3M_Pos)| (0x1UL << TIM_CCMR2_OC3PE_Pos);
            TIM1->EGR = TIM_EGR_COMG;
            break;
        }
        case 1:
        {
            //HO3
            //LO1
            TIM1->CCER =  TIM_CCER_CC1NE | TIM_CCER_CC3E | TIM_CCER_CC2E | TIM_CCER_CC2NE | TIM_CCER_CC2NP;
            TIM1->CCMR1 =(FORCE_ACTIVE << TIM_CCMR1_OC1M_Pos)| (0x1UL << TIM_CCMR1_OC1PE_Pos) | (FORCE_INACTIVE << TIM_CCMR1_OC2M_Pos)| (0x1UL << TIM_CCMR1_OC2PE_Pos);
            TIM1->CCMR2 =(PWM_MODE_1<< TIM_CCMR2_OC3M_Pos)| (0x1UL << TIM_CCMR2_OC3PE_Pos);
            TIM1->EGR = TIM_EGR_COMG;
            break;
        }
        default:
        {
            break;
        }
    }
}
void BLDC_PreAlign(TIM_HandleTypeDef *htim,uint16_t duty)
 {
       uint8_t step = ((GPIOA->IDR) >> 3) & 0x07;
       TIM1->BDTR |= TIM_BDTR_MOE;
     Bldc_Motor_Commutate(htim, step,duty);
 }
void Motor_Init(TIM_HandleTypeDef *htim, uint16_t duty)
{
    __HAL_TIM_SET_COMPARE(htim, TIM_CHANNEL_1,duty);
    __HAL_TIM_SET_COMPARE(htim, TIM_CHANNEL_2,duty);
    __HAL_TIM_SET_COMPARE(htim, TIM_CHANNEL_3,duty);
    TIM1->CR1 |= TIM_CR1_ARPE;
    TIM1->CR2 |= TIM_CR2_CCPC; // TURN ON CCPC BIT
    TIM1->CCER = 0;
    TIM1->BDTR =  TIM_BDTR_OSSI | TIM_BDTR_OSSR;
    TIM1->EGR = TIM_EGR_COMG | TIM_EGR_UG;
    __HAL_TIM_ENABLE(htim);
}

void Motor_Stop(TIM_HandleTypeDef *htim)
{
    HAL_TIM_PWM_Stop(htim, TIM_CHANNEL_1);
    HAL_TIM_PWM_Stop(htim, TIM_CHANNEL_2);
    HAL_TIM_PWM_Stop(htim, TIM_CHANNEL_3);
    HAL_TIMEx_PWMN_Stop(htim, TIM_CHANNEL_1);
    HAL_TIMEx_PWMN_Stop(htim, TIM_CHANNEL_2);
    HAL_TIMEx_PWMN_Stop(htim, TIM_CHANNEL_3);
}

void Bldc_Motor_Commutate(TIM_HandleTypeDef *htim, const uint8_t step,const uint16_t duty)
{
    __HAL_TIM_SET_COMPARE(htim, TIM_CHANNEL_1,duty);
    __HAL_TIM_SET_COMPARE(htim, TIM_CHANNEL_2,duty);
    __HAL_TIM_SET_COMPARE(htim, TIM_CHANNEL_3,duty);
    if(dir == MOTOR_CW)
    {
        Bldc_Motor_CW_Commutate(htim,step);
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
