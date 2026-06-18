// ui_CalculatorPage.c
#include "../Inc/ui_CalculatorPage.h"

// ==================== 页面布局宏 ====================
#define CALC_PAGE_BG_COLOR              COLOR_BG_BLACK
#define CALC_PAGE_BG_OPA                LV_OPA_COVER
#define CALC_PAGE_SCROLLBAR_MODE        LV_SCROLLBAR_MODE_OFF

// ==================== 显示区域宏 ====================
#define DISPLAY_AREA_WIDTH              PAGE_WIDTH
#define DISPLAY_AREA_X                  -20
#define DISPLAY_RESULT_Y                -105
#define DISPLAY_EXPRESSION_Y            -130

// ==================== 按钮布局宏 ====================
#define CAL_BUTTON_SIZE            40
#define CAL_BUTTON_RADIUS          50
#define CAL_BUTTON_BG_OPA          LV_OPA_COVER
#define CAL_BUTTON_BORDER_WIDTH    LV_BORDER_WIDTH_NONE
#define CAL_BUTTON_PRESSED_BG_COLOR 0x1C1C1D
#define CAL_BUTTON_PRESSED_BG_OPA  100

// 按钮位置坐标
#define BTN_ROW1_Y                      -185 
#define BTN_ROW2_Y                      -140  
#define BTN_ROW3_Y                      -95   
#define BTN_ROW4_Y                      -50   
#define BTN_ROW5_Y                      -5    

#define BTN_COL1_X                      15    
#define BTN_COL2_X                      70    
#define BTN_COL3_X                      125   
#define BTN_COL4_X                      180   

// ==================== 按钮颜色宏 ====================
#define BTN_COLOR_DARK_GRAY             0x5B5B5E
#define BTN_COLOR_LIGHT_GRAY            0x2A2A2B
#define BTN_COLOR_ORANGE                0xFF9E0A

// ==================== 按钮文本颜色宏 ====================
#define BTN_TEXT_COLOR_WHITE            COLOR_TEXT_WHITE

// ==================== 显示区域文本颜色宏 ====================
#define DISPLAY_RESULT_TEXT_COLOR       0xFDFDFD
#define DISPLAY_EXPRESSION_TEXT_COLOR   0x939393

// ==================== 按钮类型宏 ====================
#define BTN_TYPE_NUMBER                 0
#define BTN_TYPE_OPERATOR               1
#define BTN_TYPE_FUNCTION               2

// ==================== 运算符宏 ====================
#define OP_ADD                          1
#define OP_SUBTRACT                     2
#define OP_MULTIPLY                     3
#define OP_DIVIDE                       4
#define OP_MOD                          5
#define OP_DOT                          6

// ==================== 按钮数量宏 ====================
#define BUTTON_COUNT                    20

// ==================== 全局变量定义 ====================
lv_obj_t * ui_CalculatorPage;
lv_obj_t * ui_DisplayTextArea;
lv_obj_t * ui_ExpressionTextArea;

// ==================== 按钮信息结构体 ====================
typedef struct {
    int16_t x;
    int16_t y;
    uint32_t bg_color;
    const char* text;
    const lv_font_t* font;
    uint32_t text_color;
    uint8_t btn_type;
    uint8_t op;
} btn_info_t;

// ==================== 按钮配置数组 ====================
static const btn_info_t btn_infos[] = {
    // 第1行
    {BTN_COL1_X, BTN_ROW1_Y, BTN_COLOR_DARK_GRAY, "\xEE\x99\x8E", &ui_font_Icon12, BTN_TEXT_COLOR_WHITE, BTN_TYPE_FUNCTION, 0},
    {BTN_COL2_X, BTN_ROW1_Y, BTN_COLOR_DARK_GRAY, "\xEE\x9A\x94", &ui_font_Icon22, BTN_TEXT_COLOR_WHITE, BTN_TYPE_FUNCTION, 0},
    {BTN_COL3_X, BTN_ROW1_Y, BTN_COLOR_DARK_GRAY, "\xEE\x9F\xB8", &ui_font_Icon16, BTN_TEXT_COLOR_WHITE, BTN_TYPE_OPERATOR, OP_MOD},
    {BTN_COL4_X, BTN_ROW1_Y, BTN_COLOR_ORANGE, "\xEE\x98\x90", &ui_font_Icon16, BTN_TEXT_COLOR_WHITE, BTN_TYPE_OPERATOR, OP_DIVIDE},
    // 第2行
    {BTN_COL1_X, BTN_ROW2_Y, BTN_COLOR_LIGHT_GRAY, "7", &ui_font_SFcompactSemiBold20, BTN_TEXT_COLOR_WHITE, BTN_TYPE_NUMBER, 0},
    {BTN_COL2_X, BTN_ROW2_Y, BTN_COLOR_LIGHT_GRAY, "8", &ui_font_SFcompactSemiBold20, BTN_TEXT_COLOR_WHITE, BTN_TYPE_NUMBER, 0},
    {BTN_COL3_X, BTN_ROW2_Y, BTN_COLOR_LIGHT_GRAY, "9", &ui_font_SFcompactSemiBold20, BTN_TEXT_COLOR_WHITE, BTN_TYPE_NUMBER, 0},
    {BTN_COL4_X, BTN_ROW2_Y, BTN_COLOR_ORANGE, "\xEE\x99\x93", &ui_font_Icon14, BTN_TEXT_COLOR_WHITE, BTN_TYPE_OPERATOR, OP_MULTIPLY},
    // 第3行
    {BTN_COL1_X, BTN_ROW3_Y, BTN_COLOR_LIGHT_GRAY, "4", &ui_font_SFcompactSemiBold20, BTN_TEXT_COLOR_WHITE, BTN_TYPE_NUMBER, 0},
    {BTN_COL2_X, BTN_ROW3_Y, BTN_COLOR_LIGHT_GRAY, "5", &ui_font_SFcompactSemiBold20, BTN_TEXT_COLOR_WHITE, BTN_TYPE_NUMBER, 0},
    {BTN_COL3_X, BTN_ROW3_Y, BTN_COLOR_LIGHT_GRAY, "6", &ui_font_SFcompactSemiBold20, BTN_TEXT_COLOR_WHITE, BTN_TYPE_NUMBER, 0},
    {BTN_COL4_X, BTN_ROW3_Y, BTN_COLOR_ORANGE, "\xEE\x99\x8B", &ui_font_Icon18, BTN_TEXT_COLOR_WHITE, BTN_TYPE_OPERATOR, OP_SUBTRACT},
    // 第4行
    {BTN_COL1_X, BTN_ROW4_Y, BTN_COLOR_LIGHT_GRAY, "1", &ui_font_SFcompactSemiBold20, BTN_TEXT_COLOR_WHITE, BTN_TYPE_NUMBER, 0},
    {BTN_COL2_X, BTN_ROW4_Y, BTN_COLOR_LIGHT_GRAY, "2", &ui_font_SFcompactSemiBold20, BTN_TEXT_COLOR_WHITE, BTN_TYPE_NUMBER, 0},
    {BTN_COL3_X, BTN_ROW4_Y, BTN_COLOR_LIGHT_GRAY, "3", &ui_font_SFcompactSemiBold20, BTN_TEXT_COLOR_WHITE, BTN_TYPE_NUMBER, 0},
    {BTN_COL4_X, BTN_ROW4_Y, BTN_COLOR_ORANGE, "\xEE\x99\x8A", &ui_font_Icon18, BTN_TEXT_COLOR_WHITE, BTN_TYPE_OPERATOR, OP_ADD},
    // 第5行
    {BTN_COL1_X, BTN_ROW5_Y, BTN_COLOR_DARK_GRAY, "AC", &ui_font_SFcompactSemiBold20, BTN_TEXT_COLOR_WHITE, BTN_TYPE_FUNCTION, 0},
    {BTN_COL2_X, BTN_ROW5_Y, BTN_COLOR_LIGHT_GRAY, "0", &ui_font_SFcompactSemiBold20, BTN_TEXT_COLOR_WHITE, BTN_TYPE_NUMBER, 0},
    {BTN_COL3_X, BTN_ROW5_Y, BTN_COLOR_LIGHT_GRAY, ".", &ui_font_SFcompactSemiBold20, BTN_TEXT_COLOR_WHITE, BTN_TYPE_OPERATOR, OP_DOT},
    {BTN_COL4_X, BTN_ROW5_Y, BTN_COLOR_ORANGE, "\xEE\x9E\x8F", &ui_font_Icon12, BTN_TEXT_COLOR_WHITE, BTN_TYPE_FUNCTION, 0}
};

// 存储按钮对象
static lv_obj_t* buttons[BUTTON_COUNT];

// ==================== 静态函数声明 ====================
static void ui_event_CalculatorPage(lv_event_t* e);
static void ui_event_ButtonClick(lv_event_t* e);
static void set_page_style(lv_obj_t* page);
static void create_display_areas(void);
static void create_buttons(void);
static void set_button_style(lv_obj_t* btn, uint32_t bg_color);
static void set_button_pressed_style(lv_obj_t* btn);

// ==================== 辅助函数 ====================
static void set_page_style(lv_obj_t* page)
{
    LV_ASSERT_NULL(page);
    lv_obj_set_size(page, PAGE_WIDTH, PAGE_HEIGHT);
    lv_obj_clear_flag(page, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_scrollbar_mode(page, CALC_PAGE_SCROLLBAR_MODE);
    lv_obj_set_style_bg_color(page, lv_color_hex(CALC_PAGE_BG_COLOR), 
                               LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(page, CALC_PAGE_BG_OPA, 
                             LV_PART_MAIN | LV_STATE_DEFAULT);
}

static void set_button_style(lv_obj_t* btn, uint32_t bg_color)
{
    LV_ASSERT_NULL(btn);
    lv_obj_set_style_radius(btn, CAL_BUTTON_RADIUS, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(btn, lv_color_hex(bg_color), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(btn, CAL_BUTTON_BG_OPA, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(btn, CAL_BUTTON_BORDER_WIDTH, LV_PART_MAIN | LV_STATE_DEFAULT);
}

static void set_button_pressed_style(lv_obj_t* btn)
{
    LV_ASSERT_NULL(btn);
    lv_obj_set_style_bg_color(btn, lv_color_hex(CAL_BUTTON_PRESSED_BG_COLOR), 
                               LV_PART_MAIN | LV_STATE_PRESSED);
    lv_obj_set_style_bg_opa(btn, CAL_BUTTON_PRESSED_BG_OPA, 
                             LV_PART_MAIN | LV_STATE_PRESSED);
}

static void create_display_areas(void)
{
    // 结果显示区域
    ui_DisplayTextArea = lv_textarea_create(ui_CalculatorPage);
    LV_ASSERT_NULL(ui_DisplayTextArea);
    lv_obj_set_width(ui_DisplayTextArea, DISPLAY_AREA_WIDTH);
    lv_obj_set_height(ui_DisplayTextArea, LV_SIZE_CONTENT);
    lv_obj_set_x(ui_DisplayTextArea, DISPLAY_AREA_X);
    lv_obj_set_y(ui_DisplayTextArea, DISPLAY_RESULT_Y);
    lv_obj_set_align(ui_DisplayTextArea, LV_ALIGN_CENTER);
    lv_textarea_set_one_line(ui_DisplayTextArea, true);
    lv_obj_set_style_text_color(ui_DisplayTextArea, lv_color_hex(DISPLAY_RESULT_TEXT_COLOR), 
                                 LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui_DisplayTextArea, LV_TEXT_ALIGN_RIGHT, 
                                 LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui_DisplayTextArea, &ui_font_SFcompactSemiBold16, 
                                LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui_DisplayTextArea, lv_color_hex(COLOR_BG_BLACK), 
                               LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui_DisplayTextArea, LV_BORDER_WIDTH_NONE, 
                                   LV_PART_MAIN | LV_STATE_DEFAULT);
    
    // 表达式显示区域
    ui_ExpressionTextArea = lv_textarea_create(ui_CalculatorPage);
    LV_ASSERT_NULL(ui_ExpressionTextArea);
    lv_obj_set_width(ui_ExpressionTextArea, DISPLAY_AREA_WIDTH);
    lv_obj_set_height(ui_ExpressionTextArea, LV_SIZE_CONTENT);
    lv_obj_set_x(ui_ExpressionTextArea, DISPLAY_AREA_X);
    lv_obj_set_y(ui_ExpressionTextArea, DISPLAY_EXPRESSION_Y);
    lv_obj_set_align(ui_ExpressionTextArea, LV_ALIGN_CENTER);
    lv_textarea_set_one_line(ui_ExpressionTextArea, true);
    lv_obj_set_style_text_color(ui_ExpressionTextArea, lv_color_hex(DISPLAY_EXPRESSION_TEXT_COLOR), 
                                 LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_align(ui_ExpressionTextArea, LV_TEXT_ALIGN_RIGHT, 
                                 LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui_ExpressionTextArea, &ui_font_SFcompactSemiBold12, 
                                LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(ui_ExpressionTextArea, lv_color_hex(COLOR_BG_BLACK), 
                               LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(ui_ExpressionTextArea, LV_BORDER_WIDTH_NONE, 
                                   LV_PART_MAIN | LV_STATE_DEFAULT);
}

static void create_buttons(void)
{
    for (int i = 0; i < BUTTON_COUNT; i++) {
        lv_obj_t *btn = lv_btn_create(ui_CalculatorPage);
        LV_ASSERT_NULL(btn);
        lv_obj_set_size(btn, CAL_BUTTON_SIZE, CAL_BUTTON_SIZE);
        lv_obj_set_pos(btn, btn_infos[i].x, btn_infos[i].y);
        lv_obj_set_align(btn, LV_ALIGN_BOTTOM_LEFT);
        
        set_button_style(btn, btn_infos[i].bg_color);
        set_button_pressed_style(btn);
        
        buttons[i] = btn;
        
        lv_obj_t *label = lv_label_create(btn);
        LV_ASSERT_NULL(label);
        lv_label_set_text(label, btn_infos[i].text);
        lv_obj_center(label);
        lv_obj_set_style_text_color(label, lv_color_hex(btn_infos[i].text_color), 
                                     LV_PART_MAIN | LV_STATE_DEFAULT);
        lv_obj_set_style_text_font(label, btn_infos[i].font, 
                                    LV_PART_MAIN | LV_STATE_DEFAULT);
        
        lv_obj_add_event_cb(btn, ui_event_ButtonClick, LV_EVENT_CLICKED, NULL);
    }
}

// ==================== 事件回调函数 ====================
static void ui_event_CalculatorPage(lv_event_t* e)
{
    LV_ASSERT_NULL(e);
    
    if (lv_event_get_code(e) == LV_EVENT_GESTURE) {
        lv_indev_t *indev = lv_indev_get_act();
        LV_ASSERT_NULL(indev);
        
        if (lv_indev_get_gesture_dir(indev) == LV_DIR_RIGHT) {
            pageStack_Back(&SmartWatchPageStack);
        }
    }
}

static void ui_event_ButtonClick(lv_event_t* e)
{
    LV_ASSERT_NULL(e);
    
    lv_obj_t* btn = lv_event_get_target(e);
    lv_obj_t* textArea = ui_DisplayTextArea;
    
    // 获取按钮索引
    int idx = -1;
    for (int i = 0; i < BUTTON_COUNT; i++) {
        if (buttons[i] == btn) {
            idx = i;
            break;
        }
    }
    if (idx < 0) return;
    
    const btn_info_t* info = &btn_infos[idx];
    
    if (info->btn_type == BTN_TYPE_NUMBER) {
        writeNumber(textArea, info->text[0]);
    } else if (info->btn_type == BTN_TYPE_OPERATOR) {
        char op = 0;
        switch (info->op) {
            case OP_ADD:      op = '+'; break;
            case OP_SUBTRACT: op = '-'; break;
            case OP_MULTIPLY: op = '*'; break;
            case OP_DIVIDE:   op = '/'; break;
            case OP_MOD:      op = '%'; break;
            case OP_DOT:      op = '.'; break;
        }
        if (op != 0) writeOperator(textArea, op);
    } else {
        // 功能按钮
        if (strcmp(info->text, "AC") == 0) {
            clear_Screen(textArea);
            lv_textarea_set_text(ui_ExpressionTextArea, "");
        } else if (strcmp(info->text, "\xEE\x99\x8E") == 0) {
            backSpace(textArea);
        } else if (strcmp(info->text, "\xEE\x9A\x94") == 0) {
            sign_Conversion(textArea);
        } else if (strcmp(info->text, "\xEE\x9E\x8F") == 0) {
            char postfix[256] = {0};
            if (is_ValidExpression(textArea)) {
                const char* expression = lv_textarea_get_text(textArea);
                lv_textarea_set_text(ui_ExpressionTextArea, expression);
                infix_Convert_Postfix(textArea, postfix);
                double result = calculate_PostFix(postfix);
                char result_str[64] = {0};
                result_FormatConvert(result, result_str);
                lv_textarea_set_text(textArea, result_str);
            } else {
                lv_textarea_set_text(textArea, "ERROR");
            }
        }
    }
}

const page CalculatorPage = {ui_CalculatorPage_screen_init, ui_CalculatorPage_screen_deinit, &ui_CalculatorPage};

// ==================== 页面初始化 ====================
void ui_CalculatorPage_screen_init(void)
{
    if (ui_CalculatorPage != NULL) {
        lv_obj_invalidate(ui_CalculatorPage);
        return;
    }
    
    ui_CalculatorPage = lv_obj_create(NULL);
    LV_ASSERT_NULL(ui_CalculatorPage);
    set_page_style(ui_CalculatorPage);
    
    create_display_areas();
    create_buttons();
    
    lv_obj_add_event_cb(ui_CalculatorPage, ui_event_CalculatorPage, LV_EVENT_GESTURE, NULL);
}

void ui_CalculatorPage_screen_deinit(void)
{
    if (ui_CalculatorPage != NULL) {
        lv_obj_del(ui_CalculatorPage);
        ui_CalculatorPage = NULL;
    }
}
