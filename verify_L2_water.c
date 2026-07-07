/* POD-100 L2-6: 水位检测验证
 * 验证卡: 水位检测 (磁控)
 *   引脚: P1.5 (上拉输入, 磁铁靠近→GND→LOW)
 *   初始化: drv_waterInit() 含 GPIO_MODE_IN_PU
 *   操作: 数码管显示水位状态, "FL"=水满, "--"=正常
 *   通过标准: 磁铁靠近显FL, 远离显--
 */
#include "SC_Init.h"
#include "drv_tm1668.h"
#include "drv_water.h"

extern unsigned char TimerFlag_1ms;

void main(void)
{
    unsigned int ms = 0;
    unsigned char last = 0;
    unsigned char level;

    SC_Init();
    drv_tm1668_init();
    drv_waterInit();

    while (1) {
        if (TimerFlag_1ms) {
            TimerFlag_1ms = 0;
            ms++;
            if (ms >= 300) {  /* 300ms 刷新 */
                ms = 0;
                level = drv_waterGetLevel();
                if (level != last) {
                    last = level;
                    if (level) {
                        /* "FL" = 水满 */
                        drv_tm1668_set_digit_raw(TM1668_DIGIT_LEFT, 0x71);
                        drv_tm1668_set_digit_raw(TM1668_DIGIT_RIGHT, 0x38);
                    } else {
                        /* "--" = 正常 */
                        drv_tm1668_set_digit_raw(TM1668_DIGIT_LEFT, 0x40);
                        drv_tm1668_set_digit_raw(TM1668_DIGIT_RIGHT, 0x40);
                    }
                    drv_tm1668_flush();
                }
            }
        }
        WDT_SetReload();
    }
}
