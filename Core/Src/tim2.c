// tim2.c
#include "tim2.h"

TIM_HandleTypeDef htim2;

/**
 * @brief TIM2 10ms中断初始化
 * @note 系统时钟100MHz, APB1定时器时钟100MHz
 *       预分频: 100-1 = 99 (100MHz/100 = 1MHz)
 *       自动重载: 10000-1 = 9999 (1MHz/10000 = 100Hz = 10ms)
 */
void TIM2_Init(void)
{
    // 1. 使能TIM2时钟
    __HAL_RCC_TIM2_CLK_ENABLE();
    
    // 2. 配置定时器参数
    htim2.Instance = TIM2;
    htim2.Init.Prescaler = 100 - 1;      // 预分频: 99 (100MHz/100 = 1MHz)
    htim2.Init.CounterMode = TIM_COUNTERMODE_UP;
    htim2.Init.Period = 10000 - 1;         // 自动重载: 9999 (1MHz/1000 = 100Hz)
    htim2.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
    htim2.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_ENABLE;
    
    // 3. 初始化定时器
    if(HAL_TIM_Base_Init(&htim2) != HAL_OK) {
        Error_Handler();
    }
    
    // 4. 配置中断优先级
    HAL_NVIC_SetPriority(TIM2_IRQn, 5, 0);
    HAL_NVIC_EnableIRQ(TIM2_IRQn);
}

void TIM2_DeInit(void)
{
    // 1. 停止定时器
    HAL_TIM_Base_Stop_IT(&htim2);
    
    // 2. 反初始化定时器（复位寄存器）
    HAL_TIM_Base_DeInit(&htim2);
    
    // 3. 禁用中断
    HAL_NVIC_DisableIRQ(TIM2_IRQn);
    
    // 4. 关闭时钟
    __HAL_RCC_TIM2_CLK_DISABLE();
}

/**
 * @brief 启动定时器中断
 */
void TIM2_Start(void)
{
    HAL_TIM_Base_Start_IT(&htim2);
}

/**
 * @brief 停止定时器中断
 */
void TIM2_Stop(void)
{
    HAL_TIM_Base_Stop_IT(&htim2);
}
