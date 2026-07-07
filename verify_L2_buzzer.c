/* POD-100 L2-1: 蜂鸣器验证
 * 验证卡: 蜂鸣器
 *   引脚: P0.7
 *   初始化: drv_buzzerInit()
 *   操作: 依次 BEEP_OK(1声) → BEEP_WARN(2声) → BEEP_ALARM(3声) → BEEP_TIMER_DONE(6声)
 *   工程师听到: 4种鸣叫, 每两次间隔 1 秒
 *   通过标准: 次数准确, 时长合适 (BEEP_ON_MS=150ms, BEEP_GAP_MS=100ms)
 */
#include "SC_Init.h"
#include "drv_buzzer.h"

extern unsigned char TimerFlag_1ms;

void main(void)
{
    unsigned char step = 0;
    unsigned int ms = 0;
    unsigned int delay = 0;

    SC_Init();
    drv_buzzerInit();

    /* 先嘀 1 声确认上电 */
    drv_buzzerBeep(BEEP_OK);

    while (1) {
        if (TimerFlag_1ms) {
            TimerFlag_1ms = 0;
            drv_buzzerTick();   /* 蜂鸣器 1ms tick */

            ms++;
            if (!drv_buzzerIsBusy() && delay == 0) {
                /* 前一次鸣叫结束, 进入下一步 */
                step++;
                switch (step) {
                    case 1: drv_buzzerBeep(BEEP_OK);        break; /* 1声 */
                    case 2: drv_buzzerBeep(BEEP_WARN);      break; /* 2声 */
                    case 3: drv_buzzerBeep(BEEP_ALARM);     break; /* 3声 */
                    case 4: drv_buzzerBeep(BEEP_TIMER_DONE); break; /* 6声 */
                    default: /* 循环 */ step = 0; break;
                }
                delay = 1000; /* 间隔 1 秒 */
            }
            if (delay > 0) delay--;
        }
        WDT_SetReload();
    }
}
