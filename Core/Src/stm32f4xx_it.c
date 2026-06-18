/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    stm32f4xx_it.c
  * @brief   Interrupt Service Routines.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2025 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */

/* Includes ------------------------------------------------------------------*/
#include "stm32f4xx_it.h" 

// ===== HAL_TIM_PeriodElapsedCallback 相关宏 =====
#define PRESS_START_INITIAL              0
#define LONG_PRESS_THRESHOLD_MS          1000

// ===== HAL_UARTEx_RxEventCallback 相关宏 =====
#define USART1_RECEIVE_INDEX_INCREMENT   1
#define SIZE_ZERO                        0

// ===== HAL_GPIO_EXTI_Callback 相关宏 =====
#define GPIO_PIN_CHARGE                  GPIO_PIN_2
#define GPIO_PIN_MPU6050_INT             GPIO_PIN_12
#define GPIO_PIN_KEY2                    GPIO_PIN_4
#define GPIO_PIN_KEY1                    GPIO_PIN_5
#define STOP_MODE_ACTIVE                 1
#define MOTION_FLAG_SET                  1
#define FLAG_KEY2_WAKEUP                 2
#define FLAG_KEY1_WAKEUP                 1
#define FLAG_KEY2_PRESSED                1 
#define FLAG_KEY1_PRESSED                1
#define FLAG_WAKEUP_PENDING              1


/* External variables --------------------------------------------------------*/
extern RTC_HandleTypeDef hrtc;
extern DMA_HandleTypeDef hdma_spi1_tx;
extern DMA_HandleTypeDef hdma_usart1_tx;
extern DMA_HandleTypeDef hdma_usart1_rx;
extern UART_HandleTypeDef huart1;
extern TIM_HandleTypeDef htim1;
extern TIM_HandleTypeDef htim2;
extern TIM_HandleTypeDef htim4;

uint8_t usart1_Buff[USART1_RECEIVE_BUFFERNUM][USART1_RECEIVE_BUFFERSIZE];
volatile uint8_t usart1_ReceiveBuffIndex;
volatile uint8_t usart1_ProcessDataBuffIndex;
volatile uint8_t motion_Flag;
volatile uint8_t key1_Wakeup_Flag;
volatile uint8_t key2_Wakeup_Flag;
volatile uint8_t key1_Press_Flag;
volatile uint8_t key2_Press_Flag;
volatile uint8_t stopMode_Flag;
volatile uint8_t wakeup_Pending_Flag;
volatile uint8_t spi_Tx_Complete;

/******************************************************************************/
/*           Cortex-M4 Processor Interruption and Exception Handlers          */
/******************************************************************************/
/**
  * @brief This function handles Non maskable interrupt.
  */
void NMI_Handler(void)
{
   while (1)
  {
  
  }
  /* USER CODE END NonMaskableInt_IRQn 1 */
}

/**
  * @brief This function handles Hard fault interrupt.
  */
void HardFault_Handler(void)
{
  while (1)
  {
  
  }
}

/**
  * @brief This function handles Memory management fault.
  */
void MemManage_Handler(void)
{
  while (1)
  {

  }
}

/**
  * @brief This function handles Pre-fetch fault, memory access fault.
  */
void BusFault_Handler(void)
{
  while (1)
  {
  
  }
}

/**
  * @brief This function handles Undefined instruction or illegal state.
  */
void UsageFault_Handler(void)
{
  while (1)
  {
    
  }
}

/**
  * @brief This function handles Debug monitor.
  */
void DebugMon_Handler(void)
{

}

/******************************************************************************/
/* STM32F4xx Peripheral Interrupt Handlers                                    */
/* Add here the Interrupt Handlers for the used peripherals.                  */
/* For the available peripheral interrupt handler names,                      */
/* please refer to the startup file (startup_stm32f4xx.s).                    */
/******************************************************************************/

/**
  * @brief This function handles RTC wake-up interrupt through EXTI line 22.
  */
void RTC_WKUP_IRQHandler(void)
{
  HAL_RTCEx_WakeUpTimerIRQHandler(&hrtc);
}
/**
  * @brief  Period elapsed callback in non blocking mode
  * @note   This function is called  when TIM1 interrupt took place, inside
  * HAL_TIM_IRQHandler(). It makes a direct call to HAL_IncTick() to increment
  * a global variable "uwTick" used as application time base.
  * @param  htim : TIM handle
  * @retval None
  */
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
    if(htim->Instance == TIM1)
    {
        HAL_IncTick();
    }
    
    if(htim->Instance == TIM2){
        // 处理定时器中断
        BaseType_t xHigherPriorityTaskWoken = pdFALSE;

        // 检查任务句柄是否有效
        if(HeartRateDataUpdateTaskHandle != NULL){
            // 发送通知给心率任务
            vTaskNotifyGiveFromISR(HeartRateDataUpdateTaskHandle, &xHigherPriorityTaskWoken);
        }

        // 如果通知导致更高优先级任务就绪，则请求任务切换
        portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
    }
    
    if(htim->Instance == TIM4){
        // 处理定时器中断
        BaseType_t xHigherPriorityTaskWoken = pdFALSE;

        // 检查任务句柄是否有效
        if(StepCounterTaskHandle != NULL){
        // 发送通知给计步任务
        vTaskNotifyGiveFromISR(StepCounterTaskHandle, &xHigherPriorityTaskWoken);
        }

        // 如果通知导致更高优先级任务就绪，则请求任务切换
        portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
    }
}
/**
  * @brief This function handles TIM1 update interrupt and TIM10 global interrupt.
  */
void TIM1_UP_TIM10_IRQHandler(void)
{

    HAL_TIM_IRQHandler(&htim1);

}

/**
 * @brief TIM2中断处理函数
 */
void TIM2_IRQHandler(void)
{
    HAL_TIM_IRQHandler(&htim2);
}

/**
 * @brief TIM4中断处理函数
 */
void TIM4_IRQHandler(void)
{
    HAL_TIM_IRQHandler(&htim4);
}

void HAL_UARTEx_RxEventCallback(UART_HandleTypeDef *huart, uint16_t Size)
{
    if (huart->Instance == USART1){
         __HAL_UART_CLEAR_IDLEFLAG(huart);
        BluetoothData_t BluetoothData;
        BaseType_t xHigherPriorityTaskWoken = pdFALSE;
        if(Size > SIZE_ZERO){
            usart1_ProcessDataBuffIndex = usart1_ReceiveBuffIndex;
            usart1_ReceiveBuffIndex = (usart1_ReceiveBuffIndex + USART1_RECEIVE_INDEX_INCREMENT) % USART1_RECEIVE_BUFFERNUM;
            
            BluetoothData.buffer_index = usart1_ProcessDataBuffIndex;
            BluetoothData.length = Size;
            xQueueOverwriteFromISR(BluetoothData_MessageQueue, &BluetoothData, &xHigherPriorityTaskWoken);  
           
        } 
        
        HAL_UARTEx_ReceiveToIdle_DMA(&huart1, usart1_Buff[usart1_ReceiveBuffIndex], USART1_RECEIVE_BUFFERSIZE);
        if(xHigherPriorityTaskWoken == pdTRUE) {
            portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
        } 
    } 
}
/**
  * @brief This function handles USART1 global interrupt.
  */
void USART1_IRQHandler(void)
{
    HAL_UART_IRQHandler(&huart1);
}

void HAL_SPI_TxCpltCallback(SPI_HandleTypeDef *hspi) {
    if (hspi->Instance == SPI1) {
        BaseType_t xHigherPriorityTaskWoken = pdFALSE;
        xSemaphoreGiveFromISR(SPI_Semaphore, &xHigherPriorityTaskWoken);
        portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
    }
}


/**
  * @brief This function handles DMA2 stream2 global interrupt.
  */
void DMA2_Stream2_IRQHandler(void)
{
  HAL_DMA_IRQHandler(&hdma_usart1_rx);
}

/**
  * @brief This function handles DMA2 stream3 global interrupt.
  */
void DMA2_Stream3_IRQHandler(void)
{
  HAL_DMA_IRQHandler(&hdma_spi1_tx);
}

/**
  * @brief This function handles DMA2 stream7 global interrupt.
  */
void DMA2_Stream7_IRQHandler(void)
{
  HAL_DMA_IRQHandler(&hdma_usart1_tx);
}

void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
    // 充电中断
    if(GPIO_Pin == GPIO_PIN_CHARGE){
        osEventFlagsSet(EventFlagsHandle, EVENT_FLAG_CHARGEPAGEDATAUPDATE);
    }
    // MPU6050运动中断
    if(GPIO_Pin == GPIO_PIN_MPU6050_INT){
        if(stopMode_Flag == STOP_MODE_ACTIVE){
            motion_Flag = MOTION_FLAG_SET;
        }else{
            BaseType_t xHigherPriorityTaskWoken = pdFALSE;
            if(MPU6050MotionDetectionTaskHandle != NULL) {
                vTaskNotifyGiveFromISR(MPU6050MotionDetectionTaskHandle, &xHigherPriorityTaskWoken);
                portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
            }
        }
    }                                  
    // 按键中断 - 分开处理
    if(GPIO_Pin == GPIO_PIN_KEY2) {  // KEY2
        if(stopMode_Flag && !wakeup_Pending_Flag){
            key2_Wakeup_Flag = FLAG_KEY2_WAKEUP;  // 记录按键2唤醒
            wakeup_Pending_Flag = FLAG_WAKEUP_PENDING;
        }else if(!stopMode_Flag){
            BaseType_t xHigherPriorityTaskWoken = pdFALSE;
            if(KeyEventTaskHandle != NULL) {
                key2_Press_Flag = FLAG_KEY2_PRESSED;
                vTaskNotifyGiveFromISR(KeyEventTaskHandle, &xHigherPriorityTaskWoken);
                portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
            }
        }
    }
    
    
    if(GPIO_Pin == GPIO_PIN_KEY1) {  // KEY1
        if(stopMode_Flag && !wakeup_Pending_Flag){
            key1_Wakeup_Flag = FLAG_KEY1_WAKEUP;  // 记录按键1唤醒
            wakeup_Pending_Flag = FLAG_WAKEUP_PENDING;
        }else if((!stopMode_Flag)){
            BaseType_t xHigherPriorityTaskWoken = pdFALSE;
            if(KeyEventTaskHandle != NULL) {
                key1_Press_Flag = FLAG_KEY1_PRESSED;
                vTaskNotifyGiveFromISR(KeyEventTaskHandle, &xHigherPriorityTaskWoken);
                portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
            }
        }
    }
}

void EXTI2_IRQHandler(void)
{

    HAL_GPIO_EXTI_IRQHandler(GPIO_PIN_2);

}

void EXTI15_10_IRQHandler(void)
{

  HAL_GPIO_EXTI_IRQHandler(GPIO_PIN_12);

}

/**
  * @brief This function handles EXTI line4 interrupt.Key2 interrupt
  */
void EXTI4_IRQHandler(void)
{

  HAL_GPIO_EXTI_IRQHandler(GPIO_PIN_4);
  
}


/**
  * @brief This function handles EXTI line[9:5] interrupts.Key1 interrupt
  */
void EXTI9_5_IRQHandler(void)
{
  
  HAL_GPIO_EXTI_IRQHandler(GPIO_PIN_5);

}

/* USER CODE END 1 */
