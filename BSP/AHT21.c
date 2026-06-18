#include "AHT21.h"

// 器件地址
#define AHT21_ADDRESS                   0X38

// 状态初始值
#define STATUS_INIT_VALUE               0

// 循环起始值
#define LOOP_START_INDEX                0

// 器件状态
#define AHT21_READY                     0
#define AHT21_NOTREADY                  2
#define AHT21_INIT_FINISH               0
#define AHT21_READ_FINISH               0
#define AHT21_READ_FAILED               1
#define AHT21_MEASURE_COMPLETE          0

// 返回值定义
#define AHT21_OK                        0
#define AHT21_ERROR                     1
#define AHT21_TIMEOUT                   2
#define AHT21_RETRY_ZERO                0

// 状态位定义
#define AHT21_STATUS_CALIBRATED_MASK    0x08
#define AHT21_STATUS_BUSY_MASK          0x80

// 命令定义
#define AHT21_CMD_INIT                  0xBE
#define AHT21_CMD_TRIGGER               0xAC
#define AHT21_CMD_SOFTRESET             0xBA

// 初始化参数
#define AHT21_INIT_PARAM1               0x08
#define AHT21_INIT_PARAM2               0x00

// 测量参数
#define AHT21_MEASURE_PARAM1            0x33
#define AHT21_MEASURE_PARAM2            0x00

// 时间定义（毫秒）
#define AHT21_POWER_ON_DELAY_MS         100
#define AHT21_INIT_DELAY_MS             10
#define AHT21_MEASURE_WAIT_MS           80
#define AHT21_POLL_DELAY_MS             10

// 重试次数
#define AHT21_RETRY_COUNT               5

// 发送ACK次数
#define AHT21_ACK_COUNT                 5

// I2C NACK/ACK
#define I2C_SOFT_ACK                    0
#define I2C_SOFT_NACK                   1

// data[6] 中的 6
#define AHT21_DATA_LEN                  6

// data[1], data[2], data[3] 中的 1,2,3
#define AHT21_HUMI_BYTE1                1
#define AHT21_HUMI_BYTE2                2
#define AHT21_HUMI_BYTE3                3

// data[3], data[4], data[5] 中的 3,4,5
#define AHT21_TEMP_BYTE1                3
#define AHT21_TEMP_BYTE2                4
#define AHT21_TEMP_BYTE3                5

// 计算常量
#define AHT21_2POW20                    1048576.0f
#define AHT21_HUMI_SCALE                100.0f
#define AHT21_TEMP_SCALE                200.0f
#define AHT21_TEMP_OFFSET               50.0f

// I2C 地址移位
#define AHT21_WRITE_ADDR                (AHT21_ADDRESS << 1)
#define AHT21_READ_ADDR                 ((AHT21_ADDRESS << 1) | 0x01)

// 数据解析宏
#define AHT21_GET_RAW_HUMI(d1,d2,d3)    (((uint32_t)(d1) << 12) | ((uint32_t)(d2) << 4) | ((d3) >> 4))
#define AHT21_GET_RAW_TEMP(d3,d4,d5)    (((uint32_t)((d3) & 0x0F) << 16) | ((uint32_t)(d4) << 8) | (d5))

// 数值转换宏
#define AHT21_CALC_HUMI(raw)            ((float)(raw) * AHT21_HUMI_SCALE / AHT21_2POW20)
#define AHT21_CALC_TEMP(raw)            ((float)(raw) * AHT21_TEMP_SCALE / AHT21_2POW20 - AHT21_TEMP_OFFSET)

I2C_Bus AHT21_Struct = {
    .IC_SDA_PORT = GPIOB,
    .IC_SCL_PORT = GPIOB,
    .IC_SDA_PIN = GPIO_PIN_13,
    .IC_SCL_PIN = GPIO_PIN_14,
};

/******************************************************************************
    函数说明：AHT21状态读取
    入口数据：无
    返回值：0=就绪且已校准, 1=未就绪, 2=I2C错误
******************************************************************************/
uint8_t AHT21_ReadyStatus_Get(void)
{
    uint8_t status = STATUS_INIT_VALUE;
    
    I2C_Soft_Start(&AHT21_Struct);
    I2C_Soft_SendData(&AHT21_Struct, AHT21_READ_ADDR);
    if(I2C_Wait_Ack(&AHT21_Struct)){
        I2C_Soft_Stop(&AHT21_Struct);
        return AHT21_TIMEOUT;
    }
    
    status = I2C_Soft_ReceiveData(&AHT21_Struct);
    I2C_Send_Ack(&AHT21_Struct, I2C_SOFT_NACK);
    I2C_Soft_Stop(&AHT21_Struct);
    
    // 检查校准位
    if((status & AHT21_STATUS_CALIBRATED_MASK) != AHT21_STATUS_CALIBRATED_MASK){
        return AHT21_NOTREADY;
    }
    return AHT21_OK;
}

/******************************************************************************
    函数说明：AHT21初始化
    入口数据：无
    返回值：0=成功, 1=失败
******************************************************************************/
uint8_t AHT21_Init(void)
{
    uint8_t ret;
    
    __HAL_RCC_GPIOB_CLK_ENABLE();
    I2C_Soft_Init(&AHT21_Struct);
    osDelay(AHT21_POWER_ON_DELAY_MS);
    
    // 检查是否已校准
    ret = AHT21_ReadyStatus_Get();
    if(ret == AHT21_OK){
        return AHT21_OK;
    }
    if(ret == AHT21_TIMEOUT){
        return AHT21_ERROR;
    }
    
    // 发送初始化命令
    I2C_Soft_Start(&AHT21_Struct);
    I2C_Soft_SendData(&AHT21_Struct, AHT21_WRITE_ADDR);
    if(I2C_Wait_Ack(&AHT21_Struct)){
        I2C_Soft_Stop(&AHT21_Struct);
        return AHT21_ERROR;
    }
    
    I2C_Soft_SendData(&AHT21_Struct, AHT21_CMD_INIT);
    if(I2C_Wait_Ack(&AHT21_Struct)){
        I2C_Soft_Stop(&AHT21_Struct);
        return AHT21_ERROR;
    }
    
    I2C_Soft_SendData(&AHT21_Struct, AHT21_INIT_PARAM1);
    if(I2C_Wait_Ack(&AHT21_Struct)){
        I2C_Soft_Stop(&AHT21_Struct);
        return AHT21_ERROR;
    }
    
    I2C_Soft_SendData(&AHT21_Struct, AHT21_INIT_PARAM2);
    if(I2C_Wait_Ack(&AHT21_Struct)){
        I2C_Soft_Stop(&AHT21_Struct);
        return AHT21_ERROR;
    }
    
    I2C_Soft_Stop(&AHT21_Struct);
    osDelay(AHT21_INIT_DELAY_MS);
    
    // 验证初始化是否成功
    ret = AHT21_ReadyStatus_Get();
    return (ret == AHT21_OK) ? AHT21_OK : AHT21_ERROR;
}

/******************************************************************************
    函数说明：AHT21读取相对湿度和温度
    入口数据：T 温度指针, RH 相对湿度指针
    返回值：0=成功, 1=失败
******************************************************************************/
uint8_t AHT21_GetTempAndHumdi(float* T, float* RH)
{
    uint8_t data[AHT21_DATA_LEN];
    uint32_t RH_Raw;
    uint32_t T_Raw;
    uint8_t retry = AHT21_RETRY_COUNT;
    
    if(T == NULL || RH == NULL) return AHT21_ERROR;
    
    // 1. 发送测量命令
    I2C_Soft_Start(&AHT21_Struct);
    I2C_Soft_SendData(&AHT21_Struct, AHT21_WRITE_ADDR);
    if(I2C_Wait_Ack(&AHT21_Struct)){
        I2C_Soft_Stop(&AHT21_Struct);
        return AHT21_ERROR;
    }
    
    I2C_Soft_SendData(&AHT21_Struct, AHT21_CMD_TRIGGER);
    if(I2C_Wait_Ack(&AHT21_Struct)){
        I2C_Soft_Stop(&AHT21_Struct);
        return AHT21_ERROR;
    }
    
    I2C_Soft_SendData(&AHT21_Struct, AHT21_MEASURE_PARAM1);
    if(I2C_Wait_Ack(&AHT21_Struct)){
        I2C_Soft_Stop(&AHT21_Struct);
        return AHT21_ERROR;
    }
    
    I2C_Soft_SendData(&AHT21_Struct, AHT21_MEASURE_PARAM2);
    if(I2C_Wait_Ack(&AHT21_Struct)){
        I2C_Soft_Stop(&AHT21_Struct);
        return AHT21_ERROR;
    }
    
    I2C_Soft_Stop(&AHT21_Struct);
    
    // 2. 等待测量完成
    osDelay(AHT21_MEASURE_WAIT_MS);
    
    // 3. 轮询状态位，等待空闲
    while(retry--){
        uint8_t status;
        I2C_Soft_Start(&AHT21_Struct);
        I2C_Soft_SendData(&AHT21_Struct, AHT21_READ_ADDR);
        if(I2C_Wait_Ack(&AHT21_Struct)){
            I2C_Soft_Stop(&AHT21_Struct);
            continue;
        }
        status = I2C_Soft_ReceiveData(&AHT21_Struct);
        I2C_Send_Ack(&AHT21_Struct, I2C_SOFT_NACK);
        I2C_Soft_Stop(&AHT21_Struct);
        
        if((status & AHT21_STATUS_BUSY_MASK) == AHT21_MEASURE_COMPLETE) break;
        delay_ms(AHT21_POLL_DELAY_MS);
    }
    
    if(retry == AHT21_RETRY_ZERO) return AHT21_ERROR;
    
    // 4. 读取6字节数据
    I2C_Soft_Start(&AHT21_Struct);
    I2C_Soft_SendData(&AHT21_Struct, AHT21_READ_ADDR);
    if(I2C_Wait_Ack(&AHT21_Struct)){
        I2C_Soft_Stop(&AHT21_Struct);
        return AHT21_ERROR;
    }
    
    for(int i = LOOP_START_INDEX; i < AHT21_DATA_LEN; i++){
        data[i] = I2C_Soft_ReceiveData(&AHT21_Struct);
        if(i < AHT21_ACK_COUNT){
            I2C_Send_Ack(&AHT21_Struct, I2C_SOFT_ACK);
        } else {
            I2C_Send_Ack(&AHT21_Struct, I2C_SOFT_NACK);
        }
    }
    I2C_Soft_Stop(&AHT21_Struct);
    
    // 5. 解析数据
    RH_Raw = AHT21_GET_RAW_HUMI(data[AHT21_HUMI_BYTE1], data[AHT21_HUMI_BYTE2], data[AHT21_HUMI_BYTE3]);
    T_Raw  = AHT21_GET_RAW_TEMP(data[AHT21_TEMP_BYTE1], data[AHT21_TEMP_BYTE2], data[AHT21_TEMP_BYTE3]);
    
    *RH = AHT21_CALC_HUMI(RH_Raw);
    *T  = AHT21_CALC_TEMP(T_Raw);
    
    return AHT21_OK;
}
