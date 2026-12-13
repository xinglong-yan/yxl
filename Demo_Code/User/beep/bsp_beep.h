#ifndef __BSP_BEEP_H
#define __BSP_BEEP_H

#include "stm32f10x.h"

/*==================================================================
 * 有源蜂鸣器 —— 依据《野火_指南者原理图_2020-05-06》第 3 页
 *  BEEP1 -> IN4148 续流 -> Q4(S8050, NPN) -> PA8 经 R19 1K 驱动
 *  NPN 低侧开关：PA8【高电平响】、低电平停。
 *  若实测相反，只需对调下面两个宏里的 SetBits / ResetBits。
 *==================================================================*/

#define BEEP_GPIO_PORT    GPIOA
#define BEEP_GPIO_PIN     GPIO_Pin_8
#define BEEP_GPIO_CLK     RCC_APB2Periph_GPIOA

#define BEEP_On()         GPIO_SetBits(BEEP_GPIO_PORT, BEEP_GPIO_PIN)
#define BEEP_Off()        GPIO_ResetBits(BEEP_GPIO_PORT, BEEP_GPIO_PIN)

void BEEP_Init(void);

#endif /* __BSP_BEEP_H */
