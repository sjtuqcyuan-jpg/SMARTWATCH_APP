#include "../Inc/user_taskInit.h"

#define TOUCH_DEBOUNCE_THRESHOLD    2

volatile uint32_t IdleTimerCount; 

// 开启硬件加速，优先级映射是右移一位，因此优先级不要设置相邻，尽可能拉大

// ========== 任务属性定义==========
// 硬件初始化任务
osThreadId_t HardWareInitTaskHandle;
const osThreadAttr_t HardWareInitTask_attributes = {
    .name = "HardWareInitTask",
    .stack_size = 2048,  // 不要调整 2048 
    .priority = (osPriority_t) osPriorityRealtime,
};

// 心率任务
osThreadId_t HeartRateDataUpdateTaskHandle;
const osThreadAttr_t HeartRateDataUpdateTask_attributes = {
    .name = "HeartRateDataUpdateTask",
    .stack_size = 1024,  // 有浮点运算，栈要足够
    .priority = (osPriority_t) osPriorityRealtime,  // 
};

// LVGL 显示任务
osThreadId_t LVGLHandleTaskHandle;
const osThreadAttr_t LVGLHandleTask_attributes = {
    .name = "LVGLHandleTask",
    .stack_size = 4096,  // 只能增大 
    .priority = (osPriority_t) osPriorityHigh,  // 原值osPriorityAboveNormal
};

// 事件处理任务
osThreadId_t EventHandleTaskHandle;
const osThreadAttr_t EventHandleTask_attributes = {
    .name = "EventHandleTask",
    .stack_size = 1024,
    .priority = (osPriority_t) osPriorityHigh,  
};

// 计步任务
osThreadId_t StepCounterTaskHandle;
const osThreadAttr_t StepCounterTask_attributes = {
    .name = "StepCounterTask",
    .stack_size = 1536,
    .priority = (osPriority_t) osPriorityAboveNormal,
};

// 按键任务 -中 高优先级（用户交互）
osThreadId_t KeyEventTaskHandle;
const osThreadAttr_t KeyEventTask_attributes = {
    .name = "KeyEventTask",
    .stack_size = 512,
    .priority = (osPriority_t) osPriorityAboveNormal, 
};

// 消息发送任务 - 中高优先级
osThreadId_t MessageSendTaskHandle;
const osThreadAttr_t MessageSendTask_attributes = {
    .name = "MessageSendTask",
    .stack_size = 1280,
    .priority = (osPriority_t) osPriorityAboveNormal,
};

// 系统监控任务 - 中高优先级
osThreadId_t SystemMonitorTaskHandle;
const osThreadAttr_t SystemMonitorTask_attributes = {
    .name = "SystemMonitorTask",
    .stack_size = 768,
    .priority = (osPriority_t) osPriorityAboveNormal,
};

// MPU6050 放腕检测任务 - 高优先级
osThreadId_t MPU6050MotionDetectionTaskHandle;
const osThreadAttr_t MPU6050MotionDetectionTask_attributes = {
    .name = "MPU6050MotionDetectionTask",
    .stack_size = 1024,  
    .priority = (osPriority_t) osPriorityNormal,  // 高优先级
};

// 运行模式切换任务 - 正常优先级
osThreadId_t RunModeSwitchTaskHandle;
const osThreadAttr_t RunModeSwitchTask_attributes = {
    .name = "RunModeSwitchTask",
    .stack_size = 1024,
    .priority = (osPriority_t) osPriorityNormal,
};

// ========== 任务相关全局变量定义==========
osTimerId_t IdleTimerHandle;
osMessageQueueId_t BluetoothData_MessageQueue;
SemaphoreHandle_t I2C_Mutex;
SemaphoreHandle_t SPI_Semaphore;
osEventFlagsId_t EventFlagsHandle; // 事件标志组句柄

// ========== FREERTOS定时器回调函数==========
static void IdleTimerCallback(void *argument);

void user_TaskInit(void){

    IdleTimerHandle = osTimerNew(IdleTimerCallback, osTimerPeriodic, NULL, NULL);
    osTimerStart(IdleTimerHandle, 20); //20ms
     // 事件组包含简单标志位传递
    EventFlagsHandle = osEventFlagsNew(NULL);
    
    // 蓝牙数据参数队列
    BluetoothData_MessageQueue = osMessageQueueNew(1, sizeof(BluetoothData_t), NULL); 
    
    // 针对共享II2C总线的互斥信号量保护
    I2C_Mutex = xSemaphoreCreateMutex();
    
    // 针对SPI DMA传输完成通知
    SPI_Semaphore = xSemaphoreCreateBinary();
    
    //创建任务（按优先级从高到低）
    HardWareInitTaskHandle = osThreadNew(HardWareInitTask, NULL, &HardWareInitTask_attributes);
    HeartRateDataUpdateTaskHandle = osThreadNew(HeartRateDataUpdateTask, NULL, &HeartRateDataUpdateTask_attributes);
    // 创建完立马挂起
    vTaskSuspend(HeartRateDataUpdateTaskHandle);
    
    LVGLHandleTaskHandle = osThreadNew(LVGLHandleTask, NULL, &LVGLHandleTask_attributes);
    vTaskSuspend(LVGLHandleTaskHandle);    
    KeyEventTaskHandle = osThreadNew(KeyEventTask, NULL, &KeyEventTask_attributes);
    
    StepCounterTaskHandle = osThreadNew(StepCounterTask, NULL, &StepCounterTask_attributes);
    vTaskSuspend(StepCounterTaskHandle);
    EventHandleTaskHandle = osThreadNew(EventHandleTask, NULL, &EventHandleTask_attributes);
    MessageSendTaskHandle = osThreadNew(MessageSendTask, NULL, &MessageSendTask_attributes);
    // 蓝牙默认关闭，任务立即挂起
    if (!ui_HomePageBluetoothEn) {
        vTaskSuspend(MessageSendTaskHandle);
    }
    SystemMonitorTaskHandle = osThreadNew(SystemMonitorTask, NULL, &SystemMonitorTask_attributes);
    
    MPU6050MotionDetectionTaskHandle = osThreadNew(MPU6050MotionDetectionTask, NULL, &MPU6050MotionDetectionTask_attributes);
    vTaskSuspend(MPU6050MotionDetectionTaskHandle);
    RunModeSwitchTaskHandle = osThreadNew(RunModeSwitchTask, NULL, &RunModeSwitchTask_attributes);
   
}

void TaskTickHook(void){
    lv_tick_inc(1);
}

static void IdleTimerCallback(void *argument){                     
     IdleTimerCount++;  
     // 屏幕变暗和进入停止模式事件标志位设置
     if(ui_WakeDurationValue != 0){
        if(IdleTimerCount == (ui_WakeDurationValue * 50)){  
            osEventFlagsSet(EventFlagsHandle, EVENT_FLAG_DARKEN);
         }
     }
     
     if(ui_ScreenOffTimeValue != 0){
        if(!sportMode_Flag && IdleTimerCount == (ui_ScreenOffTimeValue * 50)){
            xTaskNotifyGive(RunModeSwitchTaskHandle);
        } 
     }
     
    // 触摸检测
    static uint8_t touch_debounce_count;
    uint8_t finger_num = 0;
    finger_num = CST816_Get_FingerNum();

    uint8_t is_touch_active = (finger_num > 0 && finger_num < 0xFF);

    // 防抖动处理（基于计数 + 时间窗口）
    if (is_touch_active) {
        touch_debounce_count++;
        if (touch_debounce_count >= TOUCH_DEBOUNCE_THRESHOLD) {
            osEventFlagsSet(EventFlagsHandle, EVENT_FLAG_BREAK);
        } 
    }     
}

