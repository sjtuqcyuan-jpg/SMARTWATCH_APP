#ifndef _DELAY_H__
#define _DELAY_H__

#include "stm32f4xx.h"
#include "stm32f4xx_hal.h"

#define SYS_CLK 100

void delay_Init(void);
void delay_us(uint32_t us);
void delay_ms(uint32_t ms); 
#endif
