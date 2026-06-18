#include "../Inc/ui_PassWordPage.h"

volatile uint8_t passWord[PASSWORD_DIGIT_COUNT]; 

// ==================== 宏定义 ====================
#define SCREEN_WIDTH            240
#define SCREEN_HEIGHT           280
#define BUTTON_COUNT            11
#define CIRCLE_SIZE             12
#define CIRCLE_SPACING          15
#define CIRCLE_START_Y          30
#define DOT_SIZE                8
#define BORDER_WIDTH            2
#define BTN_WIDTH               65
#define BTN_HEIGHT              48
#define BTN_SPACING_X           6
#define BTN_SPACING_Y           6
#define BTN_START_Y             65
#define TITLE_Y                 30
#define TIMER_DELAY             1500
#define KEYPAD_ROWS             4
#define KEYPAD_COLS             3
#define PASSWORD_DIGIT_COUNT    6
#define BTN_RADIUS              10
#define TITLE_OFFSET_Y          0
#define TITLE_X                 0
#define BTN_NUMBER_INIT         0
#define CIRCLE_TOTAL_WIDTH(num, size, spacing) ((num) * (size) + ((num) - 1) * (spacing))
#define KEYPAD_TOTAL_WIDTH(cols, w, spacing) ((cols) * (w) + ((cols) - 1) * (spacing))
#define REPEAT_COUNT            1
#define INPUT_CLEAR_VALUE       0
#define INITIAL_INDEX           -1
#define LOOP_START              0
#define RETURN_FALSE            0
#define RETURN_TRUE             1
#define BORDER_WIDTH_NONE       0
#define DIVIDE_BY_TWO           2
#define INDEX_INVALID           -1
#define LENGTH_ZERO             0
#define INDEX_THRESHOLD         0
#define STRING_COMPARE_EQUAL    0
#define STRING_EMPTY_LENGTH     0
#define STRING_FIRST_CHAR_INDEX 0

// ==================== 按钮类型定义 ====================
#define BUTTON_COUNT   11

typedef enum {
    BTN_TYPE_NUMBER,
    BTN_TYPE_BACKSPACE
} btn_type_t;

typedef struct {
    btn_type_t btn_type;
    uint8_t number;
} btn_info_t;


// ==================== 静态变量 ====================
static lv_obj_t *ui_PassWordPage;
static lv_obj_t *ui_TitleLabel;        // 标题（显示"输入密码"文字）
static lv_obj_t *ui_Dots[PASSWORD_DIGIT_COUNT];

static lv_obj_t *buttons[BUTTON_COUNT];
static btn_info_t btn_infos[BUTTON_COUNT];

static uint8_t current_length;
static uint8_t input_buffer[PASSWORD_DIGIT_COUNT];

static const char *btn_labels[] = {
    "1", "2", "3",
    "4", "5", "6",
    "7", "8", "9",
    "",  "0", "\xEE\x99\x8E"
};

// ==================== 更新圆圈显示 ====================
static void update_dots(void) {
    for (int i = LOOP_START; i < PASSWORD_DIGIT_COUNT; i++) {
        if (ui_Dots[i] == NULL) continue;
        
        lv_obj_t *dot = (lv_obj_t *)lv_obj_get_user_data(ui_Dots[i]);
        
        if (i < current_length) {
            // 已输入：显示白色填充圆
            if (dot) {
                lv_obj_clear_flag(dot, LV_OBJ_FLAG_HIDDEN);
                lv_obj_set_style_border_color(ui_Dots[i], lv_color_white(), LV_PART_MAIN | LV_STATE_DEFAULT);
            }
        } else {
            // 未输入：隐藏填充圆，边框保持灰色
            if (dot) {
                lv_obj_add_flag(dot, LV_OBJ_FLAG_HIDDEN);
                lv_obj_set_style_border_color(ui_Dots[i], lv_color_hex(0x666666), LV_PART_MAIN | LV_STATE_DEFAULT);
            }
        }
    }
}

// ==================== 重置输入状态 ====================
static void reset_input_state(void) {
    current_length = LOOP_START;
    memset(input_buffer, INPUT_CLEAR_VALUE, sizeof(input_buffer));
    
    // 隐藏所有圆圈，显示"输入密码"
    for (int i = LOOP_START; i < PASSWORD_DIGIT_COUNT; i++) {
        if (ui_Dots[i] != NULL) {
            lv_obj_add_flag(ui_Dots[i], LV_OBJ_FLAG_HIDDEN);
            lv_obj_t *dot = (lv_obj_t *)lv_obj_get_user_data(ui_Dots[i]);
            if (dot) {
                lv_obj_add_flag(dot, LV_OBJ_FLAG_HIDDEN);
            }
            lv_obj_set_style_border_color(ui_Dots[i], lv_color_hex(0x666666), LV_PART_MAIN | LV_STATE_DEFAULT);
        }
    }
    lv_label_set_text(ui_TitleLabel, "输入密码");
}

// ==================== 校验密码 ====================
static uint8_t verify_password(void) {
    for (int i = 0; i < PASSWORD_DIGIT_COUNT; i++) {
        if (input_buffer[i] != passWord[i]) return RETURN_FALSE;
    }
    return RETURN_TRUE;
}

static void reset_title_cb(lv_timer_t *t) {
    reset_input_state();
}

static void jump_To_HomePage(void){
    ui_PassWordPage_screen_deinit();
    page_Init(&SmartWatchPageStack);
}

// ==================== 创建单个密码圆圈 ====================
static lv_obj_t *create_dot_circle(lv_obj_t *parent, int x, int y) {
    // 外层圆圈
    lv_obj_t *circle = lv_obj_create(parent);
    lv_obj_set_size(circle, CIRCLE_SIZE, CIRCLE_SIZE);
    lv_obj_set_pos(circle, x, y);
    lv_obj_clear_flag(circle, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_clear_flag(circle, LV_OBJ_FLAG_CLICKABLE);
    
    // 圆圈样式：透明背景，灰色边框（空心）
    lv_obj_set_style_border_width(circle, BORDER_WIDTH, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_color(circle, lv_color_hex(0x666666), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(circle, lv_color_black(), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(circle, LV_OPA_TRANSP, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_radius(circle, LV_RADIUS_CIRCLE, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_side(circle, LV_BORDER_SIDE_FULL, LV_PART_MAIN | LV_STATE_DEFAULT);
    
    // ====== 初始隐藏整个圆圈 ======
    lv_obj_add_flag(circle, LV_OBJ_FLAG_HIDDEN);
    
    // 内层填充圆（初始隐藏）
    lv_obj_t *dot = lv_obj_create(circle);
    lv_obj_set_size(dot, DOT_SIZE, DOT_SIZE);
    lv_obj_center(dot);
    lv_obj_set_style_radius(dot, LV_RADIUS_CIRCLE, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_color(dot, lv_color_white(), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(dot, LV_OPA_COVER, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(dot, BORDER_WIDTH_NONE, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_add_flag(dot, LV_OBJ_FLAG_HIDDEN);
    
    lv_obj_set_user_data(circle, dot);
    return circle;
}

// ==================== 创建6个密码圆圈 ====================
static void create_dot_area(lv_obj_t *parent) {
    int circle_size = CIRCLE_SIZE;
    int spacing = CIRCLE_SPACING;  // 间距加大，看起来更舒服
    int total_width = CIRCLE_TOTAL_WIDTH(PASSWORD_DIGIT_COUNT, circle_size, spacing);
    int start_x = (SCREEN_WIDTH  - total_width) / DIVIDE_BY_TWO;
    int start_y = CIRCLE_START_Y;  // 位置调整到合适高度
    
    for (int i = LOOP_START; i < PASSWORD_DIGIT_COUNT; i++) {
        ui_Dots[i] = create_dot_circle(parent, start_x + i * (circle_size + spacing), start_y);
    }
}

static void ui_event_ButtonClick(lv_event_t *e) {
    lv_obj_t *btn = lv_event_get_target(e);
    int idx = INDEX_INVALID;
    for (int i = LOOP_START; i < BUTTON_COUNT; i++) {
        if (buttons[i] == btn) { idx = i; break; }
    }
    if (idx < INDEX_THRESHOLD) return;
    
    const btn_info_t *info = &btn_infos[idx];
    
    // 退格键
    if (info->btn_type == BTN_TYPE_BACKSPACE) {
        if (current_length > LENGTH_ZERO) {
            current_length--;
            input_buffer[current_length] = INPUT_CLEAR_VALUE;
            update_dots();
            if (current_length == LENGTH_ZERO) {
                // 全部清空时，隐藏所有圆圈
                for (int i = LOOP_START; i < PASSWORD_DIGIT_COUNT; i++) {
                    if (ui_Dots[i] != NULL) {
                        lv_obj_add_flag(ui_Dots[i], LV_OBJ_FLAG_HIDDEN);
                    }
                }
                lv_label_set_text(ui_TitleLabel, "输入密码");
            }
        }
        return;
    }
    
    // 数字键
    if (info->btn_type == BTN_TYPE_NUMBER) {
        if (current_length < PASSWORD_DIGIT_COUNT) {
            // 第一次输入时，显示所有圆圈
            if (current_length == LENGTH_ZERO) {
                for (int i = LOOP_START; i < PASSWORD_DIGIT_COUNT; i++) {
                    if (ui_Dots[i] != NULL) {
                        lv_obj_clear_flag(ui_Dots[i], LV_OBJ_FLAG_HIDDEN);
                    }
                }
                lv_label_set_text(ui_TitleLabel, "");  // 清空标题
            }
            
            input_buffer[current_length] = info->number;
            current_length++;
            update_dots();
            
            if (current_length == PASSWORD_DIGIT_COUNT) {
                if (verify_password()) {
                    jump_To_HomePage();
                } else {
                    // ====== 立即隐藏所有圆圈 ======
                    for (int i = LOOP_START; i < PASSWORD_DIGIT_COUNT; i++) {
                        if (ui_Dots[i] != NULL) {
                            lv_obj_add_flag(ui_Dots[i], LV_OBJ_FLAG_HIDDEN);
                            lv_obj_t *dot = (lv_obj_t *)lv_obj_get_user_data(ui_Dots[i]);
                            if (dot) {
                                lv_obj_add_flag(dot, LV_OBJ_FLAG_HIDDEN);
                            }
                        }
                    }
                    
                    lv_label_set_text(ui_TitleLabel, "密码错误");
                    lv_timer_t* showTimer = lv_timer_create(reset_title_cb, TIMER_DELAY, NULL);
                    lv_timer_set_repeat_count(showTimer, REPEAT_COUNT);
                }
            }
        }
    }
}

// ==================== 创建数字键盘 ====================
static void create_keypad(lv_obj_t *parent) {
    int btn_w = BTN_WIDTH;
    int btn_h = BTN_HEIGHT;
    int spacing_x = BTN_SPACING_X;
    int spacing_y = BTN_SPACING_Y;
    int total_width = KEYPAD_TOTAL_WIDTH(KEYPAD_COLS, btn_w, spacing_x);
    int start_x = (SCREEN_WIDTH - total_width) / DIVIDE_BY_TWO;
    int start_y = BTN_START_Y;
    
    int btn_idx = LOOP_START;
    for (int row = LOOP_START; row < KEYPAD_ROWS; row++) {
        for (int col = LOOP_START; col < KEYPAD_COLS; col++) {
            int label_idx = row * KEYPAD_COLS + col;
            const char *label = btn_labels[label_idx];
            if (strlen(label) == STRING_EMPTY_LENGTH) continue;
            
            lv_obj_t *btn = lv_btn_create(parent);
            lv_obj_set_size(btn, btn_w, btn_h);
            lv_obj_set_pos(btn, start_x + col * (btn_w + spacing_x), 
                                start_y + row * (btn_h + spacing_y));
            
            lv_obj_t *label_obj = lv_label_create(btn);
            lv_label_set_text(label_obj, label);
            lv_obj_center(label_obj);
            lv_obj_set_style_text_color(label_obj, lv_color_white(), LV_PART_MAIN | LV_STATE_DEFAULT);
            
            // 字体设置 - 扩大字体
            if (strcmp(label, "\xEE\x99\x8E") == STRING_COMPARE_EQUAL) {
                lv_obj_set_style_text_font(label_obj, &ui_font_Icon12, LV_PART_MAIN | LV_STATE_DEFAULT);
                lv_obj_set_style_bg_opa(btn, LV_OPA_TRANSP, LV_PART_MAIN | LV_STATE_DEFAULT);
                lv_obj_set_style_border_width(btn, BORDER_WIDTH_NONE, LV_PART_MAIN | LV_STATE_DEFAULT);
                btn_infos[btn_idx].btn_type = BTN_TYPE_BACKSPACE;
                btn_infos[btn_idx].number = BTN_NUMBER_INIT;
            } else {
                lv_obj_set_style_text_font(label_obj, &ui_font_PingFangHeiTi24, LV_PART_MAIN | LV_STATE_DEFAULT);
                lv_obj_set_style_bg_color(btn, lv_color_hex(0x333333), LV_PART_MAIN | LV_STATE_DEFAULT);
                lv_obj_set_style_radius(btn, BTN_RADIUS, LV_PART_MAIN | LV_STATE_DEFAULT);  // 从8改到10，圆角更大
                btn_infos[btn_idx].btn_type = BTN_TYPE_NUMBER;
                btn_infos[btn_idx].number = (uint8_t)(label[STRING_FIRST_CHAR_INDEX] - '0');
            }
            
            lv_obj_add_event_cb(btn, ui_event_ButtonClick, LV_EVENT_CLICKED, NULL);
            buttons[btn_idx] = btn;
            btn_idx++;
        }
    }
}

const page PassWordPage = { ui_PassWordPage_screen_init, ui_PassWordPage_screen_deinit, &ui_PassWordPage };

// ==================== 页面初始化 ====================
void ui_PassWordPage_screen_init(void) {
    ui_PassWordPage = lv_obj_create(NULL);
    lv_obj_set_style_bg_color(ui_PassWordPage, lv_color_black(), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_scrollbar_mode(ui_PassWordPage, LV_SCROLLBAR_MODE_OFF);
    lv_obj_clear_flag(ui_PassWordPage, LV_OBJ_FLAG_SCROLLABLE);

    
    // 1. 标题（初始显示"输入密码"）
    ui_TitleLabel = lv_label_create(ui_PassWordPage);
    lv_label_set_text(ui_TitleLabel, "输入密码");
    lv_obj_set_style_text_color(ui_TitleLabel, lv_color_white(), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui_TitleLabel, &ui_font_PingFangHeiTi22, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_align(ui_TitleLabel, LV_ALIGN_TOP_MID, TITLE_X, TITLE_Y);
    // 3. 创建6个方框
    create_dot_area(ui_PassWordPage);
    update_dots();
    
    // 4. 创建键盘
    create_keypad(ui_PassWordPage);
    
    lv_scr_load(ui_PassWordPage);
}

void ui_PassWordPage_screen_deinit(void) {
    if (ui_PassWordPage != NULL) {
        lv_obj_del(ui_PassWordPage);
        ui_PassWordPage = NULL;
    }
}
