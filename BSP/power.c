#include "power.h"

// ==================== 宏定义 ====================

// 通用零初始化宏
#define ZERO_INIT                     0

// EXTI2 中断优先级
#define EXTI2_IRQ_PRIORITY            10

// 电池参数
#define BATTERY_INTERNAL_RES          0.128f
#define BATTERY_CHARGING_CUR          1.0f
#define BATTERY_CURVE_SEGMENTS        16

// VREF 初始值
#define VREF_INITIAL_VALUE            3.3f

// ADC 通道配置
#define ADC_CHANNEL_RANK_DEFAULT      1

// ADC 采样参数
#define ADC_SAMPLE_COUNT              8
#define ADC_SAMPLE_DELAY_MS           2
#define ADC_POLL_TIMEOUT_MS           10
#define ADC_VREF_CALIBRATION_INTERVAL 5000  // 5秒
#define ADC_12BIT_MAX_VALUE           4096.0f
#define ADC_VREF_INT_VALUE            1.2f
#define ADC_VOLTAGE_DIVIDER_RATIO     2.0f

// 电压滤波系数
#define FILTER_COEFF_INIT             0.5f
#define FILTER_COEFF_FAST             0.9f
#define FILTER_COEFF_SLOW             0.9f
#define FILTER_COEFF_ONE              1.0f

// 电压死区处理
#define VOLTAGE_DEAD_ZONE             0.01f
#define VOLTAGE_STABLE_THRESHOLD      3

// 百分比滞回
#define PERCENT_HYSTERESIS            2

// 初始化时间
#define INITIALIZATION_TIME_MS        10000

// 数据初始值
#define BATTERY_DATA_INIT_VALUE       0.0f
#define BATTERY_PERCENT_INIT_VALUE    0
#define ADC_SUM_INIT_VALUE            0
#define ADC_VALID_COUNT_INIT_VALUE    0
#define ADC_VREF_CALIBRATION_COUNT    8
#define STABLE_COUNT_INIT_VALUE       0

// 电池曲线索引
#define BATTERY_CURVE_INDEX_FIRST     0
#define BATTERY_CURVE_INDEX_START     1
#define BATTERY_CURVE_INDEX_LAST      (BATTERY_CURVE_SEGMENTS - 1)
#define BATTERY_CURVE_INDEX_OFFSET    1  // 索引偏移量

// 插值计算
#define PERCENT_ROUNDING_OFFSET       0.5f

// 唤醒模式相关宏
#define WAKEUP_MODE_ENABLE          1
#define WAKEUP_MODE_DISABLE         0
#define WAKEUP_STABLE_TIME_MS       5000  // 唤醒后稳定时间 5 秒

batteryCurve_t smartWatchBattery[BATTERY_CURVE_SEGMENTS] = {
    {4.20, 4.20, 100},  // 满电
    {4.15, 4.20, 95},   // 满电后瞬间回落
    {4.10, 4.15, 90},   // 90%
    {4.05, 4.10, 85},   // 85%
    {4.00, 4.05, 80},   // 80%
    {3.95, 4.00, 75},   // 75%
    {3.90, 3.95, 70},   // 70%
    {3.87, 3.90, 60},   // 60%
    {3.82, 3.87, 50},   // 50%
    {3.77, 3.82, 40},   // 40%
    {3.72, 3.77, 30},   // 30%
    {3.67, 3.72, 20},   // 20%
    {3.62, 3.67, 15},   // 15%
    {3.55, 3.62, 10},   // 10%
    {3.48, 3.55, 5},    // 5%
    {3.40, 3.48, 0}     // 0%
};

static uint8_t filtered_percent;
static uint8_t power_Wakeup_Mode;
static uint8_t power_Saved_Percent;
static uint32_t power_Wakeup_Tick;
/******************************************************************************
    函数说明：电源及供电引脚初始化
    入口数据：无
    返回值：无
******************************************************************************/
void power_Pin_Init(void){
    __HAL_RCC_GPIOA_CLK_ENABLE();
     GPIO_InitTypeDef GPIO_InitStructure = {ZERO_INIT};
     GPIO_InitStructure.Pin = POWER_PIN;
     GPIO_InitStructure.Mode = GPIO_MODE_OUTPUT_PP;
     GPIO_InitStructure.Pull = GPIO_NOPULL;
     GPIO_InitStructure.Speed = GPIO_SPEED_FREQ_LOW;
     HAL_GPIO_Init(POWER_PORT, &GPIO_InitStructure);
     
     GPIO_InitStructure.Pin = CHARG_PIN;
     GPIO_InitStructure.Mode = GPIO_MODE_IT_RISING_FALLING;
     HAL_GPIO_Init(CHARG_PORT, &GPIO_InitStructure);
     
     HAL_NVIC_SetPriority(EXTI2_IRQn, EXTI2_IRQ_PRIORITY, ZERO_INIT);
     HAL_NVIC_EnableIRQ(EXTI2_IRQn);
}

/******************************************************************************
    函数说明：使能电源
    入口数据：无
    返回值：无
******************************************************************************/
void power_Enable(void){
    HAL_GPIO_WritePin(POWER_PORT, POWER_PIN, GPIO_PIN_SET);
}

/******************************************************************************
    函数说明：失能电源
    入口数据：无
    返回值：无
******************************************************************************/
void power_Disable(void){
    HAL_GPIO_WritePin(POWER_PORT, POWER_PIN, GPIO_PIN_RESET);
}

/******************************************************************************
    函数说明：充电状态查询
    入口数据：无
    返回值：充电状态
******************************************************************************/
uint8_t Charge_StateCheck(void){ // 高电平：充电 
    return HAL_GPIO_ReadPin(CHARG_PORT, CHARG_PIN);
}

/******************************************************************************
    函数说明：读取电压值
    入口数据：无
    返回值：电压值
******************************************************************************/
float BatteryLevel_8times_Get(void) {
    static float filtered_Voltage = BATTERY_DATA_INIT_VALUE;
    static float Vref_Value = VREF_INITIAL_VALUE;
    static uint32_t last_Vref_Time = BATTERY_DATA_INIT_VALUE;
    
    uint8_t i;
    uint32_t sum_Bat = ADC_SUM_INIT_VALUE;
    uint8_t valid_Bat = ADC_VALID_COUNT_INIT_VALUE;
    float batteryVoltage = BATTERY_DATA_INIT_VALUE;
    
    // ===== 每 5 秒校准一次 VREF+ =====
    if(HAL_GetTick() - last_Vref_Time > ADC_VREF_CALIBRATION_INTERVAL) {
        uint32_t sum_Vref = ADC_SUM_INIT_VALUE;
        uint8_t valid_Vref = ADC_VALID_COUNT_INIT_VALUE;
        
        // 切换到 VREFINT 通道
        ADC_ChannelConfTypeDef sConfig = {ZERO_INIT};
        sConfig.Channel = ADC_CHANNEL_VREFINT;
        sConfig.Rank = ADC_CHANNEL_RANK_DEFAULT;
        sConfig.SamplingTime = ADC_SAMPLETIME_480CYCLES;
        HAL_ADC_ConfigChannel(&hadc1, &sConfig);
        
        // 测量 8 次取平均
        HAL_ADC_Start(&hadc1);
        for(i = BATTERY_DATA_INIT_VALUE; i < ADC_VREF_CALIBRATION_COUNT; i++) {
            if(HAL_ADC_PollForConversion(&hadc1, ADC_POLL_TIMEOUT_MS) == HAL_OK) {
                sum_Vref += HAL_ADC_GetValue(&hadc1);
                valid_Vref++;
            }
            delay_ms(ADC_SAMPLE_DELAY_MS);
        }
        HAL_ADC_Stop(&hadc1);
        
        if(valid_Vref > ADC_VALID_COUNT_INIT_VALUE) {
            float avg_Vref = (float)sum_Vref / valid_Vref;
            Vref_Value = ADC_12BIT_MAX_VALUE  * ADC_VREF_INT_VALUE  / avg_Vref;
        }
        last_Vref_Time = HAL_GetTick();
        
        // 切换回 PA1 通道
        sConfig.Channel = ADC_CHANNEL_1;
        sConfig.Rank = ADC_CHANNEL_RANK_DEFAULT;
        sConfig.SamplingTime = ADC_SAMPLETIME_480CYCLES;
        HAL_ADC_ConfigChannel(&hadc1, &sConfig);
    }
    
    // ===== 测量电池电压 (PA1) =====
    HAL_ADC_Start(&hadc1);
    for(i = BATTERY_DATA_INIT_VALUE; i < ADC_VREF_CALIBRATION_COUNT; i++) {
        if(HAL_ADC_PollForConversion(&hadc1, ADC_POLL_TIMEOUT_MS) == HAL_OK) {
            sum_Bat += HAL_ADC_GetValue(&hadc1);
            valid_Bat++;
        }
        delay_ms(ADC_SAMPLE_DELAY_MS);
    }
    HAL_ADC_Stop(&hadc1);
    
    if(valid_Bat > ADC_VALID_COUNT_INIT_VALUE) {
        float avg_Bat = (float)sum_Bat / valid_Bat;
        batteryVoltage = avg_Bat * Vref_Value / ADC_12BIT_MAX_VALUE  * ADC_VOLTAGE_DIVIDER_RATIO;
    } else {
        batteryVoltage = BATTERY_DATA_INIT_VALUE;
    }
    
    // ===== 低通滤波 =====
     if (HAL_GetTick() < INITIALIZATION_TIME_MS) {
        if (filtered_Voltage == BATTERY_DATA_INIT_VALUE) {
            filtered_Voltage = batteryVoltage;
        } else {
            filtered_Voltage = filtered_Voltage * FILTER_COEFF_INIT  + batteryVoltage * (FILTER_COEFF_ONE - FILTER_COEFF_INIT);
        }
    } else {
        // 正常滤波 (α = 0.1)
        if (filtered_Voltage == BATTERY_DATA_INIT_VALUE) {
            filtered_Voltage = batteryVoltage;
        } else {
            filtered_Voltage = filtered_Voltage * FILTER_COEFF_FAST + batteryVoltage * (FILTER_COEFF_ONE - FILTER_COEFF_FAST);
        }
    }

    return filtered_Voltage;
}

/******************************************************************************
    函数说明：标记唤醒模式
    入口数据：无
    返回值：电池电压百分比
******************************************************************************/
void power_Set_Wakeup_Mode(void) {
    power_Wakeup_Mode = WAKEUP_MODE_ENABLE;
    power_Wakeup_Tick = HAL_GetTick();
    power_Saved_Percent = filtered_percent;
}

/******************************************************************************
    函数说明：电池电压百分比计算
    入口数据：无
    返回值：电池电压百分比
******************************************************************************/
uint8_t powerCalculate(void) {
    static float filtered_voltage = BATTERY_DATA_INIT_VALUE;
    static float last_stable_voltage = BATTERY_DATA_INIT_VALUE;
    static uint8_t stable_counter = STABLE_COUNT_INIT_VALUE;

    if (power_Wakeup_Mode) {
        // 唤醒后 5 秒内，返回保存的电量
        if (HAL_GetTick() - power_Wakeup_Tick < WAKEUP_STABLE_TIME_MS) {
            return power_Saved_Percent;
        }
        power_Wakeup_Mode = WAKEUP_MODE_DISABLE;
    } else {
        float voltage = BatteryLevel_8times_Get();

        // ===== 充电修正 =====
        if (Charge_StateCheck()) {
            voltage -= BATTERY_INTERNAL_RES * BATTERY_CHARGING_CUR;
        }

        // ===== 1. 电压强滤波 =====
        if (filtered_voltage == BATTERY_DATA_INIT_VALUE) {
            filtered_voltage = voltage;
        } else {
            filtered_voltage = filtered_voltage * FILTER_COEFF_SLOW + voltage * (FILTER_COEFF_ONE - FILTER_COEFF_SLOW);
        }

        // ===== 2. 死区处理 =====
        if (fabs(filtered_voltage - last_stable_voltage) > VOLTAGE_DEAD_ZONE) {
            stable_counter++;
            if (stable_counter >= VOLTAGE_STABLE_THRESHOLD) {
                last_stable_voltage = filtered_voltage;
                stable_counter = STABLE_COUNT_INIT_VALUE;
            }
        } else {
            stable_counter = STABLE_COUNT_INIT_VALUE;
        }

        float v = (last_stable_voltage == BATTERY_DATA_INIT_VALUE) ? filtered_voltage : last_stable_voltage;

        // ===== 3. 边界判断 =====
        if (v >= smartWatchBattery[BATTERY_CURVE_INDEX_FIRST].voltage_High) return smartWatchBattery[BATTERY_CURVE_INDEX_FIRST].battery;
        if (v < smartWatchBattery[BATTERY_CURVE_INDEX_LAST].voltage_High)
            return smartWatchBattery[BATTERY_CURVE_INDEX_LAST].battery;

        // ===== 4. 查找分段 =====
        uint8_t segmentIndex = BATTERY_CURVE_INDEX_LAST;
        for (uint8_t i = BATTERY_CURVE_INDEX_START; i < BATTERY_CURVE_INDEX_LAST; ++i) {
            if (v >= smartWatchBattery[i].voltage_Low && v < smartWatchBattery[i].voltage_High) {
                segmentIndex = i;
                break;
            }
        }

        // ===== 5. 插值 =====
        float raw_percent = smartWatchBattery[segmentIndex].battery +
                            ((smartWatchBattery[segmentIndex - BATTERY_CURVE_INDEX_OFFSET].battery - smartWatchBattery[segmentIndex].battery) *
                             ((v - smartWatchBattery[segmentIndex].voltage_Low) /
                              (smartWatchBattery[segmentIndex].voltage_High - smartWatchBattery[segmentIndex].voltage_Low)));

        uint8_t current_percent = (uint8_t)(raw_percent + PERCENT_ROUNDING_OFFSET);

        // ===== 6. 百分比滞回（变化 ≥ 2% 才更新） =====
        if (abs((int)current_percent - (int)filtered_percent) >= PERCENT_HYSTERESIS) {
            filtered_percent = current_percent;
        }

        return filtered_percent;
    }
    return power_Saved_Percent;
}

/******************************************************************************
    函数说明：供电及充电初始化
    入口数据：无
    返回值：电压值
******************************************************************************/
void power_Init(void){
    power_Pin_Init();
    power_Enable();
}
