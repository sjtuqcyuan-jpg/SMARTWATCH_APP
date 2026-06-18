#include "EventHandleTask.h"

#define GPIO_PIN_MPU6050_INT             GPIO_PIN_12

uint8_t CompassPage_Data_Valid_Flag;
uint8_t TempAndHumdiPage_Data_Valid_Flag;
uint8_t HeartRatePage_Data_Valid_Flag;
uint8_t sportMode_Flag;

// ========== 蓝牙任务相关函数 ==========
void StartBluetoothReceive(void){
    // 启动MDA
    HAL_UARTEx_ReceiveToIdle_DMA(&huart1, usart1_Buff[usart1_ReceiveBuffIndex], USART1_RECEIVE_BUFFERSIZE);
}

void StopBluetoothReceive(void){
    // 停止 DMA
    HAL_UART_DMAStop(&huart1);
    
    // 等待 DMA 停止
    while (HAL_DMA_GetState(&hdma_usart1_rx) != HAL_DMA_STATE_READY) {
       osDelay(2);
    }
}


void EventHandleTask(void* argument){
    uint32_t flags = 0;
    float T_Temp = 0;
    float RH_Temp = 0;
    uint8_t tempAndHumi_ReadSuccess = 0;
    float Azimuth_Temp = 0;
    uint8_t readSuccess;
    int16_t accX = 0, accY = 0, accZ = 0;
    float magX = 0.0f, magY = 0.0f, magZ = 0.0f;
    while(1){
        flags = osEventFlagsWait(EventFlagsHandle, EVENT_FLAG_DARKEN | EVENT_FLAG_BREAK | 
                                 EVENT_FLAG_KEY1 | EVENT_FLAG_KEY2 | EVENT_FLAG_CHARGEPAGEDATAUPDATE | 
                                 EVENT_FLAG_START_COMPASSDATAUPDATE | EVENT_FLAG_STOP_COMPASSDATAUPDATE |
                                 EVENT_FLAG_START_HUMIDITYPAGEDATAUPDATE |EVENT_FLAG_START_HEARTRATEACQUISITON | 
                                 EVENT_FLAG_STOP_HEARTRATEACQUISITON | EVENT_BLUETOOTH_START_RX | 
                                 EVENT_BLUETOOTH_STOP_RX | EVENT_FLAG_DATASAVEANDPOWERDOWN |
                                 EVENT_FLAG_ENTERSPORTMODE | EVENT_FLAG_EXITSPORTMODE
                                 , osFlagsWaitAny, osWaitForever);

        // 先判断错误
        if(flags == osFlagsErrorTimeout) {
            continue;
        } 
        else if(flags & osFlagsError) {
            continue;
        }else{
            if(flags & EVENT_FLAG_DARKEN){
                HardWare_InterfaceData.LCDInterfaceData.setBackLight(10);
            }
            if(flags & EVENT_FLAG_BREAK){
                IdleTimerCount = 0;
                HardWare_InterfaceData.LCDInterfaceData.setBackLight(ui_BackLightBrightnessValue);
            }
            if(flags & EVENT_FLAG_KEY1){
                pageStack_Back(&SmartWatchPageStack);
            }
            if(flags & EVENT_FLAG_KEY2){
                if(get_PageStackNowPage(&SmartWatchPageStack)->Page_obj != HomePage.Page_obj){
                    page_BackBottom(&SmartWatchPageStack);
                }
            }
            if(flags & EVENT_BLUETOOTH_START_RX){
              // 1. 初始化及使能蓝牙模块
              HardWare_InterfaceData.KT6368AInterfaceData.init();
              HardWare_InterfaceData.KT6368AInterfaceData.enable();
              watchdog_UpdateBleHeartbeat();
              s_bleSupervisionEnabled = 1;
              osDelay(200);  // 蓝牙硬件初始化延时
              // 2. 开启 DMA 接收
              StartBluetoothReceive();
              // 3. 恢复蓝牙接收任务
              vTaskResume(MessageSendTaskHandle);
            }
            if(flags & EVENT_BLUETOOTH_STOP_RX){
                // 1. 挂起蓝牙接收任务
                vTaskSuspend(MessageSendTaskHandle);
                // 2. 停止 DMA 接收
                StopBluetoothReceive();
                // 3. 关闭蓝牙硬件
                HardWare_InterfaceData.KT6368AInterfaceData.disable();
                s_bleSupervisionEnabled = 0;
             }
             if(flags & EVENT_FLAG_START_HEARTRATEACQUISITON){
                // 1. 初始化心率算法相关变量
                Advanced_HR_LowBandpass_Init(&hr);
                // 2. 开启心率监测任务通知定时器
                TIM2_Start();
                // 3. 开启心率监测模块
                if(xSemaphoreTake(I2C_Mutex, pdMS_TO_TICKS(10)) == pdTRUE){
                    HardWare_InterfaceData.EM7028InterfaceData.wakeup();
                    xSemaphoreGive(I2C_Mutex);
                }
                s_hrSupervisionEnabled = 1;
                // 4. 恢复心率检测任务
                vTaskResume(HeartRateDataUpdateTaskHandle);

             }
             if(flags & EVENT_FLAG_STOP_HEARTRATEACQUISITON){
                watchdog_UpdateHrHeartbeat();
                // 1. 挂起心率检测任务
                vTaskSuspend(HeartRateDataUpdateTaskHandle);
                // 2. 关闭心率监测任务通知定时器
                TIM2_Stop();
                // 2. 睡眠心率检测模块并清零
                if(xSemaphoreTake(I2C_Mutex, pdMS_TO_TICKS(10)) == pdTRUE){
                    HardWare_InterfaceData.EM7028InterfaceData.sleep();
                    xSemaphoreGive(I2C_Mutex);
                }
                HardWare_InterfaceData.EM7028InterfaceData.HR = 0;
                s_hrSupervisionEnabled = 0;
                HeartRatePage_Data_Valid_Flag = 0;
             }
             
             if(flags & EVENT_FLAG_START_HUMIDITYPAGEDATAUPDATE){
                 if(xSemaphoreTake(I2C_Mutex, pdMS_TO_TICKS(10)) == pdTRUE){
                     HardWare_InterfaceData.AHT21InterfaceData.getTempAndHumi(&T_Temp, &RH_Temp);
                     xSemaphoreGive(I2C_Mutex);
                     tempAndHumi_ReadSuccess = 1;
                 }
                 if(tempAndHumi_ReadSuccess == 1){
                     if( T_Temp >= -40.0f && T_Temp <= 120.0f && RH_Temp >= 0.0f && RH_Temp <= 100.0f){
                         HardWare_InterfaceData.AHT21InterfaceData.temperature = T_Temp;
                         HardWare_InterfaceData.AHT21InterfaceData.humidity = RH_Temp;
                         TempAndHumdiPage_Data_Valid_Flag = 1;
                     }else{
                         HardWare_InterfaceData.AHT21InterfaceData.temperature = 0;
                         HardWare_InterfaceData.AHT21InterfaceData.humidity = 0;
                     }
                 } 
            }
            if(flags & EVENT_FLAG_CHARGEPAGEDATAUPDATE){
                if(Charge_StateCheck()){
                    page_Load(&SmartWatchPageStack, &ChargePage); 
                }else if(!Charge_StateCheck() && get_PageStackNowPage(&SmartWatchPageStack)->Page_obj == ChargePage.Page_obj){
                    pageStack_Back(&SmartWatchPageStack);
                }
            }
            if(flags & EVENT_FLAG_START_COMPASSDATAUPDATE){
                if(xSemaphoreTake(I2C_Mutex, pdMS_TO_TICKS(10)) == pdTRUE){
                    LSM303DLHC_ReadMag(&magX, &magY, &magZ);
                    LSM303DLHC_ReadAcc(&accX, &accY, &accZ);
                    xSemaphoreGive(I2C_Mutex);
                    readSuccess = 1;
                }
                if(readSuccess == 1){
                    readSuccess = 0;
                    if(!CompassPage_Is_Calibrating){
                        Mag_Calibrate(&magX, &magY, &magZ);
                        CompassPage_Is_Calibrating = 1;
                    }
                    Azimuth_Temp = HardWare_InterfaceData.LSM303DLHC_InterfaceData.Azimuth_Calculate(accX, accY, accZ, magX, magY, magZ);
                    if(Azimuth_Temp < 0){
                        Azimuth_Temp += 360;
                    }
                    HardWare_InterfaceData.LSM303DLHC_InterfaceData.azimuth = (uint16_t)Azimuth_Temp;
                    CompassPage_Data_Valid_Flag = 1;
                }
            } 
            if(flags & EVENT_FLAG_STOP_COMPASSDATAUPDATE){
                if(xSemaphoreTake(I2C_Mutex, pdMS_TO_TICKS(10)) == pdTRUE){
                    HardWare_InterfaceData.LSM303DLHC_InterfaceData.sleep();
                    xSemaphoreGive(I2C_Mutex);
                }
                osDelay(10);
                HardWare_InterfaceData.LSM303DLHC_InterfaceData.azimuth = 0;
            }
            if(flags & EVENT_FLAG_DATASAVEANDPOWERDOWN){
                saveData_To_EEPROM();
                page_Load(&SmartWatchPageStack, &PowerOnPage);
                osDelay(2000);
                power_Disable();
            }
            if(flags & EVENT_FLAG_ENTERSPORTMODE){
                 MPU6050_DisableMotionInterrupt();
                 __HAL_GPIO_EXTI_CLEAR_IT(GPIO_PIN_MPU6050_INT);
                 HAL_NVIC_DisableIRQ(EXTI15_10_IRQn);
                 sportMode_Flag = 1; 
            }
            if(flags & EVENT_FLAG_EXITSPORTMODE){
                 MPU6050_EnableMotionInterrupt();
                 HAL_NVIC_EnableIRQ(EXTI15_10_IRQn);
                 sportMode_Flag = 0;
            }
        }
    }
}
