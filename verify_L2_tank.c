/* POD-100 L2-7: 水箱检测验证
 * 验证卡: 水箱检测 (磁控, P1.1)
 *   引脚: P1.1 (上拉输入, 磁铁靠近→GND→LOW=在位)
 *   初始化: drv_tankInit() 含 GPIO_MODE_IN_PU
 *   操作: "In"=在位, "no"=不在位
 *   通过标准: 磁铁靠近显In, 远离显no
 */
#include "SC_Init.h"
#include "drv_tm1668.h"
#include "drv_tank.h"

extern unsigned char TimerFlag_1ms;

void main(void)
{
    unsigned int ms = 0;
    unsigned char last = 0;
    unsigned char abs;

    SC_Init();
    drv_tm1668_init();
    drv_tankInit();

    while (1) {
        if (TimerFlag_1ms) {
            TimerFlag_1ms = 0;
            ms++;
            if (ms >= 300) {
                ms = 0;
                abs = drv_tankIsAbsent();
                if (abs != last) {
                    last = abs;
                    if (abs) {
                        drv_tm1668_set_digit(TM1668_DIGIT_LEFT, 0); /* 0=不在位 */
                        drv_tm1668_set_digit(TM1668_DIGIT_RIGHT, 0);
                    } else {
                        drv_tm1668_set_digit(TM1668_DIGIT_LEFT, 1); /* 1=在位 */
                        drv_tm1668_set_digit(TM1668_DIGIT_RIGHT, 1);
                    }
                    drv_tm1668_flush();
                }
            }
        }
        WDT_SetReload();
    }
}
