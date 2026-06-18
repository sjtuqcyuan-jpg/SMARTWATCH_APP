#include "BL24C02.h"

I2C_Bus BL24C02_Struct = {
    .IC_SDA_PORT = GPIOA,
    .IC_SCL_PORT = GPIOA,
    .IC_SDA_PIN = GPIO_PIN_11,
    .IC_SCL_PIN = GPIO_PIN_12,
};

/******************************************************************************
    函数说明：BL24C02初始化
    入口数据：无
    返回值：无
******************************************************************************/
void BL24C02_Init(void){
    __HAL_RCC_GPIOA_CLK_ENABLE();
    I2C_Soft_Init(&BL24C02_Struct);
}

/******************************************************************************
    函数说明：BL24C02读
    入口数据：
        reg 寄存器地址
        len 读取长度
        buff 存储读取数据
    返回值：读取状态值
******************************************************************************/
uint8_t BL24C02_Read(uint8_t reg, uint8_t len, uint8_t* buff){
    return I2C_Soft_ReadMutilBytes(&BL24C02_Struct, BL24C02_ADDRESS, reg, buff, len);
}

/******************************************************************************
    函数说明：BL24C02写
    入口数据：
        reg 寄存器地址
        len 读取长度
        buff 存储写入数据
    返回值：写入状态值
******************************************************************************/
uint8_t BL24C02_Write(uint8_t reg, uint8_t len, uint8_t* buff){
   return I2C_Soft_WriteMutilBytes(&BL24C02_Struct, BL24C02_ADDRESS, reg, buff, len);
}
