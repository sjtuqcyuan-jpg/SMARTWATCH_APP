#include "MPU6050MotionDetectionTask.h"

void MPU6050MotionDetectionTask(void* argument){
    static WristLowerDetector_t WristLowerDet;
    WristLowerDetector_Init(&WristLowerDet);
    while(1){
        if(ulTaskNotifyTake(pdTRUE, portMAX_DELAY) > 0){
            HAL_NVIC_DisableIRQ(EXTI15_10_IRQn);
            uint8_t WristLower_Flag = 0;
            for(uint8_t i = 0; i < 30; i++) {
                float roll = 0, pitch = 0;
                float GyroSVM = 0;
                uint8_t readSuccess = 0;
                if(xSemaphoreTake(I2C_Mutex, pdMS_TO_TICKS(10)) == pdTRUE){
                    MPU6050_Cal_GyroSVM(&GyroSVM);
                    MPU6050_Cal_Angles(&roll, &pitch);
                    xSemaphoreGive(I2C_Mutex);
                    readSuccess = 1;
                }
                if(readSuccess == 1){
                    uint8_t res = WristLower_Detect(&WristLowerDet, roll, pitch, GyroSVM, HAL_GetTick());
                    if(res){
                        WristLower_Flag = 1;
                    }
                }
                osDelay(5);
            }
            if(WristLower_Flag){
                xTaskNotifyGive(RunModeSwitchTaskHandle);
            }
            HAL_NVIC_EnableIRQ(EXTI15_10_IRQn);
        }
    }
}
