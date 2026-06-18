#ifndef UI_MENUPAGE_H
#define UI_MENUPAGE_H

#include "lvgl.h"
#include "ui_CalendarPage.h"
#include "ui_CalculatorPage.h"
#include "ui_StopWatchPage.h"
#include "ui_NFCPage.h"
#include "ui_SportPage.h"
#include "ui_HearRatePage.h"
#include "ui_TemperatureAndHumidityPage.h"
#include "ui_CompassPage.h"
#include "ui_GamePage.h"
#include "ui_SettingPage.h"
#include "ui_PersonalInfoPage.h"
#include "ui_AboutPage.h"
#include "LCD_Touch.h"

#ifdef __cplusplus
extern "C" {
#endif

// ==================== 外部变量声明 ====================
extern lv_obj_t * ui_MenuPage;
extern int16_t ui_MenuPageScrollY;
extern const page MenuPage;

// ==================== 函数声明 ====================
void ui_MenuPage_screen_init(void);
void ui_MenuPage_screen_deinit(void);

#ifdef __cplusplus
}
#endif

#endif /* UI_MENUPAGE_H */
