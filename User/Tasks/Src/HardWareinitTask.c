#include "HardWareinitTask.h"

// ==================== EEPROM 已初始化FLAG宏 ====================
#define EEPROM_INIT_FLAG_VALUE     0xAB

// ==================== EEPROM 用户运动数据阈值宏 ====================
#define MAX_WALKING_DISTANCE_M       100000
#define MAX_RUNNING_DISTANCE_M       100000
#define MAX_JUMPING_STEPS            10000
#define MAX_TOTAL_STEPS              100000
#define MAX_CALORIES_PER_ACTIVITY    5000
#define MAX_TOTAL_CALORIES           10000

// ==================== EEPROM 默认值宏 ====================
#define DEFAULT_EEPROM_VALUE         0
#define DEFAULT_EEPROM_VALUE_FLOAT   0.0f

// ==================== EEPROM开机密码宏 ====================
#define PASSWORD_FIRST_DIGIT         0
#define PASSWORD_SECOND_DIGIT        1
#define PASSWORD_THIRD_DIGIT         2
#define PASSWORD_FOURTH_DIGIT        3
#define PASSWORD_FIFTH_DIGIT         4
#define PASSWORD_SIXTH_DIGIT         5

// ==================== EEPROM 开机密码阈值宏 ====================
#define MAX_VALUE                    9
#define DEFALUT_VALUE                0
// ==================== EEPROM 用户个性化数据阈值宏 ====================
#define MAX_GENDER                   1
#define MAX_AGE                      120
#define MAX_HEIGHT                   250.0f
#define MAX_WEIGHT                   300
#define MIN_AGE                      1
#define MIN_HEIGHT                   50
#define MIN_WEIGHT                   10.0f

#define DEFAULT_GENDER               0
#define DEFAULT_AGE                  30
#define DEFAULT_HEIGHT               170
#define DEFAULT_WEIGHT               65.0f

// ==================== EEPROM 用户运动数据最小值宏 ====================
#define MIN_DATA_ZERO                0
#define MIN_DATA_ONE                 1

// ==================== EEPROM 日期阈值宏 ====================
#define YEAR_MAX_VALUE               35
#define YEAR_MIN_VALUE               22
#define YEAR_DEFALUT_VALUE           26
#define MONTH_MAX_VALUE              12
#define MONTH_MIN_VALUE              1
#define MONTH_DEFALUT_VALUE          4
#define DAY_MAX_VALUE                31
#define DAY_MIN_VALUE                1
#define DAY_DEFALUT_VALUE            20
// 允许为零的范围检查（最小值可以为 0）
#define EEPROM_READ_BYTE_RANGE_ZERO(var, addr, max_val, default_val) \
    do { \
        EEPROM_DataGet((uint8_t*)&(var), (addr), sizeof(var)); \
        if ((var) > (max_val) || (var) == 0xFF) { \
            (var) = (default_val); \
        } \
    } while(0)

// 不允许为零的范围检查（最小值 > 0）
#define EEPROM_READ_BYTE_RANGE_NONZERO(var, addr, min_val, max_val, default_val) \
    do { \
        EEPROM_DataGet((uint8_t*)&(var), (addr), sizeof(var)); \
        if ((var) < (min_val) || (var) > (max_val) || (var) == 0xFF) { \
            (var) = (default_val); \
        } \
    } while(0)

#define EEPROM_READ_VAR_RANGE(var, addr, min_val, max_val, default_val) \
    do { \
        EEPROM_DataGet((uint8_t*)&(var), (addr), sizeof(var)); \
        if ((var) < (min_val) || (var) > (max_val) || (var) == 0xFFFFFFFF) { \
            (var) = (default_val); \
        } \
    } while(0)

// 记录上一次的日期
volatile uint8_t last_day;
volatile uint8_t last_month;
volatile uint8_t last_year;
    
static void loadData_From_EEPROM(void)
{
    uint8_t init_Flag;
    EEPROM_READ_VAR(init_Flag, EEPROM_ADDR_INIT_FLAG);
    
    if (init_Flag != EEPROM_INIT_FLAG_VALUE) {
        init_Flag = EEPROM_INIT_FLAG_VALUE;
        EEPROM_WRITE_VAR(init_Flag, EEPROM_ADDR_INIT_FLAG);
        saveData_To_EEPROM();
        return;
    }
    
    //读取开机密码
    EEPROM_READ_BYTE_RANGE_ZERO(passWord[PASSWORD_FIRST_DIGIT], EEPROM_ADDR_PASSWORD_FIRST, MAX_VALUE, DEFALUT_VALUE);
    EEPROM_READ_BYTE_RANGE_ZERO(passWord[PASSWORD_SECOND_DIGIT], EEPROM_ADDR_PASSWORD_SECOND, MAX_VALUE, DEFALUT_VALUE);
    EEPROM_READ_BYTE_RANGE_ZERO(passWord[PASSWORD_THIRD_DIGIT], EEPROM_ADDR_PASSWORD_THIRD, MAX_VALUE, DEFALUT_VALUE);
    EEPROM_READ_BYTE_RANGE_ZERO(passWord[PASSWORD_FOURTH_DIGIT], EEPROM_ADDR_PASSWORD_FOURTH, MAX_VALUE, DEFALUT_VALUE);
    EEPROM_READ_BYTE_RANGE_ZERO(passWord[PASSWORD_FIFTH_DIGIT], EEPROM_ADDR_PASSWORD_FIFTH, MAX_VALUE, DEFALUT_VALUE);
    EEPROM_READ_BYTE_RANGE_ZERO(passWord[PASSWORD_SIXTH_DIGIT], EEPROM_ADDR_PASSWORD_SIXTH, MAX_VALUE, DEFALUT_VALUE);
    
    // 读取用户数据（带范围检查）
    EEPROM_READ_BYTE_RANGE_ZERO(user_Gender, EEPROM_ADDR_GENDER, MAX_GENDER, DEFAULT_GENDER);
    EEPROM_READ_BYTE_RANGE_NONZERO(user_Age, EEPROM_ADDR_AGE, MIN_AGE, MAX_AGE, DEFAULT_AGE);
    EEPROM_READ_BYTE_RANGE_NONZERO(user_Height, EEPROM_ADDR_HEIGHT, MIN_HEIGHT, MAX_HEIGHT, DEFAULT_HEIGHT);
    EEPROM_READ_BYTE_RANGE_NONZERO(user_Weight, EEPROM_ADDR_WEIGHT, MIN_WEIGHT, MAX_WEIGHT, DEFAULT_WEIGHT);

    // 运动历史数据（范围检查）
    EEPROM_READ_VAR_RANGE(user_TotalStep, EEPROM_ADDR_TOTAL_STEP, MIN_DATA_ONE, MAX_TOTAL_STEPS, DEFAULT_EEPROM_VALUE);
    EEPROM_READ_VAR_RANGE(user_TotalCalories, EEPROM_ADDR_TOTAL_CAL, MIN_DATA_ZERO, MAX_TOTAL_CALORIES, DEFAULT_EEPROM_VALUE_FLOAT); 
    
    // 日期数据待处理
    EEPROM_READ_BYTE_RANGE_NONZERO(last_year, EEPROM_ADDR_LAST_YEAR, YEAR_MIN_VALUE, YEAR_MAX_VALUE, YEAR_DEFALUT_VALUE);
    EEPROM_READ_BYTE_RANGE_NONZERO(last_month, EEPROM_ADDR_LAST_MONTH, MONTH_MIN_VALUE, MONTH_MAX_VALUE, MONTH_DEFALUT_VALUE);
    EEPROM_READ_BYTE_RANGE_NONZERO(last_day, EEPROM_ADDR_LAST_DAY, DAY_MIN_VALUE, DAY_MAX_VALUE, DAY_DEFALUT_VALUE);
}

void saveData_To_EEPROM(void)
{
    // 存储用户个性化数据
    EEPROM_WRITE_VAR(user_Gender, EEPROM_ADDR_GENDER);
    EEPROM_WRITE_VAR(user_Age, EEPROM_ADDR_AGE);
    EEPROM_WRITE_VAR(user_Height, EEPROM_ADDR_HEIGHT);
    EEPROM_WRITE_VAR(user_Weight, EEPROM_ADDR_WEIGHT);

    // 存储累加后的运动数据
    EEPROM_WRITE_VAR(user_TotalStep, EEPROM_ADDR_TOTAL_STEP);
    EEPROM_WRITE_VAR(user_TotalCalories, EEPROM_ADDR_TOTAL_CAL);
}

// test
uint8_t test1;
void HardWareInitTask(void *argument){  
    HardWare_InterfaceData.KT6368AInterfaceData.init();
    HardWare_InterfaceData.KT6368AInterfaceData.disable();
    osDelay(200);
    
    uint8_t count = 5;
    while(count-- && !HardWare_InterfaceData.AHT21InterfaceData.connectionStatus){
        HardWare_InterfaceData.AHT21InterfaceData.connectionStatus = !HardWare_InterfaceData.AHT21InterfaceData.init();
    }
    
    count = 5;
    while(count-- && !HardWare_InterfaceData.EM7028InterfaceData.connectionStatus){
        HardWare_InterfaceData.EM7028InterfaceData.connectionStatus = !HardWare_InterfaceData.EM7028InterfaceData.init();
    }
    
    count = 5;
    while(count-- && !HardWare_InterfaceData.LSM303DLHC_InterfaceData.connectionStatus){
        HardWare_InterfaceData.LSM303DLHC_InterfaceData.connectionStatus = !HardWare_InterfaceData.LSM303DLHC_InterfaceData.init();
    }
    if(HardWare_InterfaceData.LSM303DLHC_InterfaceData.connectionStatus){
        HardWare_InterfaceData.LSM303DLHC_InterfaceData.sleep();
    }

    count = 5;
    while(count-- && !HardWare_InterfaceData.MPU6050InterfaceData.connectionStatus){
        HardWare_InterfaceData.MPU6050InterfaceData.connectionStatus = !HardWare_InterfaceData.MPU6050InterfaceData.init();
    }
    test1 = MPU6050_DMP_Step_Init();
    EEPROM_Init();  
    Pedometer_Init(&pedometer);
    loadData_From_EEPROM();
    KEY_GPIOInit();
    TIM4_Start();
    
    // 初始化LVGL
    lv_init();
    lv_port_disp_init();
    lv_port_indev_init();
    ui_init();
    vTaskResume(LVGLHandleTaskHandle);
    PowerOnPage.init();
    osDelay(2000);
    PowerOnPage.deinit();
    
    page_Init(&SmartWatchPageStack);
    vTaskResume(MPU6050MotionDetectionTaskHandle);
    vTaskResume(StepCounterTaskHandle);
    PassWordPage.init();

    WDOG_Init();
    WDOG_Feed();
    osThreadExit();
}
