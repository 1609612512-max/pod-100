// smc_power.c — 开关机 (Phase 0 stub, Layer 1完善)
#include "smc_power.h"
#include "smc_timer.h"
#include "product_config.h"
#include "g_sys.h"
#include "drv_touch.h"
#include "drv_fan.h"
#include "drv_comp.h"
#include "drv_buzzer.h"
#include "drv_tm1668.h"
#include "srv_eeprom.h"
#if SMC_ENABLE_ENGINEER
#include "smc_engineer.h"
#endif

static unsigned char fan_startup_tick;
static unsigned char comp_delay_tick;
static unsigned int fan_dry_tick;
static unsigned int rest_tick;     // 8小时休息计时
static unsigned char comp_was_on;  // 压机曾运行过

void smc_power_init(void)
{
    g_stat.powered = 0;
    g_stat.dry_mode = 0;
    g_stat.mode = MODE_DRY;     // 默认干衣 (EEPROM有效时会覆盖此值)
    g_out.comp_run = 0;         // 冷启动xdata未初始化, 强制清零
    g_prot.comp_run_sec = 0;
    g_prot.comp_off_sec = 0;
    g_prot.comp_protect_ok = 1;
    g_prot.emergency_stop = 0;
    fan_startup_tick = 0; comp_delay_tick = 0; fan_dry_tick = 0; rest_tick = 0;
    comp_was_on = 0;
    P16 = 0;  // 待机断12V供电
    drv_fanSetDuty(0);
    drv_compOff();
}

unsigned char smc_power_on_key(unsigned long key)
{
    if (g_stat.locked) return 0;
    if (!(key & K_POWER)) return 0;

    if (g_stat.dry_mode) {
        // 风干中按电源 → 强制关机
        g_stat.dry_mode = 0;
        fan_dry_tick = 0;
        drv_fanSetDuty(0);
        drv_tm1668_clear();
        drv_buzzerBeep(1);
        return 1;
    }

    if (g_stat.powered) {
        // 关机 — 先用局部变量记住当前压机状态, 再做清理
        unsigned char comp_was_running = g_out.comp_run;
        g_stat.powered = 0;
        drv_compOff(); g_out.comp_run = 0;
        // 水满/水箱不在位 → 跳过风干, 直接全关
        if (g_sens.water_full || g_sens.tank_absent) {
            drv_fanSetDuty(0);
        } else if (comp_was_running && g_prot.comp_run_sec > 100) {  // 压机运行超10s→进风干
            g_stat.dry_mode = 1;
            fan_dry_tick = FAN_DRY_SEC * 10;  // 转换成100ms tick
        } else {
            drv_fanSetDuty(0);
        }
        drv_tm1668_clear();
        drv_buzzerBeep(1);
        srv_eepromMarkDirty();  // 记忆关机状态
    } else {
        // 开机 (mode由EEPROM记忆, srv_eepromLoad已恢复; 初次上电=0=MODE_DRY)
        if (g_stat.timer_active && g_stat.timer_dir == 1) smc_timer_init();
        g_stat.powered = 1;
        g_stat.dry_mode = 0;
        P16 = 1;  // 立即开DJKZ 12V供电
        // g_stat.mode 保持 EEPROM 恢复的值, 不覆盖
        g_prot.comp_run_sec = 0;    // 开机清压机保护计时
        g_prot.comp_off_sec = 0;
        g_prot.comp_protect_ok = 1;
        g_prot.emergency_stop = 0;
        fan_startup_tick = FAN_STARTUP_SEC * 10;  // 风机高档10s
        comp_delay_tick  = 0;  // 不需要, 压机跟随风机启动
        drv_fanSetDuty(FAN_DUTY_HIGH);
        drv_buzzerBeep(1);
        srv_eepromMarkDirty();  // 记忆开机状态
    }
    return 1;
}

void smc_power_tick100ms(void)
{
    // 风干 (倒计时) — 风机需电, P16必须保持
    if (g_stat.dry_mode) {
        P16 = 1;  // DJKZ供电 (风机要转)
        if (fan_dry_tick > 0) {
            fan_dry_tick--;
            if (fan_dry_tick == 0) {
                g_stat.dry_mode = 0;
                drv_fanSetDuty(0);
                P16 = 0;  // 关机断总电源
                drv_tm1668_clear();
            }
        }
        return;
    }

    // ⛔ L3/L4紧急停止: 所有负载关闭, 等待重上电
    if (g_prot.emergency_stop) {
        drv_fanSetDuty(0); drv_compOff(); P16 = 0; g_out.comp_run = 0;
        return;
    }

    if (!g_stat.powered) {
        if (!g_stat.dry_mode
#if SMC_ENABLE_ENGINEER
            && !smc_engineer_is_active()
#endif
        ) P16 = 0;
        return;
    }

    P16 = 1;

    // 风机高档10s→然后压机启动
    if (fan_startup_tick > 0) {
        fan_startup_tick--;
        drv_fanSetDuty(FAN_DUTY_HIGH);
        // 最后一步: 启动压机
        if (fan_startup_tick == 0 && g_stat.powered) {
            drv_compOn(); g_out.comp_run = 1;
        }
    }

    // 运行计时 (100ms tick)
    if (g_out.comp_run) {
        g_prot.comp_run_sec++;
        g_prot.comp_off_sec = 0;
        comp_was_on = 1;
    } else {
        g_prot.comp_run_sec = 0;
        if (comp_was_on) {
            if (g_prot.comp_off_sec < 65535) g_prot.comp_off_sec++;
        } else {
            g_prot.comp_off_sec = 0;  // 从未运行过 → 不进3min保护
        }
    }

    // 8小时休息: 压机连转8h→停8min→重启
    if (g_out.comp_run && g_prot.comp_run_sec >= COMP_8H_RUN_SEC * 10) {
        drv_compOff(); g_out.comp_run = 0;
        rest_tick = 1;  // 进入休息
    }
    if (rest_tick > 0) {
        rest_tick++;
        if (rest_tick >= COMP_8H_REST_SEC * 10) {
            rest_tick = 0;
            g_prot.comp_run_sec = 0;
            // 压机由mode/constwet的tick根据条件重启
        }
    }

    // 3分钟保护: 停机后3分钟内不让再启动 (comp_off_sec是100ms tick)
    if (g_prot.comp_off_sec > 0
        && g_prot.comp_off_sec < COMP_RESTART_SEC * 10) {
        g_prot.comp_protect_ok = 0;
    } else {
        g_prot.comp_protect_ok = 1;
    }
}

unsigned char smc_power_get_dry_sec(void)
{
    // 风干剩余秒数 (fan_dry_tick 是100ms tick数)
    return (fan_dry_tick + 9) / 10;
}

unsigned char smc_power_can_start_comp(void)
{
    // 3分钟保护: 停机后延时3分钟才能再启动
    if (!g_prot.comp_protect_ok) return 0;
    // 紧急停止
    if (g_prot.emergency_stop) return 0;
    return 1;
}

unsigned char smc_power_can_stop_comp(void)
{
    // 需求书: 压机启动后至少运行6分钟才允许自动停机
    if (g_out.comp_run && g_prot.comp_run_sec < COMP_MIN_RUN_SEC * 10) return 0;
    return 1;
}

unsigned char smc_power_is_startup(void)
{
    // 风机初始高速10s阶段
    return (fan_startup_tick > 0) ? 1 : 0;
}

void smc_power_auto_on(void)
{
    // 掉电记忆: 直接进工作状态, 不走待机
    g_stat.powered = 1;
    g_stat.dry_mode = 0;
    P16 = 1;
    g_prot.comp_run_sec = 0;    // 清压机保护
    g_prot.comp_off_sec = 0;
    g_prot.comp_protect_ok = 1;
    g_prot.emergency_stop = 0;
    comp_was_on = 0;            // 掉电后从未运行过
    fan_startup_tick = FAN_STARTUP_SEC * 10;
    drv_fanSetDuty(FAN_DUTY_HIGH);
}

unsigned char smc_power_in_startup_phase(void)
{
    return (fan_startup_tick > 0) ? 1 : 0;
}
