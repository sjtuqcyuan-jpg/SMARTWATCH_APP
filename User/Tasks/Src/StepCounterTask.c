#include "StepCounterTask.h"

void StepCounterTask(void* argument){
    uint8_t stepCounter_Notice = 0;
    while(1){
        stepCounter_Notice = ulTaskNotifyTake(pdTRUE, portMAX_DELAY);
        if(stepCounter_Notice > 0){
            int16_t AccX, AccY, AccZ;
            float gyroSVM;
            uint8_t readSuccess = 0;
            if(xSemaphoreTake(I2C_Mutex, pdMS_TO_TICKS(10)) == pdTRUE){
                MPU6050_Get_Acc(&AccX, &AccY, &AccZ);
                MPU6050_Cal_GyroSVM(&gyroSVM);
                xSemaphoreGive(I2C_Mutex);
                readSuccess = 1;
            }
            if(readSuccess == 1){
                Pedometer_Update(&pedometer, AccX, AccY, AccZ, gyroSVM, HAL_GetTick());
            }
        }
   }
}
