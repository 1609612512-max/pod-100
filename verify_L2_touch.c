/* POD-100 L2-3: 触摸按键验证
 * 验证卡: 触摸按键 ×4
 *   引脚: P2.2(TK10/电源), P2.3(TK11/模式), P2.4(TK12/恒湿), P2.5(TK13/定时)
 *   初始化: drv_touchInit() (在 EA=1 之后!)
 *   操作:
 *     短按→松手触发→蜂鸣1声+数码管显示键号(1/2/3/4)
 *     长按→300ms触发→蜂鸣2声+数码管闪烁键号
 *   通过标准: 短按松手触发, 长按300ms触发, 按键响应正确
 */
#include "SC_Init.h"
#include "drv_tm1668.h"
#include "drv_touch.h"
#include "drv_buzzer.h"

extern unsigned char TimerFlag_1ms;

void main(void)
{
    unsigned int ms10 = 0;

    SC_Init();              // EA=1 在此之后
    drv_buzzerInit();       // 蜂鸣器
    drv_tm1668_init();      // 数码管
    drv_touchInit();        // 触摸(必须在EA=1之后!)

    drv_buzzerBeep(1);      // 上电确认
    drv_tm1668_set_digit(TM1668_DIGIT_LEFT, 0);
    drv_tm1668_set_digit(TM1668_DIGIT_RIGHT, 0);
    drv_tm1668_flush();

    while (1) {
        if (TimerFlag_1ms) {
            TimerFlag_1ms = 0;
            drv_buzzerTick();
            ms10++;
            if (ms10 >= 10) {   /* 10ms tick */
                ms10 = 0;
                drv_touchScan(); /* 触摸扫描 */

                /* 检查按键事件 — 一次性读取 combo! */
                {
                    unsigned char combo = drv_touchGetCombo();
                    unsigned long k;
                    unsigned char n;
                    if (combo == COM_NONE) { ; }
                    else {
                        k = drv_touchGetKey();
                        n = 0;
                        if (k == K_POWER) n = 1;
                        else if (k == K_MODE) n = 2;
                        else if (k == K_HUMID) n = 3;
                        else if (k == K_TIMER) n = 4;
                        if (combo == COM_SHORT) {
                            drv_tm1668_set_digit(TM1668_DIGIT_LEFT, n);
                            drv_tm1668_set_digit(TM1668_DIGIT_RIGHT, 0);
                            drv_tm1668_flush();
                            drv_buzzerBeep(1);
                        } else if (combo == COM_LONG) {
                            drv_tm1668_clear();
                            drv_tm1668_set_digit(TM1668_DIGIT_LEFT, n);
                            drv_tm1668_set_digit(TM1668_DIGIT_RIGHT, n);
                            drv_tm1668_flush();
                            drv_buzzerBeep(2);
                        }
                    }
                }
            }
        }
        WDT_SetReload();
    }
}
