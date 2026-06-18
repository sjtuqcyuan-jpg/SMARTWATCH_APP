#include "MPU6050.h" 

// I2C ACK/NACK 状态
#define I2C_SOFT_ACK                  0
#define I2C_SOFT_NACK                 1

// I2C 错误状态
#define I2C_SOFT_ERROR                0

#define GrAVITATIONAL_UNIT 9.8f
#define ACC_SCALE 16384.0f
#define GYRO_SCALE 131.0f
#define RAD_TO_DEG 57.295779f

I2C_Bus MPU6050_Struct = {
    .IC_SDA_PORT = GPIOB,
    .IC_SCL_PORT = GPIOB,
    .IC_SDA_PIN = GPIO_PIN_13,
    .IC_SCL_PIN = GPIO_PIN_14,
};

/******************************************************************************
    函数说明：MPU6050初始化
    入口数据：无
    返回值：无
******************************************************************************/
void MPU6050_Pin_Init(void){
    __HAL_RCC_GPIOB_CLK_ENABLE();
    GPIO_InitTypeDef GPIO_InitStructure = {0};
    GPIO_InitStructure.Pin = GPIO_PIN_12;
    GPIO_InitStructure.Mode = GPIO_MODE_IT_FALLING;
    GPIO_InitStructure.Pull = GPIO_NOPULL;
    GPIO_InitStructure.Speed = GPIO_SPEED_FREQ_HIGH;
    HAL_GPIO_Init(GPIOB, &GPIO_InitStructure);
    
    HAL_NVIC_SetPriority(EXTI15_10_IRQn, 8, 0);
    HAL_NVIC_EnableIRQ(EXTI15_10_IRQn);
}

/******************************************************************************
    函数说明：MPU6050初始化
    入口数据：无
    返回值：初始化状态
******************************************************************************/ 
uint8_t MPU6050_Init(void){
    uint8_t ID = 0;
    uint8_t status = 0;
    I2C_Soft_Init(&MPU6050_Struct);
    I2C_Soft_WriteOneByte(&MPU6050_Struct, MPU6050_ADDRESS, PWR_MGMT_1, 0x80);
    osDelay(100);
    I2C_Soft_WriteOneByte(&MPU6050_Struct, MPU6050_ADDRESS, PWR_MGMT_1, 0x00);
    I2C_Soft_WriteOneByte(&MPU6050_Struct, MPU6050_ADDRESS, GYRO_CONFIG, 0x00);
    I2C_Soft_WriteOneByte(&MPU6050_Struct, MPU6050_ADDRESS, ACCEL_CONFIG, 0x00); //  验证下第三位高通滤波器是否能生效，消除重力偏置的影响
    I2C_Soft_WriteOneByte(&MPU6050_Struct, MPU6050_ADDRESS, SMPLRT_DIV, 0x13);
    I2C_Soft_WriteOneByte(&MPU6050_Struct, MPU6050_ADDRESS, CONFIG, 0x00);
    I2C_Soft_WriteOneByte(&MPU6050_Struct, MPU6050_ADDRESS, PWR_MGMT_1, 0x01);
    I2C_Soft_WriteOneByte(&MPU6050_Struct, MPU6050_ADDRESS, PWR_MGMT_2, 0x00);
    I2C_Soft_ReadOneByte(&MPU6050_Struct, MPU6050_ADDRESS, WHO_AM_I, &ID);
    if(ID != MPU6050_ID){
        return MPU6050_INIT_FAILED;
    }

     I2C_Soft_WriteOneByte(&MPU6050_Struct, MPU6050_ADDRESS, MOT_THR, 0x01);
     I2C_Soft_WriteOneByte(&MPU6050_Struct, MPU6050_ADDRESS, MOT_DUR, 0x01);
     I2C_Soft_WriteOneByte(&MPU6050_Struct, MPU6050_ADDRESS, INT_PIN_CFG, 0x80); 
     I2C_Soft_WriteOneByte(&MPU6050_Struct, MPU6050_ADDRESS, INT_ENABLE, 0x40);
     MPU6050_Pin_Init();
     I2C_Soft_ReadOneByte(&MPU6050_Struct, MPU6050_ADDRESS, INT_STATUS, &status);
     return MPU6050_INIT_SUCCEED;
}

/******************************************************************************
    函数说明：MPU6050进入低功耗模式
    入口数据：无
    返回值：无
******************************************************************************/
void MPU6050_EnterLowPowerMode(void){
    I2C_Soft_WriteOneByte(&MPU6050_Struct, MPU6050_ADDRESS, PWR_MGMT_1, 0x28);
    I2C_Soft_WriteOneByte(&MPU6050_Struct, MPU6050_ADDRESS, PWR_MGMT_2, 0x87);
}

/******************************************************************************
    函数说明：MPU6050进入正常模式
    入口数据：无
    返回值：无
******************************************************************************/
void MPU6050_EnterNormalMode(void){
    I2C_Soft_WriteOneByte(&MPU6050_Struct, MPU6050_ADDRESS, PWR_MGMT_1, 0x01);
    I2C_Soft_WriteOneByte(&MPU6050_Struct, MPU6050_ADDRESS, PWR_MGMT_2, 0x00);
}

/******************************************************************************
    函数说明：MPU6050使能运动中断
    入口数据：无
    返回值：无
******************************************************************************/
void MPU6050_DisableMotionInterrupt(void){
    I2C_Soft_WriteOneByte(&MPU6050_Struct, MPU6050_ADDRESS, INT_ENABLE, 0x00);
}

/******************************************************************************
    函数说明：MPU6050失能运动中断
    入口数据：无
    返回值：无
******************************************************************************/
void MPU6050_EnableMotionInterrupt(void){
    I2C_Soft_WriteOneByte(&MPU6050_Struct, MPU6050_ADDRESS, INT_ENABLE, 0x40);
}

/******************************************************************************
    函数说明：MPU6050获得加速度值
    入口数据：
        AccX X轴加速度
        AccY Y轴加速度
        AccZ Z轴加速度
    返回值：无
******************************************************************************/
void MPU6050_Get_Acc(int16_t* AccX, int16_t* AccY, int16_t* AccZ){
    uint8_t buff[6] = {0};
    uint8_t res = 1;
    res = I2C_Soft_ReadMutilBytes(&MPU6050_Struct, MPU6050_ADDRESS, ACCEL_XOUT_H, buff, 6);
    if(res == 0){
        *AccX = (int16_t) (buff[0] << 8) | buff[1];
        *AccY = (int16_t) (buff[2] << 8) | buff[3];
        *AccZ = (int16_t) (buff[4] << 8) | buff[5];
    }
}

//void MPU6050_test_w(uint8_t* data){
//    I2C_Soft_WriteOneByte(&MPU6050_Struct, MPU6050_ADDRESS, I2C_MST_CTRL,data[0]);
//    I2C_Soft_WriteOneByte(&MPU6050_Struct, MPU6050_ADDRESS, I2C_SLV0_ADDR,data[1]);
//    I2C_Soft_WriteOneByte(&MPU6050_Struct, MPU6050_ADDRESS, I2C_SLV0_REG,data[2]);
//    I2C_Soft_WriteOneByte(&MPU6050_Struct, MPU6050_ADDRESS, I2C_SLV0_CTRL,data[3]);
//    I2C_Soft_WriteOneByte(&MPU6050_Struct, MPU6050_ADDRESS, I2C_SLV1_ADDR,data[4]);
//    I2C_Soft_WriteOneByte(&MPU6050_Struct, MPU6050_ADDRESS, I2C_SLV1_REG,data[5]);
//}
//void MPU6050_test_W1(uint8_t* data){
//    MPU6050_I2C_Soft_WriteMutilBytes( MPU6050_ADDRESS, I2C_MST_CTRL, 6, data);
//}

//void MPU6050_test(uint8_t* data){
//    I2C_Soft_ReadMutilBytes(&MPU6050_Struct, MPU6050_ADDRESS, I2C_MST_CTRL, data, 6);
//}


//void MPU6050_test_1(uint8_t* buff){
//    I2C_Soft_ReadOneByte(&MPU6050_Struct, MPU6050_ADDRESS, I2C_MST_CTRL,&buff[0]);
//    I2C_Soft_ReadOneByte(&MPU6050_Struct, MPU6050_ADDRESS, I2C_SLV0_ADDR,&buff[1]);
//    I2C_Soft_ReadOneByte(&MPU6050_Struct, MPU6050_ADDRESS, I2C_SLV0_REG,&buff[2]);
//    I2C_Soft_ReadOneByte(&MPU6050_Struct, MPU6050_ADDRESS, I2C_SLV0_CTRL,&buff[3]);
//    I2C_Soft_ReadOneByte(&MPU6050_Struct, MPU6050_ADDRESS, I2C_SLV1_ADDR,&buff[4]);
//    I2C_Soft_ReadOneByte(&MPU6050_Struct, MPU6050_ADDRESS, I2C_SLV1_REG,&buff[5]);
//}
/******************************************************************************
    函数说明：MPU6050加速度值单位转换成g/m2
    入口数据：
        AccX X轴加速度
        AccY Y轴加速度
        AccZ Z轴加速度
    返回值：无
******************************************************************************/
float Acc_UnitConversion(int16_t* Acc){
    float Acc_G = 0;
    Acc_G = (float)(*Acc / ACC_SCALE) * GrAVITATIONAL_UNIT;
    return Acc_G;
}
/******************************************************************************
    函数说明：MPU6050获得角加速度值
    入口数据：无
    返回值：无
******************************************************************************/
void MPU6050_Get_Gyro(int16_t* GyroX, int16_t* GyroY, int16_t* GyroZ){
    uint8_t buff[6] = {0};
    uint8_t res = 1;
    res = I2C_Soft_ReadMutilBytes(&MPU6050_Struct, MPU6050_ADDRESS, GYRO_XOUT_H, buff, 6);
    if(res == 0){
        *GyroX = (int16_t) (buff[0] << 8) | buff[1];
        *GyroY = (int16_t) (buff[2] << 8) | buff[3];
        *GyroZ = (int16_t) (buff[4] << 8) | buff[5];
    }
}

/******************************************************************************
    函数说明：MPU6050计算横滚角和俯仰角
    入口数据：无
    返回值：无
******************************************************************************/
void MPU6050_Cal_Angles(float* roll, float* pitch){
    int16_t AccX_Raw, AccY_Raw, AccZ_Raw;
    float AccX, AccY, AccZ;
    MPU6050_Get_Acc(&AccX_Raw, &AccY_Raw, &AccZ_Raw);
    AccX = -AccX_Raw / ACC_SCALE;
    AccY = -AccY_Raw / ACC_SCALE;
    AccZ = -AccZ_Raw /  ACC_SCALE;
    
    *roll = atan2f(AccY, AccZ) * RAD_TO_DEG;
    *pitch = atan2f(-AccX, sqrtf(AccY * AccY + AccZ * AccZ)) * RAD_TO_DEG; 
}

/******************************************************************************
    函数说明：MPU6050计算角速度模值
    入口数据：无
    返回值：无
******************************************************************************/
void MPU6050_Cal_GyroSVM(float* GyroSVM){
    int16_t GyroX_Raw, GyroY_Raw, GyroZ_Raw;
    float GyroX, GyroY, GyroZ;
    MPU6050_Get_Gyro(&GyroX_Raw, &GyroY_Raw, &GyroZ_Raw);
    GyroX = GyroX_Raw / GYRO_SCALE;
    GyroY = GyroY_Raw / GYRO_SCALE;
    GyroZ = GyroZ_Raw / GYRO_SCALE;
    
    *GyroSVM = sqrtf(GyroX * GyroX + GyroY * GyroY + GyroZ * GyroZ); 
}

/******************************************************************************
    函数说明：MPU6050DMP库专用I2C写
    入口数据：无
    返回值：I2C状态
******************************************************************************/
uint8_t MPU6050_I2C_Soft_WriteMutilBytes(uint8_t addr, uint8_t reg, uint16_t len, uint8_t* data){
    uint16_t i = 0;
    I2C_Soft_Start(&MPU6050_Struct);
    I2C_Soft_SendData(&MPU6050_Struct, addr << 1);
    if(I2C_Wait_Ack(&MPU6050_Struct)){
        I2C_Soft_Stop(&MPU6050_Struct);
        return I2C_SOFT_ERROR;
    }
    I2C_Soft_SendData(&MPU6050_Struct, reg);
    if(I2C_Wait_Ack(&MPU6050_Struct)){
        I2C_Soft_Stop(&MPU6050_Struct);
        return I2C_SOFT_ERROR;
    }
    for(i = 0; i < len; i++){
        I2C_Soft_SendData(&MPU6050_Struct, data[i]);
        if(I2C_Wait_Ack(&MPU6050_Struct)){
            I2C_Soft_Stop(&MPU6050_Struct);
            return I2C_SOFT_ERROR;
        }
    }
    I2C_Soft_Stop(&MPU6050_Struct);
    return I2C_SOFT_ACK;
}

/******************************************************************************
    函数说明：MPU6050DMP库专用I2C读
    入口数据：无
    返回值：I2C状态
******************************************************************************/
uint8_t MPU6050_I2C_Soft_ReadMutilBytes(uint8_t addr, uint8_t reg, uint16_t len, uint8_t* buff){
    uint8_t i = 0;
    I2C_Soft_Start(&MPU6050_Struct);
    I2C_Soft_SendData(&MPU6050_Struct, addr << 1);
    if(I2C_Wait_Ack(&MPU6050_Struct)){
        I2C_Soft_Stop(&MPU6050_Struct);
        return I2C_SOFT_ERROR;
    }
    I2C_Soft_SendData(&MPU6050_Struct, reg);
    if(I2C_Wait_Ack(&MPU6050_Struct)){
        I2C_Soft_Stop(&MPU6050_Struct);
        return I2C_SOFT_ERROR;
    }
    I2C_Soft_Start(&MPU6050_Struct);
    I2C_Soft_SendData(&MPU6050_Struct, (addr << 1) | 0x01);
    if(I2C_Wait_Ack(&MPU6050_Struct)){
        I2C_Soft_Stop(&MPU6050_Struct);
        return I2C_SOFT_ERROR;
    }
    delay_us(10);
    for(i = 0; i < len; i++){
        buff[i] = I2C_Soft_ReceiveData(&MPU6050_Struct);
        if(i < len - 1){
            I2C_Send_Ack(&MPU6050_Struct, I2C_SOFT_ACK);
        }else{
            I2C_Send_Ack(&MPU6050_Struct, I2C_SOFT_NACK);
        }
    }
    I2C_Soft_Stop(&MPU6050_Struct);
    return I2C_SOFT_ACK;
}


