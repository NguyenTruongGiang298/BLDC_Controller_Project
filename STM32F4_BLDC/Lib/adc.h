/**
 * @file adc.h
 * @author Nguyễn Trường Giang
 * @brief Declare functions to convert adc value into desired speed
 * @version 0.1
 * @date 2025-12-07
 *
 * @copyright Copyright (c) 2025
 *
 */
#ifndef ADC_H
#define ADC_H

#include <stdint.h>
#include "stm32f4xx_hal.h"

#define ADC_12_BIT 4095
#define MAX_SPEED 4510
#define MAX_DUTY   1000
#define NUMBER_OF_SAMPLES 20
typedef struct{
    uint8_t index;
	  uint8_t adc_flag: 1;
    uint32_t val;    
	  uint32_t val_avg;
    uint16_t VelSP;
	  uint16_t pwm;
}ADC_TypeDef_t;

void ADC_Calculate(ADC_HandleTypeDef *adc, ADC_TypeDef_t *adc_val);
#endif /* ADC_H */