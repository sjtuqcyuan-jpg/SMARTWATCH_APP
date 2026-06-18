#ifndef _CALCULATOR_H__
#define _CALCULATOR_H__

#ifdef __cplusplus
extern "C" {
#endif

#include "lvgl/lvgl.h"
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include <math.h>


#define POSITION_ERROR -1
#define DIVISION_ERROR 0.1 
#define MODULO_DATATYPEERROR -0.1
#define ILLEGAL_DATATYPE 0.01

uint8_t is_Operator(char txt);
uint8_t is_Dot(char txt);
int8_t get_CurrentDigit_StartPostition(const char* text, uint8_t pos);
void sign_Conversion(lv_obj_t* textArea);
void backSpace(lv_obj_t* textArea);
void clear_Screen(lv_obj_t* textArea);
uint8_t get_OperatorPrecedence(char operator);
void infix_Convert_Postfix(lv_obj_t* textArea, char* postFix);
double calculate_PostFix(char* postFix);
void result_FormatConvert(double result, char* outPut);
uint8_t is_ValidExpression(lv_obj_t* textArea);
void writeNumber(lv_obj_t* textArea, char number);
void writeOperator(lv_obj_t* textArea, char operator);
#ifdef __cplusplus
}
#endif

#endif
