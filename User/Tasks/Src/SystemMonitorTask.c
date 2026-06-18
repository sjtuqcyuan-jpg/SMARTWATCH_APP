#include "SystemMonitorTask.h"

// ==================== 健康状态宏定义 ====================
#define SYSTEM_HEALTHY              1
#define SYSTEM_UNHEALTHY            0

// 简化判断宏
#define IS_SYSTEM_HEALTHY(status)   ((status) == SYSTEM_HEALTHY)
#define IS_SYSTEM_UNHEALTHY(status) ((status) != SYSTEM_HEALTHY)

// 设置健康的辅助宏
#define SET_SYSTEM_HEALTHY(status)  do { (status) = SYSTEM_HEALTHY; } while(0)
#define SET_SYSTEM_UNHEALTHY(status) do { (status) = SYSTEM_UNHEALTHY; } while(0)

// ==================== 任务心跳阈值配置宏 ====================
#define WATCHDOG_TASK_LVGL_TIMEOUT_MS       5000
#define WATCHDOG_TASK_BLE_TIMEOUT_MS        8000
#define WATCHDOG_TASK_HR_TIMEOUT_MS         1000

// ==================== 系统级配置 ====================
#define WATCHDOG_MONITOR_INTERVAL_MS        200
#define WATCHDOG_LVGL_STABLE_PERIOD_MS      3000    // LVGL稳定期时长
#define WATCHDOG_TASK_START_TIMEOUT_MS      8000    // 任务启动超时时间（等待首次心跳）

// ==================== 任务状态枚举 ====================
typedef enum {
    TASK_DISABLED = 0,   // 未启用（不监控）
    TASK_STARTING,       // 已启用，等待首次心跳
    TASK_RUNNING,        // 正常运行中
    TASK_TIMEOUT         // 超时（将触发复位）
} TaskState_t;

// ==================== 静态变量 ====================
volatile uint8_t s_bleSupervisionEnabled;
volatile uint8_t s_hrSupervisionEnabled;

static volatile uint32_t s_lvglLastHeartbeat;
static volatile uint32_t s_bleLastHeartbeat;
static volatile uint32_t s_hrLastHeartbeat;

static TaskState_t bleTaskState = TASK_DISABLED;
static TaskState_t hrTaskState = TASK_DISABLED;

// ==================== 对外接口实现 ====================

void watchdog_UpdateLvglHeartbeat(void)
{
    s_lvglLastHeartbeat = HAL_GetTick();
}

void watchdog_UpdateBleHeartbeat(void)
{
    s_bleLastHeartbeat = HAL_GetTick();
}

void watchdog_UpdateHrHeartbeat(void)
{
    s_hrLastHeartbeat = HAL_GetTick();
}

// ==================== 内部判断函数 ====================

static uint8_t isTaskTimeout(uint32_t lastHeartbeat, uint32_t timeoutMs, uint32_t now)
{
    // 未初始化或无效的心跳不判定为超时
    if (lastHeartbeat == 0 || lastHeartbeat == 0xFFFFFFFF) {
        return 0;
    }
    uint32_t elapsed = now - lastHeartbeat;

    // 防止时间回绕（虽然HAL_GetTick会回绕，但简单处理）
    if (elapsed > timeoutMs) {
        return 1;
    }
    return 0;
}

static void watchdog_Init(void)
{
    uint32_t now = HAL_GetTick();
    s_lvglLastHeartbeat = now;
    s_bleLastHeartbeat = now;
    s_hrLastHeartbeat = now;
}

// ==================== 监控任务主体 ====================

void SystemMonitorTask(void *pvParameters)
{
    uint32_t lastTick = HAL_GetTick();
    uint32_t now;
    uint8_t systemHealthy;
    uint32_t lvglStartTime = HAL_GetTick();
    
    uint32_t bleStartTimestamp = 0;
    uint32_t hrStartTimestamp = 0;
    
    watchdog_Init();
    while(1) {
        now = HAL_GetTick();
        
        // ========== LVGL监控（始终启用） ==========
        // LVGL稳定期
        if (now - lvglStartTime < WATCHDOG_LVGL_STABLE_PERIOD_MS) {
            WDOG_Feed();
            osDelay(WATCHDOG_MONITOR_INTERVAL_MS);
            continue;
        }
        
        SET_SYSTEM_HEALTHY(systemHealthy);
        
        // 检查LVGL
        if (isTaskTimeout(s_lvglLastHeartbeat, WATCHDOG_TASK_LVGL_TIMEOUT_MS, now)) {
            SET_SYSTEM_UNHEALTHY(systemHealthy);
        }
        
        // ========== 蓝牙任务动态监控 ==========
        if (s_bleSupervisionEnabled) {
            switch (bleTaskState) {
                case TASK_DISABLED:
                    bleTaskState = TASK_STARTING;
                    bleStartTimestamp = now;
                    break;
                    
                case TASK_STARTING:
                    if (s_bleLastHeartbeat != 0) {
                        bleTaskState = TASK_RUNNING;
                    } else if (now - bleStartTimestamp > WATCHDOG_TASK_START_TIMEOUT_MS) {
                        SET_SYSTEM_UNHEALTHY(systemHealthy);
                    }
                    break;
                    
                case TASK_RUNNING:
                    if (isTaskTimeout(s_bleLastHeartbeat, WATCHDOG_TASK_BLE_TIMEOUT_MS, now)) {
                        SET_SYSTEM_UNHEALTHY(systemHealthy);
                    }
                    break;
                    
                default:
                    break;
            }
        } else {
            // 蓝牙未启用，重置状态
            bleTaskState = TASK_DISABLED;
        }
        
        // ========== 心率任务动态监控 ==========
        if (s_hrSupervisionEnabled) {
            switch (hrTaskState) {
                case TASK_DISABLED:
                    hrTaskState = TASK_STARTING;
                    hrStartTimestamp = now;
                    break;
                    
                case TASK_STARTING:
                    if (s_hrLastHeartbeat != 0) {
                        hrTaskState = TASK_RUNNING;
                    } else if (now - hrStartTimestamp > WATCHDOG_TASK_START_TIMEOUT_MS) {
                        SET_SYSTEM_UNHEALTHY(systemHealthy);
                    }
                    break;
                    
                case TASK_RUNNING:
                    if (isTaskTimeout(s_hrLastHeartbeat, WATCHDOG_TASK_HR_TIMEOUT_MS, now)) {
                        SET_SYSTEM_UNHEALTHY(systemHealthy);
                    }
                    break;
                    
                default:
                    break;
            }
        } else {
            hrTaskState = TASK_DISABLED;
        }
        
        // 系统死锁检测
        if (now == lastTick) {
            SET_SYSTEM_UNHEALTHY(systemHealthy);
        }
        lastTick = now;
        
        // 喂狗
        if (systemHealthy) {
            WDOG_Feed();
        } else {
            while(1);
        }
        
        osDelay(200);
    }
}
