// tim.h
#ifndef TIM4_H
#define TIM4_H

#include "stm32f4xx_hal.h"
#include "main.h"
extern TIM_HandleTypeDef htim4;

void TIM4_Init(void);
void TIM4_DeInit(void);
void TIM4_Start(void);
void TIM4_Stop(void);

#endif
