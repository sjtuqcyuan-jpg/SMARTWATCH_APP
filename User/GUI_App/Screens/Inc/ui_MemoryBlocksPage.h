#ifndef _MEMORYBLOCKS_UI_H
#define _MEMORYBLOCKS_UI_H

#ifdef __cplusplus
extern "C" {
#endif

#include "../../ui.h"
#include "stdio.h"
#include "stdlib.h"
#include "string.h"

// ==================== 外部变量声明 ====================
extern const page MemoryBlocksPage;

// ==================== 函数声明 ====================
void ui_MemoryBlocksPage_screen_init(void);
void ui_MemoryBlocksPage_screen_deinit(void);

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif
