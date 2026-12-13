#ifndef __BSP_KEY_H
#define __BSP_KEY_H

#include "stm32f10x.h"

/*==================================================================
 * 独立按键 —— 依据《野火_指南者原理图_2020-05-06》第 2 页
 *  K1 = KEY1 -> PA0   ，R4 4.7K 上拉到 3V3，C6 104 硬件消抖
 *  K2 = KEY2 -> PC13  ，R5 4.7K 上拉到 3V3，C14 104 硬件消抖
 *  均为【上拉输入】，未按下为高电平，【按下为低电平】。
 *==================================================================*/

#define KEY_K1_GPIO_PORT   GPIOA
#define KEY_K1_GPIO_PIN    GPIO_Pin_0
#define KEY_K2_GPIO_PORT   GPIOC
#define KEY_K2_GPIO_PIN    GPIO_Pin_13
#define KEY_GPIO_CLK       (RCC_APB2Periph_GPIOA | RCC_APB2Periph_GPIOC)

/* 按下沿的有效电平：上拉按键 = 0 */
#define KEY_PRESSED_LEVEL  0

/* 软件消抖延时 (ms) */
#define KEY_DEBOUNCE_MS    20

void KEY_Init(void);
void KEY_Scan(void);                  /* 在 while(1) 中周期调用 */
void KEY_K1_ToggleLed(void);          /* K1 翻转 RGB 亮/灭 */
void KEY_K2_ToggleBeep(void);         /* K2 翻转蜂鸣器响/停 */
uint8_t KEY_GetLedEnable(void);       /* 查询 LED 当前亮/灭 */

#endif /* __BSP_KEY_H */
