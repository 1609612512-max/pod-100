// smc_selftest.c — 自检: 上电初始化完成后3秒内, 定时+恒湿同时长按3秒触发
#include "smc_selftest.h"
#include "smc_powerup.h"
#include "product_config.h"
#include "g_sys.h"
#include "drv_touch.h"
#include "drv_fan.h"
#include "drv_comp.h"
#include "drv_tm1668.h"
#include "drv_ntc.h"
#include "drv_buzzer.h"

#define COMBO_HOLD   300   // 双键长按3s (300×10ms)
#define WINDOW_TICKS 300   // 3秒窗口 (300×10ms)

#define SEG_t  0x70
#define SEG_5  0x6D
#define SEG_F  0x71
#define SEG_C  0x39
#define SEG_DASH 0x40

static unsigned char state;       // 0=idle, 1-5=自检阶段
static unsigned int  tick;        // 阶段计时(100ms)
static unsigned int  combo_cnt;   // 双键按下计时(10ms)
static unsigned int  window;      // 触发窗口计时(10ms)
static unsigned char window_open; // 窗口开放中
static unsigned char window_done; // 窗口已永久关闭

// NTC 4次采样平均, 防显示跳动
static signed int read_ntc_avg(void)
{
    signed long sum = 0;
    unsigned char i;
    for (i = 0; i < 4; i++) sum += drv_ntcReadTemp();
    return (signed int)(sum / 4);
}

void smc_selftest_init(void)
{
    state = 0; tick = 0; combo_cnt = 0;
    window = 0; window_open = 0; window_done = 0;
}

unsigned char smc_selftest_is_active(void)
{
    return (state != 0) ? 1 : 0;
}

void smc_selftest_10ms(unsigned long keys)
{
    // 上电初始化完成(active=0)后打开窗口(仅一次)
    if (!smc_powerup_is_active() && !window_open && !window_done && state == 0) {
        window_open = 1;
        window = 0;
    }

    if (!window_open || state != 0) return;

    // 窗口3秒内超时 → 永久关闭
    window++;
    if (window > WINDOW_TICKS) {
        window_open = 0;
        window_done = 1;
        return;
    }

    // 双键同时按下 → 开始计时
    if ((keys & K_TIMER) && (keys & K_HUMID)) {
        combo_cnt++;
        if (combo_cnt >= COMBO_HOLD) {
            // 触发自检
            combo_cnt = 0; window_open = 0;
            state = 1; tick = 0;
            drv_tm1668_all_on();          // LED全亮
            drv_tm1668_set_digit(TM1668_DIGIT_LEFT, 8);
            drv_tm1668_set_digit(TM1668_DIGIT_RIGHT, 8);
            drv_tm1668_flush();           // 数码管88 + LED全亮
        }
    } else {
        combo_cnt = 0;  // 松手就重置
    }
}

void smc_selftest_tick100ms(void)
{
    unsigned char d;

    if (state == 0) return;
    tick++;

    if (state == 1) {  // 数码管88+LED全亮 2s
        if (tick >= 20) { state = 2; tick = 0; }
    } else if (state == 2) {  // 盘管温度 5s (read_ntc_avg返回°C×10)
        signed int t = read_ntc_avg();
        if (t < 0) t = 0;  // 负值显示00
        d = (unsigned char)(t / 10);
        drv_tm1668_set_digit(TM1668_DIGIT_LEFT, d / 10);
        drv_tm1668_set_digit(TM1668_DIGIT_RIGHT, d % 10);
        if (tick >= 50) { state = 3; tick = 0; }
    } else if (state == 3) {  // "F-" + 风扇高档 2s
        P16 = 1;  // DJKZ供电, 让风扇先转
        drv_fanSetDuty(FAN_DUTY_HIGH);
        drv_tm1668_set_digit_raw(TM1668_DIGIT_LEFT, SEG_F);
        drv_tm1668_set_digit_raw(TM1668_DIGIT_RIGHT, SEG_DASH);
        if (tick >= 20) { state = 4; tick = 0; }
    } else if (state == 4) {  // 环境湿度 + 风扇高档 3s
        d = g_sens.hum_current;
        if (d < 30) d = 30; if (d > 90) d = 90;
        drv_tm1668_set_digit(TM1668_DIGIT_LEFT, d / 10);
        drv_tm1668_set_digit(TM1668_DIGIT_RIGHT, d % 10);
        if (tick >= 30) { state = 5; tick = 0; }
    } else if (state == 5) {  // "C-" + 压机启动 2s
        drv_compOn(); g_out.comp_run = 1;  // P16已在Phase3开启
        drv_tm1668_set_digit_raw(TM1668_DIGIT_LEFT, SEG_C);
        drv_tm1668_set_digit_raw(TM1668_DIGIT_RIGHT, SEG_DASH);
        if (tick >= 20) { state = 6; tick = 0; }
    } else if (state == 6) {  // 环境温度 + 压机 6s
        d = g_sens.temp_current;
        drv_tm1668_set_digit(TM1668_DIGIT_LEFT, d / 10);
        drv_tm1668_set_digit(TM1668_DIGIT_RIGHT, d % 10);
        if (tick >= 60) { state = 7; tick = 0; }
    } else if (state == 7) {  // 显示t5 1s → 开机(清残留)
        drv_tm1668_set_digit_raw(TM1668_DIGIT_LEFT, SEG_t);
        drv_tm1668_set_digit_raw(TM1668_DIGIT_RIGHT, SEG_5);
        if (tick >= 10) {
            state = 0;
            drv_tm1668_clear();
            g_stat.powered = 1;
            g_stat.dry_mode = 0;
            g_stat.mode = MODE_DRY;
            g_stat.fault = FAULT_NONE;
            drv_fanSetDuty(FAN_DUTY_HIGH);
            drv_buzzerBeep(1);
        }
    }
}
