/* POD-100 L2-2: TM1668 数码管+LED 验证
 * 验证卡: TM1668 数码管+图标
 *   引脚: P0.0/STB, P0.1/CLK, P0.2/DIO
 *   初始化: drv_tm1668_init()
 *   操作:
 *     1. 两位数码管轮流显示 0-9, 每次 500ms
 *     2. 最后显示 "88" 确认全亮, 保持 2s
 *     3. 逐一点亮 LED1-10, 各 300ms
 *     4. 全部 LED 点亮 2s → 全灭
 *   通过标准: 所有数码管段完整, LED 位置正确
 */
#include "SC_Init.h"
#include "drv_tm1668.h"

extern unsigned char TimerFlag_1ms;

void main(void)
{
    unsigned int ms = 0;
    unsigned int phase = 0;    /* 0=digit test, 1=88, 2=LED scan, 3=all on */
    unsigned int sub = 0;      /* sub-step */
    unsigned int timer = 0;

    SC_Init();
    drv_tm1668_init();

    while (1) {
        if (TimerFlag_1ms) {
            TimerFlag_1ms = 0;
            ms++;
            if (ms >= 500) {   /* 500ms per step */
                ms = 0;
                switch (phase) {
                case 0: /* 数码管 0-9 */
                    drv_tm1668_set_digit(TM1668_DIGIT_LEFT, sub);
                    drv_tm1668_set_digit(TM1668_DIGIT_RIGHT, sub);
                    drv_tm1668_flush();
                    sub++;
                    if (sub >= 10) { phase = 1; sub = 0; timer = 4; }
                    break;
                case 1: /* 88 全亮 */
                    drv_tm1668_set_digit(TM1668_DIGIT_LEFT, 8);
                    drv_tm1668_set_digit(TM1668_DIGIT_RIGHT, 8);
                    drv_tm1668_flush();
                    timer--;
                    if (timer == 0) { phase = 2; sub = 0; drv_tm1668_clear(); }
                    break;
                case 2: /* LED 逐一点亮 */
                    drv_tm1668_set_led(sub+1, 1);
                    drv_tm1668_flush();
                    sub++;
                    if (sub >= 10) { phase = 3; sub = 0; timer = 4; }
                    break;
                case 3: /* 全亮 2s */
                    if (sub == 0) {
                        drv_tm1668_all_on();
                        timer--;
                        if (timer == 0) { drv_tm1668_clear(); sub = 1; timer = 4; }
                    } else {
                        /* 循环重来 */
                        drv_tm1668_clear();
                        phase = 0; sub = 0;
                    }
                    break;
                }
            }
        }
        WDT_SetReload();
    }
}
