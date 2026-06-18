#include "../Inc/ui_Game2048Page.h"

// ==================== 页面布局宏定义 ====================
#define GAME2048_PAGE_BG_COLOR          0x000000
#define GAME2048_PAGE_BG_OPA            255

#define GAME_CONTAINER_SIZE             200
#define GAME_CONTAINER_Y_OFFSET         20
#define GAME_CONTAINER_GAP              4
#define GAME_CONTAINER_BORDER_WIDTH     0
#define GAME_CONTAINER_PAD_ALL          0

#define GAME_BUTTON_RADIUS              4
#define GAME_BUTTON_BORDER_WIDTH        0

#define REPLAY_BTN_WIDTH                85
#define REPLAY_BTN_HEIGHT               35
#define REPLAY_BTN_X_OFFSET             17
#define REPLAY_BTN_Y_OFFSET             8
#define REPLAY_BTN_BG_COLOR             0x8E8E93

#define REPLAY_LABEL_ALIGN              LV_ALIGN_LEFT_MID
#define REPLAY_LABEL_X_OFFSET           0
#define REPLAY_LABEL_Y_OFFSET           0
#define REPLAY_LABEL_TEXT_COLOR         0xFFFFFF

#define SCORE_BTN_WIDTH                 85
#define SCORE_BTN_HEIGHT                35
#define SCORE_BTN_X_OFFSET              -17
#define SCORE_BTN_Y_OFFSET              8
#define SCORE_BTN_BG_COLOR              0xE67E22

#define SCORE_LABEL_ALIGN               LV_ALIGN_CENTER
#define SCORE_LABEL_X_OFFSET            0
#define SCORE_LABEL_Y_OFFSET            0
#define SCORE_LABEL_TEXT_COLOR          0xFFFFFF

#define SCORE_TEXT_BUFFER_SIZE          20
#define MATRIX_SIZE_MINUS_ONE           (MATRIX_SIZE - 1)

// ==================== 游戏逻辑宏定义 ====================
#define TEXT_COLOR_THRESHOLD            512
#define TEXT_BUFFER_SIZE                10
#define FIRST_CHILD_INDEX               0
#define ARRAY_INDEX_OFFSET              1
#define BASE_NUMBER                     1
#define CALC_NUM_VALUE(exp)             (BASE_NUMBER << (exp))
#define MOVE_FAILED                     0
#define MOVE_SUCCESS                    1
#define GAME_NOT_OVER                   0
#define GAME_OVER                       1

// ==================== 手势方向宏定义 ====================
#define GESTURE_DIR_LEFT                LV_DIR_LEFT
#define GESTURE_DIR_RIGHT               LV_DIR_RIGHT
#define GESTURE_DIR_TOP                 LV_DIR_TOP
#define GESTURE_DIR_BOTTOM              LV_DIR_BOTTOM

// ==================== 栈操作宏定义 ====================
#define STACK_OPERATION_SUCCESS         0
#define STACK_OPERATION_FAILED          1
#define STACK_EMPTY                     1
#define STACK_NOT_EMPTY                 0
#define STACK_TOP_INITIAL_VALUE         0

// ==================== 数字颜色宏定义 ====================
#define NUM_VALUE_EMPTY                 0
#define NUM_VALUE_2                     2
#define NUM_VALUE_4                     4
#define NUM_VALUE_8                     8
#define NUM_VALUE_16                    16
#define NUM_VALUE_32                    32
#define NUM_VALUE_64                    64
#define NUM_VALUE_128                   128
#define NUM_VALUE_256                   256
#define NUM_VALUE_512                   512
#define NUM_VALUE_1024                  1024
#define NUM_VALUE_2048                  2048

// ==================== 随机数生成宏定义 ====================
#define RANDOM_4_PROBABILITY            10      // 10% 概率生成4
#define RANDOM_2_VALUE                  1       // 表示数字2（2^1）
#define RANDOM_4_VALUE                  2       // 表示数字4（2^2）
#define RANDOM_DIVISOR                  100     // 百分比分母

// ==================== 初始化标志宏定义 ====================
#define INITIALIZED_FLAG_FALSE          0
#define INITIALIZED_FLAG_TRUE           1

// ==================== 坐标索引宏定义 ====================
#define POS_X_INDEX                     0
#define POS_Y_INDEX                     1
#define POS_DIMENSION                   2       // 位置数组维度（x和y）

// ==================== 数组&栈深度宏 ====================
#define MATRIX_SIZE 4
#define STACK_DEPTH 4

// ==================== 按钮颜色宏 ====================
#define GAME_2048_TEXT_BLACK_COLOR      lv_color_hex(0X000000)
#define GAME_2048_TEXT_WHITE_COLOR      lv_color_hex(0Xffffff)

#define GAME_2048_NUMBER_EMPTY_COLOR    lv_color_hex(0x023535)
#define GAME_2048_NUMBER_2_COLOR        lv_color_hex(0x023535)
#define GAME_2048_NUMBER_4_COLOR        lv_color_hex(0x265C4B)
#define GAME_2048_NUMBER_8_COLOR        lv_color_hex(0x146551)
#define GAME_2048_NUMBER_16_COLOR       lv_color_hex(0x146551)
#define GAME_2048_NUMBER_32_COLOR       lv_color_hex(0x007566)
#define GAME_2048_NUMBER_64_COLOR       lv_color_hex(0x007566)
#define GAME_2048_NUMBER_128_COLOR      lv_color_hex(0x009A8D)
#define GAME_2048_NUMBER_256_COLOR      lv_color_hex(0x008F8C)
#define GAME_2048_NUMBER_512_COLOR      lv_color_hex(0x0CABAB)
#define GAME_2048_NUMBER_1024_COLOR     lv_color_hex(0x8FC1B5)
#define GAME_2048_NUMBER_2048_COLOR     lv_color_hex(0x8FD1B5)

// ==================== 栈操作偏移量宏定义 ====================
#define STACK_TOP_OFFSET_LAST           -1      // 栈顶元素偏移
#define STACK_TOP_OFFSET_SECOND         -2      // 栈顶第二个元素偏移
#define VALUE_INCREMENT                 1       // 数值增量（合并后指数+1）
// ==================== 移动操作宏定义 ====================
#define STACK_TOP_MIN_FOR_MERGE         1       // 栈顶至少需要2个元素才能合并
#define SCORE_SHIFT_OFFSET              1       // 分数计算偏移量

typedef struct{
    uint8_t gameOver_Flag;
    uint16_t totalScore;
    uint8_t matrix[MATRIX_SIZE][MATRIX_SIZE];
    const char* game2048ButtonMatrix[MATRIX_SIZE * MATRIX_SIZE + MATRIX_SIZE];
}game2048_t;

typedef struct {
    uint16_t data[STACK_DEPTH];
    uint8_t top;
}stack_t;

lv_obj_t * ui_Game2048Page;
lv_obj_t * ui_Game2048Pagereplaybtn;
lv_obj_t * ui_Game2048Page_ScoreLabel;
lv_obj_t * game_buttons[MATRIX_SIZE][MATRIX_SIZE];  // 全局按钮数组
const page Game2048Page = {ui_Game2048Page_screen_init, ui_Game2048Page_screen_deinit, &ui_Game2048Page};
game2048_t game2048;
const char* game2048NumberString[] = {"2", "4", "8", "16", "32", "64", "128", "256", "512", "1024", "2048"};

static lv_color_t get_num_color(uint16_t num);
static void Game2048_addRandom(uint8_t matrix[][4]);
static void Game2048_UpdateAllButtons(void);
static void Game2048_Init(void);
static uint8_t Game2048_Over(uint8_t matrix[][4]);
static uint8_t move_Up(uint16_t* totalScore, uint8_t matrix[][MATRIX_SIZE]);
static uint8_t move_Down(uint16_t* totalScore, uint8_t matrix[][MATRIX_SIZE]);
static uint8_t move_Left(uint16_t* totalScore, uint8_t matrix[][MATRIX_SIZE]);
static uint8_t move_Right(uint16_t* totalScore, uint8_t matrix[][MATRIX_SIZE]);

static void Game2048_UpdateAllButtons(void)
{
    char text[TEXT_BUFFER_SIZE];
    
    for (uint8_t i = 0; i < MATRIX_SIZE; i++) {
        for (uint8_t j = 0; j < MATRIX_SIZE; j++) {
            lv_obj_t *btn = game_buttons[i][j];
            LV_ASSERT_NULL(btn);
            
            lv_obj_t *label = lv_obj_get_child(btn, FIRST_CHILD_INDEX);
            LV_ASSERT_NULL(label);
            
            if (game2048.matrix[i][j] != 0) {
                snprintf(text, sizeof(text), "%s", 
                         game2048NumberString[game2048.matrix[i][j] - ARRAY_INDEX_OFFSET]);
                lv_label_set_text(label, text);
                
                // 根据数字大小设置背景颜色
                uint16_t num = CALC_NUM_VALUE(game2048.matrix[i][j]);
                lv_obj_set_style_bg_color(btn, get_num_color(num), LV_PART_MAIN);
                
                // 设置文字颜色（大于阈值时使用黑色文字）
                if (num > TEXT_COLOR_THRESHOLD) {
                    lv_obj_set_style_text_color(label, GAME_2048_TEXT_BLACK_COLOR, LV_PART_MAIN);
                } else {
                    lv_obj_set_style_text_color(label, GAME_2048_TEXT_WHITE_COLOR, LV_PART_MAIN);
                }
            } else {
                lv_label_set_text(label, "");
                lv_obj_set_style_bg_color(btn, GAME_2048_NUMBER_EMPTY_COLOR, LV_PART_MAIN);
            }
        }
    }
}

static void ui_event_Game2048Page(lv_event_t *e)
{
    LV_ASSERT_NULL(e);
    
    lv_event_code_t event_code = lv_event_get_code(e);
    if (event_code == LV_EVENT_GESTURE) {
        lv_indev_t *indev = lv_indev_get_act();
        LV_ASSERT_NULL(indev);
        
        game2048.gameOver_Flag = Game2048_Over(game2048.matrix);
        
        if (game2048.gameOver_Flag == GAME_NOT_OVER) {
            uint8_t moved_Flag = MOVE_FAILED;
            lv_dir_t gesture_dir = lv_indev_get_gesture_dir(indev);
            
            if (gesture_dir == GESTURE_DIR_LEFT) {
                moved_Flag = move_Left(&game2048.totalScore, game2048.matrix);
            } else if (gesture_dir == GESTURE_DIR_RIGHT) {
                moved_Flag = move_Right(&game2048.totalScore, game2048.matrix);
            } else if (gesture_dir == GESTURE_DIR_TOP) {
                moved_Flag = move_Up(&game2048.totalScore, game2048.matrix);
            } else if (gesture_dir == GESTURE_DIR_BOTTOM) {
                moved_Flag = move_Down(&game2048.totalScore, game2048.matrix);
            }
            
            if (moved_Flag == MOVE_SUCCESS) {
                Game2048_addRandom(game2048.matrix);
                Game2048_UpdateAllButtons();
                
                char stringBuf[TEXT_BUFFER_SIZE];
                snprintf(stringBuf, sizeof(stringBuf), "Score:%d", game2048.totalScore);
                lv_label_set_text(ui_Game2048Page_ScoreLabel, stringBuf);
            }
        }
    }
}

static void ui_event_ui_Game2048Pagereplaybtn(lv_event_t * e){
    lv_event_code_t event_code = lv_event_get_code(e);
    if(event_code == LV_EVENT_CLICKED){
        Game2048_Init();
        char stringBuf[TEXT_BUFFER_SIZE];
        sprintf(stringBuf, "Score:%d", game2048.totalScore);
        lv_label_set_text(ui_Game2048Page_ScoreLabel, (const char*)stringBuf);
    }
}

// ==================== 页面初始化函数 ====================
void ui_Game2048Page_screen_init(void)
{
    char stringBuf[SCORE_TEXT_BUFFER_SIZE];
    
    ui_Game2048Page = lv_obj_create(NULL);
    LV_ASSERT_NULL(ui_Game2048Page);
    lv_obj_set_style_bg_color(ui_Game2048Page, lv_color_hex(GAME2048_PAGE_BG_COLOR), 
                               LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_bg_opa(ui_Game2048Page, GAME2048_PAGE_BG_OPA, 
                             LV_PART_MAIN | LV_STATE_DEFAULT);
    
    // 创建游戏网格容器 - 200x200
    lv_obj_t *game_container = lv_obj_create(ui_Game2048Page);
    LV_ASSERT_NULL(game_container);
    lv_obj_set_size(game_container, GAME_CONTAINER_SIZE, GAME_CONTAINER_SIZE);
    lv_obj_center(game_container);
    lv_obj_set_y(game_container, GAME_CONTAINER_Y_OFFSET);
    lv_obj_set_style_bg_color(game_container, lv_color_hex(GAME2048_PAGE_BG_COLOR), LV_PART_MAIN);
    lv_obj_set_style_border_width(game_container, GAME_CONTAINER_BORDER_WIDTH, LV_PART_MAIN);
    lv_obj_set_style_pad_all(game_container, GAME_CONTAINER_PAD_ALL, LV_PART_MAIN);
    
    // 计算按钮尺寸
    uint16_t gap = GAME_CONTAINER_GAP;
    uint16_t container_width = GAME_CONTAINER_SIZE;
    uint16_t container_height = GAME_CONTAINER_SIZE;
    
    uint16_t btn_width = (container_width - MATRIX_SIZE_MINUS_ONE * gap) / MATRIX_SIZE;
    uint16_t btn_height = (container_height - MATRIX_SIZE_MINUS_ONE * gap) / MATRIX_SIZE;
    
    // 循环创建 4x4 按钮
    for (uint8_t i = 0; i < MATRIX_SIZE; i++) {
        for (uint8_t j = 0; j < MATRIX_SIZE; j++) {
            // 创建按钮
            lv_obj_t *btn = lv_btn_create(game_container);
            LV_ASSERT_NULL(btn);
            
            uint16_t x = j * (btn_width + gap);
            uint16_t y = i * (btn_height + gap);
            
            lv_obj_set_pos(btn, x, y);
            lv_obj_set_size(btn, btn_width, btn_height);
            lv_obj_set_style_bg_color(btn, GAME_2048_NUMBER_EMPTY_COLOR, LV_PART_MAIN);
            lv_obj_set_style_bg_opa(btn, LV_OPA_COVER, LV_PART_MAIN);
            lv_obj_set_style_border_width(btn, GAME_BUTTON_BORDER_WIDTH, LV_PART_MAIN);
            lv_obj_set_style_radius(btn, GAME_BUTTON_RADIUS, LV_PART_MAIN);
            lv_obj_clear_flag(btn, LV_OBJ_FLAG_CLICKABLE);
            
            // 创建按钮上的文字标签
            lv_obj_t *label = lv_label_create(btn);
            LV_ASSERT_NULL(label);
            lv_label_set_text(label, "");
            lv_obj_center(label);
            lv_obj_set_style_text_font(label, &ui_font_SFcompactSemiBold20, LV_PART_MAIN);
            
            // 保存到全局数组
            game_buttons[i][j] = btn;
        }
    }
    
    // 创建重玩按钮
    ui_Game2048Pagereplaybtn = lv_btn_create(ui_Game2048Page);
    LV_ASSERT_NULL(ui_Game2048Pagereplaybtn);
    lv_obj_align(ui_Game2048Pagereplaybtn, LV_ALIGN_TOP_LEFT, REPLAY_BTN_X_OFFSET, REPLAY_BTN_Y_OFFSET);
    lv_obj_set_size(ui_Game2048Pagereplaybtn, REPLAY_BTN_WIDTH, REPLAY_BTN_HEIGHT);
    lv_obj_set_style_bg_color(ui_Game2048Pagereplaybtn, lv_color_hex(REPLAY_BTN_BG_COLOR), LV_PART_MAIN);
    
    lv_obj_t *ui_Game2048Pagereplaylabel = lv_label_create(ui_Game2048Pagereplaybtn);
    LV_ASSERT_NULL(ui_Game2048Pagereplaylabel);
    lv_label_set_text(ui_Game2048Pagereplaylabel, "Restart");
    lv_obj_align(ui_Game2048Pagereplaylabel, REPLAY_LABEL_ALIGN, REPLAY_LABEL_X_OFFSET, REPLAY_LABEL_Y_OFFSET);
    lv_obj_set_style_text_color(ui_Game2048Pagereplaylabel, lv_color_hex(REPLAY_LABEL_TEXT_COLOR), 
                                 LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui_Game2048Pagereplaylabel, &ui_font_SFcompactSemiBold20, LV_PART_MAIN);

    // 创建分数标签
    lv_obj_t *ui_Game2048PageScorebtn = lv_btn_create(ui_Game2048Page);
    LV_ASSERT_NULL(ui_Game2048PageScorebtn);
    lv_obj_align(ui_Game2048PageScorebtn, LV_ALIGN_TOP_RIGHT, SCORE_BTN_X_OFFSET, SCORE_BTN_Y_OFFSET);
    lv_obj_set_size(ui_Game2048PageScorebtn, SCORE_BTN_WIDTH, SCORE_BTN_HEIGHT);
    lv_obj_set_style_bg_color(ui_Game2048PageScorebtn, lv_color_hex(SCORE_BTN_BG_COLOR), LV_PART_MAIN);
    
    ui_Game2048Page_ScoreLabel = lv_label_create(ui_Game2048PageScorebtn);
    LV_ASSERT_NULL(ui_Game2048Page_ScoreLabel);
    lv_label_set_text(ui_Game2048Page_ScoreLabel, "Score: 0");
    lv_obj_align(ui_Game2048Page_ScoreLabel, SCORE_LABEL_ALIGN, SCORE_LABEL_X_OFFSET, SCORE_LABEL_Y_OFFSET);
    lv_obj_set_style_text_color(ui_Game2048Page_ScoreLabel, lv_color_hex(SCORE_LABEL_TEXT_COLOR), 
                                 LV_PART_MAIN | LV_STATE_DEFAULT);
    lv_obj_set_style_text_font(ui_Game2048Page_ScoreLabel, &ui_font_SFcompactSemiBold20, LV_PART_MAIN);
    
    // 初始化游戏
    Game2048_Init();
    snprintf(stringBuf, sizeof(stringBuf), "Score:%d", game2048.totalScore);
    lv_label_set_text(ui_Game2048Page_ScoreLabel, stringBuf);
    
    // 添加事件回调
    lv_obj_add_event_cb(ui_Game2048Page, ui_event_Game2048Page, LV_EVENT_GESTURE, NULL);
    lv_obj_add_event_cb(ui_Game2048Pagereplaybtn, ui_event_ui_Game2048Pagereplaybtn, LV_EVENT_CLICKED, NULL);
}

static void stack_Init(stack_t *stack)
{
    LV_ASSERT_NULL(stack);
    
    memset(stack->data, STACK_TOP_INITIAL_VALUE, sizeof(stack->data));
    stack->top = STACK_TOP_INITIAL_VALUE;
}

static uint8_t stack_Push(stack_t *stack, uint16_t datain)
{
    LV_ASSERT_NULL(stack);
    
    if (stack->top >= STACK_DEPTH) {
        return STACK_OPERATION_FAILED;
    }
    stack->data[stack->top++] = datain;
    return STACK_OPERATION_SUCCESS;
}

static uint8_t stack_Pop(stack_t *stack)
{
    LV_ASSERT_NULL(stack);
    
    if (stack->top == STACK_TOP_INITIAL_VALUE) {
        return STACK_OPERATION_FAILED;
    }
    stack->top--;
    stack->data[stack->top] = STACK_TOP_INITIAL_VALUE;
    return STACK_OPERATION_SUCCESS;
}

static uint8_t stack_isEmpty(stack_t *stack)
{
    LV_ASSERT_NULL(stack);
    
    return (stack->top == STACK_TOP_INITIAL_VALUE) ? STACK_EMPTY : STACK_NOT_EMPTY;
}

static lv_color_t get_num_color(uint16_t num)
{
    lv_color_t color;
    
    switch (num) {
        case NUM_VALUE_EMPTY:
            color = GAME_2048_NUMBER_EMPTY_COLOR;
            break;
        case NUM_VALUE_2:
            color = GAME_2048_NUMBER_2_COLOR;
            break;
        case NUM_VALUE_4:
            color = GAME_2048_NUMBER_4_COLOR;
            break;
        case NUM_VALUE_8:
            color = GAME_2048_NUMBER_8_COLOR;
            break;
        case NUM_VALUE_16:
            color = GAME_2048_NUMBER_16_COLOR;
            break;
        case NUM_VALUE_32:
            color = GAME_2048_NUMBER_32_COLOR;
            break;
        case NUM_VALUE_64:
            color = GAME_2048_NUMBER_64_COLOR;
            break;
        case NUM_VALUE_128:
            color = GAME_2048_NUMBER_128_COLOR;
            break;
        case NUM_VALUE_256:
            color = GAME_2048_NUMBER_256_COLOR;
            break;
        case NUM_VALUE_512:
            color = GAME_2048_NUMBER_512_COLOR;
            break;
        case NUM_VALUE_1024:
            color = GAME_2048_NUMBER_1024_COLOR;
            break;
        case NUM_VALUE_2048:
            color = GAME_2048_NUMBER_2048_COLOR;
            break;
        default:
            color = GAME_2048_NUMBER_EMPTY_COLOR;
            break;
    }
    return color;
}

static void Game2048_addRandom(uint8_t matrix[][MATRIX_SIZE])
{
    static uint8_t initialized_Flag = INITIALIZED_FLAG_FALSE;
    uint8_t emptyPosMatrix[MATRIX_SIZE * MATRIX_SIZE][POS_DIMENSION] = {{0}};
    uint8_t emptyPosCount = 0;
    uint8_t x = 0, y = 0;
    uint8_t emptyPosIndex = 0;
    uint8_t randomNum = 0;
    
    if (initialized_Flag == INITIALIZED_FLAG_FALSE) {
        HardWare_RTCDateTime nowDateTime;
        HardWare_InterfaceData.RTCInterfaceData.getDateTime(&nowDateTime);
        uint16_t second = nowDateTime.second;
        srand(second);
        initialized_Flag = INITIALIZED_FLAG_TRUE;
    }
    
    for (uint8_t i = 0; i < MATRIX_SIZE; ++i) {
        for (uint8_t j = 0; j < MATRIX_SIZE; ++j) {
            if (matrix[i][j] == NUM_VALUE_EMPTY) {
                emptyPosMatrix[emptyPosCount][POS_X_INDEX] = i;
                emptyPosMatrix[emptyPosCount][POS_Y_INDEX] = j;
                emptyPosCount++;
            }
        }
    }
    
    if (emptyPosCount > 0) {
        emptyPosIndex = rand() % emptyPosCount;
        x = emptyPosMatrix[emptyPosIndex][POS_X_INDEX];
        y = emptyPosMatrix[emptyPosIndex][POS_Y_INDEX];
        // 90%概率生成2，10%概率生成4
        randomNum = (rand() % RANDOM_DIVISOR < RANDOM_4_PROBABILITY) ? RANDOM_4_VALUE : RANDOM_2_VALUE;
        matrix[x][y] = randomNum;
    }
}


static void Game2048_Init(void){
    game2048.gameOver_Flag = GAME_NOT_OVER;
    game2048.totalScore = 0;
    memset(game2048.matrix, ZERO_VALUE, sizeof(game2048.matrix));
    
    // 初始化两个随机数字
    Game2048_addRandom(game2048.matrix);
    Game2048_addRandom(game2048.matrix);
    
    // 更新所有按钮显示
    Game2048_UpdateAllButtons();
}

static uint8_t Game2048_Over(uint8_t matrix[][MATRIX_SIZE]){
    for(uint8_t i = 0; i < MATRIX_SIZE; ++i){
        for(uint8_t j = 0; j < MATRIX_SIZE; ++j){
            if(matrix[i][j] == 0){
                return 0;  // 还有空格子，未结束
            }
        }
    }
    return 1;  // 没有空格子，游戏结束
}


static uint8_t move_Up(uint16_t* totalScore, uint8_t matrix[][MATRIX_SIZE])
{
    stack_t game2048Stack;
    uint8_t moved_Flag = MOVE_FAILED;
    
    for (uint8_t j = 0; j < MATRIX_SIZE; ++j) {
        stack_Init(&game2048Stack);
        
        for (uint8_t i = 0; i < MATRIX_SIZE; ++i) {
            if (matrix[MATRIX_SIZE_MINUS_ONE - i][j] != NUM_VALUE_EMPTY) {
                stack_Push(&game2048Stack, matrix[MATRIX_SIZE_MINUS_ONE - i][j]);
            }
            
            while (game2048Stack.top > STACK_TOP_MIN_FOR_MERGE) {
                if (game2048Stack.data[game2048Stack.top + STACK_TOP_OFFSET_LAST] == 
                    game2048Stack.data[game2048Stack.top + STACK_TOP_OFFSET_SECOND]) {
                    uint8_t temp = game2048Stack.data[game2048Stack.top + STACK_TOP_OFFSET_LAST] + VALUE_INCREMENT;
                    stack_Pop(&game2048Stack);
                    stack_Pop(&game2048Stack);
                    stack_Push(&game2048Stack, temp);
                    *totalScore += CALC_NUM_VALUE(temp - VALUE_INCREMENT);
                } else {
                    break;
                }
            }
        }
        
        if (game2048Stack.top > 0) {
            moved_Flag = MOVE_SUCCESS;
            
            for (uint8_t k = 0; k < MATRIX_SIZE; ++k) {
                if (stack_isEmpty(&game2048Stack) == STACK_EMPTY) {
                    matrix[k][j] = 0;
                } else {
                    matrix[k][j] = game2048Stack.data[game2048Stack.top + STACK_TOP_OFFSET_LAST];
                    stack_Pop(&game2048Stack);
                }
            }
        }
    }
    return moved_Flag;
}


static uint8_t move_Down(uint16_t* totalScore, uint8_t matrix[][MATRIX_SIZE]){
    stack_t game2048Stack;
    uint8_t moved_Flag = MOVE_FAILED;
    
    for(uint8_t j = 0; j < MATRIX_SIZE; ++j){
        stack_Init(&game2048Stack);
        for(uint8_t i = 0; i < MATRIX_SIZE; ++i){
            if(matrix[i][j] != 0){
                stack_Push(&game2048Stack, matrix[i][j]);
            }
            
            while(game2048Stack.top > STACK_TOP_MIN_FOR_MERGE){
                if(game2048Stack.data[game2048Stack.top + STACK_TOP_OFFSET_LAST] == game2048Stack.data[game2048Stack.top + STACK_TOP_OFFSET_SECOND]){
                    uint8_t temp = game2048Stack.data[game2048Stack.top + STACK_TOP_OFFSET_LAST] + VALUE_INCREMENT;
                    stack_Pop(&game2048Stack);
                    stack_Pop(&game2048Stack);
                    stack_Push(&game2048Stack, temp);
                    *totalScore += CALC_NUM_VALUE(temp - VALUE_INCREMENT);
                } else {
                    break;
                }
            }
        }
        
        if(game2048Stack.top > 0){
            moved_Flag = MOVE_SUCCESS;
            for(uint8_t k = 0; k < MATRIX_SIZE; ++k){
                if(!stack_isEmpty(&game2048Stack)){
                    matrix[MATRIX_SIZE_MINUS_ONE - k][j] = game2048Stack.data[game2048Stack.top + STACK_TOP_OFFSET_LAST];
                    stack_Pop(&game2048Stack);
                }else{
                    matrix[MATRIX_SIZE_MINUS_ONE - k][j] = 0;
                }
            }
        }
    }
    return moved_Flag;
}

static uint8_t move_Left(uint16_t* totalScore, uint8_t matrix[][MATRIX_SIZE]){
    stack_t game2048Stack;
    uint8_t moved_Flag = MOVE_FAILED;
    
    for(uint8_t i = 0; i < MATRIX_SIZE; ++i){
        stack_Init(&game2048Stack);
        for(uint8_t j = 0; j < MATRIX_SIZE; ++j){
            if(matrix[i][MATRIX_SIZE_MINUS_ONE - j] != 0){
                stack_Push(&game2048Stack, matrix[i][MATRIX_SIZE_MINUS_ONE - j]);
            }
            
            while(game2048Stack.top > STACK_TOP_MIN_FOR_MERGE){
                if(game2048Stack.data[game2048Stack.top + STACK_TOP_OFFSET_LAST] == game2048Stack.data[game2048Stack.top + STACK_TOP_OFFSET_SECOND]){
                    uint8_t temp = game2048Stack.data[game2048Stack.top + STACK_TOP_OFFSET_LAST] + VALUE_INCREMENT;
                    stack_Pop(&game2048Stack);
                    stack_Pop(&game2048Stack);
                    stack_Push(&game2048Stack, temp);
                    *totalScore += CALC_NUM_VALUE(temp - VALUE_INCREMENT);
                } else {
                    break;
                }
            }
        }
        
        if(game2048Stack.top > 0){
            moved_Flag = MOVE_SUCCESS;
            for(uint8_t k = 0; k < MATRIX_SIZE; ++k){
                if(!stack_isEmpty(&game2048Stack)){
                    matrix[i][k] = game2048Stack.data[game2048Stack.top + STACK_TOP_OFFSET_LAST];
                    stack_Pop(&game2048Stack);
                }else{
                    matrix[i][k] = 0;
                }
            }
        }
    }
    return moved_Flag;
}

static uint8_t move_Right(uint16_t* totalScore, uint8_t matrix[][MATRIX_SIZE]){
    stack_t game2048Stack;
    uint8_t moved_Flag = MOVE_FAILED;
    
    for(uint8_t i = 0; i < MATRIX_SIZE; ++i){
        stack_Init(&game2048Stack);
        for(uint8_t j = 0; j < MATRIX_SIZE; ++j){
            if(matrix[i][j] != 0){
                stack_Push(&game2048Stack, matrix[i][j]);
            }
            
            while(game2048Stack.top > STACK_TOP_MIN_FOR_MERGE){
                if(game2048Stack.data[game2048Stack.top + STACK_TOP_OFFSET_LAST] == game2048Stack.data[game2048Stack.top + STACK_TOP_OFFSET_SECOND]){
                    uint8_t temp = game2048Stack.data[game2048Stack.top + STACK_TOP_OFFSET_LAST] + VALUE_INCREMENT;
                    stack_Pop(&game2048Stack);
                    stack_Pop(&game2048Stack);
                    stack_Push(&game2048Stack, temp);
                    *totalScore += CALC_NUM_VALUE(temp - VALUE_INCREMENT);
                } else {
                    break;
                }
            }
        }
        
        if(game2048Stack.top > 0){
            moved_Flag = MOVE_SUCCESS;
            for(uint8_t k = 0; k < MATRIX_SIZE; ++k){
                if(!stack_isEmpty(&game2048Stack)){
                    matrix[i][MATRIX_SIZE_MINUS_ONE - k] = game2048Stack.data[game2048Stack.top + STACK_TOP_OFFSET_LAST];
                    stack_Pop(&game2048Stack);
                }else{
                    matrix[i][MATRIX_SIZE_MINUS_ONE - k] = 0;
                }
            }
        }
    }
    return moved_Flag;
}

void ui_Game2048Page_screen_deinit(void){
    if(ui_Game2048Page != NULL){
        lv_obj_del(ui_Game2048Page);
        ui_Game2048Page = NULL;
    }
}
