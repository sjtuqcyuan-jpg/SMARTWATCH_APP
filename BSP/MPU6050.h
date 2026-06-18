#ifndef _MPU6050_H__
#define _MPU6050_H__ 

#include "stm32f4xx.h"
#include "stm32f4xx_hal.h"
#include "FreeRTOS.h"
#include "cmsis_os.h"
#include "II2C_Soft_HAL.h"
#include "delay.h"
#include "inv_mpu.h"
#include "inv_mpu_dmp_motion_driver.h"
#include <math.h>
#include <stdio.h>

#define MPU6050_ADDRESS 0X68
#define MPU6050_ID 0X68
#define MPU6050_INIT_FAILED 1
#define MPU6050_INIT_SUCCEED 0
#define MPU6050_HORIZONTAL 0
#define MPU6050_NOTHORIZONTAL 1
#define SELF_TEST_X 0x0D
#define SELF_TEST_Y 0x0E
#define SELF_TEST_Z 0x0F
#define SELF_TEST_A 0x10
#define SMPLRT_DIV 0x19
#define CONFIG 0x1A
#define GYRO_CONFIG 0x1B
#define ACCEL_CONFIG 0x1C
#define MOT_THR 0x1F
#define MOT_DUR 0x20
#define FIFO_EN 0x23
#define I2C_MST_CTRL 0x24
#define I2C_SLV0_ADDR 0x25
#define I2C_SLV0_REG 0x26
#define I2C_SLV0_CTRL 0x27
#define I2C_SLV1_ADDR 0x28
#define I2C_SLV1_REG 0x29
#define I2C_SLV1_CTRL 0x2A
#define I2C_SLV2_ADDR 0x2B
#define I2C_SLV2_REG 0x2C
#define I2C_SLV2_CTRL 0x2D
#define I2C_SLV3_ADDR 0x2E
#define I2C_SLV3_REG 0x2F
#define I2C_SLV3_CTRL 0x30
#define I2C_SLV4_ADDR 0x31
#define I2C_SLV4_REG 0x32
#define I2C_SLV4_DO 0x33
#define I2C_SLV4_CTRL 0x34
#define I2C_SLV4_DI 0x35
#define I2C_MST_STATUS 0x36
#define INT_PIN_CFG 0x37
#define INT_ENABLE 0X38
#define INT_STATUS 0x3A
#define ACCEL_XOUT_H 0x3B
#define ACCEL_XOUT_L 0x3C
#define ACCEL_YOUT_H 0x3D
#define ACCEL_YOUT_L 0x3E
#define ACCEL_ZOUT_H 0x3F
#define ACCEL_ZOUT_L 0x40
#define TEMP_OUT_H 0x41
#define TEMP_OUT_L 0x42
#define GYRO_XOUT_H 0x43
#define GYRO_XOUT_L 0x44
#define GYRO_YOUT_H 0x45
#define GYRO_YOUT_L 0x46
#define GYRO_ZOUT_H 0x47
#define GYRO_ZOUT_L 0x48
#define I2C_SLV0_DO 0x63
#define I2C_SLV1_DO 0x64
#define I2C_SLV2_DO 0x65
#define I2C_SLV3_DO 0x66
#define I2C_MST_DELAY_CTRL 0x67
#define SIGNAL_PATH_RESET 0x68
#define MOT_DETECT_CTRL 0x69
#define USER_CTRL 0x6A
#define PWR_MGMT_1 0x6B
#define PWR_MGMT_2 0x6C
#define FIFO_COUNTH 0x72
#define FIFO_COUNTL 0x73
#define FIFO_R_W 0x74
#define WHO_AM_I 0x75

extern I2C_Bus MPU6050_Struct;

void MPU6050_Pin_Init(void);
void MPU6050_SetRateAndLPF(uint16_t rate);
uint8_t MPU6050_Init(void);
void MPU6050_DisableMotionInterrupt(void);
void MPU6050_EnableMotionInterrupt(void);
void MPU6050_EnterLowPowerMode(void);
void MPU6050_EnterWristRaiseCheckMode(void);
void MPU6050_EnterNormalMode(void);
void MPU6050_Get_Acc(int16_t* AccX, int16_t* AccY, int16_t* AccZ);
float Acc_UnitConversion(int16_t* Acc);
void MPU6050_Get_Gyro(int16_t* GyroX, int16_t* GyroY, int16_t* GyroZ);
void MPU6050_Cal_Angles(float* roll, float* pitch);
float Acc_UnitConversion(int16_t* Acc);
void MPU6050_Cal_GyroSVM(float* GyroSVM);
uint8_t MPU6050_I2C_Soft_WriteMutilBytes(uint8_t addr, uint8_t reg, uint16_t len, uint8_t* data);
uint8_t MPU6050_I2C_Soft_ReadMutilBytes(uint8_t addr, uint8_t reg, uint16_t len, uint8_t* buff);

//void MPU6050_test(uint8_t* data);
//void MPU6050_test_1(uint8_t* buff);
//void MPU6050_test_w(uint8_t* data);
//void MPU6050_test_W1(uint8_t* data);
#endif
