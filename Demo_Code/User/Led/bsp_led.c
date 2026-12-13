#include "bsp_led.h"

/**
 * @brief  RGB LED GPIO 初始化（推挽输出，上电先全部熄灭）
 */
void LED_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;

    RCC_APB2PeriphClockCmd(LED_GPIO_CLK, ENABLE);

    GPIO_InitStructure.GPIO_Mode  = GPIO_Mode_Out_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;

    GPIO_InitStructure.GPIO_Pin = LED_R_GPIO_PIN;
    GPIO_Init(LED_R_GPIO_PORT, &GPIO_InitStructure);

    GPIO_InitStructure.GPIO_Pin = LED_G_GPIO_PIN;
    GPIO_Init(LED_G_GPIO_PORT, &GPIO_InitStructure);

    GPIO_InitStructure.GPIO_Pin = LED_B_GPIO_PIN;
    GPIO_Init(LED_B_GPIO_PORT, &GPIO_InitStructure);

    LED_SetColor(0);
}

/**
 * @brief  输出一种颜色（共阳低电平有效）
 * @param  color_mask  COLOR_RED / COLOR_GREEN / ... 的组合；0 表示三色全灭
 */
static void LED_WriteChannel(GPIO_TypeDef* port, uint16_t pin, uint8_t on)
{
    if (on)
        GPIO_ResetBits(port, pin);
    else
        GPIO_SetBits(port, pin);
}

void LED_SetColor(uint8_t color_mask)
{
    LED_WriteChannel(LED_R_GPIO_PORT, LED_R_GPIO_PIN,
                     (color_mask & COLOR_RED)   ? 1 : 0);
    LED_WriteChannel(LED_G_GPIO_PORT, LED_G_GPIO_PIN,
                     (color_mask & COLOR_GREEN) ? 1 : 0);
    LED_WriteChannel(LED_B_GPIO_PORT, LED_B_GPIO_PIN,
                     (color_mask & COLOR_BLUE)  ? 1 : 0);
}
