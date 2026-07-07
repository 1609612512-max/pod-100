// smc_wifi.c — WiFi状态指示 (仅LED控制, 无自动配网)
// 配网由用户长按HUMID触发, 代码在 app_scheduler
#include "smc_wifi.h"
#include "product_config.h"
#include "g_sys.h"
#include "drv_tm1668.h"

#if SMC_ENABLE_WIFI
#include "wifi/mcu_uart_adapt.h"
#include "wifi/cloud_system.h"
extern volatile unsigned int g_frame_count;

#define LED_WIFI 1

static unsigned char in_pairing;
static unsigned int  cooldown;
static unsigned char prev_state;

void smc_wifi_init(void)
{
    in_pairing = 0;
    cooldown = 0;
    prev_state = 0xFF;
}

void smc_wifi_tick100ms(void)
{
    unsigned char ws = wifi_work_state;
    if (!g_stat.powered) { drv_tm1668_set_led(LED_WIFI, 0); return; }

    // 已连云 → 常亮
    if (ws == 0x04) {
        in_pairing = 0;
        drv_tm1668_set_led(LED_WIFI, 1);
        return;
    }

    // 配网中(由用户长按触发) → 闪烁
    if (in_pairing) {
        if (ws == 0x05) {  // 超时回到低功耗
            cooldown++;
            if (cooldown >= 100) { cooldown = 0; in_pairing = 0; }
        }
        // 闪烁: 配网状态(0x00/01/06)快闪, 连路由(0x02/03)慢闪
        if (ws == 0x00 || ws == 0x02 || ws == 0x03) {
            drv_tm1668_set_led(LED_WIFI, (g_frame_count & 0x02) ? 1 : 0);
        } else if (ws == 0x01 || ws == 0x06) {
            drv_tm1668_set_led(LED_WIFI, (g_frame_count & 0x04) ? 1 : 0);
        }
        return;
    }

    // 常态: 灭 (不自动配网, 不闪烁)
    drv_tm1668_set_led(LED_WIFI, 0);
}

void smc_wifi_start_pairing(void)
{
    // 由长按HUMID触发, 发0x03进配网
    in_pairing = 1;
    cooldown = 0;
    mcu_reset_wifi();
}
#endif
