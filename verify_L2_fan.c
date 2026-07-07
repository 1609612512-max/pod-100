/* POD-100 L2-8: 风扇 PWM 验证
 * 验证卡: 风扇 PWM
 *   引脚: P2.6/PWM06
 *   初始化: drv_fanInit()
 *   操作: HIGH(72%)→MID(56%)→LOW(49%)→OFF(0%), 每档3秒
 *   显示: 档位数字 (H=72, M=56, L=49, --=0)
 *   通过标准: 耳朵听转速变化, 万用表DC档测电压
 */
#include "SC_Init.h"
#include "drv_tm1668.h"
#include "drv_fan.h"

extern unsigned char TimerFlag_1ms;

void main(void)
{
    unsigned int sec = 0;
    unsigned char step = 0;
    unsigned char duty[4] = {72, 56, 49, 0};

    SC_Init();
    drv_tm1668_init();
    drv_fanInit();
    P16 = 1;    /* DJKZ = 开风扇电源 (12V 供电) */

    drv_fanSetDuty(duty[0]);

    while (1) {
        if (TimerFlag_1ms) {
            TimerFlag_1ms = 0;
            sec++;
            if (sec >= 3000) {  /* 3秒 */
                sec = 0;
                step++;
                if (step >= 4) step = 0;
                drv_fanSetDuty(duty[step]);
                /* 显示当前占空比 */
                drv_tm1668_set_digit(TM1668_DIGIT_LEFT, duty[step] / 10);
                drv_tm1668_set_digit(TM1668_DIGIT_RIGHT, duty[step] % 10);
                drv_tm1668_flush();
            }
        }
        WDT_SetReload();
    }
}
