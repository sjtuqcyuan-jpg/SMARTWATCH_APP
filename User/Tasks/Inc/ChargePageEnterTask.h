#ifndef __CHARGEPAGEENTERSTASK_H__
#define __CHARGEPAGEENTERSTASK_H__

#ifdef __cplusplus
extern "C" {
#endif

#include "FreeRTOS.h"
#include "cmsis_os.h"
#include "lvgl/lvgl.h"

void ChargePageEnterTask(void* argument);
#ifdef __cplusplus
}
#endif

#endif
