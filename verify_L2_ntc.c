/* POD-100 L2-4: NTC 盘管温度验证
 * 验证卡: NTC 盘管温度
 *   引脚: P1.4/AIN9 (ADC Channel 9)
 *   初始化: drv_ntcInit()
 *   操作: 连续读 ADC, 数码管显示读数(缩放到 0-99)
 *   通过标准: 读数稳定(波动<5), 手捏探头数值变化
 */
#include "SC_Init.h"
#include "drv_ntc.h"
#include "drv_tm1668.h"

extern unsigned char TimerFlag_1ms;

void main(void)
{
    unsigned int ms = 0;
    unsigned int adc_val;

    SC_Init();
    drv_tm1668_init();
    drv_ntcInit();

    while (1) {
        if (TimerFlag_1ms) {
            TimerFlag_1ms = 0;
            ms++;
            if (ms >= 500) {  /* 每 500ms 读一次 */
                ms = 0;
                adc_val = drv_ntcReadRaw();
                /* ADC 12bit 0-4095 → 显示在 2 位数码管 (0-99) */
                adc_val = adc_val / 41;  /* 4095/41 ≈ 99 */
                if (adc_val > 99) adc_val = 99;
                drv_tm1668_set_digit(TM1668_DIGIT_LEFT, adc_val / 10);
                drv_tm1668_set_digit(TM1668_DIGIT_RIGHT, adc_val % 10);
                drv_tm1668_flush();
            }
        }
        WDT_SetReload();
    }
}
