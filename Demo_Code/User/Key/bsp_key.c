#include "bsp_key.h"
#include "bsp_beep.h"
#include "bsp_systick.h"

/* 上次读到的电平，用于“按下沿”检测；初值为释放态（高电平） */
static uint8_t s_k1_last = !KEY_PRESSED_LEVEL;
static uint8_t s_k2_last = !KEY_PRESSED_LEVEL;

/* K1 亮/灭状态（静态变量）：1 = 亮，0 = 灭 */
static uint8_t s_led_on = 1;

/* K2 响/停状态（静态变量）：1 = 响，0 = 停 */
static uint8_t s_beep_on = 0;

/**
 * @brief  按键 GPIO 初始化（上拉输入）
 */
void KEY_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;

    RCC_APB2PeriphClockCmd(KEY_GPIO_CLK, ENABLE);

    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;

    GPIO_InitStructure.GPIO_Pin = KEY_K1_GPIO_PIN;
    GPIO_Init(KEY_K1_GPIO_PORT, &GPIO_InitStructure);

    GPIO_InitStructure.GPIO_Pin = KEY_K2_GPIO_PIN;
    GPIO_Init(KEY_K2_GPIO_PORT, &GPIO_InitStructure);
}

/**
 * @brief  K1 翻转 LED 亮/灭（只翻转状态位，不直接动引脚）
 * @note   实际输出由 main 循环的 LED_SetColor() 按本状态执行：
 *         灭 -> 输出 0 关闭三色；亮 -> 立刻恢复当前颜色。
 */
void KEY_K1_ToggleLed(void)
{
    s_led_on = !s_led_on;
}

/**
 * @brief  K2 翻转蜂鸣器响/停（沿用 BEEP_On / BEEP_Off）
 */
void KEY_K2_ToggleBeep(void)
{
    s_beep_on = !s_beep_on;
    if (s_beep_on)
        BEEP_On();
    else
        BEEP_Off();
}

uint8_t KEY_GetLedEnable(void)
{
    return s_led_on;
}

/**
 * @brief  按键扫描：电平变化 -> 消抖 -> 只在“按下沿”翻转一次
 * @note   主循环轮询，不使用任何定时器中断；按住不连跳。
 */
void KEY_Scan(void)
{
    uint8_t k1_now, k2_now;

    /* ---------- K1 ---------- */
    k1_now = GPIO_ReadInputDataBit(KEY_K1_GPIO_PORT, KEY_K1_GPIO_PIN);
    if (k1_now != s_k1_last)
    {
        Delay_ms(KEY_DEBOUNCE_MS);
        k1_now = GPIO_ReadInputDataBit(KEY_K1_GPIO_PORT, KEY_K1_GPIO_PIN);
        if (k1_now != s_k1_last)
        {
            s_k1_last = k1_now;
            if (k1_now == KEY_PRESSED_LEVEL)
                KEY_K1_ToggleLed();
        }
    }

    /* ---------- K2 ---------- */
    k2_now = GPIO_ReadInputDataBit(KEY_K2_GPIO_PORT, KEY_K2_GPIO_PIN);
    if (k2_now != s_k2_last)
    {
        Delay_ms(KEY_DEBOUNCE_MS);
        k2_now = GPIO_ReadInputDataBit(KEY_K2_GPIO_PORT, KEY_K2_GPIO_PIN);
        if (k2_now != s_k2_last)
        {
            s_k2_last = k2_now;
            if (k2_now == KEY_PRESSED_LEVEL)
                KEY_K2_ToggleBeep();
        }
    }
}
