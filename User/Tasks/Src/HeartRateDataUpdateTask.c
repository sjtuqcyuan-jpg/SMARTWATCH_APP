#include "HeartRateDataUpdateTask.h"

volatile Advanced_HR_Monitor_t hr;

void HeartRateDataUpdateTask(void* argument){
    uint32_t last_Break = 0;
    while(1){
        // 接收中断发来的通知开始心率测量任务
        uint32_t HR_SamplingNotice = ulTaskNotifyTake(pdTRUE, portMAX_DELAY);
        if(HR_SamplingNotice > 0){
            if(HAL_GetTick() - last_Break > 5000){
                osEventFlagsSet(EventFlagsHandle, EVENT_FLAG_BREAK);
                last_Break = HAL_GetTick();
            }
            int16_t AccX = 0, AccY = 0, AccZ = 0;
            float AccX_G = 0, AccY_G = 0, AccZ_G = 0;
            uint16_t HRData = 0;
            uint8_t readSuccess = 0;
            if(xSemaphoreTake(I2C_Mutex, pdMS_TO_TICKS(10)) == pdTRUE){
                MPU6050_Get_Acc(&AccX, &AccY, &AccZ);
                AccX_G = Acc_UnitConversion(&AccX);
                AccY_G = Acc_UnitConversion(&AccY);
                AccZ_G = Acc_UnitConversion(&AccZ);
                HRData = EM7028_Get_Data();
                xSemaphoreGive(I2C_Mutex);
                readSuccess = 1;
            }
            if(readSuccess == 1){
                HardWare_InterfaceData.EM7028InterfaceData.HRCal (&hr, HRData, AccX_G, AccY_G, AccZ_G, HAL_GetTick());
                HardWare_InterfaceData.EM7028InterfaceData.HR = HardWare_InterfaceData.EM7028InterfaceData.getHR(&hr);
                HeartRatePage_Data_Valid_Flag = 1;
            }
            // 心跳监控
            watchdog_UpdateHrHeartbeat();
        }
   }
        
}
