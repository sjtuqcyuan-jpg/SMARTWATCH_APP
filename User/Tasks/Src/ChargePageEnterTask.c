#include "ChargePageEnterTask.h"
#include "stm32f4xx_it.h"
#include "PageManager.h"
#include "ui_ChargePage.h"
#include "user_taskInit.h"

void ChargePageEnterTask(void* argument){
    while(1){
        uint32_t chargingNotice = ulTaskNotifyTake(pdTRUE, portMAX_DELAY);
        if(chargingNotice){
            osEventFlagsSet(IdleEventFlagsHandle, EVENT_FLAG_BREAK);
        }
           
        if(Charge_StateCheck()){
            page_Load(&SmartWatchPageStack, &ChargePage); 
        }else if(!Charge_StateCheck() && get_PageStackNowPage(&SmartWatchPageStack)->Page_obj == ChargePage.Page_obj){
            pageStack_Back(&SmartWatchPageStack);
        }
        osDelay(100);
    }
}
