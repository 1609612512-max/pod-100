// smc_sensor.c — 传感器读取 (水满3秒确认+蜂鸣3声)
#include "smc_sensor.h"
#include "g_sys.h"
#include "drv_ntc.h"
#include "drv_water.h"
#include "drv_tank.h"
#include "drv_humidity.h"
#include "drv_comp.h"
#include "drv_buzzer.h"
#include "drv_tm1668.h"

static unsigned char water_tick;     // 3秒检测计时
static unsigned char water_confirmed; // 已确认水满
static unsigned char water_beeped;    // 已蜂鸣
static unsigned char sht40_fail_cnt;  // SHT40连续失败次数

void smc_sensor_init(void)
{
    INT0_ITConfig(DISABLE, LOW);
    g_sens.hum_current = 55;
    g_sens.temp_current = 25;
    g_sens.coil_temp = 0;
    g_sens.water_full = 0;
    g_sens.tank_absent = 0;
    g_sens.sht40_fault = 0;
    water_tick = 0; water_confirmed = 0; water_beeped = 0; sht40_fail_cnt = 0;
}

void smc_sensor_tick200ms(void)
{
    unsigned char w, t;

    // NTC 盘管温度 (查表, °C×10)
    g_sens.coil_temp = drv_ntcReadTemp();

    // SHT40 温湿度
    {
        unsigned char hum;
        signed int temp;
        if (drv_humidityRead(&hum, &temp)) {
            g_sens.hum_current = hum;
            g_sens.temp_current = (unsigned char)temp;
            sht40_fail_cnt = 0;
            g_sens.sht40_fault = 0;
        } else {
            if (++sht40_fail_cnt >= 3) g_sens.sht40_fault = 1;  // 3次连续失败=开路/短路
        }
    }

    // 水位 + 水箱 (原始值, 不用3秒确认)
    w = (drv_waterGetLevel() != 0) ? 1 : 0;
    t = drv_tankIsAbsent();

    // 水满3秒确认
    if (w || t) {
        water_tick++;
        if (water_tick >= 15) {  // 200ms×15=3s
            if (!water_confirmed) {
                water_confirmed = 1;
                g_sens.water_full = 1;
                g_sens.tank_absent = t;
                if (!water_beeped) {
                    water_beeped = 1;
                    if (!g_stat.sleeping) drv_buzzerBeep(3);
                }
                // 压机立即停
                if (g_out.comp_run) { drv_compOff(); g_out.comp_run = 0; }
            }
        }
    } else {
        if (water_confirmed) {
            // 水满清除
            water_tick = 0; water_confirmed = 0; water_beeped = 0;
            g_sens.water_full = 0;
            g_sens.tank_absent = 0;
        }
    }

    // LED6: 水满/水箱不在位
    drv_tm1668_set_led(6, (water_confirmed) ? 1 : 0);
}
