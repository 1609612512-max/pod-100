// smc_powerup.c — 上电自检: 嘀一声 + 全灯 + 显示88
#include "smc_powerup.h"
#include "g_sys.h"
#include "drv_buzzer.h"
#include "drv_tm1668.h"

static unsigned int tick;
static unsigned char active;

unsigned char smc_powerup_is_active(void) { return active; }

void smc_powerup_init(void)
{
    unsigned char i;
    tick = 0;
    active = 1;

    // 双8显示88
    drv_tm1668_set_digit(TM1668_DIGIT_LEFT, 8);
    drv_tm1668_set_digit(TM1668_DIGIT_RIGHT, 8);
    // LED 1-10 全亮
    for (i = 1; i <= 10; i++) {
        drv_tm1668_set_led(i, 1);
    }
    drv_tm1668_flush();
    drv_buzzerBeep(BEEP_OK);
}

void smc_powerup_tick100ms(void)
{
    if (tick < 20) {   // 自检2秒 (100ms×20)
        tick++;
        if (tick >= 20) {
            drv_tm1668_clear();
            active = 0;
        }
    }
}
