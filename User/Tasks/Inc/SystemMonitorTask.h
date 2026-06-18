#ifndef __SYSTEMMONITORTASK_H__
#define __SYSTEMMONITORTASK_H__

#ifdef __cplusplus
extern "C" {
#endif

#include "FreeRTOS.h"
#include "cmsis_os.h"
#include "lvgl/lvgl.h"
#include "user_taskInit.h"

extern volatile uint8_t s_bleSupervisionEnabled;
extern volatile uint8_t s_hrSupervisionEnabled;

void SystemMonitorTask(void* argument);
void watchdog_UpdateLvglHeartbeat(void);
void watchdog_UpdateBleHeartbeat(void);
void watchdog_UpdateHrHeartbeat(void);

#ifdef __cplusplus
}
#endif

#endif

