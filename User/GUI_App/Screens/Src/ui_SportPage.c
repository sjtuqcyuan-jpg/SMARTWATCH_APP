// ui_SportPage.c
#include "../Inc/ui_SportPage.h"

// ==================== 页面布局宏 ====================
#define SPORT_PAGE_WIDTH                240
#define SPORT_PAGE_HEIGHT               280
#define SPORT_PAGE_BG_COLOR             COLOR_BG_BLACK
#define SPORT_PAGE_BG_OPA               LV_OPA_COVER
#define SPORT_PAGE_SCROLLBAR_MODE       LV_SCROLLBAR_MODE_OFF
#define SPORT_PAGE_CONTAINER_Y_OFFSET   -10

#define MENU_PANEL_WIDTH                240
#define MENU_PANEL_HEIGHT               70
#define MENU_PANEL_BG_OPA               LV_OPA_TRANSP
#define MENU_PANEL_BORDER_WIDTH         0
#define MENU_PANEL_RADIUS               0
#define MENU_PANEL_PAD_ALL              0

#define MENU_PANEL_PRESSED_BG_COLOR     0x1C1C1D
#define MENU_PANEL_PRESSED_BG_OPA       100

#define MENU_LABEL_TEXT_OPA             LV_OPA_COVER
#define MENU_LABEL_LETTER_SPACE         4

// ==================== 菜单项配置 ====================
#define MENU_ITEM_COUNT                 3

static const char* menu_texts[MENU_ITEM_COUNT] = {"走路", "跑步", "总步数"};
static const page* menu_pages[MENU_ITEM_COUNT] = {&WalkingPage, &RunningPage, &TotalStepPage};
// 每个标签的垂直偏移量（正数向下，负数向上）
static const int8_t label_y_offsets[MENU_ITEM_COUNT] = {5, 0, 0};

// ==================== 全局变量定义 ====================
lv_obj_t * ui_SportPage;

const page SportPage = {ui_SportPage_screen_init, ui_SportPage_screen_deinit, &ui_SportPage};

// ==================== 静态函数声明 ====================
static void ui_event_SportPage(lv_event_t *e);
static void menu_click_cb(lv_event_t *e);

// ==================== 事件回调函数 ====================
static void ui_event_SportPage(lv_event_t *e)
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

static void menu_click_cb(lv_event_t *e)
{
    LV_ASSERT_NULL(e);
    
    int index = (int)(uintptr_t)lv_event_get_user_data(e);
    if (index >= 0 && index < MENU_ITEM_COUNT) {
        page_Load(&SmartWatchPageStack, menu_pages[index]);
    }
}

// ==================== 创建菜单项辅助函数 ====================
static void create_menu_item(lv_obj_t *parent, int index)
{
    if(sportMode_Flag){
        osEventFlagsSet(EventFlagsHandle, EVENT_FLAG_EXITSPORTMODE);
    }
    // 创建面板
    lv_obj_t *panel = lv_obj_create(parent);
    LV_ASSERT_NULL(panel);
    lv_obj_set_size(panel, MENU_PANEL_WIDTH, MENU_PANEL_HEIGHT);
    lv_obj_set_style_bg_opa(panel, MENU_PANEL_BG_OPA, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_border_width(panel, MENU_PANEL_BORDER_WIDTH, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_radius(panel, MENU_PANEL_RADIUS, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_pad_all(panel, MENU_PANEL_PAD_ALL, LV_PART_MAIN);
    lv_obj_add_flag(panel, LV_OBJ_FLAG_CLICKABLE);
    
    // 按下效果
    lv_obj_set_style_bg_color(panel, lv_color_hex(MENU_PANEL_PRESSED_BG_COLOR), 
                               LV_PART_MAIN | LV_STATE_PRESSED);
    lv_obj_set_style_bg_opa(panel, MENU_PANEL_PRESSED_BG_OPA, 
                             LV_PART_MAIN | LV_STATE_PRESSED);
    
    // 中文标签 - 居中后单独调整偏移
    lv_obj_t *ch_label = lv_label_create(panel);
    LV_ASSERT_NULL(ch_label);
    lv_label_set_text(ch_label, menu_texts[index]);
    lv_obj_set_align(ch_label, LV_ALIGN_CENTER);
    // 根据偏移量调整位置：走路下移5px，总步数上移5px
    lv_obj_set_pos(ch_label, POS_X_DEFAULT, label_y_offsets[index]);
    lv_obj_set_style_text_color(ch_label, lv_color_hex(COLOR_TEXT_WHITE), 
                                 LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_opa(ch_label, MENU_LABEL_TEXT_OPA, LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_letter_space(ch_label, MENU_LABEL_LETTER_SPACE, 
                                        LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ch_label, &ui_font_PingFangHeiTi28, 
                                LV_PART_MAIN | LV_STATE_DEFAULT);
    
    // 注册点击事件
    lv_obj_add_event_cb(panel, menu_click_cb, LV_EVENT_CLICKED, (void*)(uintptr_t)index);
}

// ==================== 页面初始化 ====================
void ui_SportPage_screen_init(void)
{
    // 如果页面已存在，刷新并返回
    if (ui_SportPage != NULL) {
        lv_obj_invalidate(ui_SportPage);
        return;
    }
    
    // 创建主页面
    ui_SportPage = lv_obj_create(NULL);
    LV_ASSERT_NULL(ui_SportPage);
    lv_obj_set_size(ui_SportPage, SPORT_PAGE_WIDTH, SPORT_PAGE_HEIGHT);
    lv_obj_set_style_bg_color(ui_SportPage, lv_color_hex(SPORT_PAGE_BG_COLOR), 
                               LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui_SportPage, SPORT_PAGE_BG_OPA, 
                             LV_PART_MAIN | LV_STATE_DEFAULT);
    
    // 明确禁用滚动
    lv_obj_clear_flag(ui_SportPage, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_scrollbar_mode(ui_SportPage, SPORT_PAGE_SCROLLBAR_MODE);
    
    // 内容容器 - 整体上移
    lv_obj_t *container = lv_obj_create(ui_SportPage);
    LV_ASSERT_NULL(container);
    lv_obj_set_size(container, SPORT_PAGE_WIDTH, SPORT_PAGE_HEIGHT);
    lv_obj_set_align(container, LV_ALIGN_CENTER);
    lv_obj_set_y(container, SPORT_PAGE_CONTAINER_Y_OFFSET);
    lv_obj_set_style_bg_opa(container, LV_OPA_TRANSP, LV_PART_MAIN);
    lv_obj_set_style_border_width(container, LV_BORDER_WIDTH_NONE, LV_PART_MAIN);
    lv_obj_set_style_pad_all(container, 0, LV_PART_MAIN);
    
    // 使用 flex 布局
    lv_obj_set_flex_flow(container, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_row(container, 0, LV_PART_MAIN);
    
    // 容器本身也不可滚动
    lv_obj_clear_flag(container, LV_OBJ_FLAG_SCROLLABLE);
    
    // 创建3个菜单项
    for (int i = 0; i < MENU_ITEM_COUNT; i++) {
        create_menu_item(container, i);
    }
    
    // 注册页面手势事件
    lv_obj_add_event_cb(ui_SportPage, ui_event_SportPage, LV_EVENT_GESTURE, NULL);
}

// ==================== 页面反初始化 ====================
void ui_SportPage_screen_deinit(void)
{
    if (ui_SportPage != NULL) {
        lv_obj_del(ui_SportPage);
        ui_SportPage = NULL;
    }
}
