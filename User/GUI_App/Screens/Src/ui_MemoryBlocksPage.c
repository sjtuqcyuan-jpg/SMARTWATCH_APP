#include "../Inc/ui_MemoryBlocksPage.h"

// ==================== 游戏配置宏 ====================
#define MATRIX_SIZE                     4
#define TOTAL_BLOCKS                    (MATRIX_SIZE * MATRIX_SIZE)
#define HALF_BLOCKS                     (TOTAL_BLOCKS / 2)

// ==================== 页面布局宏 ====================
#define MEMORY_PAGE_BG_COLOR            COLOR_BG_BLACK
#define MEMORY_PAGE_BG_OPA              LV_OPA_COVER
#define MEMORY_PAGE_BORDER_WIDTH        LV_BORDER_WIDTH_NONE
#define MEMORY_PAGE_PAD_ALL             LV_PAD_NONE
#define MEMORY_PAGE_SCROLLBAR_MODE      LV_SCROLLBAR_MODE_OFF
#define MEMORY_PAGE_SIZE                PAGE_WIDTH
#define MEMORY_PAGE_HEIGHT_VAL          PAGE_HEIGHT

// ==================== 游戏容器宏 ====================
#define GAME_CONTAINER_SIZE             220
#define GAME_CONTAINER_BG_COLOR         COLOR_BG_BLACK
#define GAME_CONTAINER_BORDER_WIDTH     LV_BORDER_WIDTH_NONE
#define GAME_CONTAINER_PAD_ALL          LV_PAD_NONE

// ==================== 按钮网格宏 ====================
#define BUTTON_GAP                      4
#define MEMPORYBLOCK_BUTTON_RADIUS      8
#define BUTTON_BG_COLOR_FRONT           0xE67E22
#define BUTTON_BG_COLOR_BACK            0xB07010
#define BUTTON_BG_OPA                   LV_OPA_COVER
#define BUTTON_BORDER_WIDTH             LV_BORDER_WIDTH_NONE
#define BUTTON_TEXT_COLOR               COLOR_TEXT_WHITE
#define BUTTON_OPA_HIDDEN               0
#define BUTTON_OPA_VISIBLE              1

// ==================== 网格计算宏 ====================
#define MATRIX_SIZE_MINUS_ONE           (MATRIX_SIZE - 1)

// ==================== 字体样式宏 ====================
#define FONT_STYLE_DEFAULT              0

// ==================== 内存清零宏 ====================
#define MEMORY_CLEAR_VALUE              0

// ==================== 数字起始值宏 ====================
#define NUMBER_START_VALUE              1

// ==================== 重玩按钮宏 ====================
#define RETRY_BTN_WIDTH                 90
#define RETRY_BTN_HEIGHT                40
#define RETRY_BTN_Y_OFFSET              -20
#define RETRY_BTN_BG_COLOR              0xE67E22
#define RETRY_BTN_RADIUS                8
#define RETRY_BTN_X_OFFSET              0

// ==================== 居中偏移除数宏 ====================
#define CENTER_DIVISOR                  2

// ==================== 定时器宏 ====================
#define HIDE_DELAY_MS                   800

// ==================== 无效ID宏 ====================
#define INVALID_ID                      -1

// ==================== 字符串缓冲区宏 ====================
#define TEXT_BUF_SIZE                   10

// ==================== 游戏状态结构体 ====================
typedef struct{
    uint8_t matrix[TOTAL_BLOCKS];
    uint8_t buttonLabelOpa[TOTAL_BLOCKS];
    int8_t present_ID;
    int8_t previous_ID;
} memoryBlocks_t;

// ==================== 全局变量定义 ====================
lv_obj_t * ui_MemoryBlocksPage;
lv_obj_t * ui_MemoryBlocksPage_ScoreLabel;
lv_obj_t * ui_MemoryBlocksRetryButton;
lv_obj_t * memory_buttons[MATRIX_SIZE][MATRIX_SIZE];
lv_obj_t * memory_button_labels[MATRIX_SIZE][MATRIX_SIZE];
lv_timer_t * hide_timer = NULL;
static uint8_t timer_first_id;
static uint8_t timer_second_id;

const page MemoryBlocksPage = {ui_MemoryBlocksPage_screen_init, ui_MemoryBlocksPage_screen_deinit, &ui_MemoryBlocksPage};
memoryBlocks_t memoryBlocks;

// ==================== 静态函数声明 ====================
static void MemoryBlocks_Init(void);
static void randNumber_Generate(uint8_t matrix[], uint8_t totalCount, uint8_t halfCount);
static uint8_t game_Over(uint8_t matrix[]);
static void MemoryBlocks_UpdateAllButtons(void);
static void hide_button_cb(lv_timer_t * timer);
static void ui_event_ui_MemoryBlocksButtonMatrix(lv_event_t* e);
static void ui_event_MemoryBlocksRetryButton(lv_event_t* e);
static void set_page_style(lv_obj_t* page);
static void create_game_container(lv_obj_t* parent);
static void create_buttons_in_grid(lv_obj_t* parent);
static void create_retry_button(lv_obj_t* parent);

// ==================== 辅助函数 ====================
static void set_page_style(lv_obj_t* page)
{
    LV_ASSERT_NULL(page);
    lv_obj_set_style_bg_color(page, lv_color_hex(MEMORY_PAGE_BG_COLOR), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(page, MEMORY_PAGE_BG_OPA, LV_PART_MAIN);
    lv_obj_set_style_border_width(page, MEMORY_PAGE_BORDER_WIDTH, LV_PART_MAIN);
    lv_obj_set_style_pad_all(page, MEMORY_PAGE_PAD_ALL, LV_PART_MAIN);
    lv_obj_set_scrollbar_mode(page, MEMORY_PAGE_SCROLLBAR_MODE);
    lv_obj_clear_flag(page, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_size(page, MEMORY_PAGE_SIZE, MEMORY_PAGE_HEIGHT_VAL);
}

static void create_game_container(lv_obj_t* parent)
{
    lv_obj_t * game_container = lv_obj_create(parent);
    LV_ASSERT_NULL(game_container);
    lv_obj_set_size(game_container, GAME_CONTAINER_SIZE, GAME_CONTAINER_SIZE);
    lv_obj_center(game_container);
    lv_obj_set_style_bg_color(game_container, lv_color_hex(GAME_CONTAINER_BG_COLOR), LV_PART_MAIN);
    lv_obj_set_style_border_width(game_container, GAME_CONTAINER_BORDER_WIDTH, LV_PART_MAIN);
    lv_obj_set_style_pad_all(game_container, GAME_CONTAINER_PAD_ALL, LV_PART_MAIN);
    lv_obj_set_scrollbar_mode(game_container, MEMORY_PAGE_SCROLLBAR_MODE);
    lv_obj_clear_flag(game_container, LV_OBJ_FLAG_SCROLLABLE);
    
    create_buttons_in_grid(game_container);
}

static void create_buttons_in_grid(lv_obj_t* parent)
{
    uint16_t gap = BUTTON_GAP;
    uint16_t container_size = GAME_CONTAINER_SIZE;
    uint16_t btn_size = (container_size - MATRIX_SIZE_MINUS_ONE * gap) / MATRIX_SIZE;
    uint16_t actual_width = MATRIX_SIZE * btn_size + MATRIX_SIZE_MINUS_ONE * gap;
    uint16_t offset_x = (container_size - actual_width) / CENTER_DIVISOR;
    uint16_t offset_y = offset_x;
    
    for (uint8_t i = 0; i < MATRIX_SIZE; i++) {
        for (uint8_t j = 0; j < MATRIX_SIZE; j++) {
            uint16_t x = offset_x + j * (btn_size + gap);
            uint16_t y = offset_y + i * (btn_size + gap);
            
            lv_obj_t * btn = lv_btn_create(parent);
            LV_ASSERT_NULL(btn);
            lv_obj_set_pos(btn, x, y);
            lv_obj_set_size(btn, btn_size, btn_size);
            lv_obj_set_style_bg_color(btn, lv_color_hex(BUTTON_BG_COLOR_BACK), LV_PART_MAIN);
            lv_obj_set_style_bg_opa(btn, BUTTON_BG_OPA, LV_PART_MAIN);
            lv_obj_set_style_border_width(btn, BUTTON_BORDER_WIDTH, LV_PART_MAIN);
            lv_obj_set_style_radius(btn, MEMPORYBLOCK_BUTTON_RADIUS, LV_PART_MAIN);
            lv_obj_set_scrollbar_mode(btn, MEMORY_PAGE_SCROLLBAR_MODE);
            lv_obj_clear_flag(btn, LV_OBJ_FLAG_SCROLLABLE);
            
            lv_obj_t * label = lv_label_create(btn);
            LV_ASSERT_NULL(label);
            lv_label_set_text(label, "");
            lv_obj_center(label);
            lv_obj_set_style_text_font(label, &ui_font_SFcompactSemiBold20, LV_PART_MAIN);
            lv_obj_set_style_text_color(label, lv_color_hex(BUTTON_TEXT_COLOR), LV_PART_MAIN);
            
            memory_buttons[i][j] = btn;
            memory_button_labels[i][j] = label;
            
            lv_obj_add_event_cb(btn, ui_event_ui_MemoryBlocksButtonMatrix, LV_EVENT_CLICKED, NULL);
        }
    }
}

static void create_retry_button(lv_obj_t* parent)
{
    ui_MemoryBlocksRetryButton = lv_btn_create(parent);
    LV_ASSERT_NULL(ui_MemoryBlocksRetryButton);
    lv_obj_align(ui_MemoryBlocksRetryButton, LV_ALIGN_BOTTOM_MID, RETRY_BTN_X_OFFSET, RETRY_BTN_Y_OFFSET);
    lv_obj_set_size(ui_MemoryBlocksRetryButton, RETRY_BTN_WIDTH, RETRY_BTN_HEIGHT);
    lv_obj_set_style_bg_color(ui_MemoryBlocksRetryButton, lv_color_hex(RETRY_BTN_BG_COLOR), LV_PART_MAIN);
    lv_obj_set_style_radius(ui_MemoryBlocksRetryButton, RETRY_BTN_RADIUS, LV_PART_MAIN);
    lv_obj_set_scrollbar_mode(ui_MemoryBlocksRetryButton, MEMORY_PAGE_SCROLLBAR_MODE);
    lv_obj_clear_flag(ui_MemoryBlocksRetryButton, LV_OBJ_FLAG_SCROLLABLE);
    
    lv_obj_t * label = lv_label_create(ui_MemoryBlocksRetryButton);
    LV_ASSERT_NULL(label);
    lv_label_set_text(label, "Restart");
    lv_obj_center(label);
    lv_obj_set_style_text_font(label, &ui_font_SFcompactSemiBold20, FONT_STYLE_DEFAULT);
    lv_obj_set_style_text_color(label, lv_color_hex(BUTTON_TEXT_COLOR), LV_PART_MAIN);
    lv_obj_add_flag(ui_MemoryBlocksRetryButton, LV_OBJ_FLAG_HIDDEN);
    
    lv_obj_add_event_cb(ui_MemoryBlocksRetryButton, ui_event_MemoryBlocksRetryButton, LV_EVENT_CLICKED, NULL);
}

// ==================== 游戏逻辑函数 ====================
static void MemoryBlocks_Init(void)
{
    memoryBlocks.present_ID = INVALID_ID;
    memoryBlocks.previous_ID = INVALID_ID;
    memset(memoryBlocks.matrix, MEMORY_CLEAR_VALUE, sizeof(memoryBlocks.matrix));
    memset(memoryBlocks.buttonLabelOpa, MEMORY_CLEAR_VALUE, sizeof(memoryBlocks.buttonLabelOpa));
    
    randNumber_Generate(memoryBlocks.matrix, TOTAL_BLOCKS, HALF_BLOCKS);
}

static void randNumber_Generate(uint8_t matrix[], uint8_t totalCount, uint8_t halfCount)
{
    HardWare_RTCDateTime nowDateTime;
    HardWare_InterfaceData.RTCInterfaceData.getDateTime(&nowDateTime);
    srand(nowDateTime.second);
    
    for (uint8_t i = 0; i < totalCount; ++i) {
        matrix[i] = (i % halfCount) + NUMBER_START_VALUE;
    }
    
    for (uint8_t j = 0; j < totalCount; ++j) {
        uint8_t exchangeIndex = rand() % totalCount;
        uint8_t temp = matrix[j];
        matrix[j] = matrix[exchangeIndex];
        matrix[exchangeIndex] = temp;
    }
}

static uint8_t game_Over(uint8_t matrix[])
{
    for (uint8_t i = 0; i < TOTAL_BLOCKS; ++i) {
        if (matrix[i] != 0) {
            return 0;
        }
    }
    return 1;
}

static void MemoryBlocks_UpdateAllButtons(void)
{
    char text[TEXT_BUF_SIZE];
    for (uint8_t i = 0; i < MATRIX_SIZE; i++) {
        for (uint8_t j = 0; j < MATRIX_SIZE; j++) {
            uint8_t index = i * MATRIX_SIZE + j;
            lv_obj_t * label = memory_button_labels[i][j];
            lv_obj_t * btn = memory_buttons[i][j];
            
            if (memoryBlocks.matrix[index] == 0) {
                lv_label_set_text(label, "");
                lv_obj_set_style_bg_color(btn, lv_color_hex(COLOR_BG_BLACK), LV_PART_MAIN);
                lv_obj_set_style_bg_opa(btn, LV_OPA_TRANSP, LV_PART_MAIN);
                lv_obj_clear_flag(btn, LV_OBJ_FLAG_CLICKABLE);
            } else {
                if (memoryBlocks.buttonLabelOpa[index] == BUTTON_OPA_VISIBLE) {
                    sprintf(text, "%d", memoryBlocks.matrix[index]);
                    lv_label_set_text(label, text);
                    lv_obj_set_style_bg_color(btn, lv_color_hex(BUTTON_BG_COLOR_FRONT), LV_PART_MAIN);
                    lv_obj_set_style_bg_opa(btn, BUTTON_BG_OPA, LV_PART_MAIN);
                } else {
                    lv_label_set_text(label, "");
                    lv_obj_set_style_bg_color(btn, lv_color_hex(BUTTON_BG_COLOR_BACK), LV_PART_MAIN);
                    lv_obj_set_style_bg_opa(btn, BUTTON_BG_OPA, LV_PART_MAIN);
                }
                lv_obj_add_flag(btn, LV_OBJ_FLAG_CLICKABLE);
            }
        }
    }
}

// ==================== 定时器回调 ====================
static void hide_button_cb(lv_timer_t * timer)
{
    (void)timer;
    
    if (memoryBlocks.matrix[timer_first_id] != 0) {
        memoryBlocks.buttonLabelOpa[timer_first_id] = BUTTON_OPA_HIDDEN;
    }
    if (memoryBlocks.matrix[timer_second_id] != 0) {
        memoryBlocks.buttonLabelOpa[timer_second_id] = BUTTON_OPA_HIDDEN;
    }
    MemoryBlocks_UpdateAllButtons();
    
    memoryBlocks.present_ID = INVALID_ID;
    memoryBlocks.previous_ID = INVALID_ID;
    
    if (hide_timer) {
        lv_timer_del(hide_timer);
        hide_timer = NULL;
    }
}

// ==================== 事件回调函数 ====================
static void ui_event_ui_MemoryBlocksButtonMatrix(lv_event_t* e)
{
    lv_event_code_t code = lv_event_get_code(e);
    if (code == LV_EVENT_CLICKED) {
        if (hide_timer) {
            lv_timer_del(hide_timer);
            hide_timer = NULL;
            if (memoryBlocks.previous_ID != INVALID_ID && memoryBlocks.matrix[memoryBlocks.previous_ID] != BUTTON_OPA_HIDDEN) {
                memoryBlocks.buttonLabelOpa[memoryBlocks.previous_ID] = BUTTON_OPA_HIDDEN;
            }
            if (memoryBlocks.present_ID != INVALID_ID && memoryBlocks.matrix[memoryBlocks.present_ID] != BUTTON_OPA_HIDDEN) {
                memoryBlocks.buttonLabelOpa[memoryBlocks.present_ID] = BUTTON_OPA_HIDDEN;
            }
            memoryBlocks.present_ID = INVALID_ID;
            memoryBlocks.previous_ID = INVALID_ID;
            MemoryBlocks_UpdateAllButtons();
        }
        
        lv_obj_t * target = lv_event_get_target(e);
        
        for (uint8_t i = 0; i < MATRIX_SIZE; i++) {
            for (uint8_t j = 0; j < MATRIX_SIZE; j++) {
                if (memory_buttons[i][j] == target) {
                    uint8_t id = i * MATRIX_SIZE + j;
                    
                    if (memoryBlocks.matrix[id] == 0) {
                        return;
                    }
                    if (memoryBlocks.buttonLabelOpa[id] == BUTTON_OPA_VISIBLE) {
                        return;
                    }
                    
                    if (memoryBlocks.present_ID == INVALID_ID) {
                        memoryBlocks.present_ID = id;
                        memoryBlocks.buttonLabelOpa[id] = BUTTON_OPA_VISIBLE;
                        MemoryBlocks_UpdateAllButtons();
                    } else if (memoryBlocks.present_ID != id && memoryBlocks.previous_ID == INVALID_ID) {
                        memoryBlocks.previous_ID = memoryBlocks.present_ID;
                        memoryBlocks.present_ID = id;
                        memoryBlocks.buttonLabelOpa[memoryBlocks.present_ID] = BUTTON_OPA_VISIBLE;
                        MemoryBlocks_UpdateAllButtons();
                        
                        if (memoryBlocks.matrix[memoryBlocks.present_ID] == memoryBlocks.matrix[memoryBlocks.previous_ID]) {
                            memoryBlocks.matrix[memoryBlocks.present_ID] = 0;
                            memoryBlocks.matrix[memoryBlocks.previous_ID] = 0;
                            memoryBlocks.buttonLabelOpa[memoryBlocks.present_ID] = BUTTON_OPA_HIDDEN;
                            memoryBlocks.buttonLabelOpa[memoryBlocks.previous_ID] = BUTTON_OPA_HIDDEN;
                            MemoryBlocks_UpdateAllButtons();
                            
                            memoryBlocks.present_ID = INVALID_ID;
                            memoryBlocks.previous_ID = INVALID_ID;
                            
                            if (game_Over(memoryBlocks.matrix)) {
                                lv_obj_clear_flag(ui_MemoryBlocksRetryButton, LV_OBJ_FLAG_HIDDEN);
                            }
                        } else {
                            timer_first_id = memoryBlocks.previous_ID;
                            timer_second_id = memoryBlocks.present_ID;
                            hide_timer = lv_timer_create(hide_button_cb, HIDE_DELAY_MS, NULL);
                        }
                    }
                    return;
                }
            }
        }
    }
}

static void ui_event_MemoryBlocksRetryButton(lv_event_t* e)
{
    lv_event_code_t code = lv_event_get_code(e);
    if (code == LV_EVENT_CLICKED) {
        if (hide_timer) {
            lv_timer_del(hide_timer);
            hide_timer = NULL;
        }
        MemoryBlocks_Init();
        MemoryBlocks_UpdateAllButtons();
        lv_obj_add_flag(ui_MemoryBlocksRetryButton, LV_OBJ_FLAG_HIDDEN);
    }
}

// ==================== 页面初始化和反初始化 ====================
void ui_MemoryBlocksPage_screen_init(void)
{
    ui_MemoryBlocksPage = lv_obj_create(NULL);
    LV_ASSERT_NULL(ui_MemoryBlocksPage);
    set_page_style(ui_MemoryBlocksPage);
    
    create_game_container(ui_MemoryBlocksPage);
    create_retry_button(ui_MemoryBlocksPage);
    
    MemoryBlocks_Init();
    MemoryBlocks_UpdateAllButtons();
}

void ui_MemoryBlocksPage_screen_deinit(void)
{
    if (ui_MemoryBlocksPage != NULL) {
        lv_obj_del(ui_MemoryBlocksPage);
        ui_MemoryBlocksPage = NULL;
    }
}
