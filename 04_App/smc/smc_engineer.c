// smc_engineer.c — 工程模式 (待机 TIMER+MODE+HUMID 3键长按进入)
#include "smc_engineer.h"
#include "product_config.h"
#include "g_sys.h"
#include "drv_touch.h"
#include "drv_fan.h"
#include "drv_buzzer.h"
#include "drv_tm1668.h"

// ── 工程模式状态 ──
static unsigned char active;       // 工程模式激活
static unsigned char duty;         // 当前风机占空比
static unsigned char duty_idx;     // 0=低 1=中 2=高
static unsigned char code duty_tab[3] = { FAN_DUTY_LOW, FAN_DUTY_MID, FAN_DUTY_HIGH };

// ── 入口检测状态 (文件级静态, 避免C51块作用域问题) ──
static unsigned char ent_ok;       // bit0=TIMER bit1=MODE bit2=HUMID, 已长按
static unsigned char ent_tmr[3];   // 每键按住计数(10ms)
static unsigned int  ent_wnd;      // 5秒窗口

void smc_engineer_init(void)
{
    active = 0;
    duty = 0;
    duty_idx = 0;
    ent_ok = 0;
    ent_tmr[0] = 0; ent_tmr[1] = 0; ent_tmr[2] = 0;
    ent_wnd = 0;
}

unsigned char smc_engineer_is_active(void) { return active; }
unsigned char smc_engineer_get_duty(void)
{
    if (!active) return 0;
    return duty;
}

void smc_engineer_enter(void)
{
    active = 1;
    duty = FAN_DUTY_HIGH;
    duty_idx = 2;
    P16 = 1;               // 开12V供电(风机)
    drv_fanSetDuty(duty);
    drv_buzzerBeep(1);
}

void smc_engineer_exit(void)
{
    active = 0;
    drv_fanSetDuty(0);
    P16 = 0;               // 关12V
    drv_tm1668_clear();
    drv_tm1668_flush();
    drv_buzzerBeep(1);
}

unsigned char smc_engineer_on_key(unsigned long key)
{
    if (!active) return 0;

    if (key & K_MODE) {
        if (++duty_idx > 2) duty_idx = 0;
        duty = duty_tab[duty_idx];
        drv_fanSetDuty(duty);
        drv_buzzerBeep(1);
        return 1;
    }
    if (key & K_HUMID) {
        if (duty < 100) duty++;
        drv_fanSetDuty(duty);
        drv_buzzerBeep(1);
        return 1;
    }
    if (key & K_TIMER) {
        if (duty > 0) duty--;
        drv_fanSetDuty(duty);
        drv_buzzerBeep(1);
        return 1;
    }
    if (key & K_POWER) {
        smc_engineer_exit();
        return 1;
    }
    return 0;
}

// ── 入口检测: 每10ms调一次 ──
void smc_engineer_entry_check(unsigned long raw)
{
    unsigned char i, mask;
    unsigned long code ktab[3] = {K_TIMER, K_MODE, K_HUMID};

    if (active) return;                        // 已在工程模式
    if (g_stat.powered) return;                // 不在待机
    if (g_stat.dry_mode) return;               // 风干中

    if (raw) {
        ent_wnd++;
        for (i = 0; i < 3; i++) {
            mask = (unsigned char)(1 << i);
            if (ent_ok & mask) continue;       // 该键已达成
            if (raw & ktab[i]) {
                ent_tmr[i]++;
                if (ent_tmr[i] >= 30) ent_ok |= mask;  // 300ms长按达成
            } else {
                ent_tmr[i] = 0;                // 松手重置
            }
        }
        if (ent_ok == 0x07) {                  // 3键全部达成
            ent_ok = 0; ent_wnd = 0;
            for (i = 0; i < 3; i++) ent_tmr[i] = 0;
            smc_engineer_enter();
            return;
        }
        if (ent_wnd >= 500) {                  // 5秒窗口超时
            ent_ok = 0; ent_wnd = 0;
            for (i = 0; i < 3; i++) ent_tmr[i] = 0;
        }
    } else if (ent_wnd) {
        ent_wnd = 0;
        for (i = 0; i < 3; i++) {
            if (!(ent_ok & (1 << i))) ent_tmr[i] = 0;
        }
    }
}
