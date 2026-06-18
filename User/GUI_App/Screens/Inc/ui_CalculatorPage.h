#ifndef _CALCULATOR_UI_H
#define _CALCULATOR_UI_H

#ifdef __cplusplus
extern "C" {
#endif

#include "../../ui.h"
#include "../../../Func/Inc/Calculator.h"

// ==================== 外部变量声明 ====================
extern const page CalculatorPage;

// ==================== 函数声明 ====================
void ui_CalculatorPage_screen_init(void);
void ui_CalculatorPage_screen_deinit(void);

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif
