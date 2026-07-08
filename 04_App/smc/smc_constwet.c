// smc_constwet.c — 恒湿 (达湿后: 低档20s→停3min→低档20s检查)
#include "smc_constwet.h"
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

#define LED_HUMID  8
#define LED_PCT    4

#define R_IDLE 0
#define R_FAN  1  // 低档20s
#define R_WAIT 2  // 停3min
#define R_CHK  3  // 再低档20s检查

static unsigned char setting;       // 0=idle, 1=wait_2s, 2=flash_3s, 3=continuous
static unsigned int  set_tick;
static unsigned char setting_val;
static unsigned char flash_on;
static unsigned char r_phase;       // 达湿停机阶段
static unsigned long r_tick;   // 4h=144000 tick, unsigned int溢出

void smc_constwet_init(void)
{
    g_stat.hum_target = HUM_DEFAULT;
    setting = 0; set_tick = 0; setting_val = 0; flash_on = 0;
    r_phase = R_IDLE; r_tick = 0;
}

unsigned char smc_constwet_is_setting(void) { return (setting > 0 && setting != 3) ? 1 : 0; }
unsigned char smc_constwet_get_display(void) { return setting_val; }

unsigned char smc_constwet_on_key(unsigned long key)
{
    if (g_stat.locked || !g_stat.powered) return 0;

    if (key & K_MODE && g_stat.mode == MODE_CONSTWET) {
        g_stat.mode = MODE_DRY;
        drv_tm1668_set_led(LED_HUMID, 0);
        drv_tm1668_set_led(LED_PCT, 0);
        setting = 0; r_phase = R_IDLE;
        drv_buzzerBeep(1);
        srv_eepromMarkDirty();
        return 1;
    }

    if (key & K_HUMID) {
        if (g_stat.mode != MODE_CONSTWET) {
            g_stat.mode = MODE_CONSTWET;
            setting_val = g_stat.hum_target;
        } else {
            setting_val += HUM_STEP;
            if (setting_val > HUM_MAX) setting_val = HUM_MIN;
            srv_eepromMarkDirty();
        }
        setting = 1; set_tick = 0;
        drv_buzzerBeep(1);
        drv_tm1668_set_led(LED_HUMID, 1);
        drv_tm1668_set_led(LED_PCT, 1);
        return 1;
    }
    return 0;
}

void smc_constwet_tick100ms(void)
{
    signed int delta;

    if (g_prot.emergency_stop) { drv_fanSetDuty(0); drv_compOff(); g_out.comp_run = 0; return; }
    if (smc_defrost_is_active()) { drv_fanSetDuty(FAN_DUTY_HIGH); return; }
    if (!g_stat.powered || g_stat.mode != MODE_CONSTWET) {
        drv_tm1668_set_led(LED_HUMID, 0);
        drv_tm1668_set_led(LED_PCT, 0);
        setting = 0; r_phase = R_IDLE;
        return;
    }
    drv_tm1668_set_led(LED_HUMID, 1);
    drv_tm1668_set_led(LED_PCT, 1);

    /* ── 设置中 ── */
    if (setting > 0) {
        set_tick++;
        if (setting == 3) {
            drv_tm1668_set_digit(TM1668_DIGIT_LEFT, setting_val / 10);
            drv_tm1668_set_digit(TM1668_DIGIT_RIGHT, setting_val % 10);
            if (drv_touchGetRaw() & K_HUMID) {
                if (set_tick >= 50) {  // 0.5s步进
                    set_tick = 0;
                    setting_val += HUM_STEP;
                    if (setting_val > HUM_MAX) setting_val = HUM_MIN;
                }
            } else { setting = 1; set_tick = 0; }
        } else if (setting == 1) {
            drv_tm1668_set_digit(TM1668_DIGIT_LEFT, setting_val / 10);
            drv_tm1668_set_digit(TM1668_DIGIT_RIGHT, setting_val % 10);
            if (drv_touchGetRaw() & K_HUMID) { setting = 3; set_tick = 0; }
            else if (set_tick >= 20) { set_tick = 0; setting = 2; }
        } else if (setting == 2) {
            if (set_tick % 5 == 0) flash_on = !flash_on;
            drv_tm1668_set_digit(TM1668_DIGIT_LEFT, flash_on ? (setting_val / 10) : 10);
            drv_tm1668_set_digit(TM1668_DIGIT_RIGHT, flash_on ? (setting_val % 10) : 10);
            if (set_tick >= 30) {
                setting = 0;
                if (setting_val != g_stat.hum_target) {
                    r_phase = R_IDLE;           // 目标变了才清达湿状态
                    g_stat.hum_target = setting_val;
                    srv_eepromMarkDirty();
                }
            }
        }
        return;
    }

    /* ── 达湿循环 ── */
    delta = (signed int)g_sens.hum_current - (signed int)g_stat.hum_target;

    if (r_phase > R_IDLE) {
        // 达湿循环中, 压机保护解除后自动停机
        if (g_out.comp_run && smc_power_can_stop_comp()) {
            drv_compOff(); g_out.comp_run = 0;
        }
        r_tick++;
        if (r_phase == R_FAN) {  // 低档20s
            drv_fanSetDuty(FAN_DUTY_LOW);
            if (r_tick >= REACHED_FAN_SEC * 10) {
                r_tick = 0; r_phase = R_WAIT;
                drv_fanSetDuty(0);  // 风机停
            }
            return;
        }
        if (r_phase == R_WAIT) {  // 停3min
            if (r_tick >= REACHED_WAIT_SEC * 10) {
                r_tick = 0; r_phase = R_CHK;
                drv_fanSetDuty(FAN_DUTY_LOW);  // 启动检查
            }
            return;
        }
        if (r_phase == R_CHK) {  // 低档20s检查
            drv_fanSetDuty(FAN_DUTY_LOW);
            if (r_tick >= REACHED_FAN_SEC * 10) {
                r_tick = 0;
                // 回升>目标+5% → 恢复除湿; 否则继续等
                if (delta > (signed int)HUM_STEP) {
                    r_phase = R_IDLE;
                } else {
                    drv_fanSetDuty(0);
                    r_phase = R_WAIT;
                }
            }
            return;
        }
        return;
    }

    /* ── 正常工作 ── */
    if (delta <= 0) {
        if (g_out.comp_run) {
            // 达湿: 尝试停压机(受6min保护约束), 风机20s计时独立运行
            if (smc_power_can_stop_comp()) {
                drv_compOff(); g_out.comp_run = 0;
            }
            r_phase = R_FAN; r_tick = 0;   // 风机低档20s, 不等压机
            return;
        }
        // 压机已停(开关机/达湿/改目标), 但保护已过
        // → 必须启动压机, 否则开关机后恒湿再也开不了机
        if (smc_power_can_start_comp() && r_phase == R_IDLE) {
            drv_compOn(); g_out.comp_run = 1;
        }
    } else {
        if (delta >= (signed int)HUM_STEP && smc_power_can_start_comp()) {
            drv_compOn(); g_out.comp_run = 1;
        }
    }

    if (delta >= 20)      drv_fanSetDuty(FAN_DUTY_HIGH);
    else if (delta > 5)   drv_fanSetDuty(FAN_DUTY_MID);
    else                  drv_fanSetDuty(FAN_DUTY_LOW);
}
