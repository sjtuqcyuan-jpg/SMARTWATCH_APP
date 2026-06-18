// tim.h
#ifndef TIM2_H
#define TIM2_H

#include "stm32f4xx_hal.h"
#include "main.h"
extern TIM_HandleTypeDef htim2;

void TIM2_Init(void);
void TIM2_DeInit(void);
void TIM2_Start(void);
void TIM2_Stop(void);

#endif
