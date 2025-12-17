/**
 * @file bsp_uart.h
 * @author your name (you@domain.com)
 * @brief 
 * @version 0.1
 * @date 2025-12-17
 * 
 * @copyright Copyright (c) 2025
 * 
 */

#ifndef BSP_UART_H
#define BSP_UART_H

#include "stm32f4xx_hal.h"
/**
    * @brief USART6 Initialization Function
    * @param None
    * @retval None
    */
void MX_USART6_UART_Init(UART_HandleTypeDef huart);
#endif /* BSP_UART_H */