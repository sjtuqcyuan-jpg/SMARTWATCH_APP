#ifndef _GAME2048_UI_H
#define _GAME2048_UI_H

#ifdef __cplusplus
extern "C" {
#endif

#include "../../ui.h"
#include <stdlib.h>
#include <string.h>
#include <math.h>

extern const page Game2048Page;
void ui_Game2048Page_screen_init(void);
void ui_Game2048Page_screen_deinit(void);

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif
