#include "HeartRateAlgorithm.h"

// ========== 基础参数 ==========
#define PI                      3.1415926f
#define HR_SAMPLE_RATE          100.0f      // 采样率 (Hz)
#define RR_BUFFER_SIZE          10          // RR间隔缓冲区大小

// ========== 滤波器参数 ==========
#define LPF_CUTOFF              4.0f        // 低通滤波器截止频率 (Hz)

// ========== 心率计算参数 ==========
#define RR_INTERVAL_MIN         500         // RR间隔最小值 (ms)
#define RR_INTERVAL_MAX         1500        // RR间隔最大值 (ms)
#define HR_MIN                  40          // 心率最小值 (bpm)
#define HR_MAX                  120         // 心率最大值 (bpm)

// ========== AGC参数预处理宏定义 ==========
#define PRECOLLECT_POINT_COUNT              200     // 预采集点数
#define PRECOLLECT_RETURN_IN_PROGRESS       1       // 预采集中返回标志
#define PRECOLLECT_RETURN_COMPLETE          0       // 预采集完成返回标志
#define PRECOLLECT_DIVISOR_BASE             0       // 除法基数（用于dcLevel计算）

// ========== AGC 配置参数宏定义 ==========
#define AGC_DC_LEVEL_FILTER_ALPHA          0.99f   // DC电平一阶低通滤波系数
#define AGC_DC_LEVEL_FILTER_BETA           0.01f   // DC电平一阶低通滤波系数 (1 - ALPHA)
#define AGC_LOW_PERFUSION_THRESHOLD        5.0f    // 低灌注幅值检测门限
#define AGC_DC_LEVEL_LOW_MIN               100     // 判定低灌注所需的最小DC电平
#define AGC_DC_LEVEL_LOW_MAX               4000    // 判定低灌注所需的最大DC电平
#define AGC_LOW_PERFUSION_ENTRY_CNT        50      // 进入低灌注模式的计数门限
#define AGC_LOW_PERFUSION_EXIT_CNT         0       // 退出低灌注模式的计数门限
#define AGC_MAX_LOW_PERFUSION_CNT          100     // 低灌注计数器最大值
#define AGC_LOW_PERFUSION_GAIN             8.0f    // 低灌注模式的目标增益
#define AGC_NORMAL_GAIN                    1.0f    // 正常模式的目标增益
#define AGC_GAIN_SMOOTHING_ALPHA           0.8f    // 增益平滑滤波系数 (当前增益权重)
#define AGC_GAIN_SMOOTHING_BETA            0.2f    // 增益平滑滤波系数 (目标增益权重)
#define AGC_GAIN_MAX                       8.0f    // 最大允许增益
#define AGC_GAIN_MIN                       1.0f    // 最小允许增益
#define AGC_INIT_VALUE_ZERO                0       // memset清零值
#define AGC_LOW_PERFUSION_MODE_ACTIVE      1       // 低灌注模式激活标志
#define AGC_LOW_PERFUSION_MODE_INACTIVE    0       // 低灌注模式未激活标志

// ========== 运动补偿参数宏定义 ==========
#define MOTION_COMP_INIT_VALUE_ZERO         0       // memset清零值
#define MOTION_COMP_COEFF_INIT              0.5f    // 初始运动补偿系数
#define MOTION_FREQUENCY_INIT               1.0f    // 初始运动频率
#define GRAVITY_ACCEL                       9.8f    // 重力加速度
#define MOTION_INTENSITY_MAX                49.0f   // 运动强度最大值
#define MOTION_ENERGY_SMOOTHING_ALPHA       0.95f   // 运动能量平滑系数(历史)
#define MOTION_ENERGY_SMOOTHING_BETA        0.05f   // 运动能量平滑系数(当前)
#define MOTION_ENERGY_STATIC_THRESH         0.5f    // 静态模式运动能量阈值
#define MOTION_ENERGY_WALKING_THRESH        1.5f    // 行走模式运动能量阈值
#define MOTION_COMP_COEFF_STATIC            0.2f    // 静态模式运动补偿系数
#define MOTION_COMP_COEFF_WALKING           0.5f    // 行走模式运动补偿系数
#define MOTION_COMP_COEFF_RUNNING           0.8f    // 跑步模式运动补偿系数
#define MOTION_HISTORY_SIZE                 50      // 运动历史缓冲区大小
#define MOTION_BUFFER_FILLED_FLAG           1       // 缓冲区已填满标志
#define MOTION_BUFFER_EMPTY_FLAG            0       // 缓冲区未填满标志
#define MOTION_FREQ_EST_INTERVAL            10      // 运动频率估计间隔(每N次更新一次)
#define MOTION_FREQ_CROSSING_THRESH         0.5f    // 过零检测阈值
#define MOTION_FREQ_CROSSING_FACTOR         2.0f    // 过零点转换为频率的因子
#define MOTION_FREQ_MAX                     3.0f    // 最大运动频率
#define MOTION_FREQ_MIN                     0.5f    // 最小运动频率
#define MOTION_ENERGY_MIN_FOR_COMP          0.2f    // 启用补偿的最小运动能量
#define MOTION_FREQ_LOW_LIMIT               0.5f    // 陷波器频率下限
#define MOTION_FREQ_HIGH_LIMIT              3.5f    // 陷波器频率上限
#define NOTCH_FILTER_ALPHA                  0.5f    // 陷波器alpha系数
#define NOTCH_FILTER_B0                     1.0f    // 陷波器b0系数
#define NOTCH_FILTER_B1_NEG                 2.0f    // 陷波器b1系数(配合cosW取负)
#define NOTCH_FILTER_B2                     1.0f    // 陷波器b2系数
#define MOTION_WEIGHT_MAX                   0.8f    // 补偿权重最大值
#define COMPENSATION_WEIGHT_FACTOR          1.0f    // 补偿权重计算因子
#define MOTION_FACTOR_BASE                  1.0f    // 运动因子基数
#define MOTION_FACTOR_ENERGY_COEFF          0.5f    // 运动因子能量系数
#define MOTION_FACTOR_MAX                   2.0f    // 运动因子最大值
#define INDEX_INCREMENT_STEP                1       // 索引递增步长
#define INDEX_DECREMENT_STEP                1       // 索引递减步长
#define MOTION_HISTORY_START_IDX            1       // 历史缓冲区起始索引
#define TWO_PI                              2.0f    // 2倍圆周率

// ========== 低通滤波参数宏定义 ==========
#define CALC_ALPHA_FC_MIN                   0       // 截止频率最小值
#define CALC_ALPHA_FS_MIN                   0       // 采样频率最小值
#define CALC_ALPHA_RETURN_ZERO              0       // 参数无效时的返回值
#define CALC_ALPHA_OMEGA_MAX_THRESH         5.0f    // omega最大值阈值
#define CALC_ALPHA_OMEGA_MAX_RETURN         0.99f   // omega过大时的返回值
#define CALC_ALPHA_OMEGA_MIN_THRESH         1e-6f   // omega最小值阈值
#define CALC_ALPHA_OMEGA_MIN_RETURN_OMEGA   0       // omega过小时的返回值基数
#define CALC_ALPHA_ONE                      1.0f    // 常数1
#define CALC_ALPHA_TWO                      2.0f    // 常数2
#define CALC_ALPHA_EXP_BASE                 1.0f    // expf计算基数
#define LOWBANDPASS_INIT_VALUE_ZERO         0       // memset清零值
#define LOWBANDPASS_WARMUP_COUNT_MAX        50      // 预热最大点数
#define LOWBANDPASS_WARMUP_RETURN_INPUT     0       // 预热阶段返回原始信号
#define LOWBANDPASS_LP_FILTER_ALPHA_COEFF   1.0f    // 低通滤波alpha系数中的1
#define LOWBANDPASS_LP_FILTER_BETA_COEFF    1.0f    // 低通滤波(1-alpha)系数中的1

// ========== 心率计算参数宏定义 ==========
#define HR_CALC_MIN_RR_COUNT                2       // 最少RR间隔数量
#define HR_CALC_RETURN_ZERO                 0       // 无效时返回值
#define HR_CALC_MEDIAN_DIVISOR              2       // 中位数索引除数
#define HR_CALC_HR_CONVERT_MULTIPLIER       60000   // 心率转换倍数(毫秒转分钟)
#define HR_CALC_HR_CONVERT_CONDITION        0       // 心率转换条件判断值
#define HR_CALC_HR_CONVERT_DEFAULT          0       // 心率转换默认值
#define ONE                                 1       // 数字1
#define ZERO                                0       // 数字0
#define MEDIAN_FILTER_SIZE                  5       // 中值滤波器大小
#define IDX_0                               0       // 索引0
#define IDX_1                               1       // 索引1
#define IDX_2                               2       // 索引2
#define IDX_3                               3       // 索引3
#define IDX_4                               4       // 索引4

// ========== 静态函数声明 ==========
static uint8_t HR_PreCollect(volatile Advanced_HR_Monitor_t *hr, volatile AGC_Controller_t *agc, uint16_t raw, float *acRaw);
static void AGC_Init(volatile AGC_Controller_t *agc);
static void AGC_Update(volatile AGC_Controller_t *agc, uint16_t raw, float *acOut);
//static void MotionComp_Init(volatile MotionCompensation_t *mc);
//static void MotionComp_UpdateAccel(volatile MotionCompensation_t *mc, float ax, float ay, float az);
//static float MotionComp_Compensate(volatile MotionCompensation_t *mc, float ppgSignal);
static float CalcAlpha(float fc, float fs);
static void lowBandpass_Init(volatile BandpassFilter_t *f);
static float lowBandpass_Update(volatile BandpassFilter_t *f, float input, float fs);
static uint16_t CalculateHeartRate(volatile Advanced_HR_Monitor_t *hr);
static uint8_t MedianFilter5(volatile uint8_t *arr);

// ====== AGC 参数预采集======
static uint8_t HR_PreCollect(volatile Advanced_HR_Monitor_t *hr, volatile AGC_Controller_t *agc, uint16_t raw, float *acRaw) {

    if(agc->preCollectCount < PRECOLLECT_POINT_COUNT) {
        agc->preCollectSum += raw;
        agc->preCollectCount++;
        agc->dcLevel = agc->preCollectSum / agc->preCollectCount;
        *acRaw = raw - agc->dcLevel;
    }
    
    if(agc->preCollectCount < PRECOLLECT_POINT_COUNT){
        return PRECOLLECT_RETURN_IN_PROGRESS;
    }
    return PRECOLLECT_RETURN_COMPLETE;
}

// ========== 自动增益控制 ==========
static void AGC_Init(volatile AGC_Controller_t *agc)
{
    memset((void*)agc, AGC_INIT_VALUE_ZERO, sizeof(AGC_Controller_t));
    agc->gain = AGC_NORMAL_GAIN;
    agc->targetGain = AGC_NORMAL_GAIN;
}

static void AGC_Update(volatile AGC_Controller_t *agc, uint16_t raw, float *acOut)
{
    // DC电平更新 (一阶低通滤波)
    agc->dcLevel = AGC_DC_LEVEL_FILTER_ALPHA * agc->dcLevel 
                   + AGC_DC_LEVEL_FILTER_BETA * raw;
    
    float acRaw = (raw - agc->dcLevel);
    float acAmplitude = fabsf(acRaw);

    // 低灌注检测
    if (acAmplitude < AGC_LOW_PERFUSION_THRESHOLD 
        && agc->dcLevel > AGC_DC_LEVEL_LOW_MIN 
        && agc->dcLevel < AGC_DC_LEVEL_LOW_MAX) 
    {
        if (agc->lowPerfusionCnt < AGC_MAX_LOW_PERFUSION_CNT) 
        {
            agc->lowPerfusionCnt++;
        }
        
        if (agc->lowPerfusionCnt >= AGC_LOW_PERFUSION_ENTRY_CNT 
            && !agc->lowPerfusionMode) 
        {
            agc->lowPerfusionMode = AGC_LOW_PERFUSION_MODE_ACTIVE;
            agc->targetGain = AGC_LOW_PERFUSION_GAIN;
        }
    } 
    else 
    {
        if (agc->lowPerfusionCnt > AGC_LOW_PERFUSION_EXIT_CNT) 
        {
            agc->lowPerfusionCnt--;
        }
        
        if (agc->lowPerfusionCnt == AGC_LOW_PERFUSION_EXIT_CNT 
            && agc->lowPerfusionMode) 
        {
            agc->lowPerfusionMode = AGC_LOW_PERFUSION_MODE_INACTIVE;
            agc->targetGain = AGC_NORMAL_GAIN;
        }
    }
    
    // 平滑增益调整 (一阶低通滤波)
    agc->gain = agc->gain * AGC_GAIN_SMOOTHING_ALPHA 
                + agc->targetGain * AGC_GAIN_SMOOTHING_BETA;
    
    // 增益限幅
    if (agc->gain > AGC_GAIN_MAX) 
    {
        agc->gain = AGC_GAIN_MAX;
    }
    if (agc->gain < AGC_GAIN_MIN) 
    {
        agc->gain = AGC_GAIN_MIN;
    }
    
    *acOut = acRaw * agc->gain;
    
    return;
}

//// ========== 运动补偿 ==========
//static void MotionComp_Init(volatile MotionCompensation_t *mc)
//{
//    memset((void*)mc, MOTION_COMP_INIT_VALUE_ZERO, sizeof(MotionCompensation_t));
//    mc->motionCompCoeff = MOTION_COMP_COEFF_INIT;
//    mc->motionFrequency = MOTION_FREQUENCY_INIT;
//}

//static void MotionComp_UpdateAccel(volatile MotionCompensation_t *mc, float ax, float ay, float az)
//{
//    float totalAccel = sqrtf(ax*ax + ay*ay + az*az);
//    mc->motionIntensity = fabsf(totalAccel - 9.8f);
//    if(mc->motionIntensity > 49.0f) mc->motionIntensity = 49.0f;
//    
//    // 运动能量平滑
//    mc->motionEnergy = mc->motionEnergy * 0.95f + mc->motionIntensity * 0.05f;
//    
//    // 运动类型判断
//    if(mc->motionEnergy < 0.5f) {
//        mc->motionType = HR_MOTION_STATIC;
//        mc->motionCompCoeff = 0.2f;
//    } else if(mc->motionEnergy < 1.5f) {
//        mc->motionType = HR_MOTION_WALKING;
//        mc->motionCompCoeff = 0.5f;
//    } else {
//        mc->motionType = HR_MOTION_RUNNING;
//        mc->motionCompCoeff = 0.8f;
//    }
//    // 更新运动历史
//    mc->motionHistory[mc->motionIdx] = mc->motionIntensity;
//    mc->motionIdx = (mc->motionIdx + 1) % 50;
//    
//    // 检测是否已填满
//    if(!mc->bufferFilled && mc->motionIdx == 0) {
//        mc->bufferFilled = 1;  // 循环一圈，已满50个有效数据点
//    }
//    
//    // 运动频率估计（每10次更新一次）
//    static uint8_t calcCounter = 0;
//    calcCounter++;
//    if(calcCounter >= 10 && mc->motionEnergy > 0.5f && mc->bufferFilled) {
//        calcCounter = 0;
//        float crossings = 0;
//        for(int i = 1; i < 50; i++) {
//            int idxPrev = (mc->motionIdx - i + 50) % 50;
//            int idxCurr = (mc->motionIdx - i - 1 + 50) % 50;
//            float prev = mc->motionHistory[idxPrev];
//            float curr = mc->motionHistory[idxCurr];
//            if((prev - 0.5f) * (curr - 0.5f) < 0) crossings++;
//        }
//        float windowTime = 50.0f / HR_SAMPLE_RATE;
//        mc->motionFrequency = crossings / (2.0f * windowTime);
//        if(mc->motionFrequency > 3.0f) mc->motionFrequency = 3.0f;
//        if(mc->motionFrequency < 0.5f) mc->motionFrequency = 0.5f;
//    }
//}

//static float MotionComp_Compensate(volatile MotionCompensation_t *mc, float ppgSignal)
//{
//    if(mc->motionEnergy < 0.2f) return ppgSignal;
//    if(mc->motionFrequency > 0.5f && mc->motionFrequency < 3.5f) {
//        float w = 2.0f * PI * mc->motionFrequency / HR_SAMPLE_RATE;
//        float alpha = 0.5f;
//        float cosW = cosf(w);
//        
//        float b0 = 1.0f;
//        float b1 = -2.0f * cosW;
//        float b2 = 1.0f;
//        float a1 = -2.0f * alpha * cosW;
//        float a2 = alpha * alpha;
//        
//        // 陷波滤波
//        float y = b0 * ppgSignal + b1 * mc->notchX1 + b2 * mc->notchX2
//                - a1 * mc->notchY1 - a2 * mc->notchY2;
//        
//        mc->notchX2 = mc->notchX1;
//        mc->notchX1 = ppgSignal;
//        mc->notchY2 = mc->notchY1;
//        mc->notchY1 = y;
//        
//        float compensationWeight = mc->motionCompCoeff * mc->motionEnergy;
//        if(compensationWeight > 0.8f) compensationWeight = 0.8f;
//        
//        return ppgSignal * (1.0f - compensationWeight) + y * compensationWeight;
//    }
//    
//    return ppgSignal;
//}

// ========== 低通滤波器 ==========
static float CalcAlpha(float fc, float fs)
{
    if(fc <= CALC_ALPHA_FC_MIN || fs <= CALC_ALPHA_FS_MIN) 
        return CALC_ALPHA_RETURN_ZERO;
    
    float omega = CALC_ALPHA_TWO * PI * fc / fs;
    
    if(omega > CALC_ALPHA_OMEGA_MAX_THRESH) 
        return CALC_ALPHA_OMEGA_MAX_RETURN;
    if(omega < CALC_ALPHA_OMEGA_MIN_THRESH) 
        return omega;
    
    return CALC_ALPHA_ONE - expf(-omega);
}

static void lowBandpass_Init(volatile BandpassFilter_t *f)
{
    memset((void*)f, LOWBANDPASS_INIT_VALUE_ZERO, sizeof(BandpassFilter_t));
}

static float lowBandpass_Update(volatile BandpassFilter_t *f, float input, float fs)
{
    float alphaLp = CalcAlpha(LPF_CUTOFF, fs);
    
    // 预热阶段：用前 N 个点训练滤波器，但不输出结果
    static uint16_t warmupCount = LOWBANDPASS_INIT_VALUE_ZERO;
    if(warmupCount < LOWBANDPASS_WARMUP_COUNT_MAX) {
        float lp = alphaLp * input + (CALC_ALPHA_ONE - alphaLp) * f->lpOutput;
        f->lpOutput = lp;
        warmupCount = warmupCount + CALC_ALPHA_ONE;
        return input + LOWBANDPASS_WARMUP_RETURN_INPUT;
    }
    
    // 一阶低通滤波
    float lp = alphaLp * input + (CALC_ALPHA_ONE - alphaLp) * f->lpOutput;
    f->lpOutput = lp;
    return lp;
}

// ========== 心率计算 ==========
static uint16_t CalculateHeartRate(volatile Advanced_HR_Monitor_t *hr)
{
    if(hr->rrCount < HR_CALC_MIN_RR_COUNT) return 0;
    
    // 复制并排序
    uint32_t intervals[RR_BUFFER_SIZE];
    for(int i = 0; i < hr->rrCount; i++) {
        intervals[i] = hr->rrIntervals[i];
    }
    
    for(int i = 0; i < hr->rrCount - 1; i++) {
        for(int j = 0; j < hr->rrCount - i - 1; j++) {
            if(intervals[j] > intervals[j + 1]) {
                uint32_t t = intervals[j];
                intervals[j] = intervals[j + 1];
                intervals[j + 1] = t;
            }
        }
    }
    
    // ===== 新增：截尾均值 =====
    // 去掉最大和最小的各20%，取剩余的平均值
    uint32_t sum = 0;
    int count = 0;
    int start = hr->rrCount / 5;  // 去掉前20%
    int end = hr->rrCount - hr->rrCount / 5;  // 去掉后20%
    
    for (int i = start; i < end; i++) {
        sum += intervals[i];
        count++;
    }
    
    uint32_t median = (count > 0) ? (sum / count) : intervals[hr->rrCount / 2];
    return (median > 0) ? (60000 / median) : 0;
}

static uint8_t MedianFilter5(volatile uint8_t *arr)
{
    // 使用排序网络求5个数的中位数
    uint8_t a = arr[IDX_0], b = arr[IDX_1], c = arr[IDX_2], d = arr[IDX_3], e = arr[IDX_4];
    
    // 排序网络
    if(a > b) { uint8_t t = a; a = b; b = t; }
    if(c > d) { uint8_t t = c; c = d; d = t; }
    if(a > c) { uint8_t t = a; a = c; c = t; }
    if(b > d) { uint8_t t = b; b = d; d = t; }
    if(b > c) { uint8_t t = b; b = c; c = t; }
    if(d > e) { uint8_t t = d; d = e; e = t; }
    if(c > d) { uint8_t t = c; c = d; d = t; }
    if(b > c) { uint8_t t = b; b = c; c = t; }
    
    return c;
}


// ========== 公共API实现 ==========
void Advanced_HR_LowBandpass_Init(volatile Advanced_HR_Monitor_t *hr)
{
    memset((void*)hr, 0, sizeof(Advanced_HR_Monitor_t));
   
    hr->valley = 9999.0f;
    hr->rise_threshold = 5.0f;
    AGC_Init(&hr->agc);
//    MotionComp_Init(&hr->motionComp);
    lowBandpass_Init(&hr->filter);
}

// ========== 信号质量评估 ==========
static uint8_t HR_EvaluateSignalQuality(volatile Advanced_HR_Monitor_t *hr, uint16_t raw)
{
    static float rawBuffer[100];
    static uint8_t bufIdx = 0;
    static uint8_t evalCounter = 0;
    
    rawBuffer[bufIdx] = raw;
    bufIdx = (bufIdx + 1) % 100;
    evalCounter++;
    
    // 每100个点评估一次信号质量
    if (evalCounter >= 100) {
        evalCounter = 0;
        
        // 分析100个原始点
        float sum = 0;
        float maxVal = 0;
        float minVal = 4096;
        
        for (int i = 0; i < 100; i++) {
            sum += rawBuffer[i];
            if (rawBuffer[i] > maxVal) maxVal = rawBuffer[i];
            if (rawBuffer[i] < minVal) minVal = rawBuffer[i];
        }
        
        float mean = sum / 100.0f;
        float amplitude = maxVal - minVal;
        
        // 计算方差
        float variance = 0;
        for (int i = 0; i < 100; i++) {
            float diff = rawBuffer[i] - mean;
            variance += diff * diff;
        }
        variance /= 100.0f;
        // 核心判断：有效信号的特征
        if (amplitude < 10.0f ||          // 幅度太小（桌面）
            amplitude > 1000.0f ||        // 幅度太大（异常）
            variance < 30.0f) {     // 方差太小（直流噪声）
            hr->invalidSignalCount++;
            if(hr->invalidSignalCount >= 5){
                Advanced_HR_LowBandpass_Init(hr);
            }
            return 0;  // 信号无效
        } else {
            hr->signalValid = 1;
            return 1;  // 信号有效
        }
    }
    // 未到评估周期，返回当前状态
    return hr->signalValid;
}

// ========== 心率稳定性判断 ==========
static uint8_t HR_IsStable(volatile Advanced_HR_Monitor_t *hr)
{
    if (hr->hrCount < 8) {
        return 0;
    }
    
    // 计算最近10个心率值的均值
    uint32_t sum = 0;
    for (int i = 0; i < 8; i++) {
        int idx = (hr->hrWriteIdx - 1 - i + 8) % 8;
        sum += hr->hrHistory[idx];
    }
    uint32_t mean = sum / 8;
    
    // 计算方差
    uint32_t variance = 0;
    for (int i = 0; i < 8; i++) {
        int idx = (hr->hrWriteIdx - 1 - i + 8) % 8;
        int diff = (int)hr->hrHistory[idx] - (int)mean;
        variance += diff * diff;
    }
    variance /= 8;
    
    float cv = sqrtf(variance) / mean;
//    printf("CV:%.2f\r\n", cv);
    return (cv <= 0.04f) ? 1 : 0;
}

void Advanced_HR_LowBandpass_Update(volatile Advanced_HR_Monitor_t *hr,
                                   uint16_t raw,
                                   float accelX, float accelY, float accelZ,
                                   uint32_t nowMs)
{
    if (!HR_EvaluateSignalQuality(hr, raw)) {
        return;  // 信号无效，不处理
    }
    // 1. 信号有效性检查&预处理
    if(raw < 100 || raw > 4090) {
        return;
    }

    float acRaw = 0.0f;
    if(HR_PreCollect(hr, &hr->agc, raw, &acRaw)){
        return;
    }
    // 2. 自动增益控制&预处理
    AGC_Update(&hr->agc, raw, &acRaw);
//    // 3. 运动补偿
//    MotionComp_UpdateAccel(&hr->motionComp, accelX, accelY, accelZ);
//    float acCompensated = MotionComp_Compensate(&hr->motionComp, acRaw);
//    hr->compensatedSignal = acCompensated;
//    // 4. 更新运动状态
//    hr->motionState = hr->motionComp.motionType;
    
    // 5. 带通滤波
    float ac = acRaw;
    hr->filtered = lowBandpass_Update(&hr->filter, ac, HR_SAMPLE_RATE);
    // 5. 尖峰滤波
    float delta = hr->filtered - hr->last_filtered;
    if(fabsf(delta) > 100.0f) {  // 单次变化超过100认为是尖峰
        hr->filtered = hr->last_filtered;  // 保持上一值
    }
    hr->last_filtered = hr->filtered;
    
    // 6. 寻波谷
    switch(hr->peakState) {
        case 0:  // 找波谷
        {
//            if (hr->valley_locked && (nowMs - hr->lastValleyTime) < 400) {
//                // 锁定中，等待
//                return;
//            }
            if(hr->filtered < hr->valley){
                hr->valley = hr->filtered;
            }

            if(hr->filtered > hr->valley + hr->rise_threshold) {
                float currentAmplitude = fabsf(hr->filtered - hr->valley);
                hr->signalAmplitude = hr->signalAmplitude * 0.9f + currentAmplitude * 0.1f;
                hr->rise_threshold = hr->signalAmplitude * 0.25f; // 原值0.25f
                if(!hr->valley_locked){
                    hr->lastValleyTime = nowMs;
                    hr->lastStateChange = nowMs;
                    hr->last_valley_value = hr->valley;
                    hr->valley_locked = 1;
                    hr->peakState = 1;
                    return;
                }
                
                // ===== 波谷确认！这里计算心率 =====
                    if(hr->lastValleyTime != 0) {
                        uint32_t interval = nowMs - hr->lastValleyTime;
                        if(interval >= RR_INTERVAL_MIN && interval <= RR_INTERVAL_MAX) {
                            hr->rrIntervals[hr->rrWriteIdx] = interval;
                            hr->rrWriteIdx = (hr->rrWriteIdx + 1) % RR_BUFFER_SIZE;
                            if (hr->rrCount < RR_BUFFER_SIZE) {
                                hr->rrCount++;
                            }
                            
                            // 计算心率
                            uint16_t rawHr = CalculateHeartRate(hr);
                            if(rawHr >= HR_MIN && rawHr <= HR_MAX) {
                                int maxDiff = (hr->motionState == HR_MOTION_RUNNING) ? 30 : 10;
                                int diff = (int)rawHr - (int)hr->lastHeartRate;
                                if(abs(diff) <= maxDiff || hr->lastHeartRate == 0) {
                                    hr->lastHeartRate = rawHr;
                                    hr->hrHistory[hr->hrWriteIdx] = (uint8_t)rawHr;
                                    hr->hrWriteIdx = (hr->hrWriteIdx + 1) % 8;
                                    if (hr->hrCount < 8) {
                                        hr->hrCount++;
                                    }
                                    if (HR_IsStable(hr)) {
                                        // 稳定，更新显示心率
                                        hr->heartRate = MedianFilter5(hr->hrHistory);
                                    }
                                }
                            }
                        }
                    }
                    hr->lastValleyTime = nowMs;
                    hr->lastStateChange = nowMs;
                    hr->peakState = 1;
                    hr->last_valley_value = hr->valley;
                }
                break;
            }
   
        case 1:
        {        // 等待回落
            float fall_threshold = hr->rise_threshold * 0.25f;  // 原值0.5f
            if(hr->filtered < hr->last_valley_value + fall_threshold) {
                hr->peakState = 0;  // 回落完成，重新找波谷
                hr->valley = hr->filtered;
            }
            if(nowMs - hr->lastStateChange > 2000) {
                hr->peakState = 0;
                hr->valley = hr->filtered;
            }
            break;
        }
    }
}
