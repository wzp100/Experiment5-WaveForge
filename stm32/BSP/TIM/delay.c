#include "delay.h"


extern TIM_HandleTypeDef htim1;

/* USER CODE BEGIN 1 */
/******************************************

***���ܣ�ʵ��us������ʱ

*******************************************/


void delay_us(uint16_t us)
{
    uint16_t start = __HAL_TIM_GET_COUNTER(&htim1);
    while ((uint16_t)(__HAL_TIM_GET_COUNTER(&htim1) - start) < us) {}
}

/* USER CODE END 1 */
