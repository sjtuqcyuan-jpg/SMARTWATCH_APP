#ifndef __RUNMODESWITCHTASK_H__
#define __RUNMODESWITCHTASK_H__

#ifdef __cplusplus
extern "C" {
#endif

#include "FreeRTOS.h"
#include "cmsis_os.h"
#include "lvgl/lvgl.h"
#include "user_taskInit.h"
#include "HardWareDataToUI.h"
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
#include "user_taskInit.h"

void RunModeSwitchTask(void* argument);
//test
extern uint8_t Lcddata[4];
#ifdef __cplusplus
}
#endif

#endif



