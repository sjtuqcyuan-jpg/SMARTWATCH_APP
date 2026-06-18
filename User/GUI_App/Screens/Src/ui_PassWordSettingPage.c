#include "../Inc/ui_PassWordSettingPage.h"

volatile uint8_t tempPassword[PASSWORD_DIGIT_COUNT];  // 临时存储第一次输入的密码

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

// ==================== 状态定义 ====================
typedef enum {
    MODE_FIRST_INPUT,      // 第一次输入
    MODE_SECOND_INPUT,     // 再次输入
    MODE_SUCCESS           // 设置成功
} password_mode_t;

static password_mode_t current_mode = MODE_FIRST_INPUT;

// ==================== 静态变量 ====================
static lv_obj_t *ui_PassWordSettingPage;
static lv_obj_t *ui_TitleLabel;
static lv_obj_t *ui_Dots[PASSWORD_DIGIT_COUNT];
static lv_obj_t *buttons[BUTTON_COUNT];
static btn_info_t btn_infos[BUTTON_COUNT];

static uint8_t current_length = 0;
static uint8_t input_buffer[PASSWORD_DIGIT_COUNT];

static const char *btn_labels[] = {
    "1", "2", "3",
    "4", "5", "6",
    "7", "8", "9",
    "",  "0", "\xEE\x99\x8E"
};

// ==================== 更新圆圈显示 ====================
static void update_dots(void) {
    for (int i = 0; i < PASSWORD_DIGIT_COUNT; i++) {
        if (ui_Dots[i] == NULL) continue;
        
        lv_obj_t *dot = (lv_obj_t *)lv_obj_get_user_data(ui_Dots[i]);
        
        if (i < current_length) {
            if (dot) {
                lv_obj_clear_flag(dot, LV_OBJ_FLAG_HIDDEN);
                lv_obj_set_style_border_color(ui_Dots[i], lv_color_white(), 0);
            }
        } else {
            if (dot) {
                lv_obj_add_flag(dot, LV_OBJ_FLAG_HIDDEN);
                lv_obj_set_style_border_color(ui_Dots[i], lv_color_hex(0x666666), 0);
            }
        }
    }
}

// ==================== 重置输入状态 ====================
static void reset_input_state(void) {
    current_length = 0;
    memset(input_buffer, 0, sizeof(input_buffer));
    
    // 隐藏所有圆圈
    for (int i = 0; i < PASSWORD_DIGIT_COUNT; i++) {
        if (ui_Dots[i] != NULL) {
            lv_obj_add_flag(ui_Dots[i], LV_OBJ_FLAG_HIDDEN);
            lv_obj_t *dot = (lv_obj_t *)lv_obj_get_user_data(ui_Dots[i]);
            if (dot) {
                lv_obj_add_flag(dot, LV_OBJ_FLAG_HIDDEN);
            }
            lv_obj_set_style_border_color(ui_Dots[i], lv_color_hex(0x666666), 0);
        }
    }
    
    // 重置模式
    current_mode = MODE_FIRST_INPUT;
    lv_label_set_text(ui_TitleLabel, "输入密码");
}

static void reset_title_cb(lv_timer_t *t) {
    reset_input_state();
}

// ==================== 创建单个密码圆圈 ====================
static lv_obj_t *create_dot_circle(lv_obj_t *parent, int x, int y) {
    lv_obj_t *circle = lv_obj_create(parent);
    lv_obj_set_size(circle, 12, 12);
    lv_obj_set_pos(circle, x, y);
    lv_obj_clear_flag(circle, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_clear_flag(circle, LV_OBJ_FLAG_CLICKABLE);
    
    lv_obj_set_style_border_width(circle, 2, 0);
    lv_obj_set_style_border_color(circle, lv_color_hex(0x666666), 0);
    lv_obj_set_style_bg_color(circle, lv_color_black(), 0);
    lv_obj_set_style_bg_opa(circle, LV_OPA_TRANSP, 0);
    lv_obj_set_style_radius(circle, LV_RADIUS_CIRCLE, 0);
    lv_obj_set_style_border_side(circle, LV_BORDER_SIDE_FULL, 0);
    
    lv_obj_add_flag(circle, LV_OBJ_FLAG_HIDDEN);
    
    lv_obj_t *dot = lv_obj_create(circle);
    lv_obj_set_size(dot, 8, 8);
    lv_obj_center(dot);
    lv_obj_set_style_radius(dot, LV_RADIUS_CIRCLE, 0);
    lv_obj_set_style_bg_color(dot, lv_color_white(), 0);
    lv_obj_set_style_bg_opa(dot, LV_OPA_COVER, 0);
    lv_obj_set_style_border_width(dot, 0, 0);
    lv_obj_add_flag(dot, LV_OBJ_FLAG_HIDDEN);
    
    lv_obj_set_user_data(circle, dot);
    return circle;
}

// ==================== 创建6个密码圆圈 ====================
static void create_dot_area(lv_obj_t *parent) {
    int circle_size = 12;
    int spacing = 15;
    int total_width = PASSWORD_DIGIT_COUNT * circle_size + (PASSWORD_DIGIT_COUNT - 1) * spacing;
    int start_x = (240 - total_width) / 2;
    int start_y = 30;
    
    for (int i = 0; i < PASSWORD_DIGIT_COUNT; i++) {
        ui_Dots[i] = create_dot_circle(parent, start_x + i * (circle_size + spacing), start_y);
    }
}

static void savePassWordToEEPROM(void)
{
    EEPROM_WRITE_VAR(passWord[0], EEPROM_ADDR_PASSWORD_FIRST);
    EEPROM_WRITE_VAR(passWord[1], EEPROM_ADDR_PASSWORD_SECOND);
    EEPROM_WRITE_VAR(passWord[2], EEPROM_ADDR_PASSWORD_THIRD);
    EEPROM_WRITE_VAR(passWord[3], EEPROM_ADDR_PASSWORD_FOURTH);
    EEPROM_WRITE_VAR(passWord[4], EEPROM_ADDR_PASSWORD_FIFTH);
    EEPROM_WRITE_VAR(passWord[5], EEPROM_ADDR_PASSWORD_SIXTH);
}

static void jump_To_BackPage(void){
    pageStack_Back(&SmartWatchPageStack);
}
// ==================== 处理按键 ====================
static void ui_event_ButtonClick(lv_event_t *e) {
    lv_obj_t *btn = lv_event_get_target(e);
    int idx = -1;
    for (int i = 0; i < BUTTON_COUNT; i++) {
        if (buttons[i] == btn) { idx = i; break; }
    }
    if (idx < 0) return;
    
    const btn_info_t *info = &btn_infos[idx];
    
    // 退格键
    if (info->btn_type == BTN_TYPE_BACKSPACE) {
        if (current_length > 0) {
            current_length--;
            input_buffer[current_length] = 0;
            update_dots();
            if (current_length == 0) {
                for (int i = 0; i < PASSWORD_DIGIT_COUNT; i++) {
                    if (ui_Dots[i] != NULL) {
                        lv_obj_add_flag(ui_Dots[i], LV_OBJ_FLAG_HIDDEN);
                    }
                }
                // 根据模式恢复标题
                if (current_mode == MODE_FIRST_INPUT) {
                    lv_label_set_text(ui_TitleLabel, "输入密码");
                } else if (current_mode == MODE_SECOND_INPUT) {
                    lv_label_set_text(ui_TitleLabel, "再次输入密码");
                }
            }
        }
        return;
    }
    
    // 数字键
    if (info->btn_type == BTN_TYPE_NUMBER) {
        if (current_length < PASSWORD_DIGIT_COUNT) {
            // 第一次输入时，显示所有圆圈
            if (current_length == 0) {
                for (int i = 0; i < PASSWORD_DIGIT_COUNT; i++) {
                    if (ui_Dots[i] != NULL) {
                        lv_obj_clear_flag(ui_Dots[i], LV_OBJ_FLAG_HIDDEN);
                    }
                }
                // 根据模式设置标题
                if (current_mode == MODE_FIRST_INPUT) {
                    lv_label_set_text(ui_TitleLabel, "");
                } else if (current_mode == MODE_SECOND_INPUT) {
                    lv_label_set_text(ui_TitleLabel, "");
                }
            }
            
            input_buffer[current_length] = info->number;
            current_length++;
            update_dots();
            
            // 输入完成
            if (current_length == PASSWORD_DIGIT_COUNT) {
                if (current_mode == MODE_FIRST_INPUT) {
                    // 保存第一次输入的密码
                    memcpy((void*)tempPassword, input_buffer, PASSWORD_DIGIT_COUNT);
                    
                    // 切换到再次输入模式
                    current_mode = MODE_SECOND_INPUT;
                    current_length = 0;
                    memset(input_buffer, 0, sizeof(input_buffer));
                    
                    // 隐藏所有圆圈
                    for (int i = 0; i < PASSWORD_DIGIT_COUNT; i++) {
                        if (ui_Dots[i] != NULL) {
                            lv_obj_add_flag(ui_Dots[i], LV_OBJ_FLAG_HIDDEN);
                            lv_obj_t *dot = (lv_obj_t *)lv_obj_get_user_data(ui_Dots[i]);
                            if (dot) {
                                lv_obj_add_flag(dot, LV_OBJ_FLAG_HIDDEN);
                            }
                        }
                    }
                    
                    lv_label_set_text(ui_TitleLabel, "再次输入密码");
                    
                } else if (current_mode == MODE_SECOND_INPUT) {
                    // 比较两次输入的密码
                    int match = 1;
                    for (int i = 0; i < PASSWORD_DIGIT_COUNT; i++) {
                        if (input_buffer[i] != tempPassword[i]) {
                            match = 0;
                            break;
                        }
                    }
                    
                    // 隐藏所有圆圈
                    for (int i = 0; i < PASSWORD_DIGIT_COUNT; i++) {
                        if (ui_Dots[i] != NULL) {
                            lv_obj_add_flag(ui_Dots[i], LV_OBJ_FLAG_HIDDEN);
                            lv_obj_t *dot = (lv_obj_t *)lv_obj_get_user_data(ui_Dots[i]);
                            if (dot) {
                                lv_obj_add_flag(dot, LV_OBJ_FLAG_HIDDEN);
                            }
                        }
                    }
                    
                    if (match) {
                        // 密码一致，保存为正式密码
                        memcpy((void*)passWord, input_buffer, PASSWORD_DIGIT_COUNT);
                        
                        // 显示设置成功
                        current_mode = MODE_SUCCESS;
                        lv_label_set_text(ui_TitleLabel, "密码设置成功");
                        
                        savePassWordToEEPROM();
                        
                        // 1.5秒后跳回上一页
                        lv_timer_t* t = lv_timer_create((lv_timer_cb_t)jump_To_BackPage, 1000, NULL);
                        lv_timer_set_repeat_count(t, 1);
                    } else {
                        // 密码不一致，重置
                        lv_label_set_text(ui_TitleLabel, "密码不一致");
                        
                        // 1.5秒后重置
                        lv_timer_t* t = lv_timer_create(reset_title_cb, 1500, NULL);
                        lv_timer_set_repeat_count(t, 1);
                    }
                }
            }
        }
    }
}

// ==================== 创建数字键盘 ====================
static void create_keypad(lv_obj_t *parent) {
    int btn_w = 65;
    int btn_h = 48;
    int spacing_x = 6;
    int spacing_y = 6;
    int total_width = 3 * btn_w + 2 * spacing_x;
    int start_x = (240 - total_width) / 2;
    int start_y = 65;
    
    int btn_idx = 0;
    for (int row = 0; row < 4; row++) {
        for (int col = 0; col < 3; col++) {
            int label_idx = row * 3 + col;
            const char *label = btn_labels[label_idx];
            if (strlen(label) == 0) continue;
            
            lv_obj_t *btn = lv_btn_create(parent);
            lv_obj_set_size(btn, btn_w, btn_h);
            lv_obj_set_pos(btn, start_x + col * (btn_w + spacing_x), 
                                start_y + row * (btn_h + spacing_y));
            
            lv_obj_t *label_obj = lv_label_create(btn);
            lv_label_set_text(label_obj, label);
            lv_obj_center(label_obj);
            lv_obj_set_style_text_color(label_obj, lv_color_white(), 0);
            
            if (strcmp(label, "\xEE\x99\x8E") == 0) {
                lv_obj_set_style_text_font(label_obj, &ui_font_Icon12, 0);
                lv_obj_set_style_bg_opa(btn, LV_OPA_TRANSP, 0);
                lv_obj_set_style_border_width(btn, 0, 0);
                btn_infos[btn_idx].btn_type = BTN_TYPE_BACKSPACE;
                btn_infos[btn_idx].number = 0;
            } else {
                lv_obj_set_style_text_font(label_obj, &ui_font_PingFangHeiTi24, 0);
                lv_obj_set_style_bg_color(btn, lv_color_hex(0x333333), 0);
                lv_obj_set_style_radius(btn, 10, 0);
                btn_infos[btn_idx].btn_type = BTN_TYPE_NUMBER;
                btn_infos[btn_idx].number = (uint8_t)(label[0] - '0');
            }
            
            lv_obj_add_event_cb(btn, ui_event_ButtonClick, LV_EVENT_CLICKED, NULL);
            buttons[btn_idx] = btn;
            btn_idx++;
        }
    }
}

static void ui_event_PassWordSettingPage(lv_event_t *e)
{
    LV_ASSERT_NULL(e);
    
    lv_event_code_t event_code = lv_event_get_code(e);
    
    if (event_code == LV_EVENT_GESTURE) {
        lv_indev_t *indev = lv_indev_get_act();
        LV_ASSERT_NULL(indev);
        
        if (lv_indev_get_gesture_dir(indev) == LV_DIR_RIGHT) {
            pageStack_Back(&SmartWatchPageStack);
        }
    }
}

const page PassWordSettingPage = { ui_PassWordSettingPage_screen_init, ui_PassWordSettingPage_screen_deinit, &ui_PassWordSettingPage};

// ==================== 页面初始化 ====================
void ui_PassWordSettingPage_screen_init(void) {
    ui_PassWordSettingPage = lv_obj_create(NULL);
    lv_obj_set_style_bg_color(ui_PassWordSettingPage, lv_color_black(), 0);
    lv_obj_set_scrollbar_mode(ui_PassWordSettingPage, LV_SCROLLBAR_MODE_OFF);
    lv_obj_clear_flag(ui_PassWordSettingPage, LV_OBJ_FLAG_SCROLLABLE);
    
    // 初始化状态
    current_mode = MODE_FIRST_INPUT;
    current_length = 0;
    memset(input_buffer, 0, sizeof(input_buffer));
    memset((void*)tempPassword, 0, sizeof(tempPassword));
    
    // 1. 标题
    ui_TitleLabel = lv_label_create(ui_PassWordSettingPage);
    lv_label_set_text(ui_TitleLabel, "设置密码");
    lv_obj_set_style_text_color(ui_TitleLabel, lv_color_white(), 0);
    lv_obj_set_style_text_font(ui_TitleLabel, &ui_font_PingFangHeiTi22, 0);
    lv_obj_align(ui_TitleLabel, LV_ALIGN_TOP_MID, 0, 30);
    
    // 2. 创建6个圆圈
    create_dot_area(ui_PassWordSettingPage);
    update_dots();
    
    // 3. 创建键盘
    create_keypad(ui_PassWordSettingPage);
    
    lv_obj_add_event_cb(ui_PassWordSettingPage, ui_event_PassWordSettingPage, LV_EVENT_GESTURE, NULL);
}

void ui_PassWordSettingPage_screen_deinit(void) {
    if (ui_PassWordSettingPage != NULL) {
        lv_obj_del(ui_PassWordSettingPage);
        ui_PassWordSettingPage = NULL;
    }
}
