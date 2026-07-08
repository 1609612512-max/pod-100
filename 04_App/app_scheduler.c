// app_scheduler.c — 调度槽 + 按键分发
#include "product_config.h"
#include "g_sys.h"
#include "drv_touch.h"
#include "drv_buzzer.h"
#include "drv_tm1668.h"
#include "drv_comp.h"
#include "drv_fan.h"
#include "drv_ntc.h"
#include "srv_eeprom.h"

// 模块函数声明
extern void smc_sensor_tick200ms(void);
extern void smc_display_tick200ms(void);
extern void smc_power_tick100ms(void);
extern void smc_mode_tick100ms(void);
extern void smc_constwet_tick100ms(void);
extern void smc_lock_tick100ms(void);
extern void smc_timer_tick100ms(void);
extern void smc_fault_tick100ms(void);
extern void smc_wifi_tick100ms(void);
extern void smc_powerup_tick100ms(void);
extern void smc_selftest_tick100ms(void);
extern void smc_defrost_tick100ms(void);
extern unsigned char smc_defrost_is_active(void);

extern unsigned char smc_power_on_key(unsigned long key);
extern unsigned char smc_mode_on_key(unsigned long key);
extern unsigned char smc_constwet_on_key(unsigned long key);
extern unsigned char smc_timer_on_key(unsigned long key);
extern void smc_lock_toggle(void);
extern void smc_wifi_start_pairing(void);
extern void smc_selftest_10ms(unsigned long keys);
extern unsigned char smc_timer_is_setting(void);
extern unsigned char smc_selftest_is_active(void);
extern unsigned char smc_lock_on_key(unsigned long key);
extern void smc_mode_wake(void);
extern unsigned char smc_mode_is_sleeping(void);
extern unsigned char smc_mode_consume_wake(void);
#if SMC_ENABLE_ENGINEER
extern void smc_engineer_entry_check(unsigned long raw);
extern unsigned char smc_engineer_on_key(unsigned long key);
extern unsigned char smc_engineer_is_active(void);
#if SMC_ENABLE_REFRIGERANT
extern void smc_refrigerant_entry_check(unsigned long raw);
extern void smc_refrigerant_tick100ms(void);
extern unsigned char smc_refrigerant_is_active(void);
extern void smc_refrigerant_power_key(void);
#endif
#endif

// 短按分发链
static void app_key_dispatch(unsigned long key)
{
    if (g_prot.emergency_stop) return;
#if SMC_ENABLE_DEFROST
    if (smc_defrost_is_active()) {
        if (key != 0 && !(key & K_POWER)) return;
    }
#endif
#if SMC_ENABLE_LOCK
    if (smc_lock_on_key(key)) return;
#endif
#if SMC_ENABLE_TIMER
    if (smc_timer_on_key(key)) return;
#endif
#if SMC_ENABLE_CONSTWET
    if (smc_constwet_on_key(key)) return;
#endif
#if SMC_ENABLE_POWER
    if (smc_power_on_key(key)) return;
#endif
#if SMC_ENABLE_MODE
    if (smc_mode_on_key(key)) return;
#endif
}

// 盘管温度显示状态
static unsigned char coil_disp_active;
static unsigned int  coil_disp_tick;
static unsigned char coil_disp_flash;
unsigned char smc_coil_disp_is_active(void) { return coil_disp_active; }

void app_scheduler_10ms(void)
{
    unsigned long keys = drv_touchScan();

    // 自检触发检测
    smc_selftest_10ms(keys);

    // 恢复出厂设置: 开机时 POWER+MODE 长按5秒
    {
        static unsigned int factory_tick;
        if (g_stat.powered && (keys & K_POWER) && (keys & K_MODE)) {
            factory_tick++;
            if (factory_tick >= 500) {
                factory_tick = 0;
                drv_buzzerBeep(BEEP_TIMER_DONE);
                srv_eepromFactoryReset();
                g_stat.mode = MODE_DRY;
                g_stat.hum_target = HUM_DEFAULT;
                g_stat.powered = 0;
                drv_compOff();
                drv_fanSetDuty(0);
                P16 = 0;
                drv_tm1668_clear();
                drv_tm1668_flush();
            }
        } else {
            factory_tick = 0;
        }
    }

    // 盘管显示: 开机 TIMER+MODE 3s进入; TIMER+HUMID 2s退出
    if (coil_disp_active && g_stat.powered) {
        static unsigned int coil_exit_tick;
        if ((drv_touchGetRaw() & K_TIMER) && (drv_touchGetRaw() & K_HUMID)) {
            coil_exit_tick++;
            if (coil_exit_tick >= 200) {
                coil_exit_tick = 0;
                coil_disp_active = 0;
                drv_buzzerBeep(BEEP_OK);
            }
        } else {
            coil_exit_tick = 0;
        }
    } else if (!coil_disp_active && g_stat.powered) {
        static unsigned int coil_tick;
        if ((drv_touchGetRaw() & K_TIMER) && (drv_touchGetRaw() & K_MODE)) {
            coil_tick++;
            if (coil_tick >= 300) {
                coil_tick = 0;
                coil_disp_active = 1;
                coil_disp_tick = 0;
                coil_disp_flash = 0;
                drv_buzzerBeep(BEEP_OK);
            }
        } else {
            coil_tick = 0;
        }
    }

#if SMC_ENABLE_ENGINEER
    smc_engineer_entry_check(drv_touchGetRaw());
#endif

#if SMC_ENABLE_REFRIGERANT
    smc_refrigerant_entry_check(drv_touchGetRaw());
#endif

    {
        unsigned char was_sleeping = g_stat.sleeping;
        unsigned long key;
        unsigned char combo;

        if (was_sleeping) {
            if (drv_touchGetRaw() || drv_touchGetKey()) smc_mode_wake();
            while (drv_touchGetKey()) drv_touchGetCombo();
            drv_touchGetCombo();
            srv_eepromSave();
        }

        key = drv_touchGetKey();
        combo = drv_touchGetCombo();

#if SMC_ENABLE_ENGINEER
        // 工程模式拦截所有按键
        if (smc_engineer_is_active()) {
            if (key) smc_engineer_on_key(key);
            while (drv_touchGetCombo()) ;
            srv_eepromSave();
            return;
        }
#endif

#if SMC_ENABLE_REFRIGERANT
        // 制冷自检: POWER键退出
        if (smc_refrigerant_is_active()) {
            if (key & K_POWER) smc_refrigerant_power_key();
            while (drv_touchGetCombo()) ;
            srv_eepromSave();
            return;
        }
#endif

        if (key) smc_mode_wake();

        // MODE 长按3s → 童锁 (仅开机状态)
        {
            static unsigned int lock_hold;
            if (g_stat.powered && (drv_touchGetRaw() & K_MODE)) {
                lock_hold++;
                if (lock_hold >= 300) {
                    lock_hold = 0;
                    smc_lock_toggle();
                }
            } else {
                lock_hold = 0;
            }
        }

        if (key && !smc_mode_consume_wake()) {
            if (g_prot.emergency_stop) { }
            else if (smc_defrost_is_active() && !(key & K_POWER)) { }
            else if (combo == COM_LONG) {
                if (key & K_HUMID && g_stat.mode != MODE_CONSTWET && !smc_timer_is_setting()) {
                    smc_wifi_start_pairing();
                }
            } else if (combo == COM_SHORT) {
                app_key_dispatch(key);
            }
        }
        if (was_sleeping) srv_eepromSave();
        else srv_eepromSave();
    }
}

void app_scheduler_100ms(void)
{
    if (!g_stat.powered) coil_disp_active = 0;
    smc_powerup_tick100ms();
#if SMC_ENABLE_REFRIGERANT
    if (smc_refrigerant_is_active()) { smc_refrigerant_tick100ms(); return; }
#endif
    if (smc_selftest_is_active()) { smc_selftest_tick100ms(); return; }
    smc_selftest_tick100ms();
    smc_defrost_tick100ms();
    smc_fault_tick100ms();
    smc_lock_tick100ms();
    smc_timer_tick100ms();
    smc_mode_tick100ms();
    smc_constwet_tick100ms();
    smc_power_tick100ms();
    smc_wifi_tick100ms();

    // 盘管温度显示
    if (coil_disp_active) {
        coil_disp_tick++;
        if (coil_disp_tick % 5 == 0) coil_disp_flash = !coil_disp_flash;
        if (coil_disp_tick >= 50) {
            coil_disp_active = 0;
            drv_tm1668_clear();
            drv_tm1668_flush();
        }
        if (coil_disp_active) {
            signed int t = drv_ntcReadTemp();
            unsigned char whole = (unsigned char)(t / 10);
            if (coil_disp_flash) {
                drv_tm1668_clear();
                if (t < 0) { whole = 0; }
                if (whole <= 9) {
                    drv_tm1668_set_digit(TM1668_DIGIT_LEFT, 0);
                    if (whole == 0) {
                        drv_tm1668_set_digit_raw(TM1668_DIGIT_RIGHT, 0xBF);
                    } else {
                        drv_tm1668_set_digit(TM1668_DIGIT_RIGHT, whole);
                    }
                } else {
                    drv_tm1668_set_digit(TM1668_DIGIT_LEFT, whole / 10);
                    drv_tm1668_set_digit(TM1668_DIGIT_RIGHT, whole % 10);
                }
            } else {
                drv_tm1668_clear();
            }
            drv_tm1668_flush();
        }
    }
}

void app_scheduler_200ms(void)
{
    if (smc_selftest_is_active()) return;
    smc_sensor_tick200ms();
    smc_display_tick200ms();
}
