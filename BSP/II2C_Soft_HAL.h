#ifndef _II2C_SOFT_HAL_H__
#define _II2C_SOFT_HAL_H__

#include "stm32f4xx.h"
#include "stm32f4xx_hal.h"
#include "delay.h"

typedef struct{
    GPIO_TypeDef * IC_SDA_PORT;
    GPIO_TypeDef * IC_SCL_PORT;
    uint16_t IC_SDA_PIN;
    uint16_t IC_SCL_PIN;
}I2C_Bus;

void I2C_Soft_Init(I2C_Bus* bus);
void I2C_Soft_SCL_Write(I2C_Bus* bus, uint8_t val);
void I2C_Soft_SDA_Write(I2C_Bus* bus, uint8_t val);
uint8_t  I2C_Soft_SDA_Read(I2C_Bus* bus);
void I2C_Soft_Start(I2C_Bus* bus);
void I2C_Soft_Stop(I2C_Bus* bus);
void I2C_Soft_SendData(I2C_Bus* bus, uint8_t data);
void I2C_Send_Ack(I2C_Bus* bus, uint8_t ACK);
uint8_t I2C_Soft_ReceiveData(I2C_Bus* bus);
uint8_t I2C_Wait_Ack(I2C_Bus* bus);
uint8_t I2C_Soft_WriteOneByte(I2C_Bus* bus, uint8_t addr, uint8_t reg, uint8_t data);
uint8_t I2C_Soft_WriteMutilBytes(I2C_Bus* bus, uint8_t addr, uint8_t reg, uint8_t* data, uint16_t len);
uint8_t I2C_Soft_ReadOneByte(I2C_Bus* bus, uint8_t addr, uint8_t reg, uint8_t* data);
uint8_t I2C_Soft_ReadMutilBytes(I2C_Bus* bus, uint8_t addr, uint8_t reg, uint8_t* buff, uint16_t len);
#endif
