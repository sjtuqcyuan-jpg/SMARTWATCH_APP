// ui_MenuPage.c - 使用 flex 布局
#include "../Inc/ui_MenuPage.h"

// ==================== 页面特有宏 ====================
#define MENU_PAGE_HEIGHT               240
#define MENU_ITEM_HEIGHT               70
#define MENU_ICON_BTN_SIZE             50
#define MENU_ICON_BTN_RADIUS           50
#define MENU_PRESSED_BG_COLOR          0x1C1C1D
#define MENU_PRESSED_BG_OPA            100
#define MENU_TEXT_LETTER_SPACE         4
#define MENU_ITEM_COUNT                12

// ==================== 菜单图标颜色宏 ====================
#define COLOR_CALENDAR_ICON            COLOR_TEXT_WHITE      // 日历 - 白色
#define COLOR_CALCULATOR_ICON          0xFF9E0A              // 计算器 - 橙色
#define COLOR_STOPWATCH_ICON           0xFF2D54              // 秒表 - 红色
#define COLOR_CARD_PACK_ICON           0x5756D6              // 卡包 - 紫色
#define COLOR_SPORT_ICON               0xA5FD3B              // 运动 - 黄绿色
#define COLOR_HEART_RATE_ICON          0xFF0000              // 心率 - 红色
#define COLOR_TEMP_HUMID_ICON          0x60A0D8              // 温湿度 - 淡蓝色
#define COLOR_COMPASS_ICON             0x34C859              // 指南针 - 绿色
#define COLOR_GAME_ICON                0x335EFD              // 游戏 - 蓝色
#define COLOR_SETTINGS_ICON            0x909095              // 设置 - 灰色
#define COLOR_INFO_ICON                0x119EF8              // 基础信息 - 亮蓝色
#define COLOR_ABOUT_ICON               COLOR_BG_BLACK        // 关于 - 黑色

// ==================== 全局变量定义 ====================
lv_obj_t * ui_MenuPage;
int16_t ui_MenuPageScrollY;
const page MenuPage = {ui_MenuPage_screen_init, ui_MenuPage_screen_deinit, &ui_MenuPage};

// ==================== 菜单项配置数组 ====================
static const char* menu_icons[] = {"", "", "", "", "", "", 
                                   "", "", "", "", "", ""};
static const char* menu_texts[] = {"日历", "计算器", "秒表", "卡包", "运动", "心率",
                                   "温湿度", "指南针", "游戏", "设置", "基础信息", "关于"};
static const page* menu_pages[] = {&CalendarPage, &CalculatorPage, &StopWatchPage, &NFCPage,
                                   &SportPage, &HearRatePage, &TemperatureAndHumidityPage,
                                   &CompassPage, &GamePage, &SettingPage, 
                                   &PersonalInfoPage, &AboutPage};
static const uint32_t menu_colors[] = {
    COLOR_CALENDAR_ICON,
    COLOR_CALCULATOR_ICON,
    COLOR_STOPWATCH_ICON,
    COLOR_CARD_PACK_ICON,
    COLOR_SPORT_ICON,
    COLOR_HEART_RATE_ICON,
    COLOR_TEMP_HUMID_ICON,
    COLOR_COMPASS_ICON,
    COLOR_GAME_ICON,
    COLOR_SETTINGS_ICON,
    COLOR_INFO_ICON,
    COLOR_ABOUT_ICON
};
static const lv_font_t* menu_icon_fonts[] = {
    &ui_font_Icon32,  // 日历
    &ui_font_Icon34,  // 计算器
    &ui_font_Icon32,  // 秒表
    &ui_font_Icon28,  // 卡包
    &ui_font_Icon32,  // 运动
    &ui_font_Icon34,  // 心率
    &ui_font_Icon28,  // 湿度
    &ui_font_Icon30,  // 指南针
    &ui_font_Icon32,  // 游戏
    &ui_font_Icon32,  // 设置
    &ui_font_Icon32,  // 基础信息
    &ui_font_Icon32   // 关于
};

// ==================== 静态函数声明 ====================
static void menu_click_cb(lv_event_t* e);
static void ui_event_MenuPage_gesture(lv_event_t* e);
static void ui_event_MenuPage_scroll(lv_event_t* e);

// ==================== 事件回调函数 ====================
static void menu_click_cb(lv_event_t* e) {
    int index = (int)(uintptr_t)lv_event_get_user_data(e);
    LV_ASSERT(index >= 0 && index < MENU_ITEM_COUNT);
    if(index >= 0 && index < MENU_ITEM_COUNT) {
        page_Load(&SmartWatchPageStack, menu_pages[index]);
    }
}

// 手势回调
static void ui_event_MenuPage_gesture(lv_event_t* e){
    lv_indev_t *indev = lv_indev_get_act();
    LV_ASSERT_NULL(indev);
    if(lv_indev_get_gesture_dir(indev) == LV_DIR_RIGHT){
        pageStack_Back(&SmartWatchPageStack);
    }
}

// 滚动回调
static void ui_event_MenuPage_scroll(lv_event_t* e){
    ui_MenuPageScrollY = lv_obj_get_scroll_y(ui_MenuPage);
}



// ==================== 页面初始化 ====================
void ui_MenuPage_screen_init(void)
{
    CST816_Init_Task();
    // 如果已存在，只恢复滚动位置
    if(ui_MenuPage != NULL) {
        lv_obj_clear_flag(ui_MenuPage, LV_OBJ_FLAG_HIDDEN);
        lv_obj_scroll_to(ui_MenuPage, POS_X_DEFAULT, ui_MenuPageScrollY, LV_ANIM_OFF);
        lv_obj_invalidate(ui_MenuPage);
        return;
    }
    
    // 创建主容器
    ui_MenuPage = lv_obj_create(NULL);
    LV_ASSERT_NULL(ui_MenuPage);
    
    lv_obj_set_size(ui_MenuPage, PAGE_WIDTH, MENU_PAGE_HEIGHT);
    lv_obj_set_scrollbar_mode(ui_MenuPage, LV_SCROLLBAR_MODE_OFF);
    lv_obj_set_style_bg_color(ui_MenuPage, lv_color_hex(COLOR_BG_BLACK), LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui_MenuPage, LV_OPA_COVER, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_scroll_dir(ui_MenuPage, LV_DIR_VER);
    lv_obj_set_height(ui_MenuPage, MENU_ITEM_HEIGHT * MENU_ITEM_COUNT);
//    lv_obj_clear_flag(ui_MenuPage, LV_OBJ_FLAG_SCROLL_ELASTIC);

    
    // 创建12个菜单项
    for(int i = 0; i < MENU_ITEM_COUNT; i++) {
        // 创建面板
        lv_obj_t *panel = lv_obj_create(ui_MenuPage);
        LV_ASSERT_NULL(panel);
        lv_obj_set_size(panel, PAGE_WIDTH, MENU_ITEM_HEIGHT);
        lv_obj_set_style_bg_opa(panel, LV_OPA_TRANSP, LV_PART_MAIN | LV_STATE_DEFAULT);
        lv_obj_set_style_border_width(panel, LV_BORDER_WIDTH_NONE, LV_PART_MAIN | LV_STATE_DEFAULT);
        lv_obj_set_style_radius(panel, LV_RADIUS_NONE, LV_PART_MAIN | LV_STATE_DEFAULT);
        lv_obj_set_style_pad_all(panel, LV_PAD_NONE, LV_PART_MAIN);
        lv_obj_set_pos(panel, 0, i * MENU_ITEM_HEIGHT);
        
        // 按下效果
        lv_obj_set_style_bg_color(panel, lv_color_hex(MENU_PRESSED_BG_COLOR), LV_PART_MAIN | LV_STATE_PRESSED);
        lv_obj_set_style_bg_opa(panel, MENU_PRESSED_BG_OPA, LV_PART_MAIN | LV_STATE_PRESSED);
        
        // 图标按钮（圆形）
        lv_obj_t *icon_btn = lv_btn_create(panel);
        LV_ASSERT_NULL(icon_btn);
        lv_obj_set_size(icon_btn, MENU_ICON_BTN_SIZE, MENU_ICON_BTN_SIZE);
        lv_obj_set_align(icon_btn, LV_ALIGN_LEFT_MID);
        lv_obj_set_style_radius(icon_btn, MENU_ICON_BTN_RADIUS, LV_PART_MAIN | LV_STATE_DEFAULT);
        lv_obj_set_style_bg_color(icon_btn, lv_color_hex(menu_colors[i]), LV_PART_MAIN | LV_STATE_DEFAULT);
        lv_obj_set_style_bg_opa(icon_btn, LV_OPA_COVER, LV_PART_MAIN | LV_STATE_DEFAULT);
        lv_obj_clear_flag(icon_btn, LV_OBJ_FLAG_CLICKABLE);
        
        // 图标文字
        lv_obj_t *icon_label = lv_label_create(icon_btn);
        LV_ASSERT_NULL(icon_label);
        lv_label_set_text(icon_label, menu_icons[i]);
        lv_obj_center(icon_label);
        lv_obj_set_style_text_font(icon_label, menu_icon_fonts[i], LV_PART_MAIN | LV_STATE_DEFAULT);
        if(menu_colors[i] == COLOR_TEXT_WHITE) {
            lv_obj_set_style_text_color(icon_label, lv_color_hex(COLOR_TEXT_BLACK), LV_PART_MAIN | LV_STATE_DEFAULT);
        } else {
            lv_obj_set_style_text_color(icon_label, lv_color_hex(COLOR_TEXT_WHITE), LV_PART_MAIN | LV_STATE_DEFAULT);
        }
        
        // 中文标签（居中）
        lv_obj_t *ch_label = lv_label_create(panel);
        LV_ASSERT_NULL(ch_label);
        lv_label_set_text(ch_label, menu_texts[i]);
        lv_obj_set_align(ch_label, LV_ALIGN_CENTER);
        lv_obj_set_style_text_color(ch_label, lv_color_hex(COLOR_TEXT_WHITE), LV_PART_MAIN | LV_STATE_DEFAULT);
        lv_obj_set_style_text_letter_space(ch_label, MENU_TEXT_LETTER_SPACE, LV_PART_MAIN | LV_STATE_DEFAULT);
        lv_obj_set_style_text_font(ch_label, &ui_font_PingFangHeiTi28, LV_PART_MAIN | LV_STATE_DEFAULT);
        
        // 点击事件
        lv_obj_add_event_cb(panel, menu_click_cb, LV_EVENT_CLICKED, (void*)(uintptr_t)i);
    }
    
    // 恢复滚动位置
    lv_obj_scroll_to(ui_MenuPage, POS_X_DEFAULT, ui_MenuPageScrollY, LV_ANIM_OFF);
    
    // 添加手势事件
    lv_obj_add_event_cb(ui_MenuPage, ui_event_MenuPage_gesture, LV_EVENT_GESTURE, NULL);
    lv_obj_add_event_cb(ui_MenuPage, ui_event_MenuPage_scroll, LV_EVENT_SCROLL_END, NULL);
}

void ui_MenuPage_screen_deinit(void)
{
    // Menu 页面保留不删除，避免重复创建开销
}
