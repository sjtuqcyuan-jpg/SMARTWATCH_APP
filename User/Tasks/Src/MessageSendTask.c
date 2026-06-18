#include "MessageSendTask.h"

// ==================== 时间同步最大次数 ====================
#define TIME_SYNC_MAX_COUNT         3 

// ==================== 发送亮屏时间间隔 ====================               
#define BREAK_EVENT_COOLDOWN_MS     5000  

// ==================== 蓝牙弱心跳配置 ====================
#define BLE_HEARTBEAT_IDLE_INTERVAL_MS     1000    // 无数据时弱心跳间隔ms

static uint32_t last_break_time;
static uint8_t time_Sync_Count;

// ========== 检查日期相关函数 ==========

// 检测日期是否变化
static uint8_t IsDateChanged(void)
{
    RTC_DateTypeDef nowdate;
    HAL_RTC_GetDate(&hrtc, &nowdate, RTC_FORMAT_BIN);
    
    uint16_t current_year = nowdate.Year;
    
    if(current_year != last_year || 
       nowdate.Month != last_month || 
       nowdate.Date != last_day) {
        // 日期变化，更新记录
        last_year = current_year;
        last_month = nowdate.Month;
        last_day = nowdate.Date;
        
        return 1;
    }
    return 0;
}
// 清零所有步数数据（历史数据只记录当天）
static void ResetAllSPortData(void)
{
    Pedometer_Init(&pedometer);
    user_TotalStep = 0;
    user_TotalCalories = 0;
} 

// 保存日期到 EEPROM
static void saveLastDateToEEPROM(void)
{
    EEPROM_WRITE_VAR(last_year, EEPROM_ADDR_LAST_YEAR);
    EEPROM_WRITE_VAR(last_month, EEPROM_ADDR_LAST_MONTH);
    EEPROM_WRITE_VAR(last_day, EEPROM_ADDR_LAST_DAY);
}
          
// ========== 检查是否是时间同步数据 ==========
static uint8_t IsTimeSyncData(const char* data)
{
    // 苹果手机格式：AT+PT20250527134944
    if(strncmp(data, "AT+PT", 5) == 0) {
        return 1;
    }
    return 0;
}

// ========== 解析 KT6368A 苹果手机时间字符串 ==========
static void ParseKT6368ATime(const char* time_str)
{
    // 如果已经同步过指定次数，直接忽略，不再解析
    if(time_Sync_Count >= TIME_SYNC_MAX_COUNT) {
        return;
    }
    
    // 查找 "AT+PT" 后的第一个数字
    const char* p = time_str;
    while(*p && (*p < '0' || *p > '9')) {
        p++;
    }
    
    if(strlen(p) >= 14) {
        char year_str[5] = {0};
        char month_str[3] = {0};
        char day_str[3] = {0};
        char hour_str[3] = {0};
        char minute_str[3] = {0};
        char second_str[3] = {0};
        
        strncpy(year_str, p, 4);
        strncpy(month_str, p + 4, 2);
        strncpy(day_str, p + 6, 2);
        strncpy(hour_str, p + 8, 2);
        strncpy(minute_str, p + 10, 2);
        strncpy(second_str, p + 12, 2);
        
        RTC_TimeTypeDef sTime = {0};
        RTC_DateTypeDef sDate = {0};
        
        sTime.Hours = atoi(hour_str);
        sTime.Minutes = atoi(minute_str);
        sTime.Seconds = atoi(second_str);
        
        sDate.Year = atoi(year_str) - 2000;
        sDate.Month = atoi(month_str);
        sDate.Date = atoi(day_str);
        
        // 设置 RTC
        HAL_RTC_SetTime(&hrtc, &sTime, RTC_FORMAT_BIN);
        HAL_RTC_SetDate(&hrtc, &sDate, RTC_FORMAT_BIN);
        
        time_Sync_Count++;
        
        if(time_Sync_Count == 1) {
            printf("Time synced: %04d-%02d-%02d %02d:%02d:%02d\r\n", 
                   atoi(year_str), atoi(month_str), atoi(day_str),
                   sTime.Hours, sTime.Minutes, sTime.Seconds);
        }
        
        // 同步次数达到上限，设置完成标志
        if(time_Sync_Count >= TIME_SYNC_MAX_COUNT) {
            if(IsDateChanged()){
                saveLastDateToEEPROM();
                ResetAllSPortData();
            }
            printf("Time sync completed, ignoring further sync data\r\n");
        }
    }
}
// ========== 命令表定义 ==========
typedef struct {
    const char* cmd;
    void (*handler)(void);  // 函数指针，指向上面定义的函数
} Command_t;



// ========== 命令处理函数定义 ==========
static void Cmd_Name(void){
    printf("SMARTWATCH\r\n");
}

static void Cmd_Developer(void){
    printf("WALLFACER\r\n");
}

static void Cmd_Time(void){
    RTC_TimeTypeDef nowtime;  
    HAL_RTC_GetTime(&hrtc, &nowtime, RTC_FORMAT_BIN);
    printf("%02d:%02d:%02d\r\n", nowtime.Hours, nowtime.Minutes, nowtime.Seconds);
}

static void Cmd_Date(void){
    RTC_DateTypeDef nowdate;
    HAL_RTC_GetDate(&hrtc, &nowdate, RTC_FORMAT_BIN);
    printf("%02d-%02d\r\n", nowdate.Month, nowdate.Date);
}

static void Cmd_Help(void){
    printf("Available commands:\r\n");
    printf("  name         - Show device name\r\n");
    printf("  developer    - Show developer info\r\n");
    printf("  time         - Show current time\r\n");
    printf("  date         - Show current date\r\n");
    printf("  sync_reset   - Reset time sync counter, allow sync again\r\n");
    printf("  help         - Show this help\r\n");
}

// 清除时间同步计数
static void Cmd_SyncReset(void)
{
    time_Sync_Count = 0;
    printf("Time sync counter reset, can sync again\r\n");
}

static const Command_t commands[] = {
    {"name",        Cmd_Name},
    {"developer",   Cmd_Developer},
    {"time",        Cmd_Time},
    {"date",        Cmd_Date},
    {"help",        Cmd_Help},
    {"sync_reset",  Cmd_SyncReset},  // 新增：清除同步计数
};

#define COMMAND_COUNT (sizeof(commands) / sizeof(commands[0]))
// ========== 命令处理函数 ==========
static void ProcessCommand(char* cmd){
    // 去除换行符
    char* p = cmd;
    while(*p){
        if(*p == '\r' || *p == '\n'){
            *p = '\0';
            break;
        }
        p++;
    }
    
    // 检查是否是时间同步数据
    if(IsTimeSyncData(cmd)){
        ParseKT6368ATime(cmd);
        return;
    }
    
    // 遍历命令表，查找匹配的命令
    for(uint32_t i = 0; i < COMMAND_COUNT; i++){
        if(strcmp(cmd, commands[i].cmd) == 0){
            // 找到了，调用对应的处理函数
            commands[i].handler(); 
            return;
        }
    }
    
    // 没找到，输出未知命令
    if(strlen(cmd) > 0){
        printf("Unknown command: %s\r\n", cmd);
    }
}

void MessageSendTask(void* argument){
    uint8_t welcome_Printed = 0;
    BluetoothData_t BluetoothData;
    while(1){
        if(osMessageQueueGet(BluetoothData_MessageQueue, (void*)&BluetoothData, NULL, pdMS_TO_TICKS(BLE_HEARTBEAT_IDLE_INTERVAL_MS)) == osOK){
            uint32_t now = HAL_GetTick();
           
            // 每5秒最多发送一次 BREAK 事件
            if((now - last_break_time) >= BREAK_EVENT_COOLDOWN_MS) {
                osEventFlagsSet(EventFlagsHandle, EVENT_FLAG_BREAK);
                last_break_time = now;
            }
            
            // 首次收到数据时打印欢迎信息
            if(!welcome_Printed){
                printf("Welcome to use BLE, write your command\r\n");
                welcome_Printed = 1;
            }
            
            char* data = (char*)usart1_Buff[BluetoothData.buffer_index];
        
            // 确保字符串结束
            if(BluetoothData.length < USART1_RECEIVE_BUFFERSIZE){
                data[BluetoothData.length] = '\0';
            } else {
                data[USART1_RECEIVE_BUFFERSIZE - 1] = '\0';
            }
            ProcessCommand(data);
        }
        // 心跳监控
        watchdog_UpdateBleHeartbeat();
    }
}
