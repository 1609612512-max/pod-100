/* POD-100 L2-5: SHT40 温湿度验证
 * 验证卡: SHT40 温湿度
 *   引脚: P0.3/SDA, P0.4/SCL (USCI1 I2C, 地址 0x44)
 *   初始化: drv_humidityInit()
 *   操作: 每 2s 读一次, 前 1.5s 显示温度值, 后 1.5s 显示湿度值
 *   通过标准: 温湿度读数合理(室温~湿度), 通信稳定
 */
#include "SC_Init.h"
#include "drv_tm1668.h"
#include "drv_humidity.h"

extern unsigned char TimerFlag_1ms;

void main(void)
{
    unsigned int ms = 0;
    unsigned char phase = 0;  /* 0=temp, 1=humidity */
    unsigned char need_flush = 1;
    unsigned char hum = 50;
    signed int temp = 25;
    unsigned char t_disp;

    SC_Init();
    drv_tm1668_init();
    drv_humidityInit();

    while (1) {
        if (TimerFlag_1ms) {
            TimerFlag_1ms = 0;

            /* 每 3s 读一次 + 切换显示 */
            ms++;
            if (ms >= 3000) {
                ms = 0;
                phase = !phase;
                drv_humidityRead(&hum, &temp);
                need_flush = 1;
            }

            /* 显示更新 */
            if (need_flush) {
                need_flush = 0;
                if (phase == 0) {
                    if (temp < 0) t_disp = 0;
                    else if (temp > 99) t_disp = 99;
                    else t_disp = (unsigned char)temp;
                    drv_tm1668_set_digit(TM1668_DIGIT_LEFT, t_disp / 10);
                    drv_tm1668_set_digit(TM1668_DIGIT_RIGHT, t_disp % 10);
                } else {
                    drv_tm1668_set_digit(TM1668_DIGIT_LEFT, hum / 10);
                    drv_tm1668_set_digit(TM1668_DIGIT_RIGHT, hum % 10);
                }
                drv_tm1668_flush();
            }
        }
        WDT_SetReload();
    }
}
