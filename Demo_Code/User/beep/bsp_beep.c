#include "bsp_beep.h"

/**
 * @brief  蜂鸣器 GPIO 初始化（推挽输出，上电默认停止）
 */
void BEEP_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;

    RCC_APB2PeriphClockCmd(BEEP_GPIO_CLK, ENABLE);

    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Out_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStructure.GPIO_Pin   = BEEP_GPIO_PIN;
    GPIO_Init(BEEP_GPIO_PORT, &GPIO_InitStructure);

    BEEP_Off();
}
