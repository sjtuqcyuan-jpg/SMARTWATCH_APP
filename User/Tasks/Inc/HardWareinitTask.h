#ifndef __HARDWAREINITTASK_H__
#define __HARDWAREINITTASK_H__

#ifdef __cplusplus
extern "C" {
#endif

#include "FreeRTOS.h"
#include "cmsis_os.h"
#include <math.h>
#include "delay.h"
#include "stm32f4xx.h"
#include "stm32f4xx_hal.h"
#include "key.h"
#include "LCD.h"
#include "LCD_Init.h"
#include "BL24C02.h"
#include "KT6368A.h"
#include "EEPROM.h"
#include "LCD_Touch.h"
#include "WDOG.h"
#include "usart.h"
#include "stm32f4xx_it.h"
#include "tim.h"
#include "ui_PowerOnPage.h"
#include "lv_port_disp.h"
#include "lv_port_indev.h"
#include "lvgl/lvgl.h"
#include "tim4.h"
#include "EEPROM.h"
#include "ui.h"
#include "PedometerAlgorithm.h"
#include "ui_PassWordPage.h"

extern volatile uint8_t last_day;
extern volatile uint8_t last_month;
extern volatile uint8_t last_year;

// ==================== EEPROM 数据处理宏 ====================
#define EEPROM_READ_VAR(var, addr) \
    EEPROM_DataGet((uint8_t*)&(var), (addr), sizeof(var))

#define EEPROM_WRITE_VAR(var, addr) \
    EEPROM_DataSave((uint8_t*)&(var), (addr), sizeof(var))
    
void HardWareInitTask(void *argument);
void saveData_To_EEPROM(void);
#ifdef __cplusplus
}
#endif

#endif
