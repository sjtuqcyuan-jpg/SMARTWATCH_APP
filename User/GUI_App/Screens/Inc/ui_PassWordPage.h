#ifndef _PASSWORD_UI_H
#define _PASSWORD_UI_H

#ifdef __cplusplus
extern "C" {
#endif

#include "../../ui.h"
#include <string.h>
#include "ui_HomePage.h"
#include "HardWareinitTask.h"


// ==================== ÃÜÂëÎ»Êý ====================
#define PASSWORD_DIGIT_COUNT 6 

extern const page PassWordPage;
extern volatile uint8_t passWord[PASSWORD_DIGIT_COUNT];
void ui_PassWordPage_screen_init(void);
void ui_PassWordPage_screen_deinit(void);

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif
