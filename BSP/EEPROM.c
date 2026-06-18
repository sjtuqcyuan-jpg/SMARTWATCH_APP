#include "EEPROM.h"

// ==================== 宏定义 ====================

// EEPROM 校验数据
#define EEPROM_CHECK_DATA_FIRST       0xAA
#define EEPROM_CHECK_DATA_SECOND      0xBB

// EEPROM 校验地址
#define EEPROM_CHECK_ADDR             0

// EEPROM 校验数据长度
#define EEPROM_CHECK_LEN              2

// EEPROM 校验数据索引
#define EEPROM_CHECK_INDEX_ZERO       0
#define EEPROM_CHECK_INDEX_FIRST      1

// EEPROM 地址阈值（用于保护前2字节）
#define EEPROM_ADDR_THRESHOLD         1

// EEPROM 操作延时 (ms)
#define EEPROM_OPERATION_DELAY_MS     5

// 数据初始值
#define EEPROM_BUFF_INIT_VALUE        0

// ==================== 状态宏 ====================

#define EEPROM_CHECKSUCCEED           1
#define EEPROM_CHECKFAILED            0
#define EEPROM_SAVINGSUCCEED          1
#define EEPROM_SAVINGFAILED           0
#define EEPROM_GETTINGSUCCEED         1
#define EEPROM_GETTINGFAILED          0

/******************************************************************************
    函数说明：EEPROM初始化
    入口数据：无
    返回值：无
******************************************************************************/
void EEPROM_Init(void){
    BL24C02_Init();
}

/******************************************************************************
    函数说明：EEPROM功能校验
    入口数据：无
    返回值：无
******************************************************************************/
uint8_t EEPROM_Check(void){
    uint8_t checkBuff[EEPROM_CHECK_LEN] = {EEPROM_BUFF_INIT_VALUE};
    
    BL24C02_Read(EEPROM_CHECK_ADDR, EEPROM_CHECK_LEN, checkBuff);
    
    if(checkBuff[EEPROM_CHECK_INDEX_ZERO] == EEPROM_CHECK_DATA_FIRST && 
       checkBuff[EEPROM_CHECK_INDEX_FIRST] == EEPROM_CHECK_DATA_SECOND){
        return EEPROM_CHECKSUCCEED;
    } else {
        checkBuff[EEPROM_CHECK_INDEX_ZERO] = EEPROM_CHECK_DATA_FIRST;
        checkBuff[EEPROM_CHECK_INDEX_FIRST] = EEPROM_CHECK_DATA_SECOND;
        
        BL24C02_Write(EEPROM_CHECK_ADDR, EEPROM_CHECK_LEN, checkBuff);
        osDelay(EEPROM_OPERATION_DELAY_MS);
        
        memset(checkBuff, EEPROM_BUFF_INIT_VALUE, EEPROM_CHECK_LEN);
        BL24C02_Read(EEPROM_CHECK_ADDR, EEPROM_CHECK_LEN, checkBuff);
        
        if(checkBuff[EEPROM_CHECK_INDEX_ZERO] == EEPROM_CHECK_DATA_FIRST && 
           checkBuff[EEPROM_CHECK_INDEX_FIRST] == EEPROM_CHECK_DATA_SECOND){
            return EEPROM_CHECKSUCCEED;
        }
    }
    
    return EEPROM_CHECKFAILED;
}

/******************************************************************************
    函数说明：EEPROM存储配置
    入口数据：
        buff 数据
        addr 地址
        length 数据长度
    返回值：存储状态
******************************************************************************/
uint8_t EEPROM_DataSave(uint8_t* buff, uint8_t addr, uint8_t length){
    if(addr > EEPROM_ADDR_THRESHOLD && !EEPROM_Check()){
        BL24C02_Write(addr, length, buff);
        osDelay(EEPROM_OPERATION_DELAY_MS);
        return EEPROM_SAVINGSUCCEED;
    }
    return EEPROM_SAVINGFAILED;
}

/******************************************************************************
    函数说明：EEPROM获取配置
    入口数据：
        buff 数据
        addr 地址
        length 数据长度
    返回值：获取状态
******************************************************************************/
uint8_t EEPROM_DataGet(uint8_t* buff, uint8_t addr, uint8_t length){
    if(addr > EEPROM_ADDR_THRESHOLD && !EEPROM_Check()){
        BL24C02_Read(addr, length, buff);
        return EEPROM_GETTINGSUCCEED;
    }
    return EEPROM_GETTINGFAILED;
}

