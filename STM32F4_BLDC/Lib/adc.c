/**
 * @file adc.c
 * @author Nguyễn Trường Giang
 * @brief Define functions to convert adc value into desired speed
 * @version 0.1
 * @date 2025-12-07
 *
 * @copyright Copyright (c) 2025
 *
 */
#include "adc.h"
#include "stm32f4xx_hal_adc.h"

static inline uint16_t Adc_To_Vel(int32_t adc_val)
{
    return (uint16_t)(adc_val* MAX_SPEED / ADC_12_BIT);
}
void ADC_Calculate(ADC_HandleTypeDef *adc, ADC_TypeDef_t *adc_val)
{
    adc_val->adc_avg += HAL_ADC_GetValue(adc);
	  adc_val->index++;
	  if(adc_val->index == 50)
    {
        adc_val->adc_flag=1;
        adc_val->value = adc_val->adc_avg /50;
        adc_val->index=0;
        adc_val->adc_avg=0;
        adc_val->VelSP = Adc_To_Vel(adc_val->value);
    }
}
