#include "LCD_Init.h"

/* LCD 初始化和操作相关宏定义 */
#define SPI_TRANSMIT_DATA_SIZE_8BIT    1U
#define SPI_TRANSMIT_DATA_SIZE_16BIT   2U
#define SPI_TRANSMIT_TIMEOUT           1U
#define DATA_8BIT_HIGH_BYTE_SHIFT      8U
#define DATA_8BIT_MASK                 0xFFU
#define BYTE_ZERO                      0U
#define DATA_TRANSFER_ARRAY_SIZE       2U
#define DATA_TRANSFER_INDEX_HIGH       0U
#define DATA_TRANSFER_INDEX_LOW        1U

/* 延时相关宏定义 */
#define RESET_WAIT_MS                  20U
#define RESET_DELAY_MS                 120U
#define SLEEP_DELAY_MS                 120U
#define LCD_DELAY_MS                   100U

/* 背光相关宏定义 */
#define BACKLIGHT_PERCENTAGE_DIVISOR   100U
#define BACKLIGHT_OFF_VALUE            0U

/* 屏幕方向设置值宏定义 */
#define LCD_DIRECTION_HORIZONTAL_0     0x00U

/* 寄存器初始化值宏定义 */
#define REG_3A_DATA_VALUE              0x05U

/* 寄存器地址*/
#define SLPIN_ADDR                     0X10
#define SLPOUT_ADDR                    0X11
#define COLUMN_ADDRESS_SET_ADDR        0X2A
#define ROW_ADDRESS_SET_ADDR           0X2B
#define MEMORY_WRITE_ADDR              0X2C
#define MADCTL_ADDR                    0x36
#define INVON_ADDR                     0X21
#define DISPON_ADDR                    0X29
#define COLMOD_ADDR                    0X3A
#define PORCTRL_ADDR                   0XB2
#define GCTRL_ADDR                     0XB7
#define VCOMS_ADDR                     0XBB
#define LCMCTRL_ADDR                   0XC0
#define VDVVRHEN_ADDR                  0XC2
#define VRHS_ADDR                      0xC3
#define VDVS_ADDR                      0XC4
#define FRCTRL2_ADDR                   0XC6
#define PWCTRL_ADDR                    0XD0
#define PVGAMCTRL_ADDR                 0XE0
#define NVGAMCTRL_ADDR                 0XE1

/* B2 寄存器初始化值 */
#define REG_B2_DATA1                   0x0CU
#define REG_B2_DATA2                   0x0CU
#define REG_B2_DATA3                   0x00U
#define REG_B2_DATA4                   0x33U
#define REG_B2_DATA5                   0x33U

#define REG_B7_DATA                    0x35U
#define REG_BB_DATA                    0x19U
#define REG_C0_DATA                    0x2CU
#define REG_C2_DATA                    0x01U
#define REG_C3_DATA                    0x12U
#define REG_C4_DATA                    0x20U
#define REG_C6_DATA                    0x0FU

/* D0 寄存器初始化值 */
#define REG_D0_DATA1                   0xA4U
#define REG_D0_DATA2                   0xA1U

/* E0 寄存器初始化值（正电压伽马校正）*/
#define REG_E0_DATA1                   0xD0U
#define REG_E0_DATA2                   0x04U
#define REG_E0_DATA3                   0x0DU
#define REG_E0_DATA4                   0x11U
#define REG_E0_DATA5                   0x13U
#define REG_E0_DATA6                   0x2BU
#define REG_E0_DATA7                   0x3FU
#define REG_E0_DATA8                   0x54U
#define REG_E0_DATA9                   0x4CU
#define REG_E0_DATA10                  0x18U
#define REG_E0_DATA11                  0x0DU
#define REG_E0_DATA12                  0x0BU
#define REG_E0_DATA13                  0x1FU
#define REG_E0_DATA14                  0x23U

/* E1 寄存器初始化值（负电压伽马校正）*/
#define REG_E1_DATA1                   0xD0U
#define REG_E1_DATA2                   0x04U
#define REG_E1_DATA3                   0x0CU
#define REG_E1_DATA4                   0x11U
#define REG_E1_DATA5                   0x13U
#define REG_E1_DATA6                   0x2CU
#define REG_E1_DATA7                   0x3FU
#define REG_E1_DATA8                   0x44U
#define REG_E1_DATA9                   0x51U
#define REG_E1_DATA10                  0x2FU
#define REG_E1_DATA11                  0x1FU
#define REG_E1_DATA12                  0x1FU
#define REG_E1_DATA13                  0x20U
#define REG_E1_DATA14                  0x23U

/******************************************************************************
    函数说明：LCD引脚初始化
    入口数据：无
    返回值：无
******************************************************************************/
void LCD_GPIO_Init(void){
    __HAL_RCC_GPIOB_CLK_ENABLE();
     GPIO_InitTypeDef GPIO_InitStructure = {ZERO_VALUE};
     GPIO_InitStructure.Pin = RST_PIN | CS_PIN | DC_PIN;
     GPIO_InitStructure.Mode = GPIO_MODE_OUTPUT_PP;
     GPIO_InitStructure.Pull = GPIO_NOPULL;
     GPIO_InitStructure.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
     HAL_GPIO_Init(GPIOB, &GPIO_InitStructure);
     HAL_GPIO_WritePin(GPIOB, RST_PIN|CS_PIN|DC_PIN, GPIO_PIN_SET);
}

/******************************************************************************
    函数说明：LCD写入8位数据
    入口数据：data 写入的8位数据
    返回值：无
******************************************************************************/
void LCD_Write_Data_8bits(uint8_t data){
    HAL_SPI_Transmit(&hspi1, &data, SPI_TRANSMIT_DATA_SIZE_8BIT, SPI_TRANSMIT_TIMEOUT);
}

/******************************************************************************
    函数说明：LCD写入16位数据
    入口数据：data 写入的16位数据
    返回值：无
******************************************************************************/
void LCD_Write_Data_16bits(uint16_t data){
    uint8_t data_Transfer[DATA_TRANSFER_ARRAY_SIZE] = {BYTE_ZERO};
    data_Transfer[DATA_TRANSFER_INDEX_HIGH] = (uint8_t)((data >> DATA_8BIT_HIGH_BYTE_SHIFT) & DATA_8BIT_MASK);
    data_Transfer[DATA_TRANSFER_INDEX_LOW] = (uint8_t)(data & DATA_8BIT_MASK);
    HAL_SPI_Transmit(&hspi1, data_Transfer, SPI_TRANSMIT_DATA_SIZE_16BIT, SPI_TRANSMIT_TIMEOUT);
}

/******************************************************************************
    函数说明：LCD写入命令
    入口数据：command 写入的命令
    返回值：无
******************************************************************************/
void LCD_Write_Reg(uint8_t command){
    LCD_DC_CLR;
    LCD_Write_Data_8bits(command);
    LCD_DC_SET;
}

/******************************************************************************
    函数说明：设置LCD写入坐标范围
    入口数据：x1 起始列坐标
            y1 起始行坐标
            x2 结束列坐标
            y2 结束行坐标
    返回值：无
******************************************************************************/
void LCD_Address_Set(uint16_t x1, uint16_t y1, uint16_t x2, uint16_t y2){
    LCD_Write_Reg(COLUMN_ADDRESS_SET_ADDR);
    LCD_Write_Data_16bits(x1);
    LCD_Write_Data_16bits(x2);
    LCD_Write_Reg(ROW_ADDRESS_SET_ADDR);
    LCD_Write_Data_16bits(y1);
    LCD_Write_Data_16bits(y2);
    LCD_Write_Reg(MEMORY_WRITE_ADDR);
}

/******************************************************************************
    函数说明：LCD设置背光值
    入口数据：value 设置背光值
    返回值：无
******************************************************************************/
void LCD_Set_BackLight(uint8_t percentage){
   __HAL_TIM_SetCompare(&htim3, TIM_CHANNEL_3, (percentage * PWM_PERIOD) / BACKLIGHT_PERCENTAGE_DIVISOR);
}

/******************************************************************************
    函数说明：LCD关闭背光
    入口数据：无
    返回值：无
******************************************************************************/
void LCD_Close_BackLight(void){
    __HAL_TIM_SetCompare(&htim3, TIM_CHANNEL_3, BACKLIGHT_OFF_VALUE);
}

/******************************************************************************
    函数说明：LCD打开背光
    入口数据：无
    返回值：无
******************************************************************************/
void LCD_Open_BackLight(void){
    HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_3);
}

/******************************************************************************
    函数说明：LCD进入睡眠模式
    入口数据：无
    返回值：无
******************************************************************************/
void LCD_SleepIn(void){
    LCD_Write_Reg(SLPIN_ADDR);
    delay_ms(SLEEP_DELAY_MS);
}

/******************************************************************************
    函数说明：LCD退出睡眠模式
    入口数据：无
    返回值：无
******************************************************************************/
void LCD_SleepOut(void){
    LCD_Write_Reg(SLPOUT_ADDR);
    delay_ms(SLEEP_DELAY_MS);
}

/******************************************************************************
    函数说明：LCD寄存器设置初始化
    入口数据：无
    返回值：无
******************************************************************************/
void LCD_Init(void){
    LCD_GPIO_Init();
    LCD_CS_CLR;
    
    LCD_RST_CLR;
    delay_ms(RESET_WAIT_MS);
    LCD_RST_SET;
    delay_ms(RESET_DELAY_MS);
    
    /* 退出睡眠模式 */
    LCD_Write_Reg(SLPOUT_ADDR); 
    delay_ms(SLEEP_DELAY_MS);
    /* 设置内存访问控制 */
    LCD_Write_Reg(MADCTL_ADDR); 
    LCD_Write_Data_8bits(LCD_DIRECTION_HORIZONTAL_0);

    /* 设置像素格式 */
    LCD_Write_Reg(COLMOD_ADDR);
    LCD_Write_Data_8bits(REG_3A_DATA_VALUE);

    /* 设置端口控制 */
    LCD_Write_Reg(PORCTRL_ADDR);
    LCD_Write_Data_8bits(REG_B2_DATA1);
    LCD_Write_Data_8bits(REG_B2_DATA2);
    LCD_Write_Data_8bits(REG_B2_DATA3);
    LCD_Write_Data_8bits(REG_B2_DATA4);
    LCD_Write_Data_8bits(REG_B2_DATA5);

    /* 设置栅极控制 */
    LCD_Write_Reg(GCTRL_ADDR); 
    LCD_Write_Data_8bits(REG_B7_DATA);  

    /* 设置VCOM控制 */
    LCD_Write_Reg(VCOMS_ADDR);
    LCD_Write_Data_8bits(REG_BB_DATA);

    /* 设置电源控制 */
    LCD_Write_Reg(LCMCTRL_ADDR);
    LCD_Write_Data_8bits(REG_C0_DATA);

    /* 设置电源控制 */
    LCD_Write_Reg(VDVVRHEN_ADDR);
    LCD_Write_Data_8bits(REG_C2_DATA);

    /* 设置电源控制 */
    LCD_Write_Reg(VRHS_ADDR);
    LCD_Write_Data_8bits(REG_C3_DATA);   

    /* 设置电源控制 */
    LCD_Write_Reg(VDVS_ADDR);
    LCD_Write_Data_8bits(REG_C4_DATA);  

    /* 设置电源控制 */
    LCD_Write_Reg(FRCTRL2_ADDR); 
    LCD_Write_Data_8bits(REG_C6_DATA);    

    /* 设置电源控制 */
    LCD_Write_Reg(PWCTRL_ADDR); 
    LCD_Write_Data_8bits(REG_D0_DATA1);
    LCD_Write_Data_8bits(REG_D0_DATA2);

    /* 正电压伽马校正 */
    LCD_Write_Reg(PVGAMCTRL_ADDR);
    LCD_Write_Data_8bits(REG_E0_DATA1);
    LCD_Write_Data_8bits(REG_E0_DATA2);
    LCD_Write_Data_8bits(REG_E0_DATA3);
    LCD_Write_Data_8bits(REG_E0_DATA4);
    LCD_Write_Data_8bits(REG_E0_DATA5);
    LCD_Write_Data_8bits(REG_E0_DATA6);
    LCD_Write_Data_8bits(REG_E0_DATA7);
    LCD_Write_Data_8bits(REG_E0_DATA8);
    LCD_Write_Data_8bits(REG_E0_DATA9);
    LCD_Write_Data_8bits(REG_E0_DATA10);
    LCD_Write_Data_8bits(REG_E0_DATA11);
    LCD_Write_Data_8bits(REG_E0_DATA12);
    LCD_Write_Data_8bits(REG_E0_DATA13);
    LCD_Write_Data_8bits(REG_E0_DATA14);

    /* 负电压伽马校正 */
    LCD_Write_Reg(NVGAMCTRL_ADDR);
    LCD_Write_Data_8bits(REG_E1_DATA1);
    LCD_Write_Data_8bits(REG_E1_DATA2);
    LCD_Write_Data_8bits(REG_E1_DATA3);
    LCD_Write_Data_8bits(REG_E1_DATA4);
    LCD_Write_Data_8bits(REG_E1_DATA5);
    LCD_Write_Data_8bits(REG_E1_DATA6);
    LCD_Write_Data_8bits(REG_E1_DATA7);
    LCD_Write_Data_8bits(REG_E1_DATA8);
    LCD_Write_Data_8bits(REG_E1_DATA9);
    LCD_Write_Data_8bits(REG_E1_DATA10);
    LCD_Write_Data_8bits(REG_E1_DATA11);
    LCD_Write_Data_8bits(REG_E1_DATA12);
    LCD_Write_Data_8bits(REG_E1_DATA13);
    LCD_Write_Data_8bits(REG_E1_DATA14);

    /* 显示反转 */
    LCD_Write_Reg(INVON_ADDR); 

    /* 开启显示 */
    LCD_Write_Reg(DISPON_ADDR);
    
}

