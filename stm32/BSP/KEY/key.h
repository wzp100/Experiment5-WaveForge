#ifndef __KEY_H
#define __KEY_H

#include "stm32f1xx_hal.h"
#include "main.h"

 /// @brief ����ɨ��ָ���˿ڣ����ص�ǰ��ƽ
 /// @param GPIOx 
 /// @param GPIO_Pin 
 /// @return 
 GPIO_PinState Key_Scan(GPIO_TypeDef* GPIOx,uint16_t GPIO_Pin);

 /// @brief �ж��ĸ����������£���������Ӧ��ֵ
 /// @return 0���ޣ�1����ݣ�2�����ǣ�3��������4������
 int Which_Key(void);
#endif
