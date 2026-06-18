#ifndef _HEARTRATEALGORYTHM_H__
#define _HEARTRATEALGORYTHM_H__

#include <stdint.h>
#include <stdbool.h>
#include <math.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include "stm32f4xx_hal.h"

// ========== 运动状态枚举 ==========
typedef enum {
    HR_MOTION_STATIC = 0,
    HR_MOTION_WALKING = 1,
    HR_MOTION_RUNNING = 2
} MotionState_t;

// ========== 结构体定义 ==========

// 滤波器结构体 - 用于心率信号的带通滤波
typedef struct {
    float hpPrevInput;      // 高通滤波器上一次输入值 (x[n-1])
    float hpOutput;         // 高通滤波器当前输出值 (y_hp[n])
    float lpOutput;         // 低通滤波器当前输出值 (y_lp[n])
    uint16_t warmupCount;   // 预热计数器 (0-50，用于滤波器初始稳定)
} BandpassFilter_t;

// AGC控制器 - 自动增益控制，用于低灌注信号放大
typedef struct {
    float gain;                 // 当前增益倍数 (1.0 ~ 8.0)
    float targetGain;           // 目标增益倍数 (正常=1.0，低灌注=8.0)
    float dcLevel;              // 当前DC电平 (信号基线值)
    uint16_t lowPerfusionCnt;   // 低灌注连续计数 (用于防抖)
    uint8_t lowPerfusionMode;   // 低灌注模式标志 (0=正常, 1=低灌注)
    uint16_t preCollectCount;   // 预采集计数器
    float preCollectSum;        // 预采集累加和
} AGC_Controller_t;


// 运动补偿 - 基于加速度计的运动伪影消除
typedef struct {
    float motionIntensity;      // 当前运动强度 (0~5.0g)
    float motionFrequency;      // 运动频率 (0.5~3.0Hz，步频/摆臂频率)
    float motionCompCoeff;      // 运动补偿系数 (0.2~0.8，运动越强系数越大)
    float motionEnergy;         // 运动能量 (指数平滑后的运动强度)
    uint8_t bufferFilled;       // 运动历史缓冲区填满标志 (0=未满, 1=已满50个有效数据点)
    float motionHistory[50];    // 运动历史缓冲区 (用于频率分析)
    uint8_t motionIdx;          // 运动历史缓冲区索引
    uint8_t motionType;         // 运动类型 (0=静止, 1=走路, 2=跑步)
    float notchX1, notchX2;     // 陷波滤波器 X 延迟 (x[n-1], x[n-2])
    float notchY1, notchY2;     // 陷波滤波器 Y 延迟 (y[n-1], y[n-2])
} MotionCompensation_t;

// 主结构体 - 心率监测器核心数据结构
struct Advanced_HR_Monitor {
    
    // ========== 带通滤波器模块 ==========
    BandpassFilter_t filter;    // 带通滤波器状态 (0.5Hz高通 + 5Hz低通)
    
    // ========== 波谷检测模块 ==========
    uint8_t peakState;          // 峰值检测状态机 (0=找谷, 1=找回落)
    float valley;               // 当前检测到的波谷值
    uint32_t lastValleyTime;    // 上次检测到波谷的时间戳(ms)
    uint32_t lastStateChange;   // 状态机上次变化时间(ms)，用于超时保护
    int32_t valley_locked;      // 波谷锁定标志 (1=已锁定, 0=未锁定)
    float last_valley_value;    // 上次锁定的波谷值 (用于回落判断)
    float rise_threshold;       // 回升阈值 (动态计算)
    float filtered;             // 滤波值 (用于斜率/趋势判断)
    float last_filtered;        // 上一次的滤波值 (用于斜率/趋势判断)
    float signalAmplitude;     // 信号幅度
    // ========== RR间隔缓冲 ==========
    uint32_t rrIntervals[10];  // RR间隔环形缓冲区 (相邻心跳间隔，单位ms)
    uint8_t rrWriteIdx;                   // RR间隔写入索引
    uint8_t rrCount;                      // 有效RR间隔数量 (最多4个)
    
    // ========== 心率输出模块 ==========
    uint16_t heartRate;         // 当前心率值 (bpm，经过滤波)
    uint16_t lastHeartRate;     // 上次心率值 (用于异常值剔除)
    uint8_t hrHistory[8];       // 心率历史缓冲区 (用于中位数滤波)
    uint8_t hrWriteIdx;         // 心率历史写入索引
    uint8_t hrCount;            // 有效心率历史数量
    
    // ========== 状态管理模块 ==========
    uint8_t motionState;        // 运动状态 (0=静止, 1=走路, 2=跑步)
    
    // ========== 高级功能模块 ==========
    AGC_Controller_t agc;       // 自动增益控制 (低灌注增强)
    MotionCompensation_t motionComp;  // 运动补偿 (消除运动伪影)
    float compensatedSignal;    // 运动补偿后的信号 (调试用)
    
    // ========== 预采集功能 ==========
    uint16_t preCollectCount;   // 预采集计数器
    float preCollectSum;        // 预采集交流幅度累加和
    float preCollectRawSum;     // 预采集原始信号累加和
    
    // ========== 信号质量评估功能 ==========
    uint8_t signalValid;        // 信号是否有效 
    uint8_t invalidSignalCount; // 连续无效信号个数
    
    // ========== 信号超时功能 ==========
    uint32_t lastValidHrTime;    // 最后一次有效心率时间
};

// ========== 前向声明 ==========
struct Advanced_HR_Monitor;
typedef struct Advanced_HR_Monitor Advanced_HR_Monitor_t;

extern volatile Advanced_HR_Monitor_t hr;
// ========== 函数声明 ==========

/**
 * @brief 初始化心率监测器
 * @param hr 心率监测器指针
 */
void Advanced_HR_LowBandpass_Init(volatile Advanced_HR_Monitor_t *hr);

/**
 * @brief 更新心率算法（在100Hz中断中调用）
 * @param hr 心率监测器指针
 * @param raw EM7028原始ADC值
 * @param accelX X轴加速度(g)
 * @param accelY Y轴加速度(g)
 * @param accelZ Z轴加速度(g)
 * @param nowMs 当前时间戳(ms)
 */
void Advanced_HR_LowBandpass_Update(volatile Advanced_HR_Monitor_t *hr,
                                   uint16_t raw,
                                   float accelX, float accelY, float accelZ,
                                   uint32_t nowMs);
#endif /* SIMPLE_HR_BANDPASS_H */
