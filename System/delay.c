#include "delay.h"

/******************************************************************************
      函数说明：系统嘀嗒定时器初始化
      入口数据：无
      返回值：  无
******************************************************************************/
void delay_Init(void){
    HAL_SYSTICK_CLKSourceConfig(SYSTICK_CLKSOURCE_HCLK);
    HAL_SYSTICK_Config(SystemCoreClock / (1000U / uwTickFreq));
}

/******************************************************************************
      函数说明：延迟时间设定（微秒）
      入口数据：无
      返回值：  无
******************************************************************************/
void delay_us(uint32_t us){
    uint32_t ticksCount = 0;
    uint32_t ticksPassing = 0;
    uint32_t tick_Old = 0, tick_Now = 0;
    uint32_t reload = SysTick->LOAD;
    ticksCount = us * SYS_CLK;
    tick_Old = SysTick->VAL;
    while(1){
        tick_Now = SysTick->VAL;
        if(tick_Now != tick_Old){
            if(tick_Now < tick_Old){
                ticksPassing += tick_Old - tick_Now;
            }
            else{
                ticksPassing += tick_Old + reload - tick_Now;
            }
            tick_Old = tick_Now;
            if(ticksPassing >= ticksCount){
                break;
            }
        }
    }
}

/******************************************************************************
      函数说明：延迟时间设定（毫秒）
      入口数据：无
      返回值：  无
******************************************************************************/
void delay_ms(uint32_t ms){
    uint32_t i;
    for(i = 0; i < ms; ++i){
        delay_us(1000);
    }
}
