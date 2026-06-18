#ifndef NEURAL_NET_H
#define NEURAL_NET_H

#include "stm32f4xx.h"
#include "stm32f4xx_hal.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

#ifdef __cplusplus
extern "C" {
#endif

// 推理函数声明
int predict(float input[6]);

#ifdef __cplusplus
}
#endif

#endif // MODEL_H
