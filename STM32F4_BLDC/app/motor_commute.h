/**
 * @file motor_commute.h
 * @author Nguyên Trường Giang
 * @brief Declare functions to control Motor Commutation
 * @version 0.1
 * @date 2025-12-08
 *
 * @copyright Copyright (c) 2025
 *
 */
#ifndef MOTOR_COMMUTE_H
#define MOTOR_COMMUTE_H
#include <stdint.h>
#include "stm32f4xx_hal.h"
typedef enum
{
    NONE=0,
    MOTOR_CW,
    MOTOR_CCW,
    STATE_NUMBER=2
}BLDC_direct_t;

void Bldc_Motor_Stop(TIM_HandleTypeDef *htim);
void Bldc_Motor_Commutate(TIM_HandleTypeDef *htim, const uint8_t step,const uint16_t duty);
void Bldc_Motor_Set_Dir(const BLDC_direct_t direction);
//void Bldc_PreAlign(void);
#endif /* MOTOR_COMMUTE_H */