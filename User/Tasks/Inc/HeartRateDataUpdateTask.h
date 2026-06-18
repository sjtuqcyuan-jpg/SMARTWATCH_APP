#ifndef __HEARTRATEDATAUPDATETASK_H__
#define __HEARTRATEDATAUPDATETASK_H__

#ifdef __cplusplus
extern "C" {
#endif

#include "FreeRTOS.h"
#include "cmsis_os.h"
#include "EM7028.h"
#include "stm32f4xx_hal.h"
#include "MPU6050.h"
#include "HardWareDataToUI.h"
#include "PageManager.h"
#include "ui_HearRatePage.h"
#include "tim2.h"
#include "user_taskInit.h"

void HeartRateDataUpdateTask(void* argument);
#ifdef __cplusplus
}
#endif

#endif
