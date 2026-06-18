#include "LCD.h"
#include "LCD_Font.h"

/* LCD 显示相关宏定义 */
#define ROW_OFFSET_VALUE               20U

/* LCD 填充函数相关宏定义 */
#define LOOP_START_INDEX               0U
#define LOOP_INCREMENT                 1U

/******************************************************************************
    函数说明：LCD填充单一颜色
    入口数据：
        x1 起始列坐标(0< x1 < 239)
        y1 起始行坐标(0< y1 < 279)
        x2 结束列坐标 (0 < x1 < x2 < 239)
        y2 结束行坐标 (0 < y1 < y2 < 279)
        color 填充颜色
    返回值：无
******************************************************************************/
void LCD_FillOneColor(uint16_t x1, uint16_t y1, uint16_t x2, uint16_t y2, uint16_t color){
    uint16_t i = LOOP_START_INDEX, j = LOOP_START_INDEX;
    LCD_Address_Set(x1, y1 + ROW_OFFSET_VALUE, x2, y2 + ROW_OFFSET_VALUE);
    for(i = y1; i < y2; ++i){
        for(j = x1; j < x2; ++j){
            LCD_Write_Data_16bits(color);
        }
    }
}

/******************************************************************************
    函数说明：LCD填充颜色
    入口数据：
        x1 起始列坐标
        y1 起始行坐标
        x2 结束列坐标
        y2 结束行坐标
        color 填充颜色数组
    返回值：无
******************************************************************************/
void LCD_FillMultiColors(uint16_t x1, uint16_t y1, uint16_t x2, uint16_t y2, uint16_t* color){
    uint16_t totalSize = LOOP_START_INDEX;
    uint16_t width = x2 - x1 + LOOP_INCREMENT;
    uint16_t height = y2 - y1 + LOOP_INCREMENT;
    totalSize = width * height;
    
    LCD_Address_Set(x1, y1 + ROW_OFFSET_VALUE, x2, y2 + ROW_OFFSET_VALUE);
    
    // 渲染LVGL颜色需要改成16bit模式
    hspi1.Init.DataSize = SPI_DATASIZE_16BIT;
    hspi1.Instance->CR1|=SPI_CR1_DFF;
    HAL_SPI_Transmit_DMA(&hspi1, (uint8_t*)color, totalSize);
    
    // 等待 DMA 传输完成发送信号量
    xSemaphoreTake(SPI_Semaphore, portMAX_DELAY); 
    
    hspi1.Init.DataSize = SPI_DATASIZE_8BIT;
    hspi1.Instance->CR1&=~SPI_CR1_DFF;
}

