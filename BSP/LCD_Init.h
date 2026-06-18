#ifndef _LCD_INIT_H__
#define _LCD_INIT_H__

#include "stm32f4xx.h"
#include "stm32f4xx_hal.h"
#include "spi.h"
#include "tim.h"
#include "delay.h"

#define LCD_WIDTH 240
#define LCD_HEIGHT 280

#define BLK_PORT GPIOB
#define BLK_PIN GPIO_PIN_0

#define CLK_PORT GPIOB
#define CLK_PIN GPIO_PIN_3

#define MOSI_PORT GPIOB
#define MOSI_PIN GPIO_PIN_5

#define RST_PORT GPIOB
#define RST_PIN GPIO_PIN_7

#define CS_PORT GPIOB
#define CS_PIN GPIO_PIN_8

#define DC_PORT GPIOB
#define DC_PIN GPIO_PIN_9

//背光(在tim.c配置TIM3_CH3生成PWM波形调节背光)
#define LCD_BLK_CLR HAL_GPIO_WritePin(BLK_PORT, BLK_PIN, GPIO_PIN_RESET)
#define LCD_BLK_SET HAL_GPIO_WritePin(BLK_PORT, BLK_PIN, GPIO_PIN_SET)
// spi.c中配置
#define LCD_CLK_CLR HAL_GPIO_WritePin(CLK_PORT, CLK_PIN, GPIO_PIN_RESET)
#define LCD_CLK_SET HAL_GPIO_WritePin(CLK_PORT, CLK_PIN, GPIO_PIN_SET)
// spi.c中配置
#define LCD_MOSI_CLR HAL_GPIO_WritePin(MOSI_PORT, MOSI_PIN, GPIO_PIN_RESET)
#define LCD_MOSI_SET HAL_GPIO_WritePin(MOSI_PORT, MOSI_PIN, GPIO_PIN_SET)

#define LCD_RST_CLR HAL_GPIO_WritePin(RST_PORT, RST_PIN, GPIO_PIN_RESET)
#define LCD_RST_SET HAL_GPIO_WritePin(RST_PORT, RST_PIN, GPIO_PIN_SET)

#define LCD_CS_CLR HAL_GPIO_WritePin(CS_PORT, CS_PIN, GPIO_PIN_RESET)
#define LCD_CS_SET HAL_GPIO_WritePin(CS_PORT, CS_PIN, GPIO_PIN_SET)

#define LCD_DC_CLR HAL_GPIO_WritePin(DC_PORT, DC_PIN, GPIO_PIN_RESET)
#define LCD_DC_SET HAL_GPIO_WritePin(DC_PORT, DC_PIN, GPIO_PIN_SET)

void LCD_GPIO_Init(void);
void LCD_Write_Data_8bits(uint8_t data);
void LCD_Write_Data_16bits(uint16_t data);
void LCD_Write_Reg(uint8_t command);
void LCD_Address_Set(uint16_t x1, uint16_t y1, uint16_t x2, uint16_t y2);
void LCD_Set_BackLight(uint8_t percentage);
void LCD_Close_BackLight(void);
void LCD_Open_BackLight(void);
void LCD_SleepIn(void);
void LCD_SleepOut(void);
void LCD_Init(void);

#endif
