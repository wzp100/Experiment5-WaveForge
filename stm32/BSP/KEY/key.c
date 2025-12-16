#include "key.h"



//����ɨ�躯��
GPIO_PinState Key_Scan(GPIO_TypeDef* GPIOx, uint16_t GPIO_Pin)
 {
     /*����Ƿ��а������£���������Ϊ�͵�ƽ,��RESET */
     if (HAL_GPIO_ReadPin(GPIOx,GPIO_Pin) == GPIO_PIN_RESET ) {
         /*�ȴ������ͷ� */
//         while (HAL_GPIO_ReadPin(GPIOx,GPIO_Pin) == GPIO_PIN_RESET);
         return  GPIO_PIN_RESET;
     } else
         return GPIO_PIN_SET;
 }
 int Which_Key(void)
 {
    if(Key_Scan(KEY1_GPIO_Port,KEY1_Pin) == GPIO_PIN_RESET)//
		{
			/* �жϵ�����1ʱ��������ݲ�*/
            return 1;
		}
    else if (Key_Scan(KEY2_GPIO_Port,KEY2_Pin) == GPIO_PIN_RESET)
    {
      /* ����Ϊ���ǲ� */
      return 2;
    }
    else if (Key_Scan(KEY3_GPIO_Port,KEY3_Pin) == GPIO_PIN_RESET)
    {
      /* ����Ϊ���� */
      return 3;
    }
    else if (Key_Scan(KEY4_GPIO_Port,KEY4_Pin) == GPIO_PIN_RESET)
    {
      /* ����Ϊ���Ҳ� */
      return 4;
    }
    return 0;
 }
