#ifndef __KEYEVENTTASK_H__
#define __KEYEVENTTASK_H__

#ifdef __cplusplus
extern "C" {
#endif

#include "FreeRTOS.h"
#include "cmsis_os.h"
#include "lvgl/lvgl.h"
#include "PageManager.h"
#include "key.h"
#include "user_taskInit.h"
#include "ui_HomePage.h"

void KeyEventTask(void* argument);
#ifdef __cplusplus
}
#endif

#endif

