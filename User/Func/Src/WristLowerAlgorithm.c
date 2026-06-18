#include "WristLowerAlgorithm.h"


// ========== 放腕检测相关宏定义 ==========
#define WRIST_LOWER_ARM_MOTION_THRESH       0.3f    // 手臂相对运动阈值 (°/s)
#define WRIST_LOWER_STILLNESS_DURATION      1200    // 手臂静止持续时间阈值（ms）
#define WRIST_LOWER_MIN_ACTIVE_DURATION     400     // 最小手臂活动时间阈值（ms）
#define WRIST_LOWER_BASELINE_DECAY          0.9f    // 基线衰减系数
#define WRIST_LOWER_BASELINE_NOISE_FLOOR    0.05f   // 基线最小噪音地板 (°/s)

// ========== 初始化函数 ==========
void WristLowerDetector_Init(WristLowerDetector_t* WristLowerDet) {
    if (!WristLowerDet) return; // 安全检查

    memset(WristLowerDet, 0, sizeof(WristLowerDetector_t));
    WristLowerDet->baselineGyroMagnitude = WRIST_LOWER_BASELINE_NOISE_FLOOR;
}

// ========== 放腕检测 (考虑步行干扰) ==========
uint8_t WristLower_Detect(WristLowerDetector_t* det, float roll, float pitch, float gyroMag, uint32_t nowTime)
{
    // 1. 快速更新基线

    det->baselineGyroMagnitude = fmaxf(gyroMag * (1 - WRIST_LOWER_BASELINE_DECAY) + det->baselineGyroMagnitude * WRIST_LOWER_BASELINE_DECAY, 10.0f);
    float motion = gyroMag - det->baselineGyroMagnitude;
    // 2. 状态机
    switch (det->state) {
        case 0: // 空闲
            if (motion > 180.0f) {
                det->state = 1;
                det->startTime = nowTime;
                det->maxMotion = motion;    
            }
            break;

        case 1: // 检测中
            if (motion > det->maxMotion) det->maxMotion = motion;
            if (motion <= 120.0f) {
                if (fabsf(pitch) < 15.0f && (fabsf(roll) < 110.0f && fabsf(roll) > 50.0f)) {
                    if (det->stillStart == 0) {
                        det->stillStart = nowTime;
                    } else if (nowTime - det->stillStart >= 20) {
                        det->state = 0;
                        return 1;
                    }
                } else {
                    det->stillStart = 0;
                }
            } else {
                det->stillStart = 0;
            }
            if (nowTime - det->startTime > 3000) det->state = 0;
            break;
    }
    
    // ===== 2. 转腕检测（新增：独立于运动检测） =====
    // 转腕姿态：屏幕朝外
    if (fabsf(roll) < 10.0f && (pitch < 0) && (fabsf(pitch) > 30.0f && fabsf(pitch) < 80.0f)) {
        // 使用单独的计时器（或共享一个）
        if (det->turnStart == 0) {
            det->turnStart = nowTime;
        } else if (nowTime - det->turnStart >= 10) {  // 30ms 稳定，比放腕长一点
            det->turnStart = 0;
            return 1;  // 转腕灭屏触发
        }
    } else {
        det->turnStart = 0;  // 姿态不满足，重置计时
    }

    return 0;
}


