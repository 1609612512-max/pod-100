/* POD-100 L2-10: 全外设联调
 * 水满→FL, 水箱不在位→LED6亮, 正常→交替显示
 * 触摸: 短按显键号+蜂鸣1声, 长按蜂鸣2声
 */
#include "SC_Init.h"
#include "drv_buzzer.h"
#include "drv_tm1668.h"
#include "drv_touch.h"
#include "drv_ntc.h"
#include "drv_water.h"
#include "drv_tank.h"
#include "drv_fan.h"
#include "drv_comp.h"
#include "drv_humidity.h"

extern unsigned char TimerFlag_1ms;

/* 段码: F, L, n, O */
#define SEG_F  0x71
#define SEG_L  0x38
#define SEG_n  0x54
#define SEG_O  0x3F

void main(void)
{
    unsigned int ms10 = 0;
    unsigned int sec = 0;
    unsigned int phase = 0;     /* 显示相位 0~8 */
    unsigned char combo, n, hum;
    signed int temp;
    unsigned int adc;
    unsigned char is_water_full;
    unsigned char is_tank_absent;

    SC_Init();
    drv_buzzerInit();
    drv_tm1668_init();
    drv_ntcInit();
    drv_waterInit();
    drv_tankInit();
    drv_fanInit();
    drv_compInit();
    drv_touchInit();

    drv_buzzerBeep(1);

    while (1) {
        if (TimerFlag_1ms) {
            TimerFlag_1ms = 0;
            ms10++;
            if (ms10 >= 10) {
                ms10 = 0;
                /* 触摸扫描 */
                drv_touchScan();
                combo = drv_touchGetCombo();
                if (combo != COM_NONE) {
                    if (combo == COM_SHORT) drv_buzzerBeep(1);
                    else                    drv_buzzerBeep(2);
                    drv_touchGetKey(); /* 清事件 */
                }
            }

            /* 100ms 主循环 */
            if (ms10 == 0) {
                sec++;

                /* 传感器状态 */
                is_water_full = drv_waterGetLevel();
                is_tank_absent = drv_tankIsAbsent();

                /* 水满优先 → FL */
                if (is_water_full) {
                    drv_tm1668_clear();
                    drv_tm1668_set_digit_raw(TM1668_DIGIT_LEFT, SEG_F);
                    drv_tm1668_set_digit_raw(TM1668_DIGIT_RIGHT, SEG_L);
                    drv_tm1668_flush();
                } else {
                    /* 每 10s 切换显示相位 */
                    if (sec >= 100) {
                        sec = 0;
                        phase++;
                        if (phase > 8) phase = 0;
                        drv_tm1668_clear();

                        switch (phase) {
                        case 0: /* On */
                            drv_tm1668_set_digit_raw(TM1668_DIGIT_LEFT, SEG_O);
                            drv_tm1668_set_digit_raw(TM1668_DIGIT_RIGHT, SEG_n);
                            break;
                        case 1: /* 风扇72 */
                            P16 = 1;
                            drv_fanSetDuty(72);
                            drv_tm1668_set_digit(TM1668_DIGIT_LEFT, 7);
                            drv_tm1668_set_digit(TM1668_DIGIT_RIGHT, 2);
                            break;
                        case 2: /* 风扇56 + 压缩 */
                            drv_fanSetDuty(56);
                            drv_compOn();
                            drv_tm1668_set_digit(TM1668_DIGIT_LEFT, 5);
                            drv_tm1668_set_digit(TM1668_DIGIT_RIGHT, 6);
                            break;
                        case 3: /* 风扇49 */
                            drv_fanSetDuty(49);
                            drv_compOn();
                            drv_tm1668_set_digit(TM1668_DIGIT_LEFT, 4);
                            drv_tm1668_set_digit(TM1668_DIGIT_RIGHT, 9);
                            break;
                        case 4: /* 温湿度 */
                            drv_humidityRead(&hum, &temp);
                            if (temp < 0) n = 0;
                            else if (temp > 99) n = 99;
                            else n = (unsigned char)temp;
                            drv_tm1668_set_digit(TM1668_DIGIT_LEFT, n / 10);
                            drv_tm1668_set_digit(TM1668_DIGIT_RIGHT, n % 10);
                            break;
                        case 5: /* 湿度 */
                            drv_humidityRead(&hum, &temp);
                            drv_tm1668_set_digit(TM1668_DIGIT_LEFT, hum / 10);
                            drv_tm1668_set_digit(TM1668_DIGIT_RIGHT, hum % 10);
                            break;
                        case 6: /* NTC盘管 */
                            adc = drv_ntcReadRaw() / 41;
                            drv_tm1668_set_digit(TM1668_DIGIT_LEFT, adc / 10);
                            drv_tm1668_set_digit(TM1668_DIGIT_RIGHT, adc % 10);
                            break;
                        case 7: /* 88 */
                            drv_tm1668_set_digit(TM1668_DIGIT_LEFT, 8);
                            drv_tm1668_set_digit(TM1668_DIGIT_RIGHT, 8);
                            break;
                        case 8: /* 清 */
                            drv_fanSetDuty(0);
                            drv_compOff();
                            P16 = 0;
                            drv_tm1668_clear();
                            break;
                        }
                        drv_tm1668_flush();
                    }
                }
                /* 水箱不在位 LED — 每次100ms循环独立设, 不被clear影响 */
                drv_tm1668_set_led(6, is_tank_absent ? 1 : 0);
                drv_tm1668_flush();
            }
        }
        WDT_SetReload();
    }
}
