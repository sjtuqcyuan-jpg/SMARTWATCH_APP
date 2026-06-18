#ifndef _LSM303DLHC_H__
#define _LSM303DLHC_H__

#include "stm32f4xx.h"
#include "stm32f4xx_hal.h"
#include "FreeRTOS.h"
#include "cmsis_os.h"
#include "II2C_Soft_HAL.h"
#include "delay.h"
#include <math.h>
#include <stdio.h>

extern volatile uint8_t CompassPage_Is_Calibrating;

void LSM303DLHC_ReadOneReg(uint8_t reg, uint8_t* data);
void LSM303DLHC_ReadMultiReg(uint8_t reg, uint8_t* data, uint16_t len);
void LSM303DLHC_WriteOneReg(uint8_t reg, uint8_t data);
void LSM303DLHC_WriteMultiReg(uint8_t reg, uint8_t* data, uint16_t len);
uint8_t LSM303DLHC_Init(void);
void LSM303DLHC_IsDataReady(uint8_t* status);
void LSM303DLHC_Sleep(void);
void LSM303DLHC_WakeUp(void);
void LSM303DLHC_ReadAcc(int16_t* AccX, int16_t* AccY, int16_t* AccZ);
void LSM303DLHC_ReadMag(float* MagX, float* MagY, float* MagZ);
void Mag_Calibrate(float* MagX, float* MagY, float* MagZ);
float LSM303DLHC_Azimuth_Calculate(int16_t AccX, int16_t AccY, int16_t AccZ, float MagX, float MagY, float MagZ);
#endif
