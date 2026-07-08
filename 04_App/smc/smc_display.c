// smc_display.c — 数码管渲染 (直接调 drv_tm1668_set_digit)
#include "smc_display.h"
#include "smc_mode.h"
#include "smc_timer.h"
#include "smc_power.h"
#include "smc_constwet.h"
#include "smc_constwet.h"
#include "smc_power.h"
#include "smc_selftest.h"
#include "smc_defrost.h"
#include "product_config.h"
#if SMC_ENABLE_ENGINEER
#include "smc_engineer.h"
#endif
#if SMC_ENABLE_REFRIGERANT
#include "smc_refrigerant.h"
#endif
#include "g_sys.h"
#include "drv_touch.h"
#include "drv_tm1668.h"

// 段码
#define SEG_F  0x71
#define SEG_L  0x38
#define SEG_E  0x79
#define SEG_H  0x76
#define SEG_S  0x6D
#define SEG_C  0x39
#define SEG_O  0x3F

void smc_display_init(void) {}

void smc_display_tick200ms(void)
{
    unsigned char d;

    // 自检/制冷自检中跳过
#if SMC_ENABLE_REFRIGERANT
    if (smc_refrigerant_is_active()) return;
#endif
    if (smc_selftest_is_active()) return;
    // 化霜中跳过
    if (smc_defrost_is_active()) return;

    // ⛔ 故障码最高优先级 — 不被任何状态打断
    if (g_stat.fault != FAULT_NONE && !smc_mode_is_sleeping()) {
        if (g_stat.fault == FAULT_E1) {
            drv_tm1668_set_digit_raw(TM1668_DIGIT_LEFT, SEG_E);
            drv_tm1668_set_digit(TM1668_DIGIT_RIGHT, 1);
        } else if (g_stat.fault == FAULT_E2) {
            drv_tm1668_set_digit_raw(TM1668_DIGIT_LEFT, SEG_E);
            drv_tm1668_set_digit(TM1668_DIGIT_RIGHT, 2);
        } else if (g_stat.fault == FAULT_L3) {
            drv_tm1668_set_digit_raw(TM1668_DIGIT_LEFT, SEG_L);
            drv_tm1668_set_digit(TM1668_DIGIT_RIGHT, 3);
        } else {
            drv_tm1668_set_digit_raw(TM1668_DIGIT_LEFT, SEG_L);
            drv_tm1668_set_digit(TM1668_DIGIT_RIGHT, 4);
        }
        return;
    }

    // 风干倒计时 (powered=0但仍在风干)
    if (g_stat.dry_mode) {
        d = smc_power_get_dry_sec();
        drv_tm1668_set_digit(TM1668_DIGIT_LEFT, d / 10);
        drv_tm1668_set_digit(TM1668_DIGIT_RIGHT, d % 10);
        return;
    }

    // 水满 FL
    if (g_sens.water_full || g_sens.tank_absent) {
        drv_tm1668_set_digit_raw(TM1668_DIGIT_LEFT, SEG_F);
        drv_tm1668_set_digit_raw(TM1668_DIGIT_RIGHT, SEG_L);
        return;
    }

    // 工程模式: 显示风机占空比
#if SMC_ENABLE_ENGINEER
    if (smc_engineer_is_active()) {
        d = smc_engineer_get_duty();
        drv_tm1668_set_digit(TM1668_DIGIT_LEFT, d / 10);
        drv_tm1668_set_digit(TM1668_DIGIT_RIGHT, d % 10);
        return;
    }
#endif

#if SMC_ENABLE_SW_QUERY
    // 软件查询: 待机 MODE+POWER → NA
    if (!g_stat.powered && ((drv_touchGetRaw() & (K_MODE|K_POWER)) == (K_MODE|K_POWER))) {
        drv_tm1668_set_digit_raw(TM1668_DIGIT_LEFT, 0x54);  // n
        drv_tm1668_set_digit_raw(TM1668_DIGIT_RIGHT, 0x77); // A
        return;
    }
#endif

    if (!g_stat.powered) {
        drv_tm1668_set_digit(TM1668_DIGIT_LEFT, 10);  // 清空显示
        drv_tm1668_set_digit(TM1668_DIGIT_RIGHT, 10);
        return;
    }

    // 定时设定
    if (smc_timer_is_setting()) {
        d = smc_timer_get_hours();
        drv_tm1668_set_digit(TM1668_DIGIT_LEFT, d / 10);
        drv_tm1668_set_digit(TM1668_DIGIT_RIGHT, d % 10);
        return;
    }

    if (g_stat.sub_state != SUB_NONE) return;

    // CO 显示3秒
    if (g_stat.mode == MODE_CONTINUOUS && smc_mode_co_active()) {
        drv_tm1668_set_digit_raw(TM1668_DIGIT_LEFT, SEG_C);
        drv_tm1668_set_digit_raw(TM1668_DIGIT_RIGHT, SEG_O);
        return;
    }

    // 恒湿目标
    if (g_stat.mode == MODE_CONSTWET) {
        d = g_stat.hum_target;
        drv_tm1668_set_digit(TM1668_DIGIT_LEFT, d / 10);
        drv_tm1668_set_digit(TM1668_DIGIT_RIGHT, d % 10);
        return;
    }

    // 默认: 环境湿度
    d = g_sens.hum_current;
    if (d < 30) d = 30;
    if (d > 90) d = 90;
    drv_tm1668_set_digit(TM1668_DIGIT_LEFT, d / 10);
    drv_tm1668_set_digit(TM1668_DIGIT_RIGHT, d % 10);
}
