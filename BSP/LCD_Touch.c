#include "LCD_Touch.h"

// ==================== 宏定义 ====================

// 通用零初始化宏
#define ZERO_INIT                                    0

// CST816 地址
#define CST816_ADDR                                  0x15

// CST816 寄存器地址
#define CST816_GESTUREID_REG                         0x01
#define CST816_FINGERNUM_REG                         0x02
#define CST816_XPOSH_REG                             0x03
#define CST816_XPOSL_REG                             0x04
#define CST816_YPOSH_REG                             0x05
#define CST816_YPOSL_REG                             0x06
#define CST816_CHIPID_REG                            0xA7
#define CST816_PROJID_REG                            0xA8
#define CST816_FWVERSION_REG                         0xA9
#define CST816_FACTORYID_REG                         0xAA
#define CST816_BPCOH_REG                             0xB0
#define CST816_BPCOL_REG                             0xB1
#define CST816_BPC1H_REG                             0xB2
#define CST816_BPC1L_REG                             0xB3
#define CST816_SLEEPMODE_REG                         0xE5
#define CST816_LONGPRESSTICK_REG                     0xEB
#define CST816_MOTIONMASK_REG                        0xEC
#define CST816_IRQPLUSEWIDTH_REG                     0xED
#define CST816_NORSCANPER_REG                        0xEE
#define CST816_MOTIONS1ANGLE_REG                     0xEF
#define CST816T_LPSAUTOWAKETIME_REG                  0xF4
#define CST816T_LPSCANTH_REG                         0xF5
#define CST816T_LPSCANWIN_REG                        0XF6
#define CST816T_LPSCANFREQ_REG                       0XF7
#define CST816T_LPSCANIADC_REG                       0XF8
#define CST816_AUTOSLEEPTIME_REG                     0xF9
#define CST816_AUTORESET_REG                         0xFB
#define CST816_LONGPRESSTIME_REG                     0xFC
#define CST816_DISAUTOSLEEP_REG                      0xFE

// 延时参数
#define CST816_RESET_DELAY_MS                        10
#define CST816_RESET_WAIT_MS                         120

// 寄存器读取掩码
#define CST816_XPOSH_MASK                            0x0F
#define CST816_YPOSH_MASK                            0x0F

// 数据位数
#define CST816_DATA_SHIFT                            8

// 配置参数
#define CST816_AUTOSLEEP_DISABLE_VAL                 0x01
#define CST816_AUTORESET_DISABLE_VAL                 0x00
#define CST816_SLEEP_MODE_VAL                        0x03
#define CST816_SLEEP_MODE_VAL_DEFAULT                0x01
#define CST816_NORSCANPER_DEFAULT                    1
#define CST816_NORSCANPER_MAX                        30
#define CST816_MOTIONS1ANGLE_DEFAULT                 2
#define CST816_AUTOSLEEPTIME                         1
#define CST816_LPSCAN_THREHOLD                       5
#define CST816_LPSCAN_FREQUENCY                      1
#define CST816_LPSCAN_CURRENT                        1
#define CST816_LPSACN_CALIBRATION_TIME               1
#define CST816_LPSACN_DEBOUNCE_TIME                  1

// 数据初始值
#define CST816_DATA_INIT_VALUE                       0

// 数据长度
#define CST816_POS_DATA_LEN                           2

// 数据索引
#define CST816_POS_DATA_INDEX_HIGH    (CST816_POS_DATA_LEN - 2)
#define CST816_POS_DATA_INDEX_LOW     (CST816_POS_DATA_LEN - 1)

// ==================== 延时参数宏 ====================
#define CST816_RESET_DELAY_MS          10
#define CST816_RESET_WAIT_MS           120

// ==================== I2C 总线结构体 ====================
I2C_Bus CST816_Struct = {
    .IC_SDA_PORT = GPIOB,
    .IC_SCL_PORT = GPIOB,
    .IC_SDA_PIN = GPIO_PIN_4,
    .IC_SCL_PIN = GPIO_PIN_6,
};

/******************************************************************************
    函数说明：LCD（触摸）引脚初始化
    入口数据：无
    返回值：无
******************************************************************************/
void CST816_GPIO_Init(void){
    __HAL_RCC_GPIOA_CLK_ENABLE();
    __HAL_RCC_GPIOB_CLK_ENABLE();
     GPIO_InitTypeDef GPIO_InitStructure = {ZERO_INIT};
     GPIO_InitStructure.Pin = CST816_RST_PIN;
     GPIO_InitStructure.Mode = GPIO_MODE_OUTPUT_PP;
     GPIO_InitStructure.Pull = GPIO_NOPULL;
     GPIO_InitStructure.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
     HAL_GPIO_Init(GPIOA, &GPIO_InitStructure);
     HAL_GPIO_WritePin(GPIOA, CST816_RST_PIN, GPIO_PIN_SET);
     
     I2C_Soft_Init(&CST816_Struct);
} 

/******************************************************************************
    函数说明：LCD（触摸）写寄存器
    入口数据：
        reg 寄存器地址
        data 写入值
    返回值：无
******************************************************************************/
void CST816_Write_Reg(uint8_t reg, uint8_t data){
    I2C_Soft_WriteOneByte(&CST816_Struct, CST816_ADDR, reg, data);
}

/******************************************************************************
    函数说明：LCD（触摸）读寄存器
    入口数据：
        reg 寄存器地址
    返回值：无
******************************************************************************/
uint8_t CST816_Read_Reg(uint8_t reg){
    uint8_t data = CST816_DATA_INIT_VALUE;
    I2C_Soft_ReadOneByte(&CST816_Struct, CST816_ADDR, reg, &data);
    return data;
}

/******************************************************************************
    函数说明：LCD（触摸）规定时间内无触摸自动进入低功耗模式
    入口数据：
        time 规定时间
    返回值：无
******************************************************************************/
void CST816_Config_AutoSleep(uint8_t time){
     I2C_Soft_WriteOneByte(&CST816_Struct, CST816_ADDR, CST816_AUTOSLEEPTIME_REG, time);
}

/******************************************************************************
    函数说明：LCD（触摸）重启
    入口数据：无
    返回值：无
******************************************************************************/
void CST816_Reset(void){
    CST816_RST_PIN_CLR;
    delay_ms(CST816_RESET_DELAY_MS);   
    CST816_RST_PIN_SET;
    delay_ms(CST816_RESET_WAIT_MS);
}

/******************************************************************************
    函数说明：LCD（触摸）得到X轴数据
    入口数据：无
    返回值：X轴坐标
******************************************************************************/
uint16_t CST816_GetXPos(void){
    int16_t XAxis_Pos = CST816_DATA_INIT_VALUE;
    uint8_t XAxis_Pos_Data[CST816_POS_DATA_LEN] = {CST816_DATA_INIT_VALUE};
    I2C_Soft_ReadMutilBytes(&CST816_Struct, CST816_ADDR, CST816_XPOSH_REG, XAxis_Pos_Data, CST816_POS_DATA_LEN);
    XAxis_Pos_Data[CST816_POS_DATA_INDEX_HIGH] = XAxis_Pos_Data[CST816_POS_DATA_INDEX_HIGH] & CST816_XPOSH_MASK;
    XAxis_Pos = (uint16_t)(XAxis_Pos_Data[CST816_POS_DATA_INDEX_HIGH] << CST816_DATA_SHIFT) | XAxis_Pos_Data[CST816_POS_DATA_INDEX_LOW];
    return XAxis_Pos;
}

/******************************************************************************
    函数说明：LCD（触摸）得到Y轴数据
    入口数据：无
    返回值：Y轴坐标
******************************************************************************/
uint16_t CST816_GetYPos(void){
    int16_t YAxis_Pos = CST816_DATA_INIT_VALUE;
    uint8_t YAxis_Pos_Data[CST816_POS_DATA_LEN] = {CST816_DATA_INIT_VALUE};
    I2C_Soft_ReadMutilBytes(&CST816_Struct, CST816_ADDR, CST816_YPOSH_REG, YAxis_Pos_Data, CST816_POS_DATA_LEN);
    YAxis_Pos_Data[CST816_POS_DATA_INDEX_HIGH] = YAxis_Pos_Data[CST816_POS_DATA_INDEX_HIGH] & CST816_YPOSH_MASK;
    YAxis_Pos = (uint16_t)(YAxis_Pos_Data[CST816_POS_DATA_INDEX_HIGH] << CST816_DATA_SHIFT) | YAxis_Pos_Data[CST816_POS_DATA_INDEX_LOW];
    return YAxis_Pos;
}

/******************************************************************************
    函数说明：LCD（触摸）手指个数获取
    入口数据：无
    返回值：手指个数
******************************************************************************/
uint8_t CST816_Get_FingerNum(void){
    uint8_t fingerNum = CST816_DATA_INIT_VALUE;
    I2C_Soft_ReadOneByte(&CST816_Struct, CST816_ADDR, CST816_FINGERNUM_REG, &fingerNum);
    return fingerNum;
}

/******************************************************************************
    函数说明：LCD（触摸）获取芯片ID
    入口数据：无
    返回值：无
******************************************************************************/
uint8_t CST816_Get_ChipID(void){
    uint8_t chipID = CST816_DATA_INIT_VALUE;
    I2C_Soft_ReadOneByte(&CST816_Struct, CST816_ADDR, CST816_CHIPID_REG, &chipID);
    return chipID;
}

/******************************************************************************
    函数说明：LCD（触摸）获取软件版本号
    入口数据：无
    返回值：无
******************************************************************************/
uint8_t CST816_Get_FwVersion(void){
    uint8_t version = CST816_DATA_INIT_VALUE;
    I2C_Soft_ReadOneByte(&CST816_Struct, CST816_ADDR, CST816_FWVERSION_REG, &version);
    return version;
}
/******************************************************************************
    函数说明：LCD（触摸）连续动作使能
    入口数据：
        mode 模式
    返回值：无
******************************************************************************/
void CST816_Config_MotionMask(uint8_t mode){
    I2C_Soft_WriteOneByte(&CST816_Struct, CST816_ADDR, CST816_MOTIONMASK_REG, mode);
}

/******************************************************************************
    函数说明：LCD工作模式选择
    入口数据：无
    返回值：无
******************************************************************************/
void CST816_Config_Mode(uint8_t time){
    I2C_Soft_WriteOneByte(&CST816_Struct, CST816_ADDR, CST816_SLEEPMODE_REG, time);
}

/******************************************************************************
    函数说明：LCD（触摸）进入睡眠
    入口数据：无
    返回值：无
******************************************************************************/
void CST816_Sleep(void){
    I2C_Soft_WriteOneByte(&CST816_Struct, CST816_ADDR, CST816_SLEEPMODE_REG, CST816_SLEEP_MODE_VAL);
}

/******************************************************************************
    函数说明：LCD（触摸）唤醒
    入口数据：无
    返回值：无
******************************************************************************/
void CST816_WakeUp(void){
     CST816_Reset();
}

/******************************************************************************
    函数说明：LCD（触摸）手势检测滑动分区角度控制
    入口数据：角度值
    返回值：无
******************************************************************************/
void CST816_Config_MotionS1Angle(uint8_t angle){
    I2C_Soft_WriteOneByte(&CST816_Struct, CST816_ADDR, CST816_MOTIONS1ANGLE_REG, angle);
}

/******************************************************************************
    函数说明：LCD（触摸）正常快速检测周期配置(此值会影响到LpAutoWakeTime和AutoSleepTime, 单位10ms，可选值：1～30。默认值为1.)
    入口数据：Period：周期值
    返回值：无
******************************************************************************/
void CST816_Config_NorScanPer(uint8_t period){
    if(period > CST816_NORSCANPER_MAX){
        period = CST816_NORSCANPER_MAX;
    }
    
    I2C_Soft_WriteOneByte(&CST816_Struct, CST816_ADDR, CST816_NORSCANPER_REG, period);
}

/******************************************************************************
    函数说明：自动进入低功耗模式时间
    入口数据：
    返回值：无
******************************************************************************/
void CST816_AutoSleepTime(uint8_t time){
    I2C_Soft_WriteOneByte(&CST816_Struct, CST816_ADDR, CST816_AUTOSLEEPTIME_REG, time);
}

/******************************************************************************
    函数说明：低功耗扫描唤醒门限(1~255,越小越灵敏)
    入口数据：
    返回值：无
******************************************************************************/
void CST816_LpScan_Threshold(uint8_t value){
    I2C_Soft_WriteOneByte(&CST816_Struct, CST816_ADDR, CST816T_LPSCANTH_REG, value);
}

/******************************************************************************
    函数说明：低功耗扫描量程(0~3,越大越灵敏)
    入口数据：
    返回值：无
******************************************************************************/
void CST816_LpScan_Range(uint8_t value){
    I2C_Soft_WriteOneByte(&CST816_Struct, CST816_ADDR, CST816T_LPSCANWIN_REG, value);
}

/******************************************************************************
    函数说明：低功耗扫描频率(1~255,越大越灵敏)
    入口数据：
    返回值：无
******************************************************************************/
void CST816_LpScan_Frequency(uint8_t value){
    I2C_Soft_WriteOneByte(&CST816_Struct, CST816_ADDR, CST816T_LPSCANFREQ_REG, value);
}

/******************************************************************************
    函数说明：低功耗扫描电流(1~255,)
    入口数据：
    返回值：无
******************************************************************************/
void CST816_LpScan_Current(uint8_t value){
    I2C_Soft_WriteOneByte(&CST816_Struct, CST816_ADDR, CST816T_LPSCANIADC_REG, value);
}

/******************************************************************************
    函数说明：复位周期(1~255)
    入口数据：
    返回值：无
******************************************************************************/
void CST816_DebounceTime(uint8_t value){
    I2C_Soft_WriteOneByte(&CST816_Struct, CST816_ADDR, CST816_AUTORESET_REG, value);
}

/******************************************************************************
    函数说明：低功耗时自动重校准周期(0~5)
    入口数据：
    返回值：无
******************************************************************************/
void CST816_LpScan_Calibration(uint8_t value){
    I2C_Soft_WriteOneByte(&CST816_Struct, CST816_ADDR, CST816T_LPSAUTOWAKETIME_REG, value);
}


/******************************************************************************
    函数说明：禁止自动进入低功耗模式(非零值即可)
    入口数据：
    返回值：无
******************************************************************************/
void CST816_AutoSleep_Disable(){
    I2C_Soft_WriteOneByte(&CST816_Struct, CST816_ADDR, CST816_DISAUTOSLEEP_REG, CST816_AUTOSLEEP_DISABLE_VAL);
}

/******************************************************************************
    函数说明：禁止无手势自动复位
    入口数据：
    返回值：无
******************************************************************************/
void CST816_DebounceTime_Disable(){
    I2C_Soft_WriteOneByte(&CST816_Struct, CST816_ADDR, CST816_AUTORESET_REG, CST816_AUTORESET_DISABLE_VAL);
}



/******************************************************************************
    函数说明：LCD（触摸）初始化
    入口数据：无
    返回值：无
******************************************************************************/
void CST816_Init(void){
    CST816_GPIO_Init();
    CST816_Reset();
    
    CST816_Config_NorScanPer(CST816_NORSCANPER_DEFAULT);
    CST816_LpScan_Threshold(CST816_LPSCAN_THREHOLD);
    CST816_LpScan_Frequency(CST816_LPSCAN_FREQUENCY);
    CST816_LpScan_Current(CST816_LPSCAN_CURRENT);
    CST816_AutoSleepTime(CST816_AUTOSLEEPTIME);
    CST816_LpScan_Calibration(CST816_LPSACN_CALIBRATION_TIME);
    CST816_Config_MotionS1Angle(CST816_MOTIONS1ANGLE_DEFAULT);
    CST816_DebounceTime_Disable();
} 

void MenuPage_CST816_WakeUp(void){
    CST816_RST_PIN_CLR;
    osDelay(CST816_RESET_DELAY_MS);   
    CST816_RST_PIN_SET;
    osDelay(CST816_RESET_WAIT_MS);
}

void CST816_Init_Task(void){
    CST816_GPIO_Init();
    MenuPage_CST816_WakeUp();
    
    CST816_Config_NorScanPer(CST816_NORSCANPER_DEFAULT);
    CST816_LpScan_Threshold(CST816_LPSCAN_THREHOLD);
    CST816_LpScan_Frequency(CST816_LPSCAN_FREQUENCY);
    CST816_LpScan_Current(CST816_LPSCAN_CURRENT);
    CST816_AutoSleepTime(CST816_AUTOSLEEPTIME);
    CST816_LpScan_Calibration(CST816_LPSACN_CALIBRATION_TIME);
    CST816_Config_MotionS1Angle(CST816_MOTIONS1ANGLE_DEFAULT);
    CST816_DebounceTime_Disable();
    CST816_AutoSleep_Disable();
}
