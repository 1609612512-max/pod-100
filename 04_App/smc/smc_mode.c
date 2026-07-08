// smc_mode.c — 模式循环 (睡眠5s→半亮, 任意键唤醒)
#include "smc_mode.h"
#include "smc_power.h"
#include "smc_defrost.h"
#include "product_config.h"
#include "g_sys.h"
#include "drv_touch.h"
#include "drv_fan.h"
#include "drv_comp.h"
#include "drv_buzzer.h"
#include "drv_tm1668.h"
#include "srv_eeprom.h"

#define LED_DRY     10
#define LED_SLEEP   9

static unsigned char co_disp_timer;
static unsigned int  sleep_tick;    // 无操作计时(100ms)
static unsigned char wake_skip;  // 唤醒后跳过combo计数

// 模式3s确认
static unsigned char mode_pending;
static unsigned char mode_flash_tick;
static unsigned char mode_flash;

unsigned char smc_mode_co_active(void) { return (co_disp_timer > 0) ? 1 : 0; }

void smc_mode_wake(void) {
    if (g_stat.sleeping) {
        g_stat.sleeping = 0;
        drv_tm1668_set_brightness(7);
        wake_skip = 1;
    }
    sleep_tick = 0;
}
unsigned char smc_mode_is_sleeping(void) { return g_stat.sleeping; }
unsigned char smc_mode_consume_wake(void) { if (wake_skip) { wake_skip--; return 1; } return 0; }

static void set_mode_icon(unsigned char mode)
{
    drv_tm1668_set_led(LED_DRY, 0);
    drv_tm1668_set_led(LED_SLEEP, 0);
    if (mode == MODE_DRY)       drv_tm1668_set_led(LED_DRY, 1);
    else if (mode == MODE_SLEEP) drv_tm1668_set_led(LED_SLEEP, 1);
}

void smc_mode_init(void) { co_disp_timer = 0; sleep_tick = 0; wake_skip = 0; mode_pending = 0; mode_flash_tick = 0; mode_flash = 0; set_mode_icon(g_stat.mode); }

unsigned char smc_mode_on_key(unsigned long key)
{
    if (g_stat.locked || !g_stat.powered || !(key & K_MODE)) return 0;

    g_stat.mode++;
    if (g_stat.mode > MODE_CONTINUOUS) g_stat.mode = MODE_DRY;

    // 设待确认, 风扇/CO/EEPROM等确认后才执行
    mode_pending = 1;
    mode_flash_tick = 0;

    drv_buzzerBeep(1);
    return 1;
}

void smc_mode_tick100ms(void)
{
    if (!g_stat.powered) { set_mode_icon(0xFF); g_stat.sleeping = 0; drv_tm1668_set_brightness(7); mode_pending = 0; return; }
    if (g_prot.emergency_stop) { drv_fanSetDuty(0); return; }
    if (smc_defrost_is_active()) { drv_fanSetDuty(FAN_DUTY_HIGH); return; }

    // ── 模式3s确认: 闪烁LED, 超时后执行 ──
    if (mode_pending) {
        mode_flash_tick++;
        if (mode_flash_tick % 3 == 0) mode_flash = !mode_flash;
        drv_tm1668_set_led(LED_DRY, (g_stat.mode == MODE_DRY && mode_flash) ? 1 : 0);
        drv_tm1668_set_led(LED_SLEEP, (g_stat.mode == MODE_SLEEP && mode_flash) ? 1 : 0);
        if (mode_flash_tick >= 30) {
            mode_pending = 0;
            // 确认: 执行风扇/CO/EEPROM
            if (g_stat.mode == MODE_DRY)       drv_fanSetDuty(FAN_DUTY_HIGH);
            else if (g_stat.mode == MODE_SLEEP) drv_fanSetDuty(FAN_DUTY_LOW);
            else if (g_stat.mode == MODE_CONTINUOUS) {
                drv_fanSetDuty(FAN_DUTY_MID);
                co_disp_timer = 30;
            }
            set_mode_icon(g_stat.mode);
            srv_eepromMarkDirty();
        }
        return;
    }

    // 睡眠屏保: 5s无操作 → 全灭仅LED9 (亮度1最低档)
    if (g_stat.mode == MODE_SLEEP) {
        if (!g_stat.sleeping) {
            sleep_tick++;
            if (sleep_tick >= 50) {
                g_stat.sleeping = 1;
                drv_tm1668_clear();
                drv_tm1668_set_led(LED_SLEEP, 1);
                drv_tm1668_set_brightness(1);
                drv_tm1668_flush();
            }
        }
        if (g_stat.sleeping) {
            // 深度睡眠也要保持一档风速 (10s高速由smc_power管理)
            if (!smc_power_is_startup()) drv_fanSetDuty(FAN_DUTY_LOW);
            return;
        }
    }

    if (co_disp_timer > 0) co_disp_timer--;
    set_mode_icon(g_stat.mode);

    if (smc_power_is_startup()) return;

    if (g_stat.mode != MODE_CONSTWET) {
        if (g_stat.mode == MODE_DRY)          drv_fanSetDuty(FAN_DUTY_HIGH);
        else if (g_stat.mode == MODE_SLEEP)   drv_fanSetDuty(FAN_DUTY_LOW);
        else if (g_stat.mode == MODE_CONTINUOUS) drv_fanSetDuty(FAN_DUTY_MID);

        // 启动阶段不启动压机, 由smc_power管理
        if (!smc_power_is_startup()
            && !g_sens.water_full && !g_sens.tank_absent
            && g_stat.fault == FAULT_NONE
            && !g_out.comp_run && smc_power_can_start_comp()) {
            drv_compOn();
            g_out.comp_run = 1;
        }
    }
}
