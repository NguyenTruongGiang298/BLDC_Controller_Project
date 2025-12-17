/**
 * @file bsp_gpio.h
 * @author your name (you@domain.com)
 * @brief
 * @version 0.1
 * @date 2025-12-17
 *
 * @copyright Copyright (c) 2025
 *
 */
#ifndef BSP_GPIO_H
#define BSP_GPIO_H

/* Private defines -----------------------------------------------------------*/
#define LED_TEST_Pin GPIO_PIN_1
#define LED_TEST_GPIO_Port GPIOE

void MX_GPIO_Init(void);
#endif /* BSP_GPIO_H */