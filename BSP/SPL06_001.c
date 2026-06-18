#include "SPL06_001.h"

#define STANDARD_PA 101325.0f
T_Coef_Para T_Coef; 
Pa_Coef_Para Pa_Coef;

II2C_Bus SPL06_Struct = {
    .IIC_SDA_PORT = GPIOB,
    .IIC_SCL_PORT = GPIOB,
    .IIC_SDA_PIN = GPIO_PIN_13,
    .IIC_SCL_PIN = GPIO_PIN_14,
};

/******************************************************************************
    函数说明：SPL06_001初始化
    入口数据：无
    返回值：初始化状态
******************************************************************************/
uint8_t spl06_Init(void){
    uint8_t id;
    __HAL_RCC_GPIOB_CLK_ENABLE();
    II2C_Soft_Init(&SPL06_Struct);
    II2C_Soft_WriteOneByte(&SPL06_Struct, SPL06_ADDRESS, RESET_ADDRESS, 0X89);
    delay_ms(100);
    II2C_Soft_ReadOneByte(&SPL06_Struct, SPL06_ADDRESS, ID_ADDRESS, &id);
    
    if(id != SPL06_PORDUCT_ID){
        return SPL06_INITFAILED;
    }

    II2C_Soft_WriteOneByte(&SPL06_Struct, SPL06_ADDRESS, PRS_CFG_ADDRESS, 0X01);
    II2C_Soft_WriteOneByte(&SPL06_Struct, SPL06_ADDRESS, TMP_CFG_ADDRESS, 0X80);
    II2C_Soft_WriteOneByte(&SPL06_Struct, SPL06_ADDRESS, MEAS_CFG_ADDRESS, 0X07);
    II2C_Soft_WriteOneByte(&SPL06_Struct, SPL06_ADDRESS, CFG_REG_ADDRESS, 0X00);
    coefFactor_Read();
    return SPL06_INITSUCCEED;
}

/******************************************************************************
    函数说明：SPL06_001温度比例测量转换
    入口数据：
        data 温度原始数据
        factor 温度比例因子
    返回值：比例转换后温度值
******************************************************************************/
float temperature_Conver(int32_t data, float factor){
    float T;

    T = (float)(data / factor);
    return T;
}

/******************************************************************************
    函数说明：SPL06_001压力比例测量转换
    入口数据：
        data 压力原始数据
        factor 压力比例因子
    返回值：比例转换后压力值
******************************************************************************/
float pressure_Conver(int32_t data, float factor){
    float Pa;

    Pa = (float)(data / factor);
    return Pa;
}

/******************************************************************************
    函数说明：SPL06_001过采样率系数选择
    入口数据：
        k 过采样率
    返回值：过采样率系数值
******************************************************************************/
float scale_CompensatedFactor(uint8_t k){
    float value = 0;
    switch(k){
        case 0:
            value = OVERSAMPLING_RATE_1;
            break;
        case 1:
            value = OVERSAMPLING_RATE_2;
            break;
        case 2:
            value = OVERSAMPLING_RATE_4;
            break;
        case 3:
            value = OVERSAMPLING_RATE_8;
            break;
        case 4:
            value = OVERSAMPLING_RATE_16;
            break;
        case 5:
            value = OVERSAMPLING_RATE_32;
            break;
        case 6:
            value = OVERSAMPLING_RATE_64;
            break;
        case 7:
            value = OVERSAMPLING_RATE_128;
            break;
        default:
            break;
    }
    return value;
}

/******************************************************************************
    函数说明：SPL06_001校准系数读取
    入口数据：无
    返回值：无
******************************************************************************/
void coefFactor_Read(void){
    uint8_t temp_c0, temp_c1, temp_c2;
    uint8_t pa_c0, pa_c1, pa_c2, pa_c3, pa_c4;
    uint8_t pa_c5, pa_c6, pa_c7, pa_c8, pa_c9;
    uint8_t pa_c10, pa_c11, pa_c12, pa_c13, pa_c14;
    
    II2C_Soft_ReadOneByte(&SPL06_Struct, SPL06_ADDRESS, T_C0_ADDRESS, &temp_c0);
    II2C_Soft_ReadOneByte(&SPL06_Struct, SPL06_ADDRESS, T_C1_ADDRESS, &temp_c1);
    II2C_Soft_ReadOneByte(&SPL06_Struct, SPL06_ADDRESS, T_C2_ADDRESS, &temp_c2);
  
    T_Coef.c0 = (int16_t)(temp_c0 << 4) | ((temp_c1 & 0xF0) >> 4); // c0
    T_Coef.c0 = (T_Coef.c0 & INVERSION_NUM_12) ? (SIGNBIT_NUM_12 | T_Coef.c0) : T_Coef.c0;
    
    T_Coef.c1 = (int16_t)((temp_c1 & 0x0F) << 8) | temp_c2; // c1
    T_Coef.c1 = (T_Coef.c1 & INVERSION_NUM_12) ? (SIGNBIT_NUM_12 | T_Coef.c1) : T_Coef.c1;
    
    II2C_Soft_ReadOneByte(&SPL06_Struct, SPL06_ADDRESS, PA_C0_ADDRESS, &pa_c0);
    II2C_Soft_ReadOneByte(&SPL06_Struct, SPL06_ADDRESS, PA_C1_ADDRESS, &pa_c1);
    II2C_Soft_ReadOneByte(&SPL06_Struct, SPL06_ADDRESS, PA_C2_ADDRESS, &pa_c2);
    II2C_Soft_ReadOneByte(&SPL06_Struct, SPL06_ADDRESS, PA_C3_ADDRESS, &pa_c3);
    II2C_Soft_ReadOneByte(&SPL06_Struct, SPL06_ADDRESS, PA_C4_ADDRESS, &pa_c4);
    II2C_Soft_ReadOneByte(&SPL06_Struct, SPL06_ADDRESS, PA_C5_ADDRESS, &pa_c5);
    II2C_Soft_ReadOneByte(&SPL06_Struct, SPL06_ADDRESS, PA_C6_ADDRESS, &pa_c6);
    II2C_Soft_ReadOneByte(&SPL06_Struct, SPL06_ADDRESS, PA_C7_ADDRESS, &pa_c7);
    II2C_Soft_ReadOneByte(&SPL06_Struct, SPL06_ADDRESS, PA_C8_ADDRESS, &pa_c8);
    II2C_Soft_ReadOneByte(&SPL06_Struct, SPL06_ADDRESS, PA_C9_ADDRESS, &pa_c9);
    II2C_Soft_ReadOneByte(&SPL06_Struct, SPL06_ADDRESS, PA_C10_ADDRESS, &pa_c10);
    II2C_Soft_ReadOneByte(&SPL06_Struct, SPL06_ADDRESS, PA_C11_ADDRESS, &pa_c11);
    II2C_Soft_ReadOneByte(&SPL06_Struct, SPL06_ADDRESS, PA_C12_ADDRESS, &pa_c12);
    II2C_Soft_ReadOneByte(&SPL06_Struct, SPL06_ADDRESS, PA_C13_ADDRESS, &pa_c13);
    II2C_Soft_ReadOneByte(&SPL06_Struct, SPL06_ADDRESS, PA_C14_ADDRESS, &pa_c14);
    
    Pa_Coef.c00 = (int32_t)(pa_c0 << 12) | (pa_c1 << 4) | ((pa_c2 & 0xF0) >> 4);  // c00
    Pa_Coef.c00 = (Pa_Coef.c00 & INVERSION_NUM_20) ? (SIGNBIT_NUM_20 | Pa_Coef.c00) : Pa_Coef.c00; 

    Pa_Coef.c10 = (int32_t)((pa_c2 & 0x0F) << 16) | pa_c3 << 8 | pa_c4; // c10
    Pa_Coef.c10 = (Pa_Coef.c10 & INVERSION_NUM_20) ? (SIGNBIT_NUM_20 | Pa_Coef.c10) : Pa_Coef.c10;

    Pa_Coef.c01 = (int16_t)(pa_c5 << 8) | pa_c6; // c01
    
    Pa_Coef.c11 = (int16_t)(pa_c7 << 8) | pa_c8; // c11

    Pa_Coef.c20 = (int16_t)(pa_c9 << 8) | pa_c10; // c20

    Pa_Coef.c21 = (int16_t)(pa_c11 << 8) | pa_c12; // c21

    Pa_Coef.c30 = (int16_t)(pa_c13 << 8) | pa_c14; // c30

}

/******************************************************************************
    函数说明：SPL06_001温度值校正
    入口数据：
        T 比例测量转换后的温度值
    返回值：校正温度值
******************************************************************************/
float temperature_Correct(float T){
    float T_Corr;
    T_Corr = T_Coef.c0 * 0.5 + T * T_Coef.c1;
    return  T_Corr;
}

/******************************************************************************
    函数说明：SPL06_001压力值校正
    入口数据：
        T 比例测量转换后的压力值
    返回值：校正压力值
******************************************************************************/
float pressure_Correct(float Pa, float T){
    float Pa_Corr;
    Pa_Corr = Pa_Coef.c00 + Pa * (Pa_Coef.c10 + Pa * (Pa_Coef.c20 + Pa * Pa_Coef.c30)) + 
    T * Pa_Coef.c01 + Pa * T * (Pa_Coef.c11 + Pa * Pa_Coef.c21);
    return Pa_Corr;
}

/******************************************************************************
    函数说明：SPL06_001海拔值计算
    入口数据：无
    返回值：海拔值
******************************************************************************/
float get_Altitude(void){
    float T_Factor_k = 0, Pa_Factor_k = 0; 
    float T_Raw_Sc = 0, Pa_Raw_Sc = 0;
    float Pa_Corr = 0;
    float altitude = 0;
    int32_t altitude_Cubic = 0;

    uint8_t T_Pa_Config;
    uint8_t T_Para, Pa_Para;
    int32_t T_Raw = 0;
    int32_t Pa_Raw = 0;
    uint8_t T_HSB, T_MSB, T_LSB;
    uint8_t Pa_HSB, Pa_MSB, Pa_LSB;    

    II2C_Soft_ReadOneByte(&SPL06_Struct, SPL06_ADDRESS, TMP_CFG_ADDRESS, &T_Para);
    II2C_Soft_ReadOneByte(&SPL06_Struct, SPL06_ADDRESS, PRS_CFG_ADDRESS, &Pa_Para);
    T_Factor_k = scale_CompensatedFactor((T_Para) & 0x0F); 
    Pa_Factor_k = scale_CompensatedFactor((Pa_Para) & 0x0F);
    II2C_Soft_ReadOneByte(&SPL06_Struct, SPL06_ADDRESS, MEAS_CFG_ADDRESS, &T_Pa_Config);
    if(((T_Pa_Config >> 4) & 0x01) && ((T_Pa_Config >> 5) & 0x01)){
        II2C_Soft_ReadOneByte(&SPL06_Struct, SPL06_ADDRESS, PSR_B2_ADDRESS, &Pa_HSB);
        II2C_Soft_ReadOneByte(&SPL06_Struct, SPL06_ADDRESS, PSR_B1_ADDRESS, &Pa_MSB);
        II2C_Soft_ReadOneByte(&SPL06_Struct, SPL06_ADDRESS, PSR_B0_ADDRESS, &Pa_LSB);
        II2C_Soft_ReadOneByte(&SPL06_Struct, SPL06_ADDRESS, TMP_B2_ADDRESS, &T_HSB);
        II2C_Soft_ReadOneByte(&SPL06_Struct, SPL06_ADDRESS, TMP_B1_ADDRESS, &T_MSB);
        II2C_Soft_ReadOneByte(&SPL06_Struct, SPL06_ADDRESS, TMP_B0_ADDRESS, &T_LSB);
        Pa_Raw = (int32_t) (Pa_HSB << 16) | (Pa_MSB << 8) | Pa_LSB;
        Pa_Raw = (Pa_Raw & INVERSION_NUM_24) ? (SIGNBIT_NUM_24 | Pa_Raw) : Pa_Raw;
        T_Raw = (int32_t) (T_HSB << 16) | (T_MSB << 8) | T_LSB;
        T_Raw = (T_Raw & INVERSION_NUM_24) ? (SIGNBIT_NUM_24 | T_Raw) : T_Raw;
        T_Raw_Sc = temperature_Conver(T_Raw, T_Factor_k);
        Pa_Raw_Sc = pressure_Conver(Pa_Raw, Pa_Factor_k);
        Pa_Corr = pressure_Correct(Pa_Raw_Sc, T_Raw_Sc);
        altitude_Cubic = (STANDARD_PA - Pa_Corr) / 1000.0f; // 转化成KPa
        altitude = 0.82f * altitude_Cubic * altitude_Cubic * altitude_Cubic + 0.09f * (STANDARD_PA - Pa_Corr) * 100.0f;
    }
    return altitude;
}
