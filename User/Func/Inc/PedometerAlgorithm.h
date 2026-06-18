/**
 * @file pedometer.h
 * @brief 计步器算法
 * @version
 */

#ifndef PEDOMETER_H
#define PEDOMETER_H

#include <stdint.h>
#include <stdlib.h> 
#include <stdbool.h>
#include <math.h>
#include <float.h>
#include <string.h>
#include "inv_mpu.h"
#include "inv_mpu_dmp_motion_driver.h"
#include "tim4.h"
#include "Neural_Net.h" 

// ========== 运动类型枚举 ==========
typedef enum {
    MOTION_NONE = 0,
    MOTION_STATIC = 1,      // 静止
    MOTION_WALKING = 2,     // 走路
    MOTION_RUNNING = 3,     // 跑步
} MotionType_t;

// ========== 用户配置 ==========
typedef struct {
    float Height;           // 身高 (cm)
    float Weight;           // 体重 (kg)
    uint8_t Age;            // 年龄
    uint8_t Gender;         // 性别 (0:女, 1:男)
} UserProfile_t;

// ========== 算法参数宏 ==========
#define SVM_WINDOW_SIZE         30      // SVM滑动窗口大小
#define PEAK_DETECT_WINDOW      10       // 峰值检测窗口

#define MIN_PEAK_INTERVAL_MS    200     // 最小峰值间隔时间

// SVM 阈值
#define SVM_THRESHOLD_MIN       0.20f
#define SVM_THRESHOLD_MAX       5.00f
#define SVM_PROMINENCE_MIN      0.12f

// 浮点比较容差
#define FLOAT_EPSILON           1e-6f

// 加速度转换因子 (MPU6050 ±2g: 16384 LSB/g)
#define ACCEL_SCALE_INV         (1.0f / 16384.0f)

// ========== 主结构体 ==========
typedef struct {
    // ===== 计步统计 =====
    uint32_t TotalSteps;            // 总步数
    uint32_t WalkingSteps;          // 走路步数
    uint32_t RunningSteps;          // 跑步步数
    // ===== 运动数据 =====
    float StepFrequency;            // 步频 (Hz)
    float Cadence;                  // 步频 (步/分钟)
    
    // =====分项距离统计 (m) =====
    float WalkingDistance;          // 走路距离
    float RunningDistance;          // 跑步距离
    
    // ===== 分项卡路里统计 (kcal) =====
    float WalkingCalories;          // 走路消耗
    float RunningCalories;          // 跑步消耗
    
    // ===== 派生指标 =====
    float Distance;                 // 距离 (m)
    float Speed;                    // 速度 (km/h)
    float Calories;                 // 卡路里 (kcal)
    float StrideLength;             // 步长 (m)
    
    // ===== 状态机 =====
    MotionType_t MotionType;        // 当前运动类型
    
    // ===== 峰值检测 =====
    float PeakBuffer[PEAK_DETECT_WINDOW];   // 峰值缓冲区
    uint8_t PeakIndex;              // 峰值索引
    uint8_t PeakCount;              // 峰值计数
    uint32_t LastPeakTime;          // 上次峰值时间
   
    // ===== 滤波器 =====
    float LpfAmplitude;             // 幅值低通滤波
    float LpfFrequency;             // 频率低通滤波
    float LpfEnergy;                // 能量低通滤波
    
    // ===== 时间戳 =====
    uint32_t ActiveTime;            // 运动时间 (ms)
    uint32_t LastActivityCheck;     // 上次活动检查时间
    
     // ===== 陀螺仪 =====
    float GyroNorm;                 // 陀螺仪合成值
    float gyroChange;               // 陀螺仪变化率
    float LastGyroNorm;             // 上一次陀螺仪合成值
    uint8_t GyroValid;              // 陀螺仪数据有效标志

    // ========== 步间间隔历史（用于方差计算） ==========
    uint32_t intervalHistory[10];   // 存储最近10次的有效间隔（单位：ms）
    uint8_t intervalIndex;          // 环形缓冲区的当前写入索引（0~9）
    uint8_t intervalCount;          // 已存入的历史数据数量（0~10）
     
    // ========== IsValidStep 需要的状态变量 ==========
    float lastRatio;                // 上一次的 gyroSVM / accSVM 比值，用于计算 ratioDiff
    
    // ========== 加速度趋势能量（用于区分摸头 vs 走路） ==========
    float accLowEnergy[10];      // 存储最近10次的 accLowEnergy（身体移动能量），用于计算平均值
    float accTrend;              // 低通滤波后的加速度趋势值，反映身体重心的移动趋势
    float lastAccTrend;          // 上一次的 accTrend，用于计算 accLowEnergy（趋势变化量）
    uint8_t accTrendIndex;       // 环形缓冲区的当前写入索引（0~9）
    uint8_t accTrendCount;       // 已存入的历史数据数量（0~10）
    
     // accDelta 历史数据（用于过零率和 RMS）
    float accDelta_history[10];
    int accDelta_index;
    int accDelta_count;
    
    // accSVM 历史数据（用于 RMS，如果用 accSVM 的话）
    float accSVM_history[10];
    int accSVM_index;
    int accSVM_count;
    
    // 峰值幅度历史
    float peakValue_history[10];
    uint8_t peakValue_index;
    uint8_t peakValue_count;
    
    // 峰值凸起历史
    float prominence_history[10];
    uint8_t prominence_index;
    uint8_t prominence_count;
    
    // diff_mean 相关
    float diff_history[10];      // 存储最近10个差分值的环形缓冲区
    int diff_index;              // 当前写入位置
    int diff_count;              // 已存储的有效数据个数（满10前用于计算）
    float last_AccSVM;
    
     // 跑步检测计数器
    int run_Miss_Count;      // 连续未检测到跑步的帧数
    
    // 走路检测计数器
    int walk_Miss_Count;     // 连续未检测到走路的帧数
    
    // 挠痒痒检测计数器
    int scratch_Miss_Count;  // 连续未检测到挠痒痒的帧数
    
    // 防重复检测
    float last_peak_value;      // 上一个峰值的幅度
    uint32_t last_peak_time;    // 上一个峰值的时间戳
    
    // ===== 用户配置 =====
    UserProfile_t UserProfile;      // 用户配置
} Pedometer_t;

//========== 计步算法切换相关变量定义 ==========
// 计步模式
typedef enum {
    STEP_MODE_SOFTWARE,   // 软件计步（正常模式）
    STEP_MODE_DMP         // DMP 硬件计步（停止模式）
} StepMode_t;

extern volatile Pedometer_t pedometer;
extern volatile float user_WalkingDistance;
extern volatile float user_RunningDistance;
extern volatile uint32_t user_TotalStep;
extern volatile float user_WalkingCalories;
extern volatile float user_RunningCalories;
extern volatile float user_TotalCalories;
extern volatile uint8_t user_Gender;
extern volatile uint8_t user_Age;
extern volatile uint8_t user_Height;
extern volatile float user_Weight;
// ========== 公共接口 ==========
void Pedometer_Init(volatile Pedometer_t* pedometer);
void Pedometer_Update(volatile Pedometer_t* pedometer, 
                      int16_t accX, int16_t accY, int16_t accZ,
                      float gyroSVM, uint32_t timestamp);
void Pedometer_Reset(Pedometer_t* pedometer);
void Pedometer_ResetCalibration(Pedometer_t* pedometer);
//  ========== 计步模式切换 ==========
void MPU6050_SwitchTo_SoftwareMode(volatile Pedometer_t* pedometer);
void MPU6050_SwitchTo_DMPMode(volatile Pedometer_t* pedometer);

extern uint8_t init;
#endif // PEDOMETER_H
