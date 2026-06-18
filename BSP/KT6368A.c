#include "KT6368A.h"

// 通用零初始化宏
#define ZERO_INIT                     0

/******************************************************************************
    函数说明：KT6368A初始化
    入口数据：无
    返回值：无
******************************************************************************/
void KT6368A_Init(void){
    __HAL_RCC_GPIOA_CLK_ENABLE();
    GPIO_InitTypeDef GPIO_InitStructure = {ZERO_INIT};
    GPIO_InitStructure.Pin = KT6368A_EN_PIN;
    GPIO_InitStructure.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStructure.Pull = GPIO_PULLUP;
    GPIO_InitStructure.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(KT6368A_EN_PORT, &GPIO_InitStructure);
}

/******************************************************************************
    函数说明：KT6368A使能
    入口数据：无
    返回值：无
******************************************************************************/
void KT6368A_Enable(void){
    HAL_GPIO_WritePin(KT6368A_EN_PORT, KT6368A_EN_PIN, GPIO_PIN_SET);
}

/******************************************************************************
    函数说明：KT6368A失能
    入口数据：无
    返回值：无
******************************************************************************/
void KT6368A_Disable(void){
    HAL_GPIO_WritePin(KT6368A_EN_PORT, KT6368A_EN_PIN, GPIO_PIN_RESET);
}
