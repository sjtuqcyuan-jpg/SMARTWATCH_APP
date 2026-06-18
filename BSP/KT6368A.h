#ifndef _KT6368A_H__
#define _KT6368A_H__ 

#include "stm32f4xx.h"
#include "stm32f4xx_hal.h"

#define KT6368A_EN_PORT GPIOA
#define KT6368A_EN_PIN GPIO_PIN_8

void KT6368A_Init(void);
void KT6368A_Enable(void);
void KT6368A_Disable(void);
#endif
