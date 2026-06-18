#ifndef _WDOG_H__
#define _WDOG_H__

#include "stm32f4xx.h"
#include "stm32f4xx_hal.h"

void WDOG_Init(void);
void WDOG_Enable(void);
void WDOG_Disable(void);
void WDOG_Feed(void);
#endif
