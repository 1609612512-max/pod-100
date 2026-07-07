// smc_lock.c — 童锁 (无效键LED闪烁3下)
#include "smc_lock.h"
#include "product_config.h"
#include "g_sys.h"
#include "drv_buzzer.h"
#include "drv_tm1668.h"

#define LED_LOCK 7

static unsigned char flash_cnt;   // 闪烁剩余半周期
static unsigned char flash_sub;    // 子 tick 控制速度

void smc_lock_init(void) { g_stat.locked = 0; flash_cnt = 0; flash_sub = 0; }

void smc_lock_tick100ms(void)
{
    if (flash_cnt > 0) {
        flash_sub++;
        if (flash_sub >= 3) {  // 300ms每半周期
            flash_sub = 0;
            flash_cnt--;
            drv_tm1668_set_led(LED_LOCK, flash_cnt % 2);
        }
        if (flash_cnt == 0) drv_tm1668_set_led(LED_LOCK, g_stat.locked ? 1 : 0);
    }

    if (!g_stat.powered && g_stat.locked) {
        g_stat.locked = 0;
        drv_tm1668_set_led(LED_LOCK, 0);
    }
}

unsigned char smc_lock_on_key(unsigned long key)
{
    if (g_stat.locked) {
        if (key != 0) {
            drv_buzzerBeep(2);
            flash_cnt = 7;  // 7半周期=3.5次(确保肉眼看到3次完整亮灭)
        }
        return 1;
    }
    return 0;
}

void smc_lock_toggle(void)
{
    g_stat.locked = !g_stat.locked;
    drv_tm1668_set_led(LED_LOCK, g_stat.locked ? 1 : 0);
    drv_buzzerBeep(2);
}
