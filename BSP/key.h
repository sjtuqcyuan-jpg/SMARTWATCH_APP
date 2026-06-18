#ifndef _KEY_H__
#define _KEY_H__ 

#include "stm32f4xx.h"
#include "stm32f4xx_hal.h"
#include "II2C_Soft_HAL.h"
#include "cmsis_os.h"

#define KEY1_PORT GPIOA
#define KEY1_PIN GPIO_PIN_5

#define KEY2_PORT GPIOA
#define KEY2_PIN GPIO_PIN_4

#define KEY1_READ HAL_GPIO_ReadPin(KEY1_PORT,KEY1_PIN)
#define KEY2_READ HAL_GPIO_ReadPin(KEY2_PORT,KEY2_PIN)

void KEY_GPIOInit(void);
#endif



