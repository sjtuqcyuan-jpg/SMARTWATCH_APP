#ifndef _SPL06_001_H__
#define _SPL06_001_H__ 

#include "stm32f4xx.h"
#include "stm32f4xx_hal.h"
#include "II2C_Soft_HAL.h"
#include "delay.h"

#define SPL06_ADDRESS 0X76
#define SPL06_INITFAILED 1
#define SPL06_INITSUCCEED 0

#define PSR_B2_ADDRESS 0X00
#define PSR_B1_ADDRESS 0X01
#define PSR_B0_ADDRESS 0X02
#define TMP_B2_ADDRESS 0X03
#define TMP_B1_ADDRESS 0X04
#define TMP_B0_ADDRESS 0X05
#define PRS_CFG_ADDRESS 0X06
#define TMP_CFG_ADDRESS 0X07
#define MEAS_CFG_ADDRESS 0X08
#define CFG_REG_ADDRESS 0X09
#define INT_STS_ADDRESS 0X0A
#define FIFO_STS_ADDRESS 0X0B
#define RESET_ADDRESS 0X0C
#define ID_ADDRESS 0X0D
#define SPL06_PORDUCT_ID 0X10

//温度补偿系数
#define T_C0_ADDRESS 0X10
#define T_C1_ADDRESS 0X11
#define T_C2_ADDRESS 0X12

//压强补偿系数
#define PA_C0_ADDRESS 0X13
#define PA_C1_ADDRESS 0X14
#define PA_C2_ADDRESS 0X15
#define PA_C3_ADDRESS 0X16
#define PA_C4_ADDRESS 0X17
#define PA_C5_ADDRESS 0X18
#define PA_C6_ADDRESS 0X19
#define PA_C7_ADDRESS 0X1A
#define PA_C8_ADDRESS 0X1B
#define PA_C9_ADDRESS 0X1C
#define PA_C10_ADDRESS 0X1D
#define PA_C11_ADDRESS 0X1E
#define PA_C12_ADDRESS 0X1F
#define PA_C13_ADDRESS 0X20
#define PA_C14_ADDRESS 0X21

//补偿系数
#define OVERSAMPLING_RATE_1 524288.0
#define OVERSAMPLING_RATE_2 1572864.0
#define OVERSAMPLING_RATE_4 3670016.0
#define OVERSAMPLING_RATE_8 7864320.0
#define OVERSAMPLING_RATE_16 253952.0
#define OVERSAMPLING_RATE_32 516096.0
#define OVERSAMPLING_RATE_64 1040384.0
#define OVERSAMPLING_RATE_128 2088960.0

#define INVERSION_NUM_24 0x800000
#define INVERSION_NUM_20 0x80000
#define INVERSION_NUM_16 0x8000
#define INVERSION_NUM_12 0x800

#define SIGNBIT_NUM_24 0xFF000000
#define SIGNBIT_NUM_20 0xFFF00000
#define SIGNBIT_NUM_16 0xFFFF0000
#define SIGNBIT_NUM_12 0xF000
/******************************************************************/
typedef struct {
    int16_t c0;
    int16_t c1;     
}T_Coef_Para;

typedef struct {
    int32_t c00;
    int32_t c10;
    int16_t c01;
    int16_t c11;
    int16_t c20;
    int16_t c21;
    int16_t c30;
}Pa_Coef_Para;

uint8_t spl06_Init(void);
float temperature_Conver(int32_t data, float factor);
float pressure_Conver(int32_t data, float factor);
float scale_CompensatedFactor(uint8_t k);
void coefFactor_Read(void);
float temperature_Correct(float T);
float pressure_Correct(float Pa, float T);
float get_Altitude(void);
#endif
