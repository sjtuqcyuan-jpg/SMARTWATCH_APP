#ifndef __MPU6050MOTIONDETECTIONTASK_H__
#define __MPU6050MOTIONDETECTIONTASK_H__

#ifdef __cplusplus
extern "C" {
#endif

#include "FreeRTOS.h"
#include "cmsis_os.h"
#include "lvgl/lvgl.h"
#include "stm32f4xx_it.h"
#include "HardWareDataToUI.h"
#include "MPU6050.h"
#include "PageManager.h"
#include "ui_HomePage.h"
#include "ui_MenuPage.h"
#include "user_taskInit.h"
#include "WristLowerAlgorithm.h"

void MPU6050MotionDetectionTask(void* argument);
#ifdef __cplusplus
}
#endif

#endif
