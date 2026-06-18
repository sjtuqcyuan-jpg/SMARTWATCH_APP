#include "../Inc/Calculator.h"

#define MIN_NUMBER 1e-10 

uint8_t is_Operator(char txt){
    return (txt == '/' || txt == '*' || txt == '-' || txt == '+' || txt == '%');
}

uint8_t is_Dot(char txt){
    return (txt == '.');
}

int8_t get_CurrentDigit_StartPostition(const char* text, uint8_t pos){
    uint8_t len = strlen(text);
    if(pos > len){
        return POSITION_ERROR;
    }
    
    if(pos == 0){
        return pos;
    }
    // 起始位置为右括号，返回左括号位置(负数)
    if(text[pos] == ')'){
        uint8_t bracket_Count = 1;
        for(int8_t i = pos - 1; i >= 0; --i){
            if(text[i] == ')'){
                bracket_Count++;
            }else if(text[i] == '('){
                bracket_Count--;
            }
            if(bracket_Count == 0){
                return i;
            }
        }
      // 非负数
    }else if(isdigit(text[pos])){
        for(int j = pos - 1; j >= 0; --j){
            if(is_Operator(text[j])){
                return j + 1;
            }
        }
    }
        
    return POSITION_ERROR;
}

void sign_Conversion(lv_obj_t* textArea){
    const char* text = lv_textarea_get_text(textArea);
    uint8_t len = strlen(text);
    char newText[128] = {0};
    int8_t pos;
    // 若离光标最近的不是数字或者右括号，则无法进行转换
    if(!(isdigit(text[len - 1]) || text[len - 1] == ')') || len == 0){
        return;
    }
    // 显示区域为数字
    pos = get_CurrentDigit_StartPostition(text, len - 1);
    // 产生未知错误， 用于debug
    if(pos == POSITION_ERROR){
        lv_textarea_set_text(textArea, "ERROR");
        return;
    }
    if(text[pos] == '0' && text[pos + 1] == '\0'){
        return;
    }
    // 仅有一个数字
    if(pos == 0){
        // 负数转为正数
        if(text[pos] == '('){
            strncpy(newText, text + 2, len - 3);
            newText[len - 3] = '\0';
        // 非负数转为负数
        }else if(isdigit(text[pos])){
            char temp_Pos0[30] = {0};
            strcat(newText, "(-");
            strncpy(temp_Pos0, text, len);
            temp_Pos0[len] = '\0';
            strcat(newText, temp_Pos0);
            strcat(newText, ")");
        }
    }
    
    if(pos >= 1){
        // 负数转为正数
        if(text[pos] == '('){
            strncpy(newText, text, pos);
            newText[pos] = '\0';
            strcat(newText, text + pos + 2);
            newText[len - 3] = '\0';
        // 非负数转为负数
        }else if(isdigit(text[pos])){
            char temp[30] = {0};
            strncpy(newText, text, pos);
            newText[pos] = '\0';
            strcat(newText, "(-");
            strncpy(temp, text + pos, len - pos);
            temp[len - pos] = '\0';
            strcat(newText, temp);
            strcat(newText, ")");
        }
    }
    lv_textarea_set_text(textArea, (const char*)newText);
    return;
}

void backSpace(lv_obj_t* textArea){
    const char* text = lv_textarea_get_text(textArea);
    uint8_t len = strlen(text);
    char newText[128] = {0};
    uint8_t backSpace_EndPos = 0;
    // 小于等于1个字符直接显示"0"
    if(len <= 1){
        lv_textarea_set_text(textArea, "0");
    }
    // 如果是右括号，删除整个括号极其内容
    if(text[len - 1] == ')'){
        uint8_t bracket_Count = 1;
        for(int8_t i = len - 2; i >= 0; --i){
            if(text[i] == '('){
                bracket_Count--;
            }else if(text[i] == ')'){
                bracket_Count++;
            }
            if(bracket_Count == 0){
                backSpace_EndPos = i;
                break;
            }
        }
        strncpy(newText, text, backSpace_EndPos);
        newText[backSpace_EndPos] = '\0';
    }else{
        // 如果是数字、运算符或者点都删除一个字符
        strncpy(newText, text, len - 1);
        newText[len - 1] = '\0';
    }
    
    lv_textarea_set_text(textArea, newText);
    return;
}

void clear_Screen(lv_obj_t* textArea){
    lv_textarea_set_text(textArea, "0");
}

uint8_t get_OperatorPrecedence(char operator){
    switch(operator){
        case '+':
        case '-':
            return 1;
        case '*':
        case '/':
        case '%':
            return 2;
        default:
            return 0;
    }
}

void infix_Convert_Postfix(lv_obj_t* textArea, char* postFix){
    const char* text = lv_textarea_get_text(textArea);
    uint8_t len = strlen(text);
    char operatorStack[128] = {0};
    uint8_t j = 0;
    int8_t top = -1;
    uint8_t i = 0;
    
    if(!(isdigit(text[len - 1]) || text[len - 1] == ')')){
        return;
    }
    
    while(i < len){
        // 处理数字和小数点
        if(isdigit(text[i]) || is_Dot(text[i])){
            while(i < len && (isdigit(text[i]) || is_Dot(text[i]))){
                postFix[j++] = text[i++];
            }
            postFix[j++] = ' ';  // 添加分隔符
        }
        // 处理运算符
        else if(is_Operator(text[i])){
            while(top >= 0 && get_OperatorPrecedence(operatorStack[top]) >= get_OperatorPrecedence(text[i])){
                postFix[j++] = operatorStack[top--];
                postFix[j++] = ' ';
            }
            operatorStack[++top] = text[i];
            i++;
        }
        // 处理括号（负数转换产生的括号）
        else if(text[i] == '('){
            i += 2;  // 跳过 '(' 和 '-'
            postFix[j++] = '~';
            postFix[j++] = ' ';  // 负数标记后加空格
            // 处理括号内的数字
            while(i < len && text[i] != ')'){
                if(isdigit(text[i]) || is_Dot(text[i])){
                    while(i < len && text[i] != ')' && (isdigit(text[i]) || is_Dot(text[i]))){
                        postFix[j++] = text[i++];
                    }
                    postFix[j++] = ' ';
                }else{
                    postFix[j++] = text[i++];
                }
            }
            i++;  // 跳过 ')'
        }
        // 其他字符（正常情况下不会进入）
        else{
            i++;
        }
    }
    
    // 弹出栈中剩余运算符
    while(top >= 0){
        postFix[j++] = operatorStack[top--];
        postFix[j++] = ' ';
    }
    postFix[j] = '\0';
}

double calculate_PostFix(char* postFix){
    double numberStack[64] = {0};
    int8_t top = -1;
    uint8_t i = 0;
    char token[64] = {0};
    
    while(postFix[i] != '\0'){
        // 跳过空格
        if(postFix[i] == ' '){
            i++;
            continue;
        }
        
        // 处理负数标记
        if(postFix[i] == '~'){
            i++;  // 跳过 '~'
            // 跳过可能的空格
            while(postFix[i] == ' ') i++;
            // 读取数字
            uint8_t tokenIndex = 0;
            while(postFix[i] != ' ' && postFix[i] != '\0'){
                token[tokenIndex++] = postFix[i++];
            }
            token[tokenIndex] = '\0';
            numberStack[++top] = -atof(token);
            continue;
        }
        
        // 处理数字
        if(isdigit(postFix[i]) || postFix[i] == '.'){
            uint8_t tokenIndex = 0;
            while(postFix[i] != ' ' && postFix[i] != '\0'){
                token[tokenIndex++] = postFix[i++];
            }
            token[tokenIndex] = '\0';
            numberStack[++top] = atof(token);
            continue;
        }
        
        // 处理运算符
        if(is_Operator(postFix[i])){
            if(top < 1){
                return ILLEGAL_DATATYPE;
            }
            double second = numberStack[top--];
            double first = numberStack[top--];
            double result = 0;
            
            switch(postFix[i]){
                case '+': result = first + second; break;
                case '-': result = first - second; break;
                case '*': result = first * second; break;
                case '/': 
                    if(fabs(second) < MIN_NUMBER) return DIVISION_ERROR;
                    result = first / second; 
                    break;
                case '%':
                    if(fabs(second) < MIN_NUMBER) return DIVISION_ERROR;
                    result = fmod(first, second);
                    break;
                default: return ILLEGAL_DATATYPE;
            }
            numberStack[++top] = result;
        }
        i++;
    }
    
    return (top == 0) ? numberStack[top] : ILLEGAL_DATATYPE;
}

void result_FormatConvert(double result, char* outPut){
    if(isnan(result) || isinf(result)){
        strcpy(outPut, "UNDEFINED");
    }
    if(fabs(result - (int)result) < MIN_NUMBER){
        sprintf(outPut, "%d", (int)result);
    }else{
        sprintf(outPut, "%.10g", result);
    }
}

/**
 * @brief 检查表达式是否有效
 * @param textArea 文本框对象
 * @return 1=有效, 0=无效
 */
uint8_t is_ValidExpression(lv_obj_t* textArea){
    const char* text = lv_textarea_get_text(textArea);
    uint8_t len = strlen(text);
    int8_t bracket_Count = 0;
    
    // 空表达式：无效
    if(len == 0){
        return 0;
    }
    
    // 单个字符：必须是数字
    if(len == 1){
        return isdigit(text[0]) ? 1 : 0;
    }
    
    // 检查开头和结尾
    char firstChar = text[0];
    char lastChar = text[len - 1];
    
    // 开头必须是数字、负号、或左括号
    if(!(isdigit(firstChar) || firstChar == '(')){
        return 0;
    }
    
    // 结尾必须是数字或右括号
    if(!(isdigit(lastChar) || lastChar == ')')){
        return 0;
    }
    
    // 括号匹配检查
    for(uint8_t i = 0; i < len; ++i){
        if(text[i] == '('){
            bracket_Count++;
        }else if(text[i] == ')'){
            bracket_Count--;
        }
        
        // 右括号多于左括号：无效
        if(bracket_Count < 0){
            return 0;
        }
    }
    
    // 左括号和右括号数量不匹配：无效
    if(bracket_Count != 0){
        return 0;
    }
    
    return 1;
}

/**
 * @brief 检查是否可以写入数字，并返回操作类型
 * @param textArea 文本框对象
 * @param number 要写入的数字字符 ('0'-'9')
 * @return 0=不操作, 1=追加, 2=替换(清空"0"后写入)
 */
static uint8_t writeNumberCheck(lv_obj_t* textArea, char number){
    const char* text = lv_textarea_get_text(textArea);
    uint8_t len = strlen(text);
    
    // 空屏幕：直接设置（相当于替换）
    if(len == 0){
        return 2;
    }
    
    // 规则1：屏幕只显示 "0"，再写入 "0" → 不操作
    if(len == 1 && text[0] == '0' && number == '0'){
        return 0;  // 不操作
    }
    
    // 规则2：屏幕只显示 "0"，写入非 "0" 数字 → 替换
    if(len == 1 && text[0] == '0' && number != '0'){
        return 2;  // 替换
    }
    
    // 规则3：其他情况 → 追加
    return 1;  // 追加
}

void writeNumber(lv_obj_t* textArea, char number){
    
    uint8_t action = writeNumberCheck(textArea, number);
    char str[2] = {number, '\0'};
    
    if(action == 1){
        // 追加
        // 追加：构造字符串        
        lv_textarea_add_text(textArea, str);
    }
    else if(action == 2){
        lv_textarea_set_text(textArea, str);
    }
    // action == 0 时不操作
}

/**
 * @brief 检查是否可以写入运算符（包括 + - * / % 和 .）
 * @param textArea 文本框对象
 * @param operator 要写入的运算符 (+, -, *, /, %, .)
 * @return 
 */
void writeOperator(lv_obj_t* textArea, char operator){
    const char* text = lv_textarea_get_text(textArea);
    uint8_t len = strlen(text);
    char str[2] = {operator, '\0'};
    // 空屏幕：任何运算符都不能写入（包括 -，因为 - 现在只作减法）
    if(len == 0){
        return;
    }
    
    char lastChar = text[len - 1];
    
    // 规则1：不能连续写入两个运算符（包括 .）
    if(is_Operator(lastChar) || lastChar == '.'){
        return;
    }
    
    // 规则2：小数点特殊处理（一个数字中只能有一个小数点）
    if(operator == '.'){
        int8_t startPos = get_CurrentDigit_StartPostition(text, len - 1);
        if(startPos == POSITION_ERROR){
            return;
        }
        for(uint8_t i = startPos; i < len; ++i){
            if(text[i] == '.'){
                return;  // 已经有小数点了
            }
        }
        lv_textarea_add_text(textArea, str);
        return;  
    }
    
    // 规则3：运算符前必须是数字或右括号
    if(isdigit(lastChar) || lastChar == ')'){
        lv_textarea_add_text(textArea, str);
    }
    
    return;
}
