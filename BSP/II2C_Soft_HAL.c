//#include "I2C_Soft_HAL.h"
//#include "delay.h"

///******************************************************************************
//    函数说明：软件I2C引脚初始化
//    入口数据：
//        bus I2C结构体
//    返回值：无
//******************************************************************************/
//void I2C_Soft_Init(I2C_Bus* bus){
//     GPIO_InitTypeDef GPIO_InitStructure = {0};
//     GPIO_InitStructure.Pin = bus->IIC_SCL_PIN;
//     GPIO_InitStructure.Mode = GPIO_MODE_OUTPUT_OD;
//     GPIO_InitStructure.Pull = GPIO_PULLUP;
//     GPIO_InitStructure.Speed = GPIO_SPEED_FREQ_HIGH;
//     HAL_GPIO_Init(bus->IIC_SCL_PORT, &GPIO_InitStructure);
//     
//     GPIO_InitStructure.Pin = bus->IIC_SDA_PIN;
//     HAL_GPIO_Init(bus->IIC_SDA_PORT, &GPIO_InitStructure);
//     
//     HAL_GPIO_WritePin(bus->IIC_SCL_PORT, bus->IIC_SCL_PIN, I2C_GPIO_SET);
//     HAL_GPIO_WritePin(bus->IIC_SDA_PORT, bus->IIC_SDA_PIN, I2C_GPIO_SET);
//}

///******************************************************************************
//    函数说明：软件I2C SCL写
//    入口数据：
//        bus I2C结构体
//        val 写入值
//    返回值：无
//******************************************************************************/
//void I2C_Soft_SCL_Write(I2C_Bus* bus, uint8_t val){
////    HAL_GPIO_WritePin(bus->IIC_SCL_PORT, bus->IIC_SCL_PIN, (GPIO_PinState)val);
//  if(val != GPIO_PIN_RESET)
//  {
//    bus->IIC_SCL_PORT->BSRR = bus->IIC_SCL_PIN;
//  }
//  else
//  {
//    bus->IIC_SCL_PORT->BSRR = (uint32_t)bus->IIC_SCL_PIN << 16U;
//  }
//}

///******************************************************************************
//    函数说明：软件I2C SCL写
//    入口数据：
//        bus I2C结构体
//        val 写入值
//    返回值：无
//******************************************************************************/
//void I2C_Soft_SDA_Write(I2C_Bus* bus, uint8_t val){
////    HAL_GPIO_WritePin(bus->IIC_SDA_PORT, bus->IIC_SDA_PIN, (GPIO_PinState)val);
//   if(val != GPIO_PIN_RESET)
//  {
//    bus->IIC_SDA_PORT->BSRR = bus->IIC_SDA_PIN;
//  }
//  else
//  {
//    bus->IIC_SDA_PORT->BSRR = (uint32_t)bus->IIC_SDA_PIN << 16U;
//  }
//}

///******************************************************************************
//    函数说明：软件I2C SDA读
//    入口数据：
//        bus I2C结构体
//    返回值：SDA值
//******************************************************************************/
//uint8_t  I2C_Soft_SDA_Read(I2C_Bus* bus){
//     return HAL_GPIO_ReadPin(bus->IIC_SDA_PORT, bus->IIC_SDA_PIN);
//}

///******************************************************************************
//    函数说明：软件I2C 开始
//    入口数据：
//        bus I2C结构体
//    返回值：无
//******************************************************************************/
//void I2C_Soft_Start(I2C_Bus* bus){
//    I2C_Soft_SDA_Write(bus, 1);
//    delay_us(10);
//    I2C_Soft_SCL_Write(bus, 1);
//    delay_us(10);
//    I2C_Soft_SDA_Write(bus, 0);
//    delay_us(10);
//    I2C_Soft_SCL_Write(bus, 0);
//    delay_us(10);
//}

///******************************************************************************
//    函数说明：软件I2C 停止
//    入口数据：
//        bus I2C结构体
//    返回值：无
//******************************************************************************/
//void I2C_Soft_Stop(I2C_Bus* bus){
//    I2C_Soft_SDA_Write(bus, 0);
//    delay_us(5);
//    I2C_Soft_SCL_Write(bus,1);
//    delay_us(5);
//    I2C_Soft_SDA_Write(bus, 1);
//    delay_us(5);
//}

///******************************************************************************
//    函数说明：软件I2C 发送数据
//    入口数据：
//        bus I2C结构体
//        data 发送的数据 
//    返回值：无
//******************************************************************************/
//void I2C_Soft_SendData(I2C_Bus* bus, uint8_t data){
//    uint8_t i = 0;
//    for(i = 0; i < 8; ++i){
//        I2C_Soft_SDA_Write(bus, !!((0x80 >> i) & data));
//        delay_us(5);
//        I2C_Soft_SCL_Write(bus, 1);
//        delay_us(5);
//        I2C_Soft_SCL_Write(bus, 0);
//        delay_us(5);
//    }
//}

///******************************************************************************
//    函数说明：软件I2C 发送ACK
//    入口数据：
//        bus I2C结构体
//        ACK 发送的数据 
//    返回值：无
//******************************************************************************/
//void I2C_Send_Ack(I2C_Bus* bus, uint8_t ACK){
//    I2C_Soft_SDA_Write(bus, ACK);
//    delay_us(5);
//    I2C_Soft_SCL_Write(bus, 1);
//    delay_us(5);
//    I2C_Soft_SCL_Write(bus, 0);
//}

///******************************************************************************
//    函数说明：软件I2C 接收数据
//    入口数据：
//        bus I2C结构体 
//    返回值：接收的数据
//******************************************************************************/
//uint8_t I2C_Soft_ReceiveData(I2C_Bus* bus){
//    uint8_t data = 0;
//    uint8_t i = 0;
//    I2C_Soft_SDA_Write(bus, 1);
//    for(i = 0; i < 8; ++i){
//        I2C_Soft_SCL_Write(bus, 1);
//        delay_us(20);
//        if(I2C_Soft_SDA_Read(bus)){
//            data |= (0x80 >> i); 
//        }
//        delay_us(5);
//        I2C_Soft_SCL_Write(bus, 0);
//        delay_us(5);
//    }
//    return data;
//}    

///******************************************************************************
//    函数说明：软件I2C 等待ACK
//    入口数据：
//        bus I2C结构体 
//    返回值：接收的ACK
//******************************************************************************/
//uint8_t I2C_Wait_Ack(I2C_Bus* bus){
//    uint8_t ACK = 0; 
//    uint8_t timeOut = 5;
//    I2C_Soft_SDA_Write(bus, 1);
//    delay_us(5);
//    I2C_Soft_SCL_Write(bus, 1);
//    delay_us(5);
//    while(I2C_Soft_SDA_Read(bus)) {
//        timeOut--;
//        delay_us(1);
//        if(0 == timeOut) {
//            I2C_Soft_Stop(bus);
//            return I2C_SOFT_ERROR;
//        }
//    }
//    I2C_Soft_SCL_Write(bus, 0);
//    delay_us(5);
//    return ACK;
//}

///******************************************************************************
//    函数说明：软件I2C 写1 字节
//    入口数据：
//        bus I2C结构体
//        addr 从设备地址
//        reg 从设备寄存器地址
//        data 要写入的数据
//    返回值：通信状态
//******************************************************************************/
//uint8_t I2C_Soft_WriteOneByte(I2C_Bus* bus, uint8_t addr, uint8_t reg, uint8_t data){
//    I2C_Soft_Start(bus);
//    I2C_Soft_SendData(bus, addr << 1);
//    if(I2C_Wait_Ack(bus)){
//        I2C_Soft_Stop(bus);
//        return I2C_SOFT_ERROR;
//    }
//    I2C_Soft_SendData(bus, reg);
//    if(I2C_Wait_Ack(bus)){
//        I2C_Soft_Stop(bus);
//        return I2C_SOFT_ERROR;
//    }
//    I2C_Soft_SendData(bus, data);
//    if(I2C_Wait_Ack(bus)){
//        I2C_Soft_Stop(bus);
//        return I2C_SOFT_ERROR;
//    }
//    I2C_Soft_Stop(bus);
//    return I2C_SOFT_ACK;
//}

///******************************************************************************
//    函数说明：软件I2C 写1 字节
//    入口数据：
//        bus I2C结构体
//        addr 从设备地址
//        reg 从设备寄存器地址
//        data 要写入的数据数组
//    返回值：通信状态
//******************************************************************************/
//uint8_t I2C_Soft_WriteMutilBytes(I2C_Bus* bus, uint8_t addr, uint8_t reg, uint8_t* data, uint16_t len){
//    uint16_t i = 0;
//    I2C_Soft_Start(bus);
//    I2C_Soft_SendData(bus, addr << 1);
//    if(I2C_Wait_Ack(bus)){
//        I2C_Soft_Stop(bus);
//        return I2C_SOFT_ERROR;
//    };
//    I2C_Soft_SendData(bus, reg);
//    if(I2C_Wait_Ack(bus)){ 
//        I2C_Soft_Stop(bus);
//        return I2C_SOFT_ERROR;
//    }
//    for(i = 0; i < len; ++i){
//        I2C_Soft_SendData(bus, *data);
//        data++;
//        if(I2C_Wait_Ack(bus)){ // 检查每个字节的 ACK
//            I2C_Soft_Stop(bus);
//            return I2C_SOFT_ERROR;
//        }

//    }
//    I2C_Soft_Stop(bus);
//    return I2C_SOFT_ACK;
//}

///******************************************************************************
//    函数说明：软件I2C 读1 字节
//    入口数据：
//        bus I2C结构体
//        addr 从设备地址
//        reg 从设备寄存器地址
//        data 要写入的数据数组
//    返回值：通信状态
//******************************************************************************/
//uint8_t I2C_Soft_ReadOneByte(I2C_Bus* bus, uint8_t addr, uint8_t reg, uint8_t* data){
//    I2C_Soft_Start(bus);
//    I2C_Soft_SendData(bus, addr << 1);
//    if(I2C_Wait_Ack(bus)){
//        I2C_Soft_Stop(bus);
//        return I2C_SOFT_ERROR;
//    }
//    I2C_Soft_SendData(bus, reg);
//    if(I2C_Wait_Ack(bus)){
//        I2C_Soft_Stop(bus);
//        return I2C_SOFT_ERROR;
//    }
//    I2C_Soft_Start(bus);
//    I2C_Soft_SendData(bus, (addr << 1) | 0x01);
//    *data = I2C_Soft_ReceiveData(bus);
//    I2C_Send_Ack(bus, I2C_SOFT_NACK);
//    I2C_Soft_Stop(bus);
//    return I2C_SOFT_ACK;
//}

///******************************************************************************
//    函数说明：软件I2C 读多个 字节
//    入口数据：
//        bus I2C结构体
//        addr 从设备地址
//        reg 从设备寄存器地址
//        buff 要写入的数据数组
//        len 数据长度
//    返回值：通信状态
//******************************************************************************/
//uint8_t I2C_Soft_ReadMutilBytes(I2C_Bus* bus, uint8_t addr, uint8_t reg, uint8_t* buff, uint16_t len){
//    uint8_t i = 0;
//    I2C_Soft_Start(bus);
//    I2C_Soft_SendData(bus, addr << 1);
//    if(I2C_Wait_Ack(bus)){
//        I2C_Soft_Stop(bus);
//        return I2C_SOFT_ERROR;
//    }
//    I2C_Soft_SendData(bus, reg);
//    if(I2C_Wait_Ack(bus)){
//        I2C_Soft_Stop(bus);
//        return I2C_SOFT_ERROR;
//    }
//    I2C_Soft_Start(bus);
//    I2C_Soft_SendData(bus, (addr << 1) | 0x01);
//    for(i = 0; i < len; ++i){
//        *buff = I2C_Soft_ReceiveData(bus);
//        buff++;
//        if(i < len - 1){
//            I2C_Send_Ack(bus, I2C_SOFT_ACK);
//        }
//    }
//    I2C_Send_Ack(bus, I2C_SOFT_NACK);
//    I2C_Soft_Stop(bus);
//    return I2C_SOFT_ACK;
//}

/******* 成功运行代码 *******/

#include "II2C_Soft_HAL.h"

// ==================== 宏定义 ====================

// 结构体初始化
#define ZERO_INIT                     0
#define DATA_INIT_VALUE               0

// I2C 时序参数（微秒）
#define I2C_DELAY_1_US                1
#define I2C_DELAY_2_US                2
#define I2C_DELAY_5_US                5
#define I2C_DELAY_10_US               10

#define I2C_PIN_LEVEL_HIGH            1
#define I2C_PIN_LEVEL_LOW             0

// 数据位掩码
#define I2C_DATA_MSB_MASK             0x80  // 最高位掩码

// I2C 数据位数
#define I2C_BITS_PER_BYTE             8

// I2C 超时计数
#define I2C_WAIT_ACK_TIMEOUT          5
#define I2C_TIMEOUT_ZERO              0

// I2C 地址偏移
#define I2C_ADDR_SHIFT                1
#define I2C_ADDR_READ_MASK            0x01

// 多字节读取最后一个字节偏移量
#define I2C_LAST_BYTE_OFFSET          1

// I2C ACK/NACK 状态
#define I2C_SOFT_ACK                  0
#define I2C_SOFT_NACK                 1

// I2C 错误状态
#define I2C_SOFT_ERROR                0

// 循环初始值
#define I2C_LOOP_START                0
#define I2C_LOOP_INCREMENT            1

// 设置引脚高低电平（使用BSRR）
#define PIN_SET(port, pin)   ((port)->BSRR = (pin))
#define PIN_RESET(port, pin) ((port)->BSRR = ((uint32_t)(pin) << 16U))

/******************************************************************************
    函数说明：SDA线输入模式配置
******************************************************************************/
static void SDA_Input_Mode(I2C_Bus* bus)
{
    GPIO_InitTypeDef GPIO_InitStructure = {ZERO_INIT};
    GPIO_InitStructure.Pin = bus->IC_SDA_PIN;
    GPIO_InitStructure.Mode = GPIO_MODE_INPUT;
    GPIO_InitStructure.Pull = GPIO_PULLUP;
    GPIO_InitStructure.Speed = GPIO_SPEED_FREQ_HIGH;
    HAL_GPIO_Init(bus->IC_SDA_PORT, &GPIO_InitStructure);
}

/******************************************************************************
    函数说明：SDA线输出模式配置（开漏）
******************************************************************************/
static void SDA_Output_Mode(I2C_Bus* bus)
{
    GPIO_InitTypeDef GPIO_InitStructure = {ZERO_INIT};
    GPIO_InitStructure.Pin = bus->IC_SDA_PIN;
    GPIO_InitStructure.Mode = GPIO_MODE_OUTPUT_OD;
    GPIO_InitStructure.Pull = GPIO_NOPULL;
    GPIO_InitStructure.Speed = GPIO_SPEED_FREQ_HIGH;
    HAL_GPIO_Init(bus->IC_SDA_PORT, &GPIO_InitStructure);
}

/******************************************************************************
    函数说明：软件I2C引脚初始化
******************************************************************************/
void I2C_Soft_Init(I2C_Bus* bus){
    // SCL 配置为开漏输出（标准I2C）
    GPIO_InitTypeDef GPIO_InitStructure = {ZERO_INIT};
    GPIO_InitStructure.Pin = bus->IC_SCL_PIN;
    GPIO_InitStructure.Mode = GPIO_MODE_OUTPUT_OD;
    GPIO_InitStructure.Pull = GPIO_PULLUP;
    GPIO_InitStructure.Speed = GPIO_SPEED_FREQ_HIGH;
    HAL_GPIO_Init(bus->IC_SCL_PORT, &GPIO_InitStructure);
    
    // SDA 先配置为输出模式
    SDA_Output_Mode(bus);
    
    // 初始化总线为空闲状态
    PIN_SET(bus->IC_SCL_PORT, bus->IC_SCL_PIN);
    PIN_SET(bus->IC_SDA_PORT, bus->IC_SDA_PIN);
}

/******************************************************************************
    函数说明：软件I2C SCL写
******************************************************************************/
void I2C_Soft_SCL_Write(I2C_Bus* bus, uint8_t val){
    if(val != I2C_PIN_LEVEL_LOW) {
        PIN_SET(bus->IC_SCL_PORT, bus->IC_SCL_PIN);
    } else {
        PIN_RESET(bus->IC_SCL_PORT, bus->IC_SCL_PIN);
    }
}

/******************************************************************************
    函数说明：软件I2C SDA写
******************************************************************************/
void I2C_Soft_SDA_Write(I2C_Bus* bus, uint8_t val){
    if(val != I2C_PIN_LEVEL_LOW) {
        PIN_SET(bus->IC_SDA_PORT, bus->IC_SDA_PIN);
    } else {
        PIN_RESET(bus->IC_SDA_PORT, bus->IC_SDA_PIN);
    }
}

/******************************************************************************
    函数说明：软件I2C SDA读
******************************************************************************/
uint8_t I2C_Soft_SDA_Read(I2C_Bus* bus){
    return (HAL_GPIO_ReadPin(bus->IC_SDA_PORT, bus->IC_SDA_PIN) == GPIO_PIN_SET) ? I2C_PIN_LEVEL_HIGH : I2C_PIN_LEVEL_LOW;
}

/******************************************************************************
    函数说明：软件I2C 开始
******************************************************************************/
void I2C_Soft_Start(I2C_Bus* bus){
    SDA_Output_Mode(bus);           // 确保SDA为输出模式
    I2C_Soft_SDA_Write(bus, I2C_PIN_LEVEL_HIGH);
    delay_us(I2C_DELAY_2_US);
    I2C_Soft_SCL_Write(bus, I2C_PIN_LEVEL_HIGH);
    delay_us(I2C_DELAY_1_US);
    I2C_Soft_SDA_Write(bus, I2C_PIN_LEVEL_LOW);
    delay_us(I2C_DELAY_1_US);
    I2C_Soft_SCL_Write(bus, I2C_PIN_LEVEL_LOW);
    delay_us(I2C_DELAY_1_US);
}


/******************************************************************************
    函数说明：软件I2C 停止
******************************************************************************/
void I2C_Soft_Stop(I2C_Bus* bus){
    SDA_Output_Mode(bus);           // 确保SDA为输出模式
    I2C_Soft_SCL_Write(bus, I2C_PIN_LEVEL_LOW);
    delay_us(I2C_DELAY_2_US);
    I2C_Soft_SDA_Write(bus, I2C_PIN_LEVEL_LOW);
    delay_us(I2C_DELAY_1_US);
    I2C_Soft_SCL_Write(bus, I2C_PIN_LEVEL_HIGH);
    delay_us(I2C_DELAY_1_US);
    I2C_Soft_SDA_Write(bus, I2C_PIN_LEVEL_HIGH);
    delay_us(I2C_DELAY_1_US);
}

/******************************************************************************
    函数说明：软件I2C 发送数据
******************************************************************************/
void I2C_Soft_SendData(I2C_Bus* bus, uint8_t data){
    uint8_t i = I2C_BITS_PER_BYTE;
    SDA_Output_Mode(bus);           // 确保SDA为输出模式
    while(i--) {
        I2C_Soft_SCL_Write(bus, I2C_PIN_LEVEL_LOW);
        delay_us(I2C_DELAY_2_US);
        I2C_Soft_SDA_Write(bus, (data & I2C_DATA_MSB_MASK) ? I2C_PIN_LEVEL_HIGH : I2C_PIN_LEVEL_LOW);
        delay_us(I2C_DELAY_1_US);
        data <<= I2C_ADDR_SHIFT;
        delay_us(I2C_DELAY_1_US);
        I2C_Soft_SCL_Write(bus, I2C_PIN_LEVEL_HIGH);
        delay_us(I2C_DELAY_1_US);
    }
    I2C_Soft_SCL_Write(bus, I2C_PIN_LEVEL_LOW);
    delay_us(I2C_DELAY_2_US);
}

/******************************************************************************
    函数说明：软件I2C 发送ACK
******************************************************************************/
void I2C_Send_Ack(I2C_Bus* bus, uint8_t ACK){
    SDA_Output_Mode(bus);
    I2C_Soft_SDA_Write(bus, ACK);  
    delay_us(I2C_DELAY_1_US);
    I2C_Soft_SCL_Write(bus, I2C_PIN_LEVEL_HIGH);
    delay_us(I2C_DELAY_1_US);
    I2C_Soft_SCL_Write(bus, I2C_PIN_LEVEL_LOW);
    delay_us(I2C_DELAY_1_US);
}

/******************************************************************************
    函数说明：软件I2C 接收数据
******************************************************************************/
uint8_t I2C_Soft_ReceiveData(I2C_Bus* bus){
    unsigned char i = I2C_BITS_PER_BYTE;
    unsigned char data = DATA_INIT_VALUE;
    
    SDA_Input_Mode(bus);            // 切换为输入模式
    while(i--) {
        data <<= I2C_ADDR_SHIFT;
        I2C_Soft_SCL_Write(bus, I2C_PIN_LEVEL_LOW);
        delay_us(I2C_DELAY_2_US);
        I2C_Soft_SCL_Write(bus, I2C_PIN_LEVEL_HIGH);
        delay_us(I2C_DELAY_1_US);
        data |= I2C_Soft_SDA_Read(bus);
    }
    I2C_Soft_SCL_Write(bus, I2C_PIN_LEVEL_LOW);
    SDA_Output_Mode(bus);           // 恢复输出模式
    return data;
}

/******************************************************************************
    函数说明：软件I2C 等待ACK
******************************************************************************/
uint8_t I2C_Wait_Ack(I2C_Bus* bus){
    unsigned short cErrTime = I2C_WAIT_ACK_TIMEOUT;
    
    SDA_Input_Mode(bus);
    I2C_Soft_SCL_Write(bus, I2C_PIN_LEVEL_HIGH);
    while(I2C_Soft_SDA_Read(bus)) {
        cErrTime--;
        delay_us(I2C_DELAY_1_US);
        if(I2C_TIMEOUT_ZERO == cErrTime) {
            SDA_Output_Mode(bus);
            I2C_Soft_Stop(bus);
            return I2C_SOFT_ERROR;
        }
    }
    SDA_Output_Mode(bus);
    I2C_Soft_SCL_Write(bus, I2C_PIN_LEVEL_LOW);
    delay_us(I2C_DELAY_2_US);
    return I2C_SOFT_ACK;
}

/******************************************************************************
    函数说明：软件I2C 写1字节
******************************************************************************/
uint8_t I2C_Soft_WriteOneByte(I2C_Bus* bus, uint8_t addr, uint8_t reg, uint8_t data){
    I2C_Soft_Start(bus);
    I2C_Soft_SendData(bus, addr << I2C_ADDR_SHIFT);
    if(I2C_Wait_Ack(bus)){
        I2C_Soft_Stop(bus);
        return I2C_SOFT_ERROR;
    }
    I2C_Soft_SendData(bus, reg);
    if(I2C_Wait_Ack(bus)){
        I2C_Soft_Stop(bus);
        return I2C_SOFT_ERROR;
    }
    I2C_Soft_SendData(bus, data);
    if(I2C_Wait_Ack(bus)){
        I2C_Soft_Stop(bus);
        return I2C_SOFT_ERROR;
    }
    I2C_Soft_Stop(bus);
    return I2C_SOFT_ACK;
}

/******************************************************************************
    函数说明：软件I2C 写多字节
******************************************************************************/
uint8_t I2C_Soft_WriteMutilBytes(I2C_Bus* bus, uint8_t addr, uint8_t reg, uint8_t* data, uint16_t len){
    uint16_t i = DATA_INIT_VALUE;
    I2C_Soft_Start(bus);
    I2C_Soft_SendData(bus, addr << I2C_ADDR_SHIFT);
    if(I2C_Wait_Ack(bus)){
        I2C_Soft_Stop(bus);
        return I2C_SOFT_ERROR;
    }
    I2C_Soft_SendData(bus, reg);
    if(I2C_Wait_Ack(bus)){
        I2C_Soft_Stop(bus);
        return I2C_SOFT_ERROR;
    }
    for(i = I2C_LOOP_START; i < len; i++){
        I2C_Soft_SendData(bus, data[i]);
        if(I2C_Wait_Ack(bus)){
            I2C_Soft_Stop(bus);
            return I2C_SOFT_ERROR;
        }
    }
    I2C_Soft_Stop(bus);
    return I2C_SOFT_ACK;
}

/******************************************************************************
    函数说明：软件I2C 读1字节
******************************************************************************/
uint8_t I2C_Soft_ReadOneByte(I2C_Bus* bus, uint8_t addr, uint8_t reg, uint8_t* data){
    I2C_Soft_Start(bus);
    I2C_Soft_SendData(bus, addr << I2C_ADDR_SHIFT);
    if(I2C_Wait_Ack(bus)){
        I2C_Soft_Stop(bus);
        return I2C_SOFT_ERROR;
    }
    I2C_Soft_SendData(bus, reg);
    if(I2C_Wait_Ack(bus)){
        I2C_Soft_Stop(bus);
        return I2C_SOFT_ERROR;
    }
    I2C_Soft_Start(bus);
    I2C_Soft_SendData(bus, (addr << I2C_ADDR_SHIFT) | I2C_ADDR_READ_MASK);
    if(I2C_Wait_Ack(bus)){
        I2C_Soft_Stop(bus);
        return I2C_SOFT_ERROR;
    }
    *data = I2C_Soft_ReceiveData(bus);
    I2C_Send_Ack(bus, I2C_SOFT_NACK);
    I2C_Soft_Stop(bus);
    return I2C_SOFT_ACK;
}

/******************************************************************************
    函数说明：软件I2C 读多字节
******************************************************************************/
uint8_t I2C_Soft_ReadMutilBytes(I2C_Bus* bus, uint8_t addr, uint8_t reg, uint8_t* buff, uint16_t len){
    uint8_t i = DATA_INIT_VALUE;
    I2C_Soft_Start(bus);
    I2C_Soft_SendData(bus, addr << I2C_ADDR_SHIFT);
    if(I2C_Wait_Ack(bus)){
        I2C_Soft_Stop(bus);
        return I2C_SOFT_ERROR;
    }
    I2C_Soft_SendData(bus, reg);
    if(I2C_Wait_Ack(bus)){
        I2C_Soft_Stop(bus);
        return I2C_SOFT_ERROR;
    }
    I2C_Soft_Start(bus);
    I2C_Soft_SendData(bus, (addr << I2C_ADDR_SHIFT) | I2C_ADDR_READ_MASK);
    if(I2C_Wait_Ack(bus)){
        I2C_Soft_Stop(bus);
        return I2C_SOFT_ERROR;
    }
    delay_us(I2C_DELAY_10_US);
    for(i = I2C_LOOP_START; i < len; i++){
        buff[i] = I2C_Soft_ReceiveData(bus);
        if(i < len - I2C_LAST_BYTE_OFFSET){
            I2C_Send_Ack(bus, I2C_SOFT_ACK);
        }else{
            I2C_Send_Ack(bus, I2C_SOFT_NACK);
        }
    }
    I2C_Soft_Stop(bus);
    return I2C_SOFT_ACK;
}
