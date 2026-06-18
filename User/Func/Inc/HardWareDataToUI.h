#ifndef _HARDWAREDATATOUI_H
#define _HARDWAREDATATOUI_H

#ifdef __cplusplus
extern "C" {
#endif

#define HARDWARE_DATA_AVAILABLE 1

#if HARDWARE_DATA_AVAILABLE
#define HARDWARE_LCD_AVAILABLE 1
#define HARDWARE_POWER_AVAILABLE 1
#define HARDWARE_AHT21_AVAILABLE 1
#define HARDWARE_RTC_AVAILABLE 1
#define HARDWARE_LSM303DLHC_AVAILABLE 1
#define HARDWARE_SPL006_AVAILABLE 1
#define HARDWARE_KT6368A_AVAILABLE 1
#define HARDWARE_MPU6050_AVAILABLE 1
#define HARDWARE_EM7028_AVAILABLE 1


#endif

#if HARDWARE_LCD_AVAILABLE 
    #include "LCD_Init.h"
#endif

#if HARDWARE_POWER_AVAILABLE
    #include "power.h"
#endif

#if HARDWARE_AHT21_AVAILABLE
    #include "AHT21.h"
#endif

#if HARDWARE_RTC_AVAILABLE
    #include "rtc.h"
#endif

#if HARDWARE_LSM303DLHC_AVAILABLE
    #include "LSM303DLHC.h"
#endif

#if HARDWARE_SPL006_AVAILABLE
    #include "SPL06_001.h"
#endif

#if HARDWARE_KT6368A_AVAILABLE
    #include "KT6368A.h"
#endif

#if HARDWARE_MPU6050_AVAILABLE
    #include "MPU6050.h"
    #include "PedometerAlgorithm.h"
#endif

#if HARDWARE_EM7028_AVAILABLE
    #include "EM7028.h"
    #include "HeartRateAlgorithm.h"
#endif

#define CONNECTION_FAILED 0
#define CONNECTTION_SUCCESS 1
#define WRIST_UP 0
#define WRIST_DOWN 1
#define WRIST_ENABLE 1
#define WRIST_DISABLE 0

typedef struct{
    void (*init)(void);
    void (*openBackLight)(void);
    void (*setBackLight)(uint8_t BL);
}HardWare_LCD_InterfaceDataType;

typedef struct{
    uint8_t remainingPower;
    void (*init)(void);
    void (*powerDown)(void);
    uint8_t (*batteryChargeCal)(void);
}HardWare_Power_InterfaceDataType;

typedef struct{
    uint8_t connectionStatus;
    uint8_t humidity;
    int16_t temperature;
    uint8_t (*init)(void);
    void (*getTempAndHumi)(float* T, float* RH);
}HardWare_AHT21_InterfaceDataType;

typedef struct {
    uint8_t year;
    uint8_t month;
    uint8_t date;
    uint8_t weekday;
    uint8_t hour;
    uint8_t minute;
    uint8_t second;
}HardWare_RTCDateTime;

typedef struct{
    void (*getDateTime)(HardWare_RTCDateTime *nowDateTime);
    void (*setDate)(uint8_t year, uint8_t month, uint8_t date);
    void (*setTime)(uint8_t hour, uint8_t minute, uint8_t second);
    uint8_t (*calculateWeekday)(uint8_t year, uint8_t month, uint8_t day, int8_t century);
}HardWare_RTC_InterfaceDataType;

typedef struct{
    uint8_t connectionStatus;
    uint16_t azimuth;
    uint8_t (*init)(void);
    void (*sleep)(void);
    void (*wakeUp)(void);
    float (*Azimuth_Calculate)(int16_t AccX, int16_t AccY, int16_t AccZ, float MagX, float MagY, float MagZ);
}HardWare_LSM303DLHC_InterfaceDataType;

typedef struct{
    uint8_t connectionStatus;
    void (*init)(void);
    void (*enable)(void);
    void (*disable)(void);
}HardWare_KT6368A_InterfaceDataType;

typedef struct{
    uint8_t connectionStatus;
    uint16_t steps;
    uint8_t (*init)(void);
    uint16_t (*getSteps)(void);
    void (*setSteps)(uint16_t value);
}HardWare_MPU6050_InterfaceDataType;

typedef struct{
    uint8_t connectionStatus;
    uint16_t HR;
    
    uint8_t (*init)(void);
    void (*sleep)(void);
    void (*wakeup)(void);
    void (*HRCal) (volatile Advanced_HR_Monitor_t *hr, uint16_t raw, 
                             float accelX, float accelY, float accelZ, uint32_t nowMs);
    uint16_t (*getHR) (volatile Advanced_HR_Monitor_t *hr);                         
}HardWare_EM7028_InterfaceDataType;

typedef struct{
    HardWare_LCD_InterfaceDataType LCDInterfaceData;
    HardWare_Power_InterfaceDataType PowerInterfaceData;
    HardWare_AHT21_InterfaceDataType AHT21InterfaceData;
    HardWare_RTC_InterfaceDataType RTCInterfaceData;
    HardWare_LSM303DLHC_InterfaceDataType LSM303DLHC_InterfaceData;
    HardWare_KT6368A_InterfaceDataType KT6368AInterfaceData;
    HardWare_MPU6050_InterfaceDataType MPU6050InterfaceData;
    HardWare_EM7028_InterfaceDataType EM7028InterfaceData;
}HardWare_InterfaceDataType;

extern volatile HardWare_InterfaceDataType HardWare_InterfaceData; 

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif
