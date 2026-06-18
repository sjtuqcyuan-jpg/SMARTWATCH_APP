#include "WristRaiseAlgorithm.h"

// ========== 算法参数宏 ==========
#define WRIST_RAISE_GYRO_SUCCESS_THRESH      80.0f   // 成功角速度阈值 (°/s)
#define WRIST_RAISE_ROLL_UP_THRESH           20.0f    // 抬腕成功时，roll角距离水平面的阈值（度）
#define WRIST_RAISE_PITCH_VIEWING_MIN        20.0f   // 抬腕成功时，允许的最小pitch角（度），表示屏幕朝向用户
#define WRIST_RAISE_PITCH_VIEWING_MAX        80.0f    // 抬腕成功时，允许的最大pitch角（度）
#define WRIST_DETECT_STATE_INIT              0
#define WRIST_DETECT_STATE_RAISED            1
#define WRIST_DETECT_START_TIME_INIT         0
#define WRIST_DETECT_MAX_GYRO_INIT           0.0f
#define WRIST_DETECT_START_ROLL_INIT         0.0f
#define PITCH_ZERO                           0.0f   

#define WRIST_RAISE_DETECT_SUCCESS           1
#define WRIST_RAISE_DETECT_FAILURE           0

#define WRIST_RAISE_FABS_PITCH_OFFSET        90.0f
#define WRIST_RAISE_PITCH_NEAR_THRESH        40.0f

// ========== 初始化 ==========
void WristRaise_Init(WristRaiseDetector_t* det)
{
    det->state = WRIST_DETECT_STATE_INIT;
    det->startTime = WRIST_DETECT_START_TIME_INIT;
    det->maxGyro = WRIST_DETECT_MAX_GYRO_INIT;
    det->startRoll = WRIST_DETECT_START_ROLL_INIT;
}

// ========== 抬腕检测 ==========
uint8_t WristRaise_Detect(WristRaiseDetector_t* wristRaiseDet, 
                                 float roll, float pitch, 
                                 float gyroMag)
{
   // 1. 抬腕检测（手臂从下垂抬起）
    if (gyroMag > WRIST_RAISE_GYRO_SUCCESS_THRESH) {
        if (fabsf(roll) < WRIST_RAISE_ROLL_UP_THRESH &&
            pitch >= WRIST_RAISE_PITCH_VIEWING_MIN &&
            pitch <= WRIST_RAISE_PITCH_VIEWING_MAX) {
            return WRIST_RAISE_DETECT_SUCCESS;
        }
    }
    
    // 2. 翻转手腕检测（屏幕对着人）
    if (fabsf(roll) < WRIST_RAISE_ROLL_UP_THRESH && (pitch > PITCH_ZERO) &&
       (fabsf(fabsf(pitch) - WRIST_RAISE_FABS_PITCH_OFFSET) < WRIST_RAISE_PITCH_NEAR_THRESH)) {
        return WRIST_RAISE_DETECT_SUCCESS;
    }
    return WRIST_RAISE_DETECT_FAILURE;
}
