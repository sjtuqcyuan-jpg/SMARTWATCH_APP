#include "RunModeSwitchTask.h"
//test
uint8_t Lcddata[4];
void HAL_SYSTICK_Disable(void)
{
    CLEAR_BIT(SysTick->CTRL, SysTick_CTRL_TICKINT_Msk);
}

static void peripheral_Init(void){
    MX_GPIO_Init();
    MX_DMA_Init();
    MX_ADC1_Init();
    MX_USART1_UART_Init();
    MX_TIM3_Init();
    TIM2_Init();
    TIM4_Init();
    
}

static void peripheral_Deinit(void){
    HAL_ADC_DeInit(&hadc1);
    if(ui_HomePageBluetoothEn){
        osEventFlagsSet(EventFlagsHandle, EVENT_BLUETOOTH_STOP_RX);
    }    
    HAL_UART_DeInit(&huart1);
    TIM3_DeInit();    
    TIM2_DeInit();
    TIM4_DeInit();
}

// 进入停止模式
static void LCD_Enter_StopMode(void)
{
    LCD_SleepIn();
    LCD_Write_Reg(0X28);
    LCD_Close_BackLight();       // 关闭背光
}

// 唤醒后
static void LCD_WakeUp_From_StopMode(void)
{

    LCD_SleepOut();
    //test
    LCD_Write_Reg(0X29);  // 强制开启显示
    osDelay(20);
    LCD_Open_BackLight();     // 开背光
    LCD_Set_BackLight(ui_BackLightBrightnessValue);
}
static uint8_t wirst_Up_Check(void){
    osThreadSetPriority(RunModeSwitchTaskHandle, osPriorityRealtime);
    static WristRaiseDetector_t wristRaiseDet;
    static float max_gyroMag = -1.0f;
    uint8_t is_WristRaise = 0;
    float final_roll = 0, final_pitch = 0;
    uint8_t readSuccess = 0;
    
    if(xSemaphoreTake(I2C_Mutex, pdMS_TO_TICKS(10)) == pdTRUE){
        for (int i = 0; i < 30; i++) {
            float roll, pitch, GyroMag;
            MPU6050_Cal_GyroSVM(&GyroMag);
            MPU6050_Cal_Angles(&roll, &pitch);
            // 更新最大值和对应的角度
            if (GyroMag > max_gyroMag) {
                max_gyroMag = GyroMag;
            }
            final_roll = roll;
            final_pitch = pitch;
            osDelay(10);
        }
        xSemaphoreGive(I2C_Mutex);
        readSuccess = 1;
    }
    if(readSuccess == 1){
        WristRaise_Init(&wristRaiseDet);
        is_WristRaise = WristRaise_Detect(&wristRaiseDet, final_roll, final_pitch, max_gyroMag);
    }
    osThreadSetPriority(RunModeSwitchTaskHandle, osPriorityNormal);
    max_gyroMag = -1.0f;
    return is_WristRaise;
   
}

static void wakeUp_ToInit(void){
    peripheral_Init();
    LCD_WakeUp_From_StopMode(); 
    CST816_Init();
    if(ui_HomePageBluetoothEn){
        osEventFlagsSet(EventFlagsHandle, EVENT_BLUETOOTH_START_RX);
    }
    WDOG_Enable();
    WDOG_Feed();
    HAL_NVIC_EnableIRQ(EXTI15_10_IRQn);
    IdleTimerCount = 0;
    while(!KEY1_READ || KEY2_READ) {
        osDelay(5);
    }
    stopMode_Flag = 0;
}

static uint8_t get_wakeup_source(void)
{
    // 检查按键唤醒标志
    if(key1_Wakeup_Flag == 1) {
        key1_Wakeup_Flag = 0;  // 清除标志
        return 1;
    }
    if(key2_Wakeup_Flag == 2) {
        key2_Wakeup_Flag = 0;
        return 2;
    }
    
    // 检查运动中断标志
    if(motion_Flag == 1) {
        motion_Flag = 0;
        return 3;
    }
    return 0;
}

static void WaitForPLLLock_WithTick(uint32_t timeout_ms)
{
    uint32_t start_tick = HAL_GetTick();
    
    while (__HAL_RCC_GET_FLAG(RCC_FLAG_PLLRDY) == RESET) {
        if ((HAL_GetTick() - start_tick) > timeout_ms) {
            // 超时，直接复位系统
            NVIC_SystemReset();
        }
    }
}

void RunModeSwitchTask(void* argument){
    while(1){
        if(ulTaskNotifyTake(pdTRUE, portMAX_DELAY) > 0){
            stopMode_Flag = 1;
            HAL_NVIC_EnableIRQ(EXTI15_10_IRQn);
            LCD_Enter_StopMode();
            MPU6050_SwitchTo_DMPMode(&pedometer);
            CST816_Sleep();
            power_Set_Wakeup_Mode();
            MPU6050_EnterLowPowerMode();
            osDelay(30);
            peripheral_Deinit();
            WDOG_Disable();
            vTaskSuspendAll();
            HAL_SYSTICK_Disable();
            HAL_PWR_EnterSTOPMode(PWR_MAINREGULATOR_ON, PWR_STOPENTRY_WFI);
            SystemClock_Config();
            WaitForPLLLock_WithTick(10);
            HAL_SYSTICK_Config(SystemCoreClock / (1000U / uwTickFreq));
            xTaskResumeAll();
            HAL_NVIC_DisableIRQ(EXTI15_10_IRQn);
            wakeup_Pending_Flag = 0;
            uint8_t wakeup_source = get_wakeup_source();
            switch(wakeup_source) {
                case 1:
                case 2:
                    // 按键唤醒：完全恢复
                    wakeUp_ToInit();
                    MPU6050_EnterNormalMode();
                    osDelay(50);
                    MPU6050_SwitchTo_SoftwareMode(&pedometer);
                    break;
                case 3:
                    // 运动唤醒：判断是否有效抬腕
                    motion_Flag = 0;
                    peripheral_Init();
                    MPU6050_EnterNormalMode();
                    osDelay(50);
                    if(wirst_Up_Check()) {
                        // 有效抬腕，完全恢复
                        LCD_WakeUp_From_StopMode();
                        CST816_Init();
                        if(ui_HomePageBluetoothEn){
                            osEventFlagsSet(EventFlagsHandle, EVENT_BLUETOOTH_START_RX);
                        }
                        MPU6050_SwitchTo_SoftwareMode(&pedometer);
                        IdleTimerCount = 0;
                        stopMode_Flag = 0;
                        HAL_NVIC_EnableIRQ(EXTI15_10_IRQn);
                        WDOG_Enable();
                        WDOG_Feed();
                    } else {
                       // 选择：直接重新进 STOP
                       xTaskNotifyGive(RunModeSwitchTaskHandle);
                    }
                    break;
                default:
                    // 未知唤醒源，重新进 STOP
                    xTaskNotifyGive(RunModeSwitchTaskHandle);
                    break;
            }
        }
    }
}
