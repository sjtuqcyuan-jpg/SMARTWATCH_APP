// tim4.c
#include "tim4.h"

TIM_HandleTypeDef htim4;

/**
 * @brief TIM4 20ms中断初始化
 * @note 系统时钟100MHz, APB1定时器时钟100MHz
 *       预分频: 200-1 = 199 (100MHz/200 = 0.5MHz)
 *       自动重载: 10000-1 = 9999 (0.5MHz/10000 = 50Hz = 20ms)
 */
void TIM4_Init(void)
{
    // 1. 使能TIM4时钟
    __HAL_RCC_TIM4_CLK_ENABLE();
    
    // 2. 配置定时器参数
    htim4.Instance = TIM4;
    htim4.Init.Prescaler = 200 - 1;      // 预分频: 199 (100MHz/200 = 0.5MHz)
    htim4.Init.CounterMode = TIM_COUNTERMODE_UP;
    htim4.Init.Period = 10000 - 1;         // 自动重载: 9999 (0.5MHz/10000 = 50Hz)
    htim4.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
    htim4.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_ENABLE;
    
    // 3. 初始化定时器
    if(HAL_TIM_Base_Init(&htim4) != HAL_OK) {
        Error_Handler();
    }
    
    // 4. 配置中断优先级
    HAL_NVIC_SetPriority(TIM4_IRQn, 6, 0);
    HAL_NVIC_EnableIRQ(TIM4_IRQn);
}

void TIM4_DeInit(void)
{
    // 1. 停止定时器
    HAL_TIM_Base_Stop_IT(&htim4);
    
    // 2. 反初始化定时器（复位寄存器）
    HAL_TIM_Base_DeInit(&htim4);
    
    // 3. 禁用中断
    HAL_NVIC_DisableIRQ(TIM4_IRQn);
    
    // 4. 关闭时钟
    __HAL_RCC_TIM4_CLK_DISABLE();
}
/**
 * @brief 启动定时器中断
 */
void TIM4_Start(void)
{
    HAL_TIM_Base_Start_IT(&htim4);
}

/**
 * @brief 停止定时器中断
 */
void TIM4_Stop(void)
{
    HAL_TIM_Base_Stop_IT(&htim4);
}
