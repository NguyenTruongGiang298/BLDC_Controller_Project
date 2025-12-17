/* USER CODE BEGIN Header */
/**
    ******************************************************************************
    * @file  : main.c
    * @brief : Main program body
    ******************************************************************************
    * @attention
    *
    * Copyright (c) 2025 STMicroelectronics.
    * All rights reserved.
    *
    * This software is licensed under terms that can be found in the LICENSE file
    * in the root directory of this software component.
    * If no LICENSE file comes with this software, it is provided AS-IS.
    *
    ******************************************************************************
    */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "adc.h"
#include <stdint.h>
#include "hall_sensor.h"
#include "motor_commute.h"
#include "pid.h"
#include "ssd1309.h"
#include "Fonts.h"
#include <stdbool.h>
#include "stm32f407xx.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
I2C_HandleTypeDef hi2c3;
ADC_HandleTypeDef hadc1;
TIM_HandleTypeDef htim1;
TIM_HandleTypeDef htim2;
UART_HandleTypeDef huart6;
/* USER CODE BEGIN PV */
static ADC_TypeDef_t adc_val={0};

static volatile uint8_t step_cur=0;
static volatile uint8_t step_prev=0;

/* PID_Controller */
static PID_t pid={0};
static uint16_t duty =0;

/* For speed control */
static uint16_t VelPV;
static uint8_t VelCnt=0;

static BLDC_direct_t direction=NONE;
static bool Start_Flag=false;

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_ADC1_Init(void);
static void MX_I2C3_Init(void);
static void MX_TIM1_Init(void);
static void MX_USART6_UART_Init(void);
static void MX_TIM2_Init(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/**
    * @brief  This function is executed in case of error occurrence.
    * @retval None
    */
void Error_Handler(void)
{
    /* USER CODE BEGIN Error_Handler_Debug */
    /* User can add his own implementation to report the HAL error return state */
    __disable_irq();
    while (1)
    {
    }
    /* USER CODE END Error_Handler_Debug */
}
#ifdef USE_FULL_ASSERT
/**
    * @brief  Reports the name of the source file and the source line number
    *         where the assert_param error has occurred.
    * @param  file: pointer to the source file name
    * @param  line: assert_param error line source number
    * @retval None
    */
void assert_failed(uint8_t *file, uint32_t line)
{
    /* USER CODE BEGIN 6 */
    /* User can add his own implementation to report the file name and line number,
        ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
    /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */

void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
    if( htim->Instance == htim2.Instance)
    {
    uint8_t VelCntTemp = VelCnt;
    VelCnt=0;
    VelPV = Calculate_Vel(VelCntTemp); /* RPM */
    double PV_rads = Calculate_Vel_Rads(VelCntTemp); /* Rad_s */
    double SP_rads =(adc_val.VelSP) *PI/30.0;
    duty = PI_Compute(&pid,SP_rads,PV_rads);
    }
}
void HAL_ADC_ConvCpltCallback(ADC_HandleTypeDef *hadc)
{
    ADC_Calculate(hadc, &adc_val);
}


void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
    if(GPIO_Pin==GPIO_PIN_3 || GPIO_Pin==GPIO_PIN_4 || GPIO_Pin==GPIO_PIN_5)
    {
        step_cur = Read_Hall_Sensor();
        if(Start_Flag && step_cur != step_prev)
        {
            step_prev = step_cur;
            Bldc_Motor_Commutate(&htim1, step_cur, duty);
            VelCnt++;
        }
    }
    else
    {
        switch (GPIO_Pin)
        {
            case GPIO_PIN_12:
            {
                    if(direction == NONE || direction == MOTOR_CCW)
                    {
                        direction = MOTOR_CW;
            Bldc_Motor_Set_Dir(direction);
            HAL_GPIO_WritePin(GPIOD,GPIO_PIN_6,GPIO_PIN_SET);
            HAL_GPIO_WritePin(GPIOD,GPIO_PIN_5,GPIO_PIN_RESET);
                    }
                    else if (direction ==MOTOR_CW)
                    {
                        direction = MOTOR_CCW;
            Bldc_Motor_Set_Dir(direction);
            HAL_GPIO_WritePin(GPIOD,GPIO_PIN_5,GPIO_PIN_SET);
            HAL_GPIO_WritePin(GPIOD,GPIO_PIN_6,GPIO_PIN_RESET);
                    }
                    else
                    {
                        direction = NONE;
                    }
                    break;
            }
            case GPIO_PIN_10:
            {
        Start_Flag = true;
        HAL_GPIO_WritePin(GPIOD,GPIO_PIN_7,GPIO_PIN_SET);
                break;
            }
            case GPIO_PIN_15:
            {
        Start_Flag = false;
        HAL_GPIO_WritePin(GPIOD,GPIO_PIN_7,GPIO_PIN_RESET);
                Bldc_Motor_Stop(&htim1);
                break;
            }
            default:
            {
                    break;
            }
        }
    }
}
/* USER CODE END 0 */

/**
    * @brief  The application entry point.
    * @retval int
    */
int main(void)
{

    /* USER CODE BEGIN 1 */

    /* USER CODE END 1 */

    /* MCU Configuration--------------------------------------------------------*/

    /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
    HAL_Init();

    /* USER CODE BEGIN Init */

    /* USER CODE END Init */

    /* Configure the system clock */
    SystemClock_Config();

    /* USER CODE BEGIN SysInit */

    /* USER CODE END SysInit */

    /* Initialize all configured peripherals */
    MX_GPIO_Init();
    MX_ADC1_Init();
    MX_I2C3_Init();
    MX_TIM1_Init();
    MX_USART6_UART_Init();
    MX_TIM2_Init();
    /* USER CODE BEGIN 2 */
    HAL_ADC_Start_IT(&hadc1);
    HAL_TIM_Base_Start_IT(&htim2);
    // HAL_TIM_PWM_Start(&htim1, TIM_CHANNEL_1);
    // HAL_TIMEx_PWMN_Start(&htim1, TIM_CHANNEL_1);

    // HAL_TIM_PWM_Start(&htim1, TIM_CHANNEL_2);
    // HAL_TIMEx_PWMN_Start(&htim1, TIM_CHANNEL_2);

    // HAL_TIM_PWM_Start(&htim1, TIM_CHANNEL_3);
    // HAL_TIMEx_PWMN_Start(&htim1, TIM_CHANNEL_3);

    /* USER CODE END 2 */

    /* Infinite loop */
    /* USER CODE BEGIN WHILE */
    while (1)
    {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
    }
    /* USER CODE END 3 */
}
