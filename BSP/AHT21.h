#ifndef _AHT21_H__
#define _AHT21_H__

#include "stm32f4xx.h"
#include "stm32f4xx_hal.h"
#include "II2C_Soft_HAL.h"
#include "FreeRTOS.h"
#include "cmsis_os.h"

uint8_t AHT21_ReadyStatus_Get(void);
uint8_t AHT21_Init(void);
uint8_t AHT21_GetTempAndHumdi(float* T, float* RH);
#endif
