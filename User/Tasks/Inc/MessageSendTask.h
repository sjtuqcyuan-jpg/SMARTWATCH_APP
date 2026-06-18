#ifndef __MESSAGESENDTASK_H__
#define __MESSAGESENDTASK_H__

#ifdef __cplusplus
extern "C" {
#endif

#include "FreeRTOS.h"
#include "cmsis_os.h"
#include "lvgl/lvgl.h"
#include "stm32f4xx_it.h"
#include "user_taskInit.h"
#include "string.h"
#include "stdio.h"
#include "HardWareDataToUI.h"
#include "rtc.h"
#include "usart.h"
#include "ui_HomePage.h"

// 蓝牙数据结构体
typedef struct {
    uint8_t buffer_index;       // 缓冲区索引 (0 或 1)
    uint16_t length;            // 接收到的数据长度（字节）
    uint32_t timestamp;         // 接收时间戳（ms）
} BluetoothData_t;

void MessageSendTask(void* argument);
#ifdef __cplusplus
}
#endif

#endif

