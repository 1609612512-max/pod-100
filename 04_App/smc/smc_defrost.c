// smc_defrost.c — 化霜 (自包含, 直接调drv_*, 不改其他模块)
#include "smc_defrost.h"
#include "product_config.h"
#include "g_sys.h"
#include "drv_comp.h"
#include "drv_fan.h"
#include "drv_tm1668.h"
#include "drv_buzzer.h"

#if SMC_ENABLE_DEFROST

// 实际时间 (100ms tick) — 自检缩时
#define COMP_20MIN   ST(12000)  // 20min
#define COMP_25MIN   ST(15000)  // 25min
#define NEG5_2MIN    ST(1200)   // ≤-5°C持续2min
#define NEG5_20MIN   ST(12000)  // -5~0°C持续20min
#define DEFROST_MAX  ST(5100)   // 最大化霜8.5min
#define DEFROST_EXIT ST(4800)   // 8min后可提前退出
#define SAMPLE_INT   ST(300)    // 每30s采样 (条件②)
#define HIST_DEPTH   8          // 8×30s=4min历史 (采样间隔会缩, 深度不变)

#define SEG_H  0x76
#define SEG_S  0x6D
#define SEG_d  0x5E

static unsigned char active;
static unsigned int  timer;          // 化霜计时
static unsigned int  disp_tick;      // 显示交替计时
static unsigned int  cond_tick;      // 条件计时
static unsigned char hist_idx;       // 温度历史槽位
static signed int    hist[HIST_DEPTH];  // NTC历史
static unsigned char hist_ready;     // 历史填满
static unsigned char saved_mode;     // 保存化霜前模式
static unsigned char saved_duty;     // 保存化霜前风速
static unsigned char saved_led9;     // 保存化霜前LED9(睡眠)
static unsigned char saved_led10;    // 保存化霜前LED10(干衣)

void smc_defrost_init(void)
{
    unsigned char i;
    active = 0; timer = 0; disp_tick = 0; cond_tick = 0;
    hist_idx = 0; hist_ready = 0;
    saved_mode = 0; saved_duty = 0;
    for (i = 0; i < HIST_DEPTH; i++) hist[i] = 0;
}

unsigned char smc_defrost_is_active(void)
{
    return active;
}

static void enter_defrost(void)
{
    // 保存化霜前状态
    saved_mode = g_stat.mode;
    saved_duty = g_out.fan_duty;

    active = 1;
    timer = 0; disp_tick = 0;
    drv_compOff(); g_out.comp_run = 0;
    drv_fanSetDuty(FAN_DUTY_HIGH);  // 高速风
    drv_tm1668_set_digit_raw(TM1668_DIGIT_LEFT, SEG_H);
    drv_tm1668_set_digit_raw(TM1668_DIGIT_RIGHT, SEG_S);
    drv_tm1668_set_led(3, 0); drv_tm1668_set_led(4, 0);
}

static void exit_defrost(void)
{
    active = 0;
    timer = 0; cond_tick = 0; hist_ready = 0;

    // 恢复化霜前状态
    g_stat.mode = saved_mode;
    drv_fanSetDuty(saved_duty ? saved_duty : FAN_DUTY_HIGH);
}

void smc_defrost_tick100ms(void)
{
    signed int temp;
    unsigned char i;

    if (g_stat.fault != FAULT_NONE) return;
    if (!g_stat.powered && active) { exit_defrost(); return; }

    if (active) {
        // ── 化霜中 ──
        timer++;
        // 交替显示: HS 2s ↔ 风速数字 2s
        disp_tick++;
        if (disp_tick < 20) {
            drv_tm1668_set_digit_raw(TM1668_DIGIT_LEFT, SEG_H);
            drv_tm1668_set_digit_raw(TM1668_DIGIT_RIGHT, SEG_S);
        } else {
            drv_tm1668_set_digit(TM1668_DIGIT_LEFT, FAN_DUTY_HIGH / 10);
            drv_tm1668_set_digit(TM1668_DIGIT_RIGHT, FAN_DUTY_HIGH % 10);
            if (disp_tick >= 40) disp_tick = 0;
        }
        // 风扇强制高速
        drv_fanSetDuty(FAN_DUTY_HIGH);
        // 压机保持关
        drv_compOff(); g_out.comp_run = 0;

        // 退出条件
        temp = g_sens.coil_temp;
        if (temp > 50 && timer >= DEFROST_EXIT) {  // 盘管>5.0°C + 至少8min
            exit_defrost();
        } else if (timer >= DEFROST_MAX) {           // 8.5min强制退出
            exit_defrost();
        }
        return;
    }

    // ── 非化霜: 检测触发条件 ──
    if (!g_out.comp_run || g_stat.fault != FAULT_NONE) {
        cond_tick = 0; hist_ready = 0;
        return;
    }

    // 条件共用: 压机连续运行时间
    // 条件①③需要压机>20min
    if (g_prot.comp_run_sec <= COMP_20MIN) return;

    temp = g_sens.coil_temp;  // 整度数°C (例如 -5 = -5°C)

    // ── 条件①: NTC ≤ -5°C 持续2min ──
    if (temp <= -50) {
        cond_tick++;
        if (cond_tick >= NEG5_2MIN) {
            cond_tick = 0;
            enter_defrost();
            return;
        }
    }
    // ── 条件③: -5°C < NTC ≤ 0°C 持续20min ──
    else if (temp > -50 && temp <= 0) {
        cond_tick++;
        if (cond_tick >= NEG5_20MIN) {
            cond_tick = 0;
            enter_defrost();
            return;
        }
    }
    // ── 条件②: NTC≤0°C + 温度变化检测 (需压机>25min) ──
    else if (temp <= 0 && g_prot.comp_run_sec > COMP_25MIN) {
        cond_tick++;
        if (cond_tick >= SAMPLE_INT) {  // 每30s采样
            cond_tick = 0;
            hist[hist_idx] = temp;
            hist_idx++;
            if (hist_idx >= HIST_DEPTH) { hist_idx = 0; hist_ready = 1; }
            if (hist_ready) {
                signed int old = hist[(hist_idx + HIST_DEPTH - 1) % HIST_DEPTH];
                if (temp <= old - 20) {  // 4分钟前降>2°C
                    hist_ready = 0;
                    enter_defrost();
                    return;
                }
            }
        }
    }
    else {
        cond_tick = 0;
    }
}

#else
void smc_defrost_init(void) {}
void smc_defrost_tick100ms(void) {}
unsigned char smc_defrost_is_active(void) { return 0; }
#endif
