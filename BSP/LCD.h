#ifndef _LCD_H__
#define _LCD_H__ 

#include "stm32f4xx.h"
#include "stm32f4xx_hal.h"
#include "user_taskInit.h"
#include "spi.h"
#include "delay.h"
#include "LCD_Init.h"
#include "stddef.h"

#define SINGLECHINESECHARACTER_SIZE 2

#define CHINESECHARACTER_SIZE12X12 12
#define CHINESECHARACTER_SIZE16X16 16
#define CHINESECHARACTER_SIZE24X24 24
#define CHINESECHARACTER_SIZE32X32 32

#define CHARACTER_SIZE6X12 12
#define CHARACTER_SIZE8X16 16
#define CHARACTER_SIZE12X24 24
#define CHARACTER_SIZE16X32 32

#define WHITE         	 0xFFFF
#define BLACK         	 0x0000	  
#define BLUE           	 0x001F  
#define BRED             0XF81F
#define GRED 			       0XFFE0
#define GBLUE			       0X07FF
#define RED           	 0xF800
#define MAGENTA       	 0xF81F
#define GREEN         	 0x07E0
#define CYAN          	 0x7FFF
#define YELLOW        	 0xFFE0
#define BROWN 			     0XBC40 //棕色
#define BRRED 			     0XFC07 //棕红色
#define GRAY  			     0X8430 //灰色
#define DARKBLUE      	 0X01CF	//深蓝色
#define LIGHTBLUE      	 0X7D7C	//浅蓝色  
#define GRAYBLUE       	 0X5458 //灰蓝色
#define LIGHTGREEN     	 0X841F //浅绿色
#define LGRAY 			     0XC618 //浅灰色(PANNEL),窗体背景色
#define LGRAYBLUE        0XA651 //浅灰蓝色(中间层颜色)
#define LBBLUE           0X2B12 //浅棕蓝色(选择条目的反色)

void LCD_FillOneColor(uint16_t x1, uint16_t y1, uint16_t x2, uint16_t y2, uint16_t color);
void LCD_FillMultiColors(uint16_t x1, uint16_t y1, uint16_t x2, uint16_t y2, uint16_t* color);
void LCD_DrawPoint(uint16_t x, uint16_t y, uint16_t color);
// 需验证函数功能
void LCD_ShowChinese_12x12(uint16_t x, uint16_t y, uint8_t* ChineseCharacter, uint16_t fontColor, 
                           uint16_t backgroundColor, uint8_t fontSize, uint8_t displayMode);
void LCD_ShowChinese_16x16(uint16_t x, uint16_t y, uint8_t* ChineseCharacter, uint16_t fontColor, 
                           uint16_t backgroundColor, uint8_t fontSize, uint8_t displayMode);
void LCD_ShowChinese_24x24(uint16_t x, uint16_t y, uint8_t* ChineseCharacter, uint16_t fontColor, 
                           uint16_t backgroundColor, uint8_t fontSize, uint8_t displayMode);
void LCD_ShowChinese_32x32(uint16_t x, uint16_t y, uint8_t* ChineseCharacter, uint16_t fontColor, 
                           uint16_t backgroundColor, uint8_t fontSize, uint8_t displayMode);
void LCD_ShowChinese(uint16_t x, uint16_t y, uint8_t* ChineseCharacter, uint16_t fontColor, 
                     uint16_t backgroundColor, uint8_t fontSize, uint8_t displayMode);
void LCD_ShowChar(uint16_t x, uint16_t y, uint8_t character, uint16_t fontColor, 
                  uint16_t backgroundColor, uint8_t fontSize, uint8_t displayMode);
void LCD_ShowString(uint16_t x, uint16_t y, uint8_t* character, uint16_t fontColor, 
                    uint16_t backgroundColor, uint8_t fontSize, uint8_t displayMode);
uint32_t myPow(uint8_t m, uint8_t n);
void LCD_ShowIntNum(uint16_t x, uint16_t y, uint32_t num, uint8_t len, uint16_t fontColor, 
                    uint16_t backgroundColor, uint8_t fontSize, uint8_t displayMode);
void LCD_ShowFloatNum(uint16_t x, uint16_t y, uint32_t num, uint8_t len, uint8_t decimal, uint16_t fontColor, 
                      uint16_t backgroundColor, uint8_t fontSize, uint8_t displayMode);
                      
                      
void LCD_ShowChar(uint16_t x,uint16_t y,uint8_t num,uint16_t fc,uint16_t bc,uint8_t sizey,uint8_t mode);
#endif
