#include "LVGLHandleTask.h"

void LVGLHandleTask(void* argument){
    TickType_t xLastWakeTime = xTaskGetTickCount();
    while(1){
        uint32_t start = HAL_GetTick();
        lv_task_handler();
        uint32_t duration = HAL_GetTick() - start;

        // 根据处理时间动态调整间隔
        uint32_t next_Delay = 6;
        if (duration > 5) {
            next_Delay = 5;  // 负载高时缩短间隔
        } else if (duration < 3) {
            next_Delay = 10;  // 负载低时延长间隔（省电）
        }
        
        // 心跳监控
        watchdog_UpdateLvglHeartbeat();
        
        xLastWakeTime += pdMS_TO_TICKS(next_Delay);
        osDelayUntil(xLastWakeTime);
    }
}
