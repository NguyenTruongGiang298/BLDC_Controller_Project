/**
 * @file bsp_tim.c
 * @author your name (you@domain.com)
 * @brief 
 * @version 0.1
 * @date 2025-12-17
 * 
 * @copyright Copyright (c) 2025
 * 
 */
#include "stm32f4xx_hal.h"
#include "bsp_tim.h"

/**
    * @brief TIM1 Initialization Function
    * @param None
    * @retval None
    */
void MX_TIM1_Init(TIM_HandleTypeDef htim)
{

    /* USER CODE BEGIN TIM1_Init 0 */

    /* USER CODE END TIM1_Init 0 */

    TIM_ClockConfigTypeDef sClockSourceConfig = {0};
    TIM_MasterConfigTypeDef sMasterConfig = {0};
    TIM_OC_InitTypeDef sConfigOC = {0};
    TIM_BreakDeadTimeConfigTypeDef sBreakDeadTimeConfig = {0};

    /* USER CODE BEGIN TIM1_Init 1 */

    /* USER CODE END TIM1_Init 1 */
    htim.Instance = TIM1;
    htim.Init.Prescaler = 5;
    htim.Init.CounterMode = TIM_COUNTERMODE_CENTERALIGNED1;
    htim.Init.Period = 1000;
    htim.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
    htim.Init.RepetitionCounter = 0;
    htim.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
    if (HAL_TIM_Base_Init(&htim) != HAL_OK)
    {
    Error_Handler();
    }
    sClockSourceConfig.ClockSource = TIM_CLOCKSOURCE_INTERNAL;
    if (HAL_TIM_ConfigClockSource(&htim, &sClockSourceConfig) != HAL_OK)
    {
    Error_Handler();
    }
    if (HAL_TIM_PWM_Init(&htim) != HAL_OK)
    {
    Error_Handler();
    }
    sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
    sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
    if (HAL_TIMEx_MasterConfigSynchronization(&htim, &sMasterConfig) != HAL_OK)
    {
    Error_Handler();
    }
    sConfigOC.OCMode = TIM_OCMODE_PWM1;
    sConfigOC.Pulse = 0;
    sConfigOC.OCPolarity = TIM_OCPOLARITY_HIGH;
    sConfigOC.OCNPolarity = TIM_OCNPOLARITY_HIGH;
    sConfigOC.OCFastMode = TIM_OCFAST_DISABLE;
    sConfigOC.OCIdleState = TIM_OCIDLESTATE_RESET;
    sConfigOC.OCNIdleState = TIM_OCNIDLESTATE_RESET;
    if (HAL_TIM_PWM_ConfigChannel(&htim, &sConfigOC, TIM_CHANNEL_1) != HAL_OK)
    {
    Error_Handler();
    }
    if (HAL_TIM_PWM_ConfigChannel(&htim, &sConfigOC, TIM_CHANNEL_2) != HAL_OK)
    {
    Error_Handler();
    }
    if (HAL_TIM_PWM_ConfigChannel(&htim, &sConfigOC, TIM_CHANNEL_3) != HAL_OK)
    {
    Error_Handler();
    }
    sBreakDeadTimeConfig.OffStateRunMode = TIM_OSSR_DISABLE;
    sBreakDeadTimeConfig.OffStateIDLEMode = TIM_OSSI_DISABLE;
    sBreakDeadTimeConfig.LockLevel = TIM_LOCKLEVEL_OFF;
    sBreakDeadTimeConfig.DeadTime = 14;
    sBreakDeadTimeConfig.BreakState = TIM_BREAK_DISABLE;
    sBreakDeadTimeConfig.BreakPolarity = TIM_BREAKPOLARITY_HIGH;
    sBreakDeadTimeConfig.AutomaticOutput = TIM_AUTOMATICOUTPUT_DISABLE;
    if (HAL_TIMEx_ConfigBreakDeadTime(&htim, &sBreakDeadTimeConfig) != HAL_OK)
    {
    Error_Handler();
    }
    /* USER CODE BEGIN TIM1_Init 2 */

    /* USER CODE END TIM1_Init 2 */
    HAL_TIM_MspPostInit(&htim);

}

/**
    * @brief TIM2 Initialization Function
    * @param None
    * @retval None
    */
void MX_TIM2_Init(TIM_HandleTypeDef htim)
{

    /* USER CODE BEGIN TIM2_Init 0 */

    /* USER CODE END TIM2_Init 0 */

    TIM_ClockConfigTypeDef sClockSourceConfig = {0};
    TIM_MasterConfigTypeDef sMasterConfig = {0};

    /* USER CODE BEGIN TIM2_Init 1 */

    /* USER CODE END TIM2_Init 1 */
    htim.Instance = TIM2;
    htim.Init.Prescaler = 499;
    htim.Init.CounterMode = TIM_COUNTERMODE_UP;
    htim.Init.Period = 3359;
    htim.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
    htim.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
    if (HAL_TIM_Base_Init(&htim) != HAL_OK)
    {
    Error_Handler();
    }
    sClockSourceConfig.ClockSource = TIM_CLOCKSOURCE_INTERNAL;
    if (HAL_TIM_ConfigClockSource(&htim, &sClockSourceConfig) != HAL_OK)
    {
    Error_Handler();
    }
    sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
    sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
    if (HAL_TIMEx_MasterConfigSynchronization(&htim, &sMasterConfig) != HAL_OK)
    {
    Error_Handler();
    }
    /* USER CODE BEGIN TIM2_Init 2 */

    /* USER CODE END TIM2_Init 2 */

}
// RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN;

// GPIOA->MODER &= ~(3U << (6*2));
// GPIOA->MODER |=  (2U << (6*2));     // AF

// GPIOA->AFR[0] &= ~(0xF << (6*4));
// GPIOA->AFR[0] |=  (2U << (6*4));    // AF2 = TIM3
/* USER CODE BEGIN 4 // GET VALUE CCR1 */
void TIM3_Input_Capture_Init(TIM_HandleTypeDef htim3)
{
    /* Enable clock APB1 Timer Clocks*/
    RCC->APB1ENR |= RCC_APB1ENR_TIM3EN;
    /* Disable counter */
    TIM3->CR1 &=~ TIM_CR1_CEN;
    /* Disable capture input register */
    TIM3->CCER &=~ TIM_CCER_CC1E;
    /* Setup CNT, PSC, ARR*/
    TIM3->CNT =0;
    TIM3->PSC =0x53;
    TIM3->ARR = 0x0000FFFF;
    // /* Disable */
    // TIM3->CCER &=~ TIM_CCER_CC1E;
    /* Set mode: filter = 0001, Select TI1, Prescaler = 0 */
    TIM3->CCMR1 |= TIM_CCMR1_IC1F_0 | TIM_CCMR1_CC1S_0;
    /* Capture rising edge: CC1P =0 , CC1NP =0 */
    TIM3->CCER &= ~(TIM_CCER_CC1P | TIM_CCER_CC1NP);
    /* Clear flag */
    TIM3->SR =0;
    /* Enable interrupt */
    TIM3->DIER |=TIM_DIER_CC1IE | TIM_DIER_UIE;
    /* Enable capture input register*/
    TIM3->CCER |= TIM_CCER_CC1E;
    /* Enable counter */
    TIM3->CR1 |= TIM_CR1_CEN;
    // read : tim_sr_cc1of , CC1IF
    NVIC_EnableIRQ(TIM3_IRQn);
    NVIC_SetPriority(TIM3_IRQn, 1);
}
/* USER CODE END 4 */
