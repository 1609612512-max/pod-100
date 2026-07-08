// POD-100 除湿机 — L3 SMC (模块直接调 drv_*)
#include "Include.h"
#include "srv_eeprom.h"
#if SMC_ENABLE_WIFI
#include "wifi/mcu_uart_adapt.h"
#endif

extern unsigned char TimerFlag_1ms;
extern unsigned char smc_coil_disp_is_active(void);
extern void app_scheduler_10ms(void);
extern void app_scheduler_100ms(void);
extern void app_scheduler_200ms(void);

void main(void)
{
    unsigned int ms_cnt = 0;

    IcResourceInit();
    drv_buzzerInit();
    drv_tm1668_init();
    drv_ntcInit();
    drv_waterInit();
    drv_fanInit();
    drv_compInit();
    drv_touchInit();
    drv_humidityInit();

    smc_sensor_init();
    smc_display_init();
    smc_power_init();
    smc_mode_init();
    smc_constwet_init();
    smc_lock_init();
    smc_timer_init();
    smc_fault_init();
    smc_wifi_init();
    smc_powerup_init();
#if SMC_ENABLE_ENGINEER
    smc_engineer_init();
#endif
#if SMC_ENABLE_REFRIGERANT
    smc_refrigerant_init();
#endif

#if SMC_ENABLE_WIFI
    wifi_protocol_init();
#endif

    // 恢复掉电记忆: 返回1=掉电前开机状态 → auto-on
    if (srv_eepromLoad()) {
        smc_power_auto_on();
    }

    while (1) {
        WDT_SetReload();

#if SMC_ENABLE_WIFI
        wifi_uart_service();
#endif

        if (TimerFlag_1ms) {
            TimerFlag_1ms = 0;
            ms_cnt++;

            if (ms_cnt % 10  == 0) app_scheduler_10ms();
            if (ms_cnt % 100 == 0) {
                // 睡眠覆写: 在模块tick之前清buffer, 防模块写数据导致闪屏
                if (smc_mode_is_sleeping()) {
                    unsigned char i;
                    for (i = 0; i < TM1668_RAM_SIZE; i++) g_tm1668_buf[i] = 0x00;
                    drv_tm1668_set_led(9, 1);
                    drv_tm1668_set_brightness(1);
                    drv_tm1668_flush();
                }
                app_scheduler_100ms();
                if (!smc_powerup_is_active() && !smc_mode_is_sleeping() && !smc_coil_disp_is_active()) {
                    drv_tm1668_flush();
                }
            }
            if (ms_cnt % 200 == 0) app_scheduler_200ms();
            if (ms_cnt >= 60000) ms_cnt = 0;
        }
    }
}
