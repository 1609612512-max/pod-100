// smc_fault.c — 故障检测 (E1/E2 30/10循环, L3/L4关负载)
#include "smc_fault.h"
#include "smc_mode.h"
#include "product_config.h"
#include "g_sys.h"
#include "drv_comp.h"
#include "drv_fan.h"

// 测试压缩 (量产改回: FAULT_CYCLE_ON=18000, FAULT_CYCLE_OFF=6000)
#define FAULT_CYCLE_ON  18000     // E1/E2 压机开3s (用万用表测)
#define FAULT_CYCLE_OFF 6000     // E1/E2 压机关1s

static unsigned int l3_tick;       // L3 持续计时
static unsigned int l4_tick;       // L4 持续计时
static unsigned int fault_tick;    // E1/E2 30/10循环计时
static unsigned char fault_phase;  // 0=off周期, 1=on周期

void smc_fault_init(void)
{
    g_stat.fault = FAULT_NONE;
    l3_tick = 0; l4_tick = 0;
    fault_tick = 0; fault_phase = 0;
}

void smc_fault_tick100ms(void)
{
    if (g_stat.fault != FAULT_NONE) {
        // ── L3/L4: 所有负载关闭, 重上电恢复 ──
        if (g_stat.fault == FAULT_L3 || g_stat.fault == FAULT_L4) {
            drv_compOff(); g_out.comp_run = 0;
            drv_fanSetDuty(0); P16 = 0;
            g_prot.emergency_stop = 1;
            return;
        }

        // ── E1/E2: 30/10循环 ──
        fault_tick++;
        if (fault_phase == 1) {  // 开周期
            if (fault_tick >= FAULT_CYCLE_ON) {
                fault_tick = 0; fault_phase = 0;
                drv_compOff(); g_out.comp_run = 0;
            }
        } else {  // 关周期
            drv_fanSetDuty(FAN_DUTY_LOW);
            if (fault_tick >= FAULT_CYCLE_OFF) {
                fault_tick = 0; fault_phase = 1;
                drv_compOn(); g_out.comp_run = 1;
            }
        }

        if (!g_stat.powered) { g_stat.fault = FAULT_NONE; fault_phase = 0; }
        return;
    }

    if (!g_stat.powered) { l3_tick = 0; l4_tick = 0; return; }

    // E1: 盘管温度 > 80℃
    if (g_sens.coil_temp > 800) {
        g_stat.fault = FAULT_E1;
        fault_tick = 0; fault_phase = 0;
        return;
    }

    // E2: 湿度传感器故障 (开路/短路)
    if (g_sens.sht40_fault) {
        g_stat.fault = FAULT_E2;
        fault_tick = 0; fault_phase = 0;
        return;
    }

    // L3: 环境温度 ≥ 45℃ 持续 ≥ 30s
    if (g_sens.temp_current >= 45) {
        l3_tick++;
        if (l3_tick >= 300) {
            g_stat.fault = FAULT_L3;
            drv_compOff(); g_out.comp_run = 0;
            drv_fanSetDuty(0); P16 = 0;
            return;
        }
    } else { l3_tick = 0; }

    // L4: 环境温度 ≤ 0℃ 持续 ≥ 60s
    if (g_sens.temp_current <= 0) {
        l4_tick++;
        if (l4_tick >= 600) {
            g_stat.fault = FAULT_L4;
            drv_compOff(); g_out.comp_run = 0;
            drv_fanSetDuty(0); P16 = 0;
            return;
        }
    } else { l4_tick = 0; }
}
