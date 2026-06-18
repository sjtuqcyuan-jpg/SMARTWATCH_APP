#ifndef _EM7028_H__
#define _EM7028_H__

#include "stm32f4xx.h"
#include "stm32f4xx_hal.h"
#include "FreeRTOS.h"
#include "cmsis_os.h"
#include "II2C_Soft_HAL.h"

uint8_t EM7028_Get_ID(void);
uint8_t EM7028_Init(void);
void EM7028_Enable(void);
void EM7028_Disable(void);
uint16_t EM7028_Get_Data(void);

#endif
