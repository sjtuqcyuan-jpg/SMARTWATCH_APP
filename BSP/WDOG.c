#include "WDOG.h"

// 通用零初始化宏
#define ZERO_INIT                     0

#define WDOG_EN_PORT GPIOB
#define WDOG_EN_PIN GPIO_PIN_1

#define WDOG_WDI_PORT GPIOB
#define WDOG_WDI_PIN GPIO_PIN_2

/******************************************************************************
    函数说明：看门狗初始化
    入口数据：无
    返回值：无
******************************************************************************/
void WDOG_Init(void){
    __HAL_RCC_GPIOB_CLK_ENABLE();
     GPIO_InitTypeDef GPIO_InitStructure = {ZERO_INIT};
     GPIO_InitStructure.Pin = WDOG_EN_PIN;
     GPIO_InitStructure.Mode = GPIO_MODE_OUTPUT_PP;
     GPIO_InitStructure.Pull = GPIO_PULLUP;
     GPIO_InitStructure.Speed = GPIO_SPEED_FREQ_LOW;
     HAL_GPIO_Init(WDOG_EN_PORT, &GPIO_InitStructure);
     
     GPIO_InitStructure.Pin = WDOG_WDI_PIN;
     GPIO_InitStructure.Speed = GPIO_SPEED_FREQ_HIGH;
     HAL_GPIO_Init(WDOG_EN_PORT, &GPIO_InitStructure);

}

/******************************************************************************
    函数说明：看门狗使能
    入口数据：无
    返回值：无
******************************************************************************/
void WDOG_Enable(void){
    HAL_GPIO_WritePin(WDOG_EN_PORT, WDOG_EN_PIN, GPIO_PIN_RESET);
}

/******************************************************************************
    函数说明：看门狗失能
    入口数据：无
    返回值：无
******************************************************************************/
void WDOG_Disable(void){
    HAL_GPIO_WritePin(WDOG_EN_PORT, WDOG_EN_PIN, GPIO_PIN_SET);
}

/******************************************************************************
    函数说明：看门狗复位
    入口数据：无
    返回值：无
******************************************************************************/
void WDOG_Feed(void){
    HAL_GPIO_TogglePin(WDOG_WDI_PORT, WDOG_WDI_PIN);
}
