#ifndef _PASSWORDSETTING_UI_H
#define _PASSWORDSETTING_UI_H

#ifdef __cplusplus
extern "C" {
#endif

#include "../../ui.h"
#include <string.h>
#include "ui_HomePage.h"
#include "HardWareinitTask.h"
#include "ui_PassWordPage.h"

extern const page PassWordSettingPage;
void ui_PassWordSettingPage_screen_init(void);
void ui_PassWordSettingPage_screen_deinit(void);

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif
