// smc_wifi.c — WiFi状态指示 (仅LED控制, 无自动配网)
// 配网由用户长按HUMID触发, 代码在 app_scheduler
#include "smc_wifi.h"
#include "product_config.h"
#include "g_sys.h"
#include "drv_tm1668.h"

#if SMC_ENABLE_WIFI
#include "wifi/mcu_uart_adapt.h"
#include "wifi/cloud_system.h"
#define LED_WIFI 1

static unsigned char in_pairing;
static unsigned int  cooldown;
static unsigned char prev_state;
static unsigned char led_tick;   // LED闪烁计时(100ms)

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

    // 配网中(由用户长按触发) → 快闪/慢闪
    if (in_pairing) {
        led_tick++;
        if (ws == 0x04) { in_pairing = 0; drv_tm1668_set_led(LED_WIFI, 1); return; }
        if (ws == 0x05) {
            cooldown++;
            if (cooldown >= 100) { cooldown = 0; in_pairing = 0; }
        }
        // 快闪(1s2次): SmartConfig(0x00) / 连路由(0x02-0x03) / 初始
        if (ws == 0x00 || ws == 0x02 || ws == 0x03 || ws == 0xFF) {
            drv_tm1668_set_led(LED_WIFI, (led_tick & 0x02) ? 1 : 0);
        } else {  // 慢闪(1s1次): AP(0x01) / BLE+AP(0x06) / 低功耗(0x05)
            drv_tm1668_set_led(LED_WIFI, (led_tick & 0x04) ? 1 : 0);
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
