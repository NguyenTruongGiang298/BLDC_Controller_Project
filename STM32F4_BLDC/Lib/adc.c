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

static inline uint16_t Adc_To_Vel(int32_t v)
{
    return (uint16_t)(v* MAX_SPEED / ADC_12_BIT);
}
static inline uint16_t Adc_To_Pwm(int32_t v)
{
    return (uint16_t)(v* MAX_DUTY / ADC_12_BIT);
}
void ADC_Calculate(ADC_HandleTypeDef *adc, ADC_TypeDef_t *v)
{
    v->val_avg += HAL_ADC_GetValue(adc);
      v->index++;
      if(NUMBER_OF_SAMPLES == v->index)
    {
        v->adc_flag=1;
        v->val = v->val_avg /NUMBER_OF_SAMPLES;
        v->index=0;
        v->val_avg=0;
        v->VelSP = Adc_To_Vel(v->val);
              v->pwm = Adc_To_Pwm(v->val);
    }
}