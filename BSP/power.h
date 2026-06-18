#ifndef _POWER_H__
#define _POWER_H__

#include "stm32f4xx.h"
#include "stm32f4xx_hal.h"
#include <math.h>
#include <stdlib.h>
#include "adc.h"
#include "delay.h"

#define BAT_DET_PORT GPIOA
#define BAT_DET_PIN GPIO_PIN_1

#define CHARG_PORT GPIOA
#define CHARG_PIN GPIO_PIN_2

#define POWER_PORT GPIOA
#define POWER_PIN GPIO_PIN_3

typedef struct{
    float voltage_Low;
    float voltage_High;
    uint8_t battery;
}batteryCurve_t;

void power_Pin_Init(void);
void power_Enable(void);
void power_Disable(void);
uint8_t Charge_StateCheck(void);
float BatteryLevel_8times_Get(void);
void power_Set_Wakeup_Mode(void);
uint8_t powerCalculate(void);
void power_Init(void);

#endif
