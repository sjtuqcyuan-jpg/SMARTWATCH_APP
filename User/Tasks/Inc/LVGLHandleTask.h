#ifndef __LVGLHANDLETASK_H__
#define __LVGLHANDLETASK_H__

#ifdef __cplusplus
extern "C" {
#endif

#include "FreeRTOS.h"
#include "cmsis_os.h"
#include "lvgl/lvgl.h"
#include "user_taskInit.h"

void LVGLHandleTask(void* argument);

#ifdef __cplusplus
}
#endif

#endif

