// smc_timer.c — 定时 (长按连续递增, 松手2s后闪烁3s确认)
#include "smc_timer.h"
#include "smc_power.h"
#include "product_config.h"
#include "g_sys.h"
#include "drv_touch.h"
#include "drv_fan.h"
#include "drv_comp.h"
#include "drv_buzzer.h"
#include "drv_tm1668.h"

#define LED_HOUR  3
#define LED_TIMER 5

#define T_IDLE     0
#define T_SETTING  1
#define T_RUNNING  2

static unsigned char state;          // T_IDLE/T_SETTING/T_RUNNING
static unsigned char hours, dir;     // dir: 0=定时关, 1=定时开
static unsigned int  set_tick;       // 设置阶段计时(100ms)
static unsigned char confirm;        // 0=正常, 1=等待2s, 2=闪烁3s, 3=连续
static unsigned char flash_on;
static unsigned long hour_tick;      // 运行计时(100ms)
static unsigned char query_tick;     // 查询倒计时(100ms), 0=不在查询

void smc_timer_init(void)
{
    state = T_IDLE; hours = 0; dir = 0;
    set_tick = 0; confirm = 0; flash_on = 0; hour_tick = 0; query_tick = 0;
    g_stat.timer_active = 0; g_stat.timer_hours = 0; g_stat.timer_dir = 0;
}

unsigned char smc_timer_is_setting(void) { return (confirm > 0) ? 1 : 0; }
unsigned char smc_timer_get_hours(void)  { return hours; }

/* 进入设置阶段: 等待2s → 闪烁3s → 确认 */
static void start_confirm(void)
{
    confirm = 1; set_tick = 0;
}

unsigned char smc_timer_on_key(unsigned long key)
{
    if (g_stat.locked) return 0;

    // 设置中: K_TIMER步进
    if (confirm > 0 && (key & K_TIMER)) {
        if (++hours > 24) hours = 0;
        start_confirm();
        drv_buzzerBeep(1);
        return 1;
    }
    // 设置中: 其他键退出(除K_TIMER)
    if (confirm > 0 && key != 0 && !(key & K_TIMER)) {
        confirm = 0;
        drv_tm1668_set_led(LED_HOUR, 0); drv_tm1668_set_led(LED_TIMER, 0);
        return 0;
    }

    if (!(key & K_TIMER)) return 0;

    if (state == T_IDLE) {
        state = T_SETTING; hours = 0;
        dir = g_stat.powered ? 0 : 1;
        start_confirm();
        drv_tm1668_set_led(LED_HOUR, 1); drv_tm1668_set_led(LED_TIMER, 1);
    } else if (confirm > 0) {
        if (hours == 0) {
            confirm = 0; state = T_IDLE;
            drv_tm1668_set_led(LED_HOUR, 0); drv_tm1668_set_led(LED_TIMER, 0);
        } else {
            confirm = 0; state = T_RUNNING;
            hour_tick = (unsigned long)hours * 36000UL;
            g_stat.timer_active = 1; g_stat.timer_hours = hours; g_stat.timer_dir = dir;
        }
        set_tick = 0;
    } else {  // T_RUNNING
        if (query_tick == 0) {
            // 首次按→查询(5s闪烁)
            query_tick = 50;
        } else {
            // 查询中再按→清旧定时, 进入T_SETTING
            query_tick = 0;
            hour_tick = 0; g_stat.timer_active = 0;
            state = T_SETTING; hours = 0;
            confirm = 1; set_tick = 0;
            drv_tm1668_set_led(LED_HOUR, 1); drv_tm1668_set_led(LED_TIMER, 1);
        }
    }
    drv_buzzerBeep(1);
    return 1;
}

void smc_timer_tick100ms(void)
{
    // 关机清定时(仅定时关, 定时开不受影响)
    if (!g_stat.powered && state != T_IDLE && dir == 0) {
        state = T_IDLE; hours = 0; g_stat.timer_active = 0;
        confirm = 0;
        drv_tm1668_set_led(LED_HOUR, 0); drv_tm1668_set_led(LED_TIMER, 0);
        return;
    }

    if (state == T_IDLE) {
        drv_tm1668_set_led(LED_HOUR, 0); drv_tm1668_set_led(LED_TIMER, 0);
        return;
    }

    // T_RUNNING: 定时倒计时
    if (state == T_RUNNING) {
        drv_tm1668_set_led(LED_HOUR, 1); drv_tm1668_set_led(LED_TIMER, 1);
        // 查询: 闪烁显示剩余小时
        if (query_tick > 0) {
            query_tick--;
            if (set_tick % 5 == 0) flash_on = !flash_on;
            set_tick++;
            {
                unsigned char h = (unsigned char)(hour_tick / 36000UL);
                drv_tm1668_set_digit(TM1668_DIGIT_LEFT, flash_on ? (h / 10) : 10);
                drv_tm1668_set_digit(TM1668_DIGIT_RIGHT, flash_on ? (h % 10) : 10);
            }
        } else if (dir == 1) {
            // 定时开: 显示设定时间(非剩余)
            drv_tm1668_set_digit(TM1668_DIGIT_LEFT, hours / 10);
            drv_tm1668_set_digit(TM1668_DIGIT_RIGHT, hours % 10);
        }
        if (hour_tick > 0) {
            if (g_compress) {
                if (hour_tick > 60) hour_tick -= 60; else hour_tick = 0;
            } else {
                hour_tick--;
            }
        }
        if (hour_tick == 0) {
            state = T_IDLE; hours = 0; g_stat.timer_active = 0;
            drv_tm1668_set_led(LED_HOUR, 0); drv_tm1668_set_led(LED_TIMER, 0);
            drv_buzzerBeep(6);
            if (dir == 0) { g_stat.powered = 0; drv_compOff(); drv_fanSetDuty(0); drv_tm1668_clear(); }
            else          { smc_power_on_key(K_POWER); }
        }
        return;
    }

    // T_SETTING: 确认流程
    if (confirm > 0) {
        drv_tm1668_set_led(LED_HOUR, 1); drv_tm1668_set_led(LED_TIMER, 1);
        set_tick++;

        if (confirm == 3) {  // 连续递增中
            drv_tm1668_set_digit(TM1668_DIGIT_LEFT, hours / 10);
            drv_tm1668_set_digit(TM1668_DIGIT_RIGHT, hours % 10);
            if (drv_touchGetRaw() & K_TIMER) {
                if (set_tick >= 5) {
                    set_tick = 0;
                    if (++hours > 24) hours = 0;
                }
            } else {  // 松手
                confirm = 1; set_tick = 0;
            }
        } else if (confirm == 1) {  // 等待2s
            drv_tm1668_set_digit(TM1668_DIGIT_LEFT, hours / 10);
            drv_tm1668_set_digit(TM1668_DIGIT_RIGHT, hours % 10);
            if (drv_touchGetRaw() & K_TIMER) { confirm = 3; set_tick = 0; }
            else if (set_tick >= 20) { set_tick = 0; confirm = 2; }
        } else if (confirm == 2) {  // 闪烁3s
            if (set_tick % 5 == 0) flash_on = !flash_on;
            drv_tm1668_set_digit(TM1668_DIGIT_LEFT, flash_on ? (hours / 10) : 10);
            drv_tm1668_set_digit(TM1668_DIGIT_RIGHT, flash_on ? (hours % 10) : 10);
            if (set_tick >= 30) {
                confirm = 0;
                if (hours == 0) {
                    state = T_IDLE;
                    drv_tm1668_set_led(LED_HOUR, 0); drv_tm1668_set_led(LED_TIMER, 0);
                } else {
                    state = T_RUNNING;
                    hour_tick = (unsigned long)hours * 36000UL;
                    g_stat.timer_active = 1; g_stat.timer_hours = hours; g_stat.timer_dir = dir;
                }
            }
        }
    }
}
