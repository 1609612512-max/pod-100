/* POD-100 L2-9: 压缩机验证
 * 验证卡: 压缩机
 *   引脚: P2.7(YJ 继电器), P1.6(DJKZ 风扇电源)
 *   初始化: drv_compInit()
 *   操作: On 5秒 → Off 5秒, 循环
 *   显示: "On"=运行, "OF"=停止
 *   通过标准: 继电器吸合声, 万用表通断档测输出
 */
#include "SC_Init.h"
#include "drv_tm1668.h"
#include "drv_comp.h"

extern unsigned char TimerFlag_1ms;

void main(void)
{
    unsigned int sec = 0;
    unsigned char step = 0;  /* 0=Off, 1=On */

    SC_Init();
    drv_tm1668_init();
    drv_compInit();

    while (1) {
        if (TimerFlag_1ms) {
            TimerFlag_1ms = 0;
            sec++;
            if (sec >= 5000) {  /* 5秒切换 */
                sec = 0;
                step = !step;
                if (step) {
                    drv_compOn();
                    drv_tm1668_set_digit_raw(TM1668_DIGIT_LEFT, 0x3F); /* O */
                    drv_tm1668_set_digit_raw(TM1668_DIGIT_RIGHT, 0x37); /* n */
                } else {
                    drv_compOff();
                    drv_tm1668_set_digit_raw(TM1668_DIGIT_LEFT, 0x3F); /* O */
                    drv_tm1668_set_digit_raw(TM1668_DIGIT_RIGHT, 0x71); /* F */
                }
                drv_tm1668_flush();
            }
        }
        WDT_SetReload();
    }
}
