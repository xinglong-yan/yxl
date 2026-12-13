#include "stm32f10x.h"
#include "bsp_led.h"
#include "bsp_beep.h"
#include "bsp_key.h"
#include "bsp_systick.h"

/* 每种颜色保持时间 (ms) —— 沿用原有 7 色循环时长 */
#define COLOR_HOLD_MS    500
/* 按键扫描周期 (ms)：把长延时切成小片，使按键与颜色循环互不阻塞 */
#define SCAN_PERIOD_MS   10

/* 原有 7 色循环顺序不变：红、绿、蓝、黄、青、紫、白 */
static const uint8_t color_table[7] = {
    COLOR_RED,
    COLOR_GREEN,
    COLOR_BLUE,
    COLOR_YELLOW,
    COLOR_CYAN,
    COLOR_PURPLE,
    COLOR_WHITE
};

/**
  * @brief  主函数
  * @param  无
  * @retval 无
  */
int main(void)
{
    uint8_t  i;
    uint16_t hold;

    SysTick_Init();
    LED_Init();
    BEEP_Init();
    KEY_Init();

    while (1)
    {
        for (i = 0; i < 7; i++)
        {
            /* 把原来的 Delay_ms(COLOR_HOLD_MS) 拆成若干 10ms 小片：
             * 每片扫描一次按键、刷新一次 RGB，颜色循环与按键互不阻塞。 */
            for (hold = 0; hold < COLOR_HOLD_MS / SCAN_PERIOD_MS; hold++)
            {
                KEY_Scan();

                /* K1 熄灭 -> 传 0 关闭三色；点亮 -> 恢复当前颜色 */
                LED_SetColor(KEY_GetLedEnable() ? color_table[i] : 0);

                Delay_ms(SCAN_PERIOD_MS);
            }
        }
    }
}

/*********************************************END OF FILE**********************/
