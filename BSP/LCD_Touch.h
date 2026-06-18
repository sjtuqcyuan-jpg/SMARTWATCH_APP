#ifndef _LCD_TOUCH_H__
#define _LCD_TOUCH_H__ 

#include "stm32f4xx.h"
#include "stm32f4xx_hal.h"
#include "II2C_Soft_HAL.h"
#include "delay.h"
#include <stdio.h>
#include "FreeRTOS.h"
#include "cmsis_os.h"

typedef enum{
    NO_GESTURE = 0X00,
    SWIPE_UP = 0X01,
    SWIPE_DOWN = 0X02,
    SWIPE_LEFT = 0X03,
    SWIPE_RIGHT = 0X04,
    SINGLE_CLICK = 0X05,
    DOUBLE_CLICK = 0X0B,
    LONG_PRESS = 0X0C,
}CST816_GestureID;

typedef enum{
    ENCONLR = 0X04,
    ENCONUD = 0X02,
    ENDCLICK = 0X00,
}CST816_MOTIONMASK;

// CST816 引脚定义
#define CST816_RST_PORT               GPIOA
#define CST816_RST_PIN                GPIO_PIN_15

// 复位操作宏
#define CST816_RST_PIN_SET            HAL_GPIO_WritePin(CST816_RST_PORT, CST816_RST_PIN, GPIO_PIN_SET)
#define CST816_RST_PIN_CLR            HAL_GPIO_WritePin(CST816_RST_PORT, CST816_RST_PIN, GPIO_PIN_RESET)

void CST816_GPIO_Init(void);
void CST816_Write_Reg(uint8_t reg, uint8_t data);
uint8_t CST816_Read_Reg(uint8_t reg);
void CST816_Config_AutoSleep(uint8_t time);
void CST816_Init(void);
void CST816_Reset(void);
uint16_t CST816_GetXPos(void);
uint16_t CST816_GetYPos(void);
uint8_t CST816_Get_FingerNum(void);
uint8_t CST816_Get_ChipID(void);
uint8_t CST816_Get_FwVersion(void);
void CST816_Config_MotionMask(uint8_t mode);
void CST816_Sleep(void);
void CST816_WakeUp(void);
void CST816_Config_MotionS1Angle(uint8_t angle);
void CST816_Config_NorScanPer(uint8_t period);
void CST816_Init_Task(void);

void CST816_READ(void);
#endif
