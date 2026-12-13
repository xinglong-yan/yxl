#include "bsp_systick.h"

static __IO uint32_t g_timing_delay = 0;

/**
 * @brief  滴答定时器初始化：1ms 一次中断，供 Delay_ms 使用
 */
void SysTick_Init(void)
{
    /* SystemCoreClock / 1000 -> 1ms 时基 */
    if (SysTick_Config(SystemCoreClock / 1000))
    {
        while (1);
    }
    /* 上电先关闭，用到时再开 */
    SysTick->CTRL &= ~SysTick_CTRL_ENABLE_Msk;
}

/**
 * @brief  毫秒延时（阻塞）
 */
void Delay_ms(__IO uint32_t nms)
{
    g_timing_delay = nms;
    SysTick->CTRL |= SysTick_CTRL_ENABLE_Msk;
    while (g_timing_delay != 0);
    SysTick->CTRL &= ~SysTick_CTRL_ENABLE_Msk;
}

/**
 * @brief  在 SysTick 中断中调用，递减延时计数
 * @note   工程 stm32f10x_it.c 的 SysTick_Handler 已声明并调用本函数
 */
void TimingDelay_Decrement(void)
{
    if (g_timing_delay != 0)
        g_timing_delay--;
}
