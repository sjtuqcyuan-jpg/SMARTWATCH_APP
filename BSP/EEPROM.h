#ifndef _EEPROM_H__
#define _EEPROM_H__

#include "stm32f4xx.h"
#include "stm32f4xx_hal.h"
#include "FreeRTOS.h"
#include "cmsis_os.h"
#include "BL24C02.h"
#include "delay.h"
#include "string.h"

// 用户个性化数据地址
#define EEPROM_ADDR_GENDER              0x0010      // 1字节
#define EEPROM_ADDR_AGE                 0x0011      // 1字节
#define EEPROM_ADDR_HEIGHT              0x0012      // 1字节
#define EEPROM_ADDR_WEIGHT              0x0013      // 1字节

// 用户运动数据地址
#define EEPROM_ADDR_TOTAL_STEP          0x0018      // 4字节 float
#define EEPROM_ADDR_TOTAL_CAL           0x001C      // 4字节 float

// 上一次关机前日期数据
#define EEPROM_ADDR_LAST_YEAR           0x0040      // 1字节
#define EEPROM_ADDR_LAST_MONTH          0x0041      // 1字节
#define EEPROM_ADDR_LAST_DAY            0x0042      // 1字节

// 开机密码
#define EEPROM_ADDR_PASSWORD_FIRST      0x0044      // 1字节
#define EEPROM_ADDR_PASSWORD_SECOND     0x0045      // 1字节
#define EEPROM_ADDR_PASSWORD_THIRD      0x0046      // 1字节
#define EEPROM_ADDR_PASSWORD_FOURTH     0x0047      // 1字节
#define EEPROM_ADDR_PASSWORD_FIFTH      0x0048      // 1字节
#define EEPROM_ADDR_PASSWORD_SIXTH      0x0049      // 1字节

// 第一次开机标志位
#define EEPROM_ADDR_INIT_FLAG           0x0050      // 1字节

void EEPROM_Init(void);
uint8_t EEPROM_Check(void);
uint8_t EEPROM_DataSave(uint8_t* buff, uint8_t addr, uint8_t length);
uint8_t EEPROM_DataGet(uint8_t* buff, uint8_t addr, uint8_t length); 
#endif
