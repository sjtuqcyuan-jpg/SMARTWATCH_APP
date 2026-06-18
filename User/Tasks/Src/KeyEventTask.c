#include "KeyEventTask.h"

void KeyEventTask(void* argument){
    uint32_t first_Press_Time = 0;
    while(1){
        if(ulTaskNotifyTake(pdTRUE, portMAX_DELAY) > 0){
            osDelay(20);
            uint32_t now = HAL_GetTick();
            if(key1_Press_Flag == 1){
                if(!KEY1_READ) {
                    // 第一次按下：记录时间，开始等待
                    first_Press_Time = now;
                    // 启动一个定时器或继续等待后续通知
                } else if (KEY1_READ) {
                    // 第二次通知（按键释放）
                    uint32_t key1_Press_Duration = now - first_Press_Time;
                    if(key1_Press_Duration >= 2000) {
                        // 长按：关机
                        osEventFlagsSet(EventFlagsHandle, EVENT_FLAG_DATASAVEANDPOWERDOWN);
                    } else {
                        // 短按：切换页面
                        if(key1_Press_Duration >= 100){
                            key1_Press_Flag = 0;
                            osEventFlagsSet(EventFlagsHandle, EVENT_FLAG_KEY1 | EVENT_FLAG_BREAK);
                        }
                        
                    }
              }
            }
            if(key2_Press_Flag == 1){
                if(KEY2_READ){
                first_Press_Time = now;
                }else if(!KEY2_READ){
                    uint32_t key2_Press_Duration = now - first_Press_Time;
                    if(key2_Press_Duration <= 300 && key2_Press_Duration >= 100) {
                        // 长按：关机
                        key1_Press_Flag = 0;
                        if(get_PageStackNowPage(&SmartWatchPageStack)->Page_obj != HomePage.Page_obj){
                            osEventFlagsSet(EventFlagsHandle, EVENT_FLAG_KEY2);
                        }
                        osEventFlagsSet(EventFlagsHandle, EVENT_FLAG_BREAK);
                    }
                }
            } 
        }
    }
}
