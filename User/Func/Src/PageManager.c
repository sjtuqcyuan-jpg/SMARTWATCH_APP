#include "../Inc/PageManager.h"
#include "ui_HomePage.h"
#include "ui_MenuPage.h"

volatile pageStack SmartWatchPageStack;

static void pageStack_Init( volatile pageStack* stack){
    stack->pageTop = 0;
    for(uint8_t i = 0; i < MAX_STACKDEPTH; ++i){
        stack->pages[i] = NULL;
    }
}

static uint8_t pageStack_Push(volatile pageStack* stack, const page* pushPage){
    if(stack->pageTop >= MAX_STACKDEPTH){
        return PAGESTACK_PUSHFAILED;
    }
    stack->pages[stack->pageTop++] = pushPage;
    return PAGESTACK_PUSHSUCCESS;
}

static uint8_t pageStack_Pop(volatile pageStack* stack){
    if(stack->pageTop <= 0){
        return PAGESTACK_POPFAILED;
    }
    if(stack->pages[--stack->pageTop]->deinit){
        stack->pages[stack->pageTop]->deinit();
    }
    
    return PAGESTACK_POPSUCCESS;
}

static uint8_t pageStack_isEmpty(volatile pageStack* stack){
    return stack->pageTop == 0;
}

static const page* get_pageStackTop(volatile pageStack* stack){
    if(stack->pageTop == 0){
        return NULL;
    }
    return stack->pages[stack->pageTop - 1];
}

const page* get_PageStackNowPage(volatile pageStack* stack){
    return get_pageStackTop(stack);
}
 
uint8_t pageStack_Back(volatile pageStack* stack){
    static uint32_t last_back_time;
    static uint8_t is_backing;
    
    uint32_t now = HAL_GetTick();
    if(is_backing || now - last_back_time < 100) {
        return PAGESTACK_BACKFAILED;
    }
    
    is_backing = 1;
    last_back_time = now;
    
    if(stack->pageTop <= 0){
        return PAGESTACK_BACKFAILED;
    }
    
    pageStack_Pop(stack);
    
    if(pageStack_isEmpty(stack)){
        MenuPage.init();
        lv_scr_load(*MenuPage.Page_obj);
        pageStack_Push(stack, &HomePage);
        pageStack_Push(stack, &MenuPage);
        
    }else{
        const page* previousPage = stack->pages[stack->pageTop - 1];
        previousPage->init();
        lv_scr_load(*previousPage->Page_obj);
    }
    
    is_backing = 0;
    return PAGESTACK_BACKSUCCESS;
}

uint8_t page_BackBottom(volatile pageStack* stack){
    if(pageStack_isEmpty(stack)){
        return PAGESTACK_BACKBOTTOMFAILED;
    }
    while(stack->pageTop > 1){
        pageStack_Pop(stack);
    }
    
    const page* bottomPage = stack->pages[stack->pageTop - 1];
     if(bottomPage && bottomPage->init){
        bottomPage->init();
        lv_scr_load(*bottomPage->Page_obj);

    }
    
    return PAGESTACK_BACKBOTTOMSUCCESS;
}

uint8_t page_Load(volatile pageStack* stack, const page* newPage)
{
    static uint32_t last_load_time = 0;
    static uint8_t is_loading = 0;
    
    uint32_t now = HAL_GetTick();
    if (is_loading || now - last_load_time < 100) {
        return PAGESTACK_LOADFAILED;
    }
    
    if (!newPage || !newPage->init || !newPage->Page_obj) {
        return PAGESTACK_LOADFAILED;
    }
    
    is_loading = 1;
    last_load_time = now;
    
    // 1. 删除当前页面（调用其 deinit）
    if (stack->pageTop > 0) {
        const page* currentPage = stack->pages[stack->pageTop - 1];
        if (currentPage->deinit) {
            currentPage->deinit();
        }
        // 注意：deinit 内部决定是否删除屏幕对象
        // 常驻页面（HomePage、MenuPage）的 deinit 不删除屏幕对象
        // 临时页面的 deinit 会删除屏幕对象
    }
    
    // 2. 栈满保护（理论上 pageTop 已经减1，不会满，但保留作为安全保护）
    if (stack->pageTop >= MAX_STACKDEPTH) {
        uint8_t pop_index = 0;
        for (uint8_t i = 0; i < stack->pageTop; i++) {
            if (stack->pages[i] != &HomePage) {
                pop_index = i;
                break;
            }
        }
        
        if (stack->pages[pop_index]->deinit) {
            stack->pages[pop_index]->deinit();
        }
        if (stack->pages[pop_index]->Page_obj && *stack->pages[pop_index]->Page_obj) {
            lv_obj_del(*stack->pages[pop_index]->Page_obj);
            *stack->pages[pop_index]->Page_obj = NULL;
        }
        
        for (uint8_t i = pop_index; i < stack->pageTop - 1; i++) {
            stack->pages[i] = stack->pages[i + 1];
        }
        stack->pageTop--;
    }
    
    // 3. 加载新页面
    pageStack_Push(stack, newPage);
    newPage->init();
    lv_scr_load(*newPage->Page_obj);

    is_loading = 0;
    return PAGESTACK_LOADSUCCESS;
}

uint8_t page_Init(volatile pageStack* stack){
   pageStack_Init(stack);
   pageStack_Push(stack, &HomePage);
   HomePage.init();
   lv_disp_load_scr(*HomePage.Page_obj);

   return PAGE_INITSUCCESS;
} 

