#ifndef _PAGEMANAGER_H__
#define _PAGEMANAGER_H__

#include "lvgl/lvgl.h"

#define MAX_STACKDEPTH 6
#define PAGESTACK_PUSHFAILED 1
#define PAGESTACK_PUSHSUCCESS 0
#define PAGESTACK_POPFAILED 1
#define PAGESTACK_POPSUCCESS 0
#define PAGESTACK_BACKFAILED 1
#define PAGESTACK_BACKSUCCESS 0
#define PAGESTACK_BACKBOTTOMFAILED 1
#define PAGESTACK_BACKBOTTOMSUCCESS 0
#define PAGESTACK_LOADFAILED 1
#define PAGESTACK_LOADSUCCESS 0
#define PAGE_INITFAILED 1
#define PAGE_INITSUCCESS 0

typedef struct {
    void (*init)(void);
    void (*deinit)(void);
    lv_obj_t **Page_obj;
}page;

typedef struct {
    uint8_t pageTop;
    const page* pages[MAX_STACKDEPTH];
}pageStack;

extern volatile pageStack SmartWatchPageStack;

const page* get_PageStackNowPage(volatile pageStack* stack);
uint8_t pageStack_Back(volatile pageStack* stack);
uint8_t page_BackBottom(volatile pageStack* stack);
uint8_t page_Load(volatile pageStack* stack, const page*  newPage);
uint8_t page_Init(volatile pageStack* stack);

#endif
