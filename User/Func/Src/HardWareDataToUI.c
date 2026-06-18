#include "../Inc/HardWareDataToUI.h"

void HardWareLCD_Init(void){
    #if HARDWARE_LCD_AVAILABLE
        LCD_Init();
    #endif
}

void HardWareLCD_OpenBackLight(void){
    #if HARDWARE_LCD_AVAILABLE
        LCD_Open_BackLight();
    #endif
}

void HardWareLCD_setBackLight(uint8_t BL){
    #if HARDWARE_LCD_AVAILABLE
        LCD_Set_BackLight(BL);
    #endif
}

void HardWarePower_Init(void){
    #if HARDWARE_POWER_AVAILABLE
        power_Init();
    #endif
}

void HardWarePower_PowerDown(void){
    #if HARDWARE_POWER_AVAILABLE
        power_Disable();
    #endif
}

uint8_t HardWarePower_BatteryChargeCal(void){
    #if HARDWARE_POWER_AVAILABLE
        return powerCalculate();
    #else
        return 0;
    #endif
        
}

uint8_t HardWareAHT21_Init(void){
    #if HARDWARE_AHT21_AVAILABLE
        return AHT21_Init();
    #else
        return 1;
    #endif 
}

void HardWareAHT21_GetTempAndHumi(float* T, float* RH){
    #if HARDWARE_AHT21_AVAILABLE
        AHT21_GetTempAndHumdi(T, RH);
    #endif
}

void HardWareRTC_GetDateTime(HardWare_RTCDateTime *nowDateTime){
    #if HARDWARE_RTC_AVAILABLE
        if(nowDateTime != NULL){
             RTC_DateTypeDef nowdate;
            RTC_TimeTypeDef nowtime;
			HAL_RTC_GetTime(&hrtc, &nowtime, RTC_FORMAT_BIN);
			HAL_RTC_GetDate(&hrtc, &nowdate, RTC_FORMAT_BIN);
            nowDateTime->year = nowdate.Year;
            nowDateTime->month = nowdate.Month;
            nowDateTime->date = nowdate.Date;
			nowDateTime->weekday = weekDay_Calculate(nowDateTime->year, nowDateTime->month, nowDateTime->date, 20);
            nowDateTime->hour = nowtime.Hours;
            nowDateTime->minute = nowtime.Minutes;
            nowDateTime->second = nowtime.Seconds;
		}
	#else
		nowDateTime->Year = 25;
		nowDateTime->Month = 4;
		nowDateTime->Date = 20;
		nowDateTime->WeekDay = 5;
		nowDateTime->Hours = 23;
		nowDateTime->Minutes = 59;
		nowDateTime->Seconds = 59;
    #endif
}

void HardWareRTC_SetDate(uint8_t year, uint8_t month, uint8_t date){
    #if HARDWARE_RTC_AVAILABLE
        RTC_SetDate(year, month, date);
    #endif
}

void HardWareRTC_SetTime(uint8_t hour, uint8_t minute, uint8_t second){
    #if HARDWARE_RTC_AVAILABLE
        RTC_SetDate(hour, minute, second);
    #endif
}

uint8_t HardWareRTC_CalculateWeekday(uint8_t year_LastTwo, uint8_t month, uint8_t day, int8_t year_FirstTwo){
    #if HARDWARE_RTC_AVAILABLE
        return weekDay_Calculate(year_LastTwo, month, day, year_FirstTwo);
    #else
        return 0;
    #endif
}

uint8_t HardWareLSM303DLHC_Init(void){
    #if HARDWARE_LSM303DLHC_AVAILABLE
        return LSM303DLHC_Init();
    #else
        return 1;
    #endif 
}

void HardWareLSM303DLHC_Sleep(void){
    #if HARDWARE_LSM303DLHC_AVAILABLE
        LSM303DLHC_Sleep();
    #endif
}

void HardWareLSM303DLHC_wakeUp(void){
    #if HARDWARE_LSM303DLHC_AVAILABLE
        LSM303DLHC_WakeUp();
    #endif
}

float HardWareLSM303DLHC_Calculate(int16_t AccX, int16_t AccY, int16_t AccZ, int16_t MagX, int16_t MagY, int16_t MagZ){
    #if HARDWARE_LSM303DLHC_AVAILABLE
        return LSM303DLHC_Azimuth_Calculate(AccX, AccY, AccZ, MagX, MagY, MagZ);
    #endif
}

void HardWareKT6368A_Init(void){
    #if HARDWARE_KT6368A_AVAILABLE
        KT6368A_Init();
    #endif

}

void HardWareKT6368A_Enable(void){
    #if HARDWARE_KT6368A_AVAILABLE
        KT6368A_Enable();
    #endif
}

void HardWareKT6368A_Disable(void){
    #if HARDWARE_KT6368A_AVAILABLE
        KT6368A_Disable();
    #endif
}

uint8_t HardWareMPU6050_Init(void){
    #if HARDWARE_MPU6050_AVAILABLE
        return MPU6050_Init();
    #else
        return 1;
    #endif
}

uint16_t HardWareMPU6050_GetSteps(void){
    #if HARDWARE_MPU6050_AVAILABLE
        return user_TotalStep;
    #else
        return 0;
    #endif
}

void HardWareMPU6050_setSteps(uint16_t value){
    #if HARDWARE_MPU6050_AVAILABLE
        user_TotalStep = value;
    #endif
}

uint8_t HardWareEM7028_Init(void){
    #if HARDWARE_EM7028_AVAILABLE
        return EM7028_Init();
    #else
        return 1;
    #endif
}

void HardWareEM7028_Sleep(void){
    #if HARDWARE_EM7028_AVAILABLE
        EM7028_Disable();
    #endif
}

void HardWareEM7028_WakeUp(void){
    #if HARDWARE_EM7028_AVAILABLE
        EM7028_Enable();
    #endif
}

void HardWareEM7028_HRCal(volatile Advanced_HR_Monitor_t *hr, uint16_t raw, 
                             float accelX, float accelY, float accelZ, uint32_t nowMs){
    #if HARDWARE_EM7028_AVAILABLE
        Advanced_HR_LowBandpass_Update(hr, raw, accelX, accelY, accelZ, nowMs); 
    #else
    return;
    #endif
}

uint16_t HardWareEM7028_GetHR(volatile Advanced_HR_Monitor_t *hr){
    #if HARDWARE_EM7028_AVAILABLE
        return hr->heartRate;
    #else
        return 0;
    #endif
}
volatile HardWare_InterfaceDataType HardWare_InterfaceData = {
    .LCDInterfaceData = {
        .init = HardWareLCD_Init,
        .setBackLight = HardWareLCD_setBackLight,
        .openBackLight = HardWareLCD_OpenBackLight,
    },
    .PowerInterfaceData = {
        .remainingPower = 0,
        .init = HardWarePower_Init,
        .powerDown = HardWarePower_PowerDown,
        .batteryChargeCal = HardWarePower_BatteryChargeCal,
    },
    .AHT21InterfaceData = {
        .connectionStatus = CONNECTION_FAILED,
        .humidity = 0,
        .temperature = 0,
        .init = HardWareAHT21_Init,
        .getTempAndHumi = HardWareAHT21_GetTempAndHumi,
    },
    .RTCInterfaceData = {
        .getDateTime = HardWareRTC_GetDateTime,
        .setDate = HardWareRTC_SetDate,
        .setTime = HardWareRTC_SetTime,
        .calculateWeekday = HardWareRTC_CalculateWeekday,
    },
    .LSM303DLHC_InterfaceData = {
        .connectionStatus = CONNECTION_FAILED,
        .azimuth = 0,
        .init = HardWareLSM303DLHC_Init,
        .sleep = HardWareEM7028_Sleep,
        .wakeUp = HardWareEM7028_WakeUp,
        .Azimuth_Calculate = LSM303DLHC_Azimuth_Calculate,
    },
    .KT6368AInterfaceData = {
        .connectionStatus = CONNECTION_FAILED,
        .init = HardWareKT6368A_Init,
        .enable = HardWareKT6368A_Enable,
        .disable = HardWareKT6368A_Disable,
    },
    .MPU6050InterfaceData = {
        .connectionStatus = CONNECTION_FAILED,
        .steps = 0,
        .init = HardWareMPU6050_Init,
        .getSteps = HardWareMPU6050_GetSteps,
        .setSteps = HardWareMPU6050_setSteps,
    },
    .EM7028InterfaceData = {
        .connectionStatus = CONNECTION_FAILED,
        .HR = 0,
        .getHR = HardWareEM7028_GetHR,
        .init = HardWareEM7028_Init,
        .sleep = HardWareEM7028_Sleep,
        .wakeup = HardWareEM7028_WakeUp,
        .HRCal = HardWareEM7028_HRCal,
    },
};

