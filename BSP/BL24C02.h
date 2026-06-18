#ifndef _BL24C02_H__
#define _BL24C02_H__

#include "stm32f4xx.h"
#include "stm32f4xx_hal.h"
#include "II2C_Soft_HAL.h"
#include "delay.h"

#define BL24C02_ADDRESS 0X50

void BL24C02_Init(void);
uint8_t BL24C02_Read(uint8_t reg, uint8_t len, uint8_t* buff);
uint8_t BL24C02_Write(uint8_t reg, uint8_t len, uint8_t* buff);
#endif

