/**
 * @file bsp_tim.h
 * @author your name (you@domain.com)
 * @brief 
 * @version 0.1
 * @date 2025-12-17
 * 
 * @copyright Copyright (c) 2025
 * 
 */
#ifndef BSP_TIM_H
#define BSP_TIM_H
#include "stm32f4xx_hal.h"
void TIM3_Input_Capture_Init(TIM_HandleTypeDef htim3);
void MX_TIM2_Init(TIM_HandleTypeDef htim);
void MX_TIM1_Init(TIM_HandleTypeDef htim);
#elif /* BSP_TIM_H */