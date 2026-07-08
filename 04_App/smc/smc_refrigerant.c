// smc_refrigerant.c — 制冷系统自检
#include "smc_refrigerant.h"
#include "g_sys.h"
#include "drv_touch.h"
#include "drv_fan.h"
#include "drv_comp.h"
#include "drv_buzzer.h"
#include "drv_tm1668.h"
#include "drv_ntc.h"

#define SEG_C  0x39
#define SEG_t  0x70
#define SEG_L  0x38
#define SEG_A  0x77
#define SEG_H  0x76

#define RF_IDLE  0
#define RF_FAN   1
#define RF_RUN   2

static unsigned char state;
static unsigned int  tick;
static unsigned char disp_phase;
static unsigned char disp_sub;
static unsigned char code lbl_tab[4][2] = {{SEG_C,SEG_t},{SEG_A,SEG_t},{SEG_H,0},{SEG_C,SEG_L}};

void smc_refrigerant_enter(void);
void smc_refrigerant_exit(void);

void smc_refrigerant_init(void) { state = RF_IDLE; }
// ── 入口检测: 每10ms调一次 ──
void smc_refrigerant_entry_check(unsigned long raw)
{
    static unsigned int rf_t;
    if (state != RF_IDLE || g_stat.powered || g_stat.dry_mode) { rf_t = 0; return; }
    if (raw) {
        if ((raw & K_POWER) && (raw & K_MODE) && (raw & K_TIMER)) rf_t++;
        else rf_t = 0;
        if (rf_t >= 300) { rf_t = 0; smc_refrigerant_enter(); }
    } else rf_t = 0;
}

unsigned char smc_refrigerant_is_active(void) { return (state != RF_IDLE) ? 1 : 0; }

void smc_refrigerant_enter(void)
{
    state = RF_FAN; tick = 0; disp_phase = 0; disp_sub = 0;
    P16 = 1;
    drv_fanSetDuty(FAN_DUTY_HIGH);
    drv_compOff(); g_out.comp_run = 0;
    drv_buzzerBeep(1);
}

void smc_refrigerant_exit(void)
{
    state = RF_IDLE;
    drv_fanSetDuty(0);
    drv_compOff(); g_out.comp_run = 0;
    P16 = 0;
    drv_tm1668_clear();
    drv_tm1668_flush();
}

void smc_refrigerant_power_key(void)
{
    if (state != RF_IDLE) smc_refrigerant_exit();
}

void smc_refrigerant_tick100ms(void)
{
    unsigned char d;

    if (state == RF_IDLE) return;
    tick++;

    if (state == RF_FAN) {
        drv_fanSetDuty(FAN_DUTY_HIGH);
        drv_tm1668_set_digit_raw(TM1668_DIGIT_LEFT, SEG_C);
        drv_tm1668_set_digit_raw(TM1668_DIGIT_RIGHT, SEG_C);
        if (tick >= 100) {   // 10s @100ms tick
            tick = 0; state = RF_RUN;
            drv_compOn(); g_out.comp_run = 1;
        }
        return;
    }

    // RF_RUN: 轮播 标签(1s)+数值(2s) ×4组
    if (++disp_sub >= 10) {
        disp_sub = 0;
        if (++disp_phase > 7) disp_phase = 0;
    }
    drv_tm1668_set_led(4, (disp_phase == 4 || disp_phase == 5) ? 1 : 0);

    if (disp_phase & 1) {  // 奇数=数值
        if (disp_phase == 1) d = (unsigned char)(tick / 600);      // Ct
        else if (disp_phase == 3) d = g_sens.temp_current;         // At
        else if (disp_phase == 5) { d = g_sens.hum_current;        // Hum
            if (d < 30) d = 30; if (d > 90) d = 90;
        } else d = (unsigned char)(drv_ntcReadTemp() / 10);        // CL
        if (d > 99) d = 99;
        drv_tm1668_set_digit(TM1668_DIGIT_LEFT, d / 10);
        drv_tm1668_set_digit(TM1668_DIGIT_RIGHT, d % 10);
    } else {               // 偶数=标签
        drv_tm1668_set_digit_raw(TM1668_DIGIT_LEFT, lbl_tab[disp_phase>>1][0]);
        drv_tm1668_set_digit_raw(TM1668_DIGIT_RIGHT, lbl_tab[disp_phase>>1][1]);
    }
}
