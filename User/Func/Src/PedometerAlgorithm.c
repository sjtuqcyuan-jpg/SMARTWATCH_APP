/**
 * @file pedometer.c
 * @brief 计步器算法
 * @version
 */
#include "PedometerAlgorithm.h"

#define COLLECT_STEPS 10.0f  // 采集步数

volatile StepMode_t current_mode = STEP_MODE_SOFTWARE;
volatile Pedometer_t pedometer;

// 用于关机前存储进EEPROM
volatile float user_WalkingDistance;
volatile float user_RunningDistance;
volatile uint32_t user_TotalStep;
volatile float user_WalkingCalories;
volatile float user_RunningCalories;
volatile float user_TotalCalories;
volatile uint8_t user_Gender;
volatile uint8_t user_Age;
volatile uint8_t user_Height;
volatile float user_Weight;
// ========== 内部函数声明 ==========
static inline float SvmCompute(int16_t x, int16_t y, int16_t z);
static inline float LowpassFilter(float current, float last, float alpha);
static float CalculateBaseline(volatile Pedometer_t* pedometer, int peakIdx);
static bool DetectPeak(volatile Pedometer_t* pedometer, float accSVM, float* peakValue, float* prominence,  uint32_t timestamp);
static void CalculateDerivedMetrics(volatile Pedometer_t* pedometer);
static void UpdateActiveTime(volatile Pedometer_t* pedometer, uint32_t timestamp);

// ========== 初始化 ==========
void Pedometer_Init(volatile Pedometer_t* pedometer)
{
    // 清零所有数据
    memset((void *)pedometer, 0, sizeof(Pedometer_t));
    
    // 运动数据默认值
    pedometer->StrideLength = 0.75f;  // 默认步长75cm
    
    // 状态机
    pedometer->MotionType = MOTION_NONE;
    
    // 个性化数据初始化
    pedometer->UserProfile.Gender = (user_Gender == 0 || user_Gender == 1) ? user_Gender : 0;
    pedometer->UserProfile.Age = (user_Age > 0) ? user_Age : 30.0f;
    pedometer->UserProfile.Height = (user_Height > 0) ? user_Height : 170.0f;
    pedometer->UserProfile.Weight = (user_Weight > 0) ? user_Weight : 65.0f;
   

}

// ========== SVM计算==========
static inline float SvmCompute(int16_t x, int16_t y, int16_t z)
{
    float fx = (float)x * ACCEL_SCALE_INV;
    float fy = (float)y * ACCEL_SCALE_INV;
    float fz = (float)z * ACCEL_SCALE_INV;
    
    return sqrtf(fx*fx + fy*fy + fz*fz);
}

// ========== 一阶低通滤波 ==========
static inline float LowpassFilter(float current, float last, float alpha)
{
    return last + alpha * (current - last);
}

// ========== 计算基线（找最小值）==========
static float CalculateBaseline(volatile Pedometer_t* pedometer, int peakIdx)
{
    // 在峰值左右各找2个点的最小值
    float minVal = 100.0f;
    int start = (peakIdx - 2 + PEAK_DETECT_WINDOW) % PEAK_DETECT_WINDOW;
    int end = (peakIdx + 2) % PEAK_DETECT_WINDOW;
    
    for (int i = start; i != (end + 1) % PEAK_DETECT_WINDOW; i = (i + 1) % PEAK_DETECT_WINDOW) {
        if (pedometer->PeakBuffer[i] < minVal) {
            minVal = pedometer->PeakBuffer[i];
        }
    }
    
    return minVal;
}

// ========== 峰值检测==========
static bool DetectPeak(volatile Pedometer_t* pedometer, float accSVM, float* peakValue, float* prominence,  uint32_t timestamp)
{
    // 1. 将当前SVM值存入环形缓冲区
    pedometer->PeakBuffer[pedometer->PeakIndex] = accSVM;
    pedometer->PeakIndex = (pedometer->PeakIndex + 1) % PEAK_DETECT_WINDOW;
    if (pedometer->PeakCount < PEAK_DETECT_WINDOW) {
        pedometer->PeakCount++;
        return false;
    }
    
    // 2. 在整个窗口中寻找最大值（候选峰值）
    int peakIdx = -1;
    float maxVal = -1e6;
    
    // 遍历整个窗口
    for (int i = 0; i < PEAK_DETECT_WINDOW; i++) {
        if (pedometer->PeakBuffer[i] > maxVal) {
            maxVal = pedometer->PeakBuffer[i];
            peakIdx = i;
        }
    }
    
    if (peakIdx == -1) return false;
    
    // 3. 确认peakIdx是有效的峰值（左右各3个点）
    // 左侧：从远到近必须是递增的
    uint8_t checkRadius = 2;
    for (int i = checkRadius; i > 0; i--) {
        int far = (peakIdx - i + PEAK_DETECT_WINDOW) % PEAK_DETECT_WINDOW;
        int near = (peakIdx - (i - 1) + PEAK_DETECT_WINDOW) % PEAK_DETECT_WINDOW;
        if (pedometer->PeakBuffer[far] >= pedometer->PeakBuffer[near]) {
            return false;
        }
    }

    // 右侧：从近到远必须是递减的
    for (int i = 1; i <= checkRadius; i++) {
        int near = (peakIdx + i - 1) % PEAK_DETECT_WINDOW;
        int far = (peakIdx + i) % PEAK_DETECT_WINDOW;
        if (pedometer->PeakBuffer[near] <= pedometer->PeakBuffer[far]) {
            return false;
        }
    }
    
    // 使用峰值位置计算特征
    float curr = pedometer->PeakBuffer[peakIdx];
    float baseline = CalculateBaseline(pedometer, peakIdx);
    *peakValue = curr - baseline;
    if (*peakValue < 0) *peakValue = 0;
    
    int leftIdx = (peakIdx - 1 + PEAK_DETECT_WINDOW) % PEAK_DETECT_WINDOW;
    int rightIdx = (peakIdx + 1) % PEAK_DETECT_WINDOW;
    *prominence = curr - ((pedometer->PeakBuffer[leftIdx] + pedometer->PeakBuffer[rightIdx]) * 0.5f);
    
    // ===== 新增：防重复检测 =====
    // 检查是否与上一个峰值过于接近（幅度和时间都接近）
    if (pedometer->last_peak_time > 0 && timestamp - pedometer->last_peak_time < 300) {  // 300ms内
        if (fabs(*peakValue - pedometer->last_peak_value) / pedometer->last_peak_value < 0.3f) {  // 幅度变化小于30%
            // 认为是同一个步态事件的副峰，忽略
            return false;
        }
    }
    
    // 更新上一个峰值信息
    pedometer->last_peak_value = *peakValue;
    pedometer->last_peak_time = timestamp;
    
    // 原有的阈值判断
    if (*peakValue < SVM_THRESHOLD_MIN || *peakValue > SVM_THRESHOLD_MAX || 
        *prominence < SVM_PROMINENCE_MIN) {
        return false;
    }

    return true;
}

// ========== 派生指标计算（距离、卡路里等）==========
static void CalculateDerivedMetrics(volatile Pedometer_t* pedometer)
{
    // ========== 1. 步频转换 ==========
    pedometer->Cadence = pedometer->StepFrequency * 60.0f;
    
    // ========== 2. 步长估算（整合身高体重） ==========
    // 获取用户身高（cm转m）和体重
    float heightM = pedometer->UserProfile.Height / 100.0f;
    float weight = pedometer->UserProfile.Weight;

    float cadence = pedometer->Cadence;
    
    // 基础步幅系数（基于步频）
    float baseStrideFactor = 0.45f;
    if (cadence < 100) {
        baseStrideFactor = 0.40f;   // 慢走
    } else if (cadence < 120) {
        baseStrideFactor = 0.45f;   // 正常走
    } else if (cadence < 150) {
        baseStrideFactor = 0.55f;   // 快走
    } else if (cadence < 170) {
        baseStrideFactor = 0.65f;   // 慢跑
    } else {
        baseStrideFactor = 0.75f;   // 跑步
    }
    
    // 身高修正：标准身高 1.70m，身高每增加 10cm，步幅系数增加 2%
    float heightCorrection = 1.0f + (heightM - 1.70f) / 0.10f * 0.02f;
    if (heightCorrection < 0.85f) heightCorrection = 0.85f;
    if (heightCorrection > 1.15f) heightCorrection = 1.15f;
    
    // 年龄修正（仅老年人和儿童）
    float ageCorrection = 1.0f;
    uint8_t age = pedometer->UserProfile.Age;
    if (age > 0) {
        if (age < 18) {
            ageCorrection = 0.96f;   // 青少年：步幅略小 (-4%)
        } else if (age >= 65) {
            ageCorrection = 0.90f;   // 老年人：步幅明显减小 (-10%)
        }
        // 18-64岁成年人：系数 1.0
    }
    
    // 综合步幅系数
    float finalStrideFactor = baseStrideFactor * heightCorrection * ageCorrection;
    
    // 限制步幅系数范围
    if (finalStrideFactor < 0.30f) finalStrideFactor = 0.30f;
    if (finalStrideFactor > 0.90f) finalStrideFactor = 0.90f;
    
    // 最终步长 = 身高 × 综合步幅系数
    float strideLength = heightM * finalStrideFactor;
    
    // 限制步长范围
    if (strideLength < 0.30f) strideLength = 0.30f;
    if (strideLength > 1.50f) strideLength = 1.50f;
    
    pedometer->StrideLength = strideLength;
    
    // ========== 3. 计算总距离 ==========
    if(pedometer->MotionType == MOTION_WALKING){
        pedometer->Distance = pedometer->WalkingSteps * pedometer->StrideLength;
        user_WalkingDistance += pedometer->Distance;
    }else if(pedometer->MotionType == MOTION_RUNNING){
        pedometer->Distance = pedometer->RunningSteps * pedometer->StrideLength;
        user_RunningDistance += pedometer->Distance;
    }
    
    // ========== 4. 计算总速度 (km/h) ==========
    if (pedometer->ActiveTime > 0 && pedometer->ActiveTime < 3600000) {
        // 距离(m) → km，时间(ms) → 小时
        pedometer->Speed = (pedometer->Distance / 1000.0f) / (pedometer->ActiveTime / 3600000.0f);
    } else {
        pedometer->Speed = 0.0f;
    }

    // ========== 5. 计算总卡路里（MET公式 + 体重） ==========
    float met = 1.0f;  // 基础代谢当量
    if (pedometer->MotionType == MOTION_WALKING) {
        // 根据速度细化 MET
        if (pedometer->Speed < 3.0f) {
            met = 2.5f;   // 慢走
        } else if (pedometer->Speed < 5.0f) {
            met = 3.5f;   // 中速走
        } else {
            met = 4.5f;   // 快走
        }
    } else if (pedometer->MotionType == MOTION_RUNNING) {
        // 根据速度细化 MET
        if (pedometer->Speed < 8.0f) {
            met = 8.0f;
        } else if (pedometer->Speed < 12.0f) {
            met = 10.0f;
        } else {
            met = 12.0f;
        }
    }
    
    // 总卡路里 = MET × 体重(kg) × 时间(小时)
    float timeHours = pedometer->ActiveTime / 3600000.0f;
    pedometer->Calories = met * weight * timeHours;
    
    if(pedometer->MotionType == MOTION_WALKING){
        user_WalkingCalories += pedometer->Calories;
    }else if(pedometer->MotionType == MOTION_RUNNING){
        user_RunningCalories += pedometer->Calories;
    }
    user_TotalCalories += pedometer->Calories;
    
}


// ========== 活动时间更新 ==========
static void UpdateActiveTime(volatile Pedometer_t* pedometer, uint32_t timestamp)
{
    if (pedometer->LastActivityCheck == 0) {
        pedometer->LastActivityCheck = timestamp;
        return;
    }
    
    if (pedometer->MotionType != MOTION_STATIC) {
        pedometer->ActiveTime = (timestamp - pedometer->LastActivityCheck);
    }
    pedometer->LastActivityCheck = timestamp;
}

static void UpdateIntervalHistory(volatile Pedometer_t* pedometer, uint32_t interval)
{
    pedometer->intervalHistory[pedometer->intervalIndex] = interval;
    pedometer->intervalIndex = (pedometer->intervalIndex + 1) % 10;
    if (pedometer->intervalCount < 10) {
        pedometer->intervalCount++;
    }
}

static float CalculateIntervalVariance(volatile Pedometer_t* pedometer)
{
    
    float sum = 0.0f;
    for (int i = 0; i < pedometer->intervalCount; i++) {
        sum += pedometer->intervalHistory[i];
    }
    float avg = sum / pedometer->intervalCount;
    
    float variance = 0.0f;
    for (int i = 0; i < pedometer->intervalCount; i++) {
        float diff = pedometer->intervalHistory[i] - avg;
        variance += diff * diff;
    }
    variance /= pedometer->intervalCount;
    
    return variance;
}

static void UpdateAccLowEnergyHistory(volatile Pedometer_t* pedometer, float accLowEnergy)
{
    pedometer->accLowEnergy[pedometer->accTrendIndex] = accLowEnergy;
    pedometer->accTrendIndex = (pedometer->accTrendIndex + 1) % 10;
    if (pedometer->accTrendCount < 10) {
        pedometer->accTrendCount++;
    }
}

// 更新 accDelta 历史数据
static void UpdateAccDeltaHistory(volatile Pedometer_t* pedometer, float accDelta)
{
    pedometer->accDelta_history[pedometer->accDelta_index] = accDelta;
    pedometer->accDelta_index = (pedometer->accDelta_index + 1) % 10;
    if (pedometer->accDelta_count < 10) {
        pedometer->accDelta_count++;
    }
}

// 更新 accSVM 历史数据（如果需要用 accSVM 计算 RMS）
static void UpdateAccSVMHistory(volatile Pedometer_t* pedometer, float accSVM)
{
    pedometer->accSVM_history[pedometer->accSVM_index] = accSVM;
    pedometer->accSVM_index = (pedometer->accSVM_index + 1) % 10;
    if (pedometer->accSVM_count < 10) {
        pedometer->accSVM_count++;
    }
}

// 更新峰值幅度历史
static void UpdatePeakValueHistory(volatile Pedometer_t* pedometer, float peakValue)
{
    pedometer->peakValue_history[pedometer->peakValue_index] = peakValue;
    pedometer->peakValue_index = (pedometer->peakValue_index + 1) % 10;
    if (pedometer->peakValue_count < 10) {
        pedometer->peakValue_count++;
    }
}

// 更新峰值凸起历史
static void UpdateProminenceHistory(volatile Pedometer_t* pedometer, float prominence)
{
    pedometer->prominence_history[pedometer->prominence_index] = prominence;
    pedometer->prominence_index = (pedometer->prominence_index + 1) % 10;
    if (pedometer->prominence_count < 10) {
        pedometer->prominence_count++;
    }
}

static float CalculateAveAccLowEnergy(volatile Pedometer_t* pedometer)
{
    // 计算均值
    float sum = 0.0f;
    for (int i = 0; i < 10; i++) {
        sum += pedometer->accLowEnergy[i];
    }
    
    return sum / 10.0f;
}


static int CalculateZeroCrossings(volatile Pedometer_t* pedometer)
{
    // 计算过零次数
    int zcr = 0;
    for (int i = 1; i < 10; i++) {
        // 使用 accDelta_history 计算过零
        if (pedometer->accDelta_history[i-1] * pedometer->accDelta_history[i] < 0) {
            zcr++;
        }
    }
    
    return zcr;
}

float CalculateAccSVM_RMS(volatile Pedometer_t* pedometer)
{
    // 如果窗口未满，返回 0
    if (pedometer->accSVM_count < 10) {
        return 0.0f;
    }
    
    // 计算平方和
    float sum_sq = 0.0f;
    for (int i = 0; i < 10; i++) {
        float val = pedometer->accSVM_history[i];
        sum_sq += val * val;
    }
    
    // 计算 RMS
    return sqrtf(sum_sq / 10.0f);
}

// 计算峰值幅度的平均值
static float CalculateAvgPeakValue(volatile Pedometer_t* pedometer)
{
    float sum = 0.0f;
    for (int i = 0; i < pedometer->peakValue_count; i++) {
        sum += pedometer->peakValue_history[i];
    }
    return (sum / 10.0f);
}

// 计算峰值凸起的平均值
static float CalculateAvgProminence(volatile Pedometer_t* pedometer)
{
    float sum = 0.0f;
    for (int i = 0; i < pedometer->prominence_count; i++) {
        sum += pedometer->prominence_history[i];
    }
    return (sum / 10.0f);
}

static bool IsSwingMotion(float ratioDiff)
{
    static float ratioDiffHistory[6];
    static int index = 0;
    static int count = 0;  // 当前已存点数
    
    // 存入历史
    ratioDiffHistory[index] = ratioDiff;
    index = (index + 1) % 6;
    if (count < 6) {
        count++;
    }
    
    // 如果还没填满，不计步
    if (count < 6) {
        return true;  // 暂时认为是甩手
    }
    
    int largeDiffCount = 0;
    // 填满后正常判断
    for (int i = 0; i < 6; i++) {
        if (ratioDiffHistory[i] > 300) {
            largeDiffCount++;
        }
    }
    
    if (largeDiffCount >= 2) {
        return true; // 判定为甩手
    }
    
    return false;
}

// 返回值：
//  0: 数据收集阶段（历史已更新，但不计步）
// -1: 无效步（噪声，不计步）
//  0: 正常有效步（外部加1步）
//  n > 0: 需要一次性加 n 步（初始批量或补偿）
static int IsValidStep(volatile Pedometer_t* pedometer, uint32_t interval, float peakValue, 
                       float accSVM, float gyroSVM, float prominence, float newFreq)
{
    float SVMRatio = gyroSVM / accSVM;
    float ratioDiff = fabs(SVMRatio - pedometer->lastRatio);
    pedometer->lastRatio = SVMRatio;
    
    // 计算 accLowEnergy
    float accTrend = LowpassFilter(accSVM, pedometer->accTrend, 0.1f);
    float accLowEnergy = fabs(accTrend - pedometer->lastAccTrend);
    float accDelta = accTrend - pedometer->lastAccTrend;  // 去掉绝对值
    pedometer->last_AccSVM = accSVM;
    pedometer->lastAccTrend = accTrend;
    
    // 甩手检测
    if (IsSwingMotion(ratioDiff)) {
        return -1;
    }

    // 更新历史
    UpdateIntervalHistory(pedometer, interval);
    UpdateAccLowEnergyHistory(pedometer, accLowEnergy); 
    UpdateAccDeltaHistory(pedometer, accDelta);
    UpdateAccSVMHistory(pedometer, accSVM);
    UpdatePeakValueHistory(pedometer, peakValue);
    UpdateProminenceHistory(pedometer, prominence);
    
    // 如果历史数据不足，返回 0（收集阶段）
    if (pedometer->intervalCount < 10 || pedometer->accTrendCount < 10 || pedometer->accDelta_count < 10 || 
        pedometer->accSVM_count < 10 || pedometer->prominence_count < 10 || pedometer->peakValue_count < 10 ) {
        return 0;
    }
    
    // 计算特征值
    float intervalVariance = CalculateIntervalVariance(pedometer);
    float accLowEnergyAvg = CalculateAveAccLowEnergy(pedometer);
    float zcr = CalculateZeroCrossings(pedometer);
    float rms = CalculateAccSVM_RMS(pedometer);
    float peakValueAvg = CalculateAvgPeakValue(pedometer);
    float prominenceAvg = CalculateAvgProminence(pedometer);
    float input[6] = {intervalVariance, accLowEnergyAvg, peakValueAvg, prominenceAvg, zcr, rms};
//    printf("%.4f, %.4f, %.4f, %.4f, %.4f, %.4f\r\n", intervalVariance, accLowEnergyAvg, peakValueAvg, prominenceAvg, zcr, rms);
    int8_t is_Run = 0;
    int8_t res = 0;
    // 跑步状态检测
    if (intervalVariance < 18000.0f && accLowEnergyAvg > 0.05f && 
        peakValueAvg > 0.5f && rms > 1.25f) {
        is_Run = 1;
    }
    
    // 神经网络模型区分走路和挠痒痒
    uint8_t result = predict(input);
    
    // 运动状态切换与补偿
    switch (pedometer->MotionType) {
        case MOTION_NONE:
            // 第一次判断（初始化后的第一次）
            if (is_Run) {
                pedometer->MotionType = MOTION_RUNNING;
                pedometer->run_Miss_Count = 0;
                res = 10;
            } else if (result == 0) {
                pedometer->MotionType = MOTION_STATIC;
                res = 0;
            } else {
                pedometer->MotionType = MOTION_WALKING;
                res = 7;
            }
            break;
            
        case MOTION_RUNNING:
            if (is_Run) {
                pedometer->run_Miss_Count = 0;
                res = 1;
            } else {
                pedometer->run_Miss_Count++;
                res = 1;
                if (pedometer->run_Miss_Count >= 5) {
                    pedometer->MotionType = MOTION_NONE;
                    pedometer->run_Miss_Count = 0;
                    res = -1;
                }
            }
            break;
            
        case MOTION_WALKING:
            if (result == 1) {
                pedometer->walk_Miss_Count = 0;
                res = 1;
            } else {
                pedometer->walk_Miss_Count++;
                res = 1;
                if (pedometer->walk_Miss_Count >= 5) {
                    pedometer->MotionType = MOTION_NONE;
                    pedometer->walk_Miss_Count = 0;
                    res = -1;
                }
            }
            break;
            
        case MOTION_STATIC:
            if (result == 0) {
                pedometer->scratch_Miss_Count = 0;
                res = 0;
            } else {
                pedometer->scratch_Miss_Count++;
                res = 0;
                if (pedometer->scratch_Miss_Count >= 3) {
                    pedometer->MotionType = MOTION_NONE;
                    pedometer->scratch_Miss_Count = 0;
                    res = -1;
                }
            }
            break;
    }
    return res;

}

// test
uint32_t count_test;
// ========== 主更新函数 ==========
void Pedometer_Update(volatile Pedometer_t* pedometer, 
                      int16_t accX, int16_t accY, int16_t accZ,
                      float gyroSVM, uint32_t timestamp)
{
    
    // 超时检测
    if (pedometer->LastPeakTime > 0 && timestamp - pedometer->LastPeakTime > 5000) {
        Pedometer_Init(pedometer);  // 完全重置
        return;
    }
    // 1. 计算SVM
    float accSVM = SvmCompute(accX, accY, accZ);
    
    // 2. 峰值检测（加入陀螺仪验证）
    float peakValue = 0.0f, prominence = 0.0f;
    
    if (DetectPeak(pedometer, accSVM, &peakValue, &prominence, timestamp)) {
        uint32_t interval = 0;
        if(pedometer->LastPeakTime == 0){
            pedometer->LastPeakTime = timestamp;
            return;
        } else if (pedometer->LastPeakTime > 0) {
            interval = timestamp - pedometer->LastPeakTime;
            if (interval > MIN_PEAK_INTERVAL_MS && interval < 2000) {
                float instantFreq = 1000.0f / interval;
//                printf("interval:%u\r\n", interval);
                float newFreq = LowpassFilter(instantFreq, pedometer->StepFrequency, 0.1f);
                int result = IsValidStep(pedometer, interval, peakValue, accSVM, gyroSVM, prominence, newFreq);
                if (result > 0) {
//                    printf("steps:%u\r\n", count_test + result);
                    // 有效步（包括正常单步、初始批量、补偿步）
                    pedometer->TotalSteps += result;
                    user_TotalStep += result;
                    switch (pedometer->MotionType) {
                        case MOTION_WALKING:
                            pedometer->WalkingSteps = result;
                            break;
                        case MOTION_RUNNING:
                            pedometer->RunningSteps = result;
                            break;
                        default:
                            break;
                    }

                    // 更新状态参数
                    pedometer->StepFrequency = newFreq;
                    pedometer->LastPeakTime = timestamp;

                    // 派生指标计算
                    UpdateActiveTime(pedometer, timestamp);
                    CalculateDerivedMetrics(pedometer);
                 }else if(result == 0){
                    // 更新状态参数
                    pedometer->StepFrequency = newFreq;
                    pedometer->LastPeakTime = timestamp;
                 }else if(result == -1){
                     Pedometer_Init(pedometer);
                 }
            }
        }
    }
}

//========== 计步算法切换相关函数 ==========
void MPU6050_SwitchTo_SoftwareMode(volatile Pedometer_t* pedometer)
{
    if (current_mode == STEP_MODE_DMP) {
        // 1. 停止 DMP
        mpu_set_dmp_state(0);
        
        // 2. 读取 DMP 期间的步数
        uint32_t dmp_stepCount = MPU6050_Get_Step_Count();
        
        // 3. 同步到总步数
        user_TotalStep += dmp_stepCount;
        
        // 4.开启计步任务中断时钟
        TIM4_Start();

        current_mode = STEP_MODE_SOFTWARE;
    }
}

void MPU6050_SwitchTo_DMPMode(volatile Pedometer_t* pedometer)
{
    if (current_mode == STEP_MODE_SOFTWARE) {
        // 1.关闭计步任务中断时钟
        TIM4_Stop(); 
        
        // 1. DMP库初始化
       MPU6050_DMP_Step_Init();
        
        // 2. 清零 DMP 步数（开始新计数）
        dmp_set_pedometer_step_count(0);

        current_mode = STEP_MODE_DMP;
    }
}
