#include "LSM303DLHC.h"

// ==================== 寄存器地址阈值（用于区分磁力计和加速度计） ====================
#define LSM303DLHC_REG_THRESHOLD      0x19
#define LSM303DLHC_ADDRESS_ACC        0x19
#define LSM303DLHC_ADDRESS_MAG        0x1E
#define LSM303DLHC_SLAVE_ADDRESS_INIT 0

// ==================== 寄存器地址 ====================
#define CRA_REG_M                     0x00
#define CRB_REG_M                     0x01
#define MR_REG_M                      0x02
#define OUT_X_H_M                     0x03
#define OUT_X_L_M                     0x04
#define OUT_Z_H_M                     0x05
#define OUT_Z_L_M                     0x06
#define OUT_Y_H_M                     0x07
#define OUT_Y_L_M                     0x08
#define SR_REG_M                      0x09
#define IRA_REG_M                     0x0A
#define IRB_REG_M                     0x0B
#define IRC_REG_M                     0x0C
#define CTRL_REG1_A                   0x20
#define CTRL_REG2_A                   0x21
#define CTRL_REG3_A                   0x22
#define CTRL_REG4_A                   0x23
#define CTRL_REG5_A                   0x24
#define CTRL_REG6_A                   0x25
#define REFERENCE_A                   0x26
#define STATUS_REG_A                  0x27
#define OUT_X_L_A                     0x28
#define OUT_X_H_A                     0x29
#define OUT_Y_L_A                     0x2A
#define OUT_Y_H_A                     0x2B
#define OUT_Z_L_A                     0x2C
#define OUT_Z_H_A                     0x2D
#define FIFO_CTRL_REG_A               0x2E
#define FIFO_SRC_REG_A                0x2F
#define INT1_CFG_A                    0x30
#define INT1_SRC_A                    0x31
#define INT1_THS_A                    0x32
#define INT1_DURATION_A               0x33
#define INT2_CFG_A                    0x34
#define INT2_SRC_A                    0x35
#define INT2_THS_A                    0x36
#define INT2_DURATION_A               0x37
#define TEMP_OUT_H_M                  0x31
#define TEMP_OUT_L_M                  0x32

// ==================== 变量初始值 ====================
#define LSM303DLHC_VALUE_INIT         0

// ==================== 加速度计配置值 ====================
#define ACC_CTRL_REG1_CONFIG          0x57  // ODR=100Hz, X/Y/Z 使能
#define ACC_CTRL_REG4_CONFIG          0x28  // ±4g 量程, 高分辨率模式

// ==================== 磁力计配置值 ====================
#define MAG_CRA_REG_CONFIG            0x1C  // ODR=75Hz
#define MAG_CRB_REG_CONFIG            0x20  // ±1.3 Gauss, 灵敏度更高
#define MAG_MR_REG_CONFIG             0x00  // 连续转换模式

// ==================== 休眠模式配置值 ====================
#define MAG_SLEEP_CONFIG              0x03  // 磁力计休眠模式
#define ACC_SLEEP_CONFIG              0x0F  // 加速度计低功耗休眠模式

// ==================== 初始化状态 ====================
#define LSMD303DLHC_INITFAILED        1
#define LSMD303DLHC_INITSUCCEED       0

// ==================== 数据数组大小 ====================
#define DATA_SIZE                     6

// ==================== 数据初始值 ====================
#define DATA_INIT_VALUE               0

// ==================== 数据索引 ====================
#define ACC_DATA_X_L                  0
#define ACC_DATA_X_H                  1
#define ACC_DATA_Y_L                  2
#define ACC_DATA_Y_H                  3
#define ACC_DATA_Z_L                  4
#define ACC_DATA_Z_H                  5

#define MAG_DATA_X_H                  0
#define MAG_DATA_X_L                  1
#define MAG_DATA_Z_H                  2
#define MAG_DATA_Z_L                  3
#define MAG_DATA_Y_H                  4
#define MAG_DATA_Y_L                  5

// ==================== 位移位数 ====================
#define DATA_SHIFT                    8

// ==================== 磁力计校准参数 ====================
#define MAG_CALIBRATION_TIME          5000   // 校准采样时间 (ms)
#define MAG_SAMPLE_INTERVAL           120    // 采样间隔 (ms)
#define MAG_CALIBRATION_YIELD_DELAY   10     // 校准循环中的让出CPU延时(ms)

// ==================== 极值初始值 ====================
#define MAG_MIN_INITIAL               1.5f
#define MAG_MAX_INITIAL              -1.5f

// ==================== 除法和偏移计算 ====================
#define MAG_CALIBRATION_DIVIDER       2      // 除以 2 计算平均值

// ==================== 时间变量初始值 ====================
#define MAG_LAST_READ_TIME_INIT       0

// ==================== 数学常数 ====================
#define PI                            3.1415926f

// ==================== 角度转换系数 ====================
#define AZIMUTH_SCALE_FACTOR          180.0f

// ==================== 磁力计灵敏度 ====================
#define MAG_SENSITIVITY               1100.0f
I2C_Bus LSM303DLHC_Struct = {
    .IC_SDA_PORT = GPIOB,
    .IC_SCL_PORT = GPIOB,
    .IC_SDA_PIN = GPIO_PIN_13,
    .IC_SCL_PIN = GPIO_PIN_14,
};

volatile int16_t magX_Offset;
volatile int16_t magY_Offset; 
volatile int16_t magZ_Offset;
volatile uint8_t CompassPage_Is_Calibrating;
/******************************************************************************
    函数说明：LSM303DLHC读取单个寄存器
    入口数据：
        reg 寄存器地址
        data 读取值
    返回值：无
******************************************************************************/
void LSM303DLHC_ReadOneReg(uint8_t reg, uint8_t* data){
    uint8_t slaveAddress = LSM303DLHC_SLAVE_ADDRESS_INIT;
    slaveAddress = (reg < LSM303DLHC_REG_THRESHOLD) ? LSM303DLHC_ADDRESS_MAG : LSM303DLHC_ADDRESS_ACC;
    I2C_Soft_ReadOneByte(&LSM303DLHC_Struct, slaveAddress, reg, data);
}

/******************************************************************************
    函数说明：LSM303DLHC写单个寄存器
    入口数据：
        reg 寄存器地址
        data 写入值
    返回值：无
******************************************************************************/
void LSM303DLHC_WriteOneReg(uint8_t reg, uint8_t data){
    uint8_t slaveAddress = LSM303DLHC_SLAVE_ADDRESS_INIT;
    slaveAddress = (reg < LSM303DLHC_REG_THRESHOLD) ? LSM303DLHC_ADDRESS_MAG : LSM303DLHC_ADDRESS_ACC;
    I2C_Soft_WriteOneByte(&LSM303DLHC_Struct, slaveAddress, reg, data);
}

/******************************************************************************
    函数说明：LSM303DLHC初始化
    入口数据：无
    返回值：初始化状态
******************************************************************************/
uint8_t LSM303DLHC_Init(void){
    uint8_t value_Acc = LSM303DLHC_VALUE_INIT;
    uint8_t value_Mag = LSM303DLHC_VALUE_INIT;
    __HAL_RCC_GPIOB_CLK_ENABLE();
    I2C_Soft_Init(&LSM303DLHC_Struct);
     // --- 加速度计初始化 (ODR=100Hz, ±4g 量程) ---
    LSM303DLHC_WriteOneReg(CTRL_REG1_A, ACC_CTRL_REG1_CONFIG);    // 0b01010111: ODR=100Hz, X/Y/Z 使能
    LSM303DLHC_WriteOneReg(CTRL_REG4_A, ACC_CTRL_REG4_CONFIG);    // 0b00101000: ±4g 量程, 高分辨率模式
    // --- 磁力计初始化 (ODR=75Hz, ±8.1 Gauss 量程) ---
    LSM303DLHC_WriteOneReg(CRA_REG_M, MAG_CRA_REG_CONFIG);      // 0b00011100: ODR=75Hz
    LSM303DLHC_WriteOneReg(CRB_REG_M, MAG_CRB_REG_CONFIG);      //0x20 (±1.3 Gauss, 灵敏度更高)
    LSM303DLHC_WriteOneReg(MR_REG_M, MAG_MR_REG_CONFIG);
    
    LSM303DLHC_ReadOneReg(CTRL_REG1_A, &value_Acc);
    LSM303DLHC_ReadOneReg(MR_REG_M, &value_Mag);
    if(value_Acc != ACC_CTRL_REG1_CONFIG || value_Mag != MAG_MR_REG_CONFIG){
        return LSMD303DLHC_INITFAILED;
    }
    return LSMD303DLHC_INITSUCCEED;
}

/******************************************************************************
    函数说明：LSM303DLHC数据状态
    入口数据：无
    返回值：无
******************************************************************************/
void LSM303DLHC_IsDataReady(uint8_t* status){
     LSM303DLHC_ReadOneReg(SR_REG_M, status);
}

/******************************************************************************
    函数说明：LSM303DLHC睡眠
    入口数据：无
    返回值：无
******************************************************************************/
void LSM303DLHC_Sleep(void){
    LSM303DLHC_WriteOneReg(MR_REG_M, MAG_SLEEP_CONFIG);
    LSM303DLHC_WriteOneReg(CTRL_REG1_A, ACC_SLEEP_CONFIG);
}

/******************************************************************************
    函数说明：LSM303DLHC唤醒
    入口数据：无
    返回值：无
******************************************************************************/
void LSM303DLHC_WakeUp(void){
    LSM303DLHC_WriteOneReg(MR_REG_M, MAG_MR_REG_CONFIG);
    LSM303DLHC_WriteOneReg(CTRL_REG1_A, ACC_CTRL_REG1_CONFIG);
}
/******************************************************************************
    函数说明：LSM303DLHC读取加速度
    入口数据：
        AccX X轴加速度存放地址
        AccY Y轴加速度存放地址
        AccZ Z轴加速度存放地址
    返回值：无
******************************************************************************/
void LSM303DLHC_ReadAcc(int16_t* accX, int16_t* accY, int16_t* accZ){
    uint8_t data[DATA_SIZE] = {DATA_INIT_VALUE};
    int16_t temp = DATA_INIT_VALUE;
    
    // 读取加速度计数据寄存器（低字节和高字节）
    LSM303DLHC_ReadOneReg(OUT_X_L_A, &data[ACC_DATA_X_L]);
    LSM303DLHC_ReadOneReg(OUT_X_H_A, &data[ACC_DATA_X_H]);
    LSM303DLHC_ReadOneReg(OUT_Y_L_A, &data[ACC_DATA_Y_L]);
    LSM303DLHC_ReadOneReg(OUT_Y_H_A, &data[ACC_DATA_Y_H]);
    LSM303DLHC_ReadOneReg(OUT_Z_L_A, &data[ACC_DATA_Z_L]);
    LSM303DLHC_ReadOneReg(OUT_Z_H_A, &data[ACC_DATA_Z_H]);
    
    // 组合 X 轴数据（高字节 << 8 | 低字节）
    temp = data[ACC_DATA_X_H];
    temp = (temp << DATA_SHIFT) | data[ACC_DATA_X_L];
    *accX = temp;
    
    // 组合 Y 轴数据（高字节 << 8 | 低字节）
    temp = data[ACC_DATA_Y_H];
    temp = (temp << DATA_SHIFT) | data[ACC_DATA_Y_L];
    *accY = temp;
    
    // 组合 Z 轴数据（高字节 << 8 | 低字节）
    temp = data[ACC_DATA_Z_H];
    temp = (temp << DATA_SHIFT) | data[ACC_DATA_Z_L];
    *accZ = temp;
}

/******************************************************************************
    函数说明：LSM303DLHC读取磁场强度
    入口数据：
        magX X轴磁场强度存放地址
        magY Y轴磁场强度存放地址
        magZ Z轴磁场强度存放地址
    返回值：无
******************************************************************************/
void LSM303DLHC_ReadMag(float* magX, float* magY, float* magZ){
    uint8_t data[DATA_SIZE] = {DATA_INIT_VALUE};
    int16_t temp = DATA_INIT_VALUE;
    int16_t rawX, rawY, rawZ;
    // 读取磁力计数据寄存器（高字节和低字节）
    LSM303DLHC_ReadOneReg(OUT_X_H_M, &data[MAG_DATA_X_H]);
    LSM303DLHC_ReadOneReg(OUT_X_L_M, &data[MAG_DATA_X_L]);
    LSM303DLHC_ReadOneReg(OUT_Z_H_M, &data[MAG_DATA_Z_H]);
    LSM303DLHC_ReadOneReg(OUT_Z_L_M, &data[MAG_DATA_Z_L]);
    LSM303DLHC_ReadOneReg(OUT_Y_H_M, &data[MAG_DATA_Y_H]);
    LSM303DLHC_ReadOneReg(OUT_Y_L_M, &data[MAG_DATA_Y_L]);
    
    // 组合 X 轴数据（高字节 << 8 | 低字节）
    temp = data[MAG_DATA_X_H];
    temp = (temp << DATA_SHIFT) | data[MAG_DATA_X_L];
    rawX = temp;
    
    // 组合 Z 轴数据（高字节 << 8 | 低字节）
    temp = data[MAG_DATA_Z_H];
    temp = (temp << DATA_SHIFT) | data[MAG_DATA_Z_L];
    rawZ = temp;
    
    // 组合 Y 轴数据（高字节 << 8 | 低字节）
    temp = data[MAG_DATA_Y_H];
    temp = (temp << DATA_SHIFT) | data[MAG_DATA_Y_L];
    rawY = temp;
    
    *magX = (float)rawX / MAG_SENSITIVITY;
    *magY = (float)rawZ / MAG_SENSITIVITY;
    *magZ = (float)rawY / MAG_SENSITIVITY;
}

/******************************************************************************
    函数说明：LSM303DLHC硬铁校准
    入口数据：
        magX X轴磁场强度存放地址
        magY Y轴磁场强度存放地址
        magZ Z轴磁场强度存放地址
    返回值：无
******************************************************************************/
void Mag_Calibrate(float* magX, float* magY, float* magZ){
    float raw_magX, raw_magY, raw_magZ;
    float min_magX = MAG_MIN_INITIAL, max_magX = MAG_MAX_INITIAL;
    float min_magY = MAG_MIN_INITIAL, max_magY = MAG_MAX_INITIAL;
    float min_magZ = MAG_MIN_INITIAL, max_magZ = MAG_MAX_INITIAL; 
    
    uint32_t startTime = HAL_GetTick();
    uint32_t samplingTime = MAG_CALIBRATION_TIME;
    uint32_t lastReadTime = MAG_LAST_READ_TIME_INIT;
    
    while(HAL_GetTick() - startTime < samplingTime){
        if(HAL_GetTick() - lastReadTime >= MAG_SAMPLE_INTERVAL) {
            LSM303DLHC_ReadMag(&raw_magX, &raw_magY, &raw_magZ);
            lastReadTime = HAL_GetTick();

            // 更新极值
            if(raw_magX < min_magX) min_magX = raw_magX;
            if(raw_magX > max_magX) max_magX = raw_magX;
            if(raw_magY < min_magY) min_magY = raw_magY;
            if(raw_magY > max_magY) max_magY = raw_magY;
            if(raw_magZ < min_magZ) min_magZ = raw_magZ;
            if(raw_magZ > max_magZ) max_magZ = raw_magZ;
        }
        osDelay(MAG_CALIBRATION_YIELD_DELAY);
    } 
    
    magX_Offset = (min_magX + max_magX) / MAG_CALIBRATION_DIVIDER;
    magY_Offset = (min_magY + max_magY) / MAG_CALIBRATION_DIVIDER;
    magZ_Offset = (min_magZ + max_magZ) / MAG_CALIBRATION_DIVIDER;
     
    *magX -= magX_Offset;
    *magY -= magY_Offset;
    *magZ -= magZ_Offset;
}

/******************************************************************************
    函数说明：LSM303DLHC计算方位角
    入口数据：
        AccX X轴加速度
        AccY Y轴加速度
        AccZ Z轴加速度
        magX X轴磁场强度
        magY Y轴磁场强度
        magZ Z轴磁场强度
    返回值：方位角
******************************************************************************/
float LSM303DLHC_Azimuth_Calculate(int16_t accX, int16_t accY, int16_t accZ, float magX, float magY, float magZ){
    float pitch, roll, Hy, Hx, Azimuth;
    float norm = sqrtf(accX * accX + accY * accY + accZ * accZ);
    float ax_n = accX / norm;
    float ay_n = accY / norm;
    float az_n = accZ / norm;

    pitch = asinf(-ax_n);
    roll = asinf(ay_n);
    
    Hy = cosf(roll) * magY + sinf(roll) * sinf(pitch) * magX - sinf(roll) * cosf(pitch) * magZ;
    Hx = cosf(pitch) * magX + sinf(pitch) * magZ;
    
    Azimuth = (atan2f(Hy, Hx) * AZIMUTH_SCALE_FACTOR) / PI;

    return Azimuth;
}


