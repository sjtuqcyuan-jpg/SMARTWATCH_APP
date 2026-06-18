#ifndef __EVENTHANDLETASK_H__
#define __EVENTHANDLETASK_H__

#ifdef __cplusplus
extern "C" {
#endif

#include "FreeRTOS.h"
#include "cmsis_os.h"
#include "lvgl/lvgl.h"
#include "user_taskInit.h"
#include "HardWareDataToUI.h"
#include "ui_HomePage.h"
#include "rtc.h"
#include "spi.h"
#include "tim.h"
#include "usart.h"
#include "gpio.h"
#include "LCD_Init.h"
#include "LCD_Touch.h"
#include "WDOG.h"
#include "main.h"
#include "key.h"
#include "MPU6050.h"
#include "dma.h"
#include "adc.h"
#include "WristRaiseAlgorithm.h"
#include "HeartRateDataUpdateTask.h"
#include "SystemMonitorTask.h"
#include "ui_TemperatureAndHumidityPage.h"
#include "ui_ChargePage.h"

extern uint8_t CompassPage_Data_Valid_Flag;
extern uint8_t TempAndHumdiPage_Data_Valid_Flag;
extern uint8_t HeartRatePage_Data_Valid_Flag;
extern uint8_t sportMode_Flag;

void EventHandleTask(void* argument);
void StartBluetoothReceive(void);
void StopBluetoothReceive(void);
#ifdef __cplusplus
}
#endif

#endif

