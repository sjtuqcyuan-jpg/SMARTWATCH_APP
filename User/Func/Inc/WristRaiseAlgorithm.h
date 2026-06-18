
#ifndef WRISTRAISEALGORITHM_H
#define WRISTRAISEALGORITHM_H

#include <stdint.h>
#include <stdbool.h>
#include <math.h>
#include <stdio.h>

// ========== 抬腕检测器结构体 ==========
typedef struct {
    uint8_t state;          // 0:空闲, 1:检测中
    uint32_t startTime;     // 开始时间 (ms)
    float maxGyro;          // 最大角速度 (°/s)
    float startRoll;        // 起始横滚角 (°)
} WristRaiseDetector_t;


// ========== 公共接口 ==========
void WristRaise_Init(WristRaiseDetector_t* det);
uint8_t WristRaise_Detect(WristRaiseDetector_t* det, float roll, float pitch,  float gyroMag);

#endif 
