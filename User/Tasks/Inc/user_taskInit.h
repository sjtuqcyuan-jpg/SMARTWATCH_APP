#ifndef __USER_TASKSINIT_H__
#define __USER_TASKSINIT_H__

#ifdef __cplusplus
extern "C" {
#endif

#include "FreeRTOS.h"
#include "cmsis_os.h"
#include "semphr.h"  // 信号量相关的头文件
#include "lvgl/lvgl.h"
#include "LCD_Touch.h"
#include "EventHandleTask.h"
#include "KeyEventTask.h"
#include "HardWareinitTask.h"
#include "ui_WakeDurationPage.h"
#include "ui_ScreenOffTimePage.h"
#include "LVGLHandleTask.h"
#include "SystemMonitorTask.h"
#include "MPU6050MotionDetectionTask.h"
#include "StepCounterTask.h"
#include "RunModeSwitchTask.h"

#define EVENT_FLAG_DARKEN                          (1UL << 0) // 事件标志：表示有变暗消息
#define EVENT_FLAG_BREAK                           (1UL << 1) // 事件标志：表示有解除空闲消息
#define EVENT_FLAG_STOPMODE                        (1UL << 2) // 事件标志：表示进入停止模式
#define EVENT_FLAG_KEY1                            (1UL << 3) // 事件标志：页面返回事件
#define EVENT_FLAG_KEY2                            (1UL << 4) // 事件标志：回到主页
#define EVENT_FLAG_CHARGEPAGEDATAUPDATE            (1UL << 5) // 事件标志：充电界面数据更新
#define EVENT_FLAG_START_HUMIDITYPAGEDATAUPDATE    (1UL << 6) // 事件标志：开启温湿度数据更新
#define EVENT_FLAG_START_HEARTRATEACQUISITON       (1UL << 7) // 事件标志：开启心率监测
#define EVENT_FLAG_STOP_HEARTRATEACQUISITON        (1UL << 8) // 事件标志：关闭心率监测
#define EVENT_BLUETOOTH_START_RX                   (1UL << 9) // 事件标志：蓝牙启动接收
#define EVENT_BLUETOOTH_STOP_RX                    (1UL << 10) // 事件标志：蓝牙停止接收
#define EVENT_FLAG_START_COMPASSDATAUPDATE         (1UL << 11) // 事件标志：开启指南针界面数据更新
#define EVENT_FLAG_STOP_COMPASSDATAUPDATE          (1UL << 12) // 事件标志：停止指南针界面数据更新
#define EVENT_FLAG_DATASAVEANDPOWERDOWN            (1UL << 13) // 事件标志：保存数据后关机
#define EVENT_FLAG_ENTERSPORTMODE                  (1UL << 14) // 事件标志：进入运动模式
#define EVENT_FLAG_EXITSPORTMODE                   (1UL << 15) // 事件标志：退出运动模式

extern volatile uint32_t IdleTimerCount;
extern osMessageQueueId_t BluetoothData_MessageQueue;
extern SemaphoreHandle_t I2C_Mutex;
extern SemaphoreHandle_t SPI_Semaphore;
extern osEventFlagsId_t EventFlagsHandle;
extern osThreadId_t HardWareInitTaskHandle;
extern osThreadId_t LVGLHandleTaskHandle;
extern osThreadId_t EventHandleTaskHandle;
extern osThreadId_t MessageSendTaskHandle;
extern osThreadId_t HeartRateDataUpdateTaskHandle;
extern osThreadId_t StepCounterTaskHandle;
extern osThreadId_t RunModeSwitchTaskHandle;
extern osThreadId_t KeyEventTaskHandle;
extern osThreadId_t MPU6050MotionDetectionTaskHandle;

void user_TaskInit(void);
void TaskTickHook(void);

#ifdef __cplusplus
}
#endif

#endif
