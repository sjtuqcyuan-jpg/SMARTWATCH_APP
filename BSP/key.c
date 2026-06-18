#include "key.h"

// ==================== 宏定义 ====================

// 通用零初始化宏
#define ZERO_INIT                     0

// 中断优先级
#define EXTI9_5_IRQ_PRIORITY          5
#define EXTI4_IRQ_PRIORITY            5

// 中断优先级子优先级
#define EXTI_IRQ_SUB_PRIORITY         0

/******************************************************************************
    函数说明：按键初始化
    入口数据：无
    返回值：无
******************************************************************************/
void KEY_GPIOInit(void){
    __HAL_RCC_GPIOA_CLK_ENABLE();
    GPIO_InitTypeDef GPIO_InitStructure = {ZERO_INIT};
    GPIO_InitStructure.Pin = KEY1_PIN;
    GPIO_InitStructure.Mode = GPIO_MODE_IT_RISING_FALLING;
    GPIO_InitStructure.Pull = GPIO_PULLUP;
    GPIO_InitStructure.Speed = GPIO_SPEED_FREQ_HIGH;
    HAL_GPIO_Init(KEY1_PORT, &GPIO_InitStructure);

    GPIO_InitStructure.Pin = KEY2_PIN;
    GPIO_InitStructure.Mode = GPIO_MODE_IT_RISING_FALLING;
    GPIO_InitStructure.Pull = GPIO_NOPULL;
    GPIO_InitStructure.Speed = GPIO_SPEED_FREQ_HIGH;
    HAL_GPIO_Init(KEY2_PORT, &GPIO_InitStructure);
    
     /* EXTI interrupt init*/
    HAL_NVIC_SetPriority(EXTI9_5_IRQn, EXTI9_5_IRQ_PRIORITY, EXTI_IRQ_SUB_PRIORITY);
    HAL_NVIC_EnableIRQ(EXTI9_5_IRQn);

    HAL_NVIC_SetPriority(EXTI4_IRQn, EXTI4_IRQ_PRIORITY, EXTI_IRQ_SUB_PRIORITY);
    HAL_NVIC_EnableIRQ(EXTI4_IRQn);
}


