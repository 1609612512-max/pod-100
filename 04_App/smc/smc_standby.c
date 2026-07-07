// smc_standby.c — 待机空壳 (Phase 0 stub)
#include "smc_standby.h"
#include "g_sys.h"
#include "drv_tm1668.h"

extern unsigned char smc_timer_is_setting(void);

void smc_standby_init(void) {}

void smc_standby_tick200ms(void)
{
    // 待机清屏, 跳过: 风干中/定时设置中
    if (!g_stat.powered && !g_stat.dry_mode && !smc_timer_is_setting()) drv_tm1668_clear();
}
