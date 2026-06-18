#include "EM7028.h"

// 初始化状态
#define EM7028_INIT_SUCCEED              0
#define EM7028_INIT_FAILED               1

// 寄存器地址
#define EM7028_PRODUCT_ID                0x36
#define EM7028_I2C_ADDR                  0x24
#define EM7028_ID_REG                    0x00
#define EM7028_CONFIGURE_REG             0x01
#define EM7028_INTERRUPT_REG             0x02
#define EM7028_HRS_LT_L_REG              0x03
#define EM7028_HRS_LT_H_REG              0x04 
#define EM7028_HRS_HT_L_REG              0x05
#define EM7028_HRS_HT_H_REG              0x06
#define EM7028_HRS2_LED_CURRENT_REG      0x07
#define EM7028_HRS_DATA_OFFSET_REG       0x08
#define EM7028_HRS_HRS2_CTRL_REG         0x09
#define EM7028_HRS_GAIN_CTRL_REG         0x0A
#define EM7028_HRS1_CTRL_REG             0x0D
#define EM7028_INT_CTRL_REG              0x0E
#define EM7028_HRS2_DATA0_L_REG          0x20
#define EM7028_HRS2_DATA0_H_REG          0x21
#define EM7028_HRS1_DATA0_L_REG          0x28
#define EM7028_HRS1_DATA0_H_REG          0x29


// 配置值
#define EM7028_CONFIGURE_VALUE           0x08
#define EM7028_HRS_DATA_OFFSET_VALUE     0x00
#define EM7028_HRS1_CTRL_VALUE           0xC3
#define EM7028_INT_CTRL_VALUE            0x00
#define EM7028_DISABLE_VALUE             0x00
#define EM7028_HRS_GAIN_CTRL_VALUE       0x7F

// 数据读取
#define EM7028_DATA_H_BYTE               EM7028_HRS1_DATA0_H_REG
#define EM7028_DATA_L_BYTE               EM7028_HRS1_DATA0_L_REG
#define EM7028_DATA_16BIT(high, low)     (((uint16_t)(high) << 8) | (low))

#define EM7028_INIT_DELAY_MS             10

I2C_Bus EM7028_Struct = {
    .IC_SDA_PORT = GPIOB,
    .IC_SCL_PORT = GPIOB,
    .IC_SDA_PIN = GPIO_PIN_13,
    .IC_SCL_PIN = GPIO_PIN_14,
};

/******************************************************************************
    函数说明：EM7028获取产品ID
    入口数据：无
    返回值：产品ID
******************************************************************************/
uint8_t EM7028_Get_ID(void)
{
    uint8_t id;
    I2C_Soft_ReadOneByte(&EM7028_Struct, EM7028_I2C_ADDR, EM7028_ID_REG, &id);
    return id;     
}

/******************************************************************************
    函数说明：EM7028初始化
    入口数据：无
    返回值：0=成功, 1=失败
******************************************************************************/
uint8_t EM7028_Init(void)
{
    uint8_t id;
    
    __HAL_RCC_GPIOB_CLK_ENABLE();
    I2C_Soft_Init(&EM7028_Struct);
    
    I2C_Soft_ReadOneByte(&EM7028_Struct, EM7028_I2C_ADDR, EM7028_ID_REG, &id);
    osDelay(EM7028_INIT_DELAY_MS);
    
    if(id != EM7028_PRODUCT_ID){
        return EM7028_INIT_FAILED;
    }
    
    I2C_Soft_WriteOneByte(&EM7028_Struct, EM7028_I2C_ADDR, EM7028_CONFIGURE_REG, EM7028_DISABLE_VALUE);
    I2C_Soft_WriteOneByte(&EM7028_Struct, EM7028_I2C_ADDR, EM7028_HRS_DATA_OFFSET_REG, EM7028_HRS_DATA_OFFSET_VALUE);
    I2C_Soft_WriteOneByte(&EM7028_Struct, EM7028_I2C_ADDR, EM7028_HRS1_CTRL_REG, EM7028_HRS1_CTRL_VALUE);
    I2C_Soft_WriteOneByte(&EM7028_Struct, EM7028_I2C_ADDR, EM7028_INT_CTRL_REG, EM7028_INT_CTRL_VALUE);
    I2C_Soft_WriteOneByte(&EM7028_Struct, EM7028_I2C_ADDR, EM7028_HRS_GAIN_CTRL_REG, EM7028_HRS_GAIN_CTRL_VALUE);
    
    return EM7028_INIT_SUCCEED;
}

/******************************************************************************
    函数说明：EM7028使能
    入口数据：无
    返回值：无
******************************************************************************/
void EM7028_Enable(void)
{
    I2C_Soft_WriteOneByte(&EM7028_Struct, EM7028_I2C_ADDR, EM7028_CONFIGURE_REG, EM7028_CONFIGURE_VALUE);
}

/******************************************************************************
    函数说明：EM7028失能
    入口数据：无
    返回值：无
******************************************************************************/
void EM7028_Disable(void)
{
    I2C_Soft_WriteOneByte(&EM7028_Struct, EM7028_I2C_ADDR, EM7028_CONFIGURE_REG, EM7028_DISABLE_VALUE);
}

/******************************************************************************
    函数说明：EM7028获取数据
    入口数据：无
    返回值：HRS1值
******************************************************************************/
uint16_t EM7028_Get_Data(void)
{
    uint8_t data_h, data_l;

    I2C_Soft_ReadOneByte(&EM7028_Struct, EM7028_I2C_ADDR, EM7028_HRS1_DATA0_H_REG, &data_h);
    I2C_Soft_ReadOneByte(&EM7028_Struct, EM7028_I2C_ADDR, EM7028_HRS1_DATA0_L_REG, &data_l);
    
    return EM7028_DATA_16BIT(data_h, data_l);
}
