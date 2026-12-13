#ifndef __BSP_LED_H
#define __BSP_LED_H

#include "stm32f10x.h"

/*==================================================================
 * RGB 三色 LED 硬件定义 —— 依据《野火_指南者原理图_2020-05-06》第 2 页
 *
 *  D3 RGBLED_5MM 为【共阳】：公共端接 3V3，因此【低电平点亮】。
 *  R26 470R -> PB5 (LED_R / TIM3_CH2)
 *  R24 330R -> PB0 (LED_G / TIM3_CH3)
 *  R44 100R -> PB1 (LED_B / TIM3_CH4)
 *==================================================================*/

#define LED_R_GPIO_PORT   GPIOB
#define LED_R_GPIO_PIN    GPIO_Pin_5
#define LED_G_GPIO_PORT   GPIOB
#define LED_G_GPIO_PIN    GPIO_Pin_0
#define LED_B_GPIO_PORT   GPIOB
#define LED_B_GPIO_PIN    GPIO_Pin_1
#define LED_GPIO_CLK      RCC_APB2Periph_GPIOB

/* 共阳：低电平点亮，高电平熄灭。若换成共阴灯，把下面两个值对调即可。 */
#define LED_ON_LEVEL      0
#define LED_OFF_LEVEL     1

/* 颜色位定义 */
#define COLOR_RED         (1u << 0)
#define COLOR_GREEN       (1u << 1)
#define COLOR_BLUE        (1u << 2)
#define COLOR_YELLOW      (COLOR_RED  | COLOR_GREEN)
#define COLOR_CYAN        (COLOR_GREEN| COLOR_BLUE)
#define COLOR_PURPLE      (COLOR_RED  | COLOR_BLUE)
#define COLOR_WHITE       (COLOR_RED  | COLOR_GREEN | COLOR_BLUE)

void LED_Init(void);
void LED_SetColor(uint8_t color_mask);   /* 按颜色位输出；熄灭时传 0 */

#endif /* __BSP_LED_H */
