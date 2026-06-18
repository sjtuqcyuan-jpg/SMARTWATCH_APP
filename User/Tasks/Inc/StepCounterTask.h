#ifndef __STEPCOUNTERTASK_H__
#define __STEPCOUNTERTASK_H__

#ifdef __cplusplus
extern "C" {
#endif

#include "FreeRTOS.h"
#include "cmsis_os.h"
#include "stm32f4xx_hal.h"
#include "PedometerAlgorithm.h"
#include "MPU6050.h"
#include "HardWareDataToUI.h"
#include "PageManager.h"
#include "tim4.h"
#include "user_taskInit.h"

void StepCounterTask(void* argument);
#ifdef __cplusplus
}
#endif

#endif
