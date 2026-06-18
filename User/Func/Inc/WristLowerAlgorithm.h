 #ifndef WRISTLOWERALGORITHM_H
#define WRISTLOWERALGORITHM_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>
#include <stdbool.h>
#include <string.h> // for memset
#include <math.h>   // for fmaxf, fminf, fabsf
#include <stdio.h>
/**
 * @brief 放腕检测器状态机结构体
 */
typedef struct {
    uint8_t state;                      //< 状态机当前状态 (0=IDLE, 1=DETECTING)
    uint32_t startTime;                 //< 动作开始时间戳 (ms)
    uint32_t stillStart;                //< 进入静止状态的时间戳 (ms)
    uint32_t turnStart;                  //< 进入翻腕状态的时间戳 (ms)
    float baselineGyroMagnitude;        //< 动态基线：代表身体运动噪音 (°/s)
    float maxMotion;                    //< 检测期间最大手臂相对运动幅值 (°/s)
    // ... 可根据需要扩展其他成员 ...
} WristLowerDetector_t;

/**
 * @brief 初始化放腕检测器
 * @param det 指向检测器结构体的指针
 */
void WristLowerDetector_Init(WristLowerDetector_t* det);

/**
 * @brief 放腕检测算法 (考虑步行干扰)
 * @param det 指向检测器结构体的指针
 * @param roll 当前roll角 (度)
 * @param pitch 当前pitch角 (度)
 * @param gyroMag 当前陀螺仪矢量幅值 (°/s)
 * @param timestamp 当前时间戳 (ms)
 * @return 1: 检测到放腕, 0: 未检测到
 */
uint8_t WristLower_Detect(WristLowerDetector_t* det,
                          float roll, float pitch,
                          float gyroMag, uint32_t timestamp);

#ifdef __cplusplus
}
#endif

#endif 
