#include "SC_Init.h"
#include "SCDriver_list.h"
#include "drv_touch.h"

static unsigned long g_keys_last = 0;
static unsigned int  g_press_tick = 0;
static unsigned char g_release_db = 0;
static unsigned long g_fire_key = 0;
static unsigned char g_fire_combo = 0;
static unsigned char g_long_fired = 0;

#define PRESS_LONG  30   // 长按: 30×10ms = 300ms

void drv_touchInit(void)
{
    P1CON |= 0x01; P1PH |= 0x01; P10 = 1;
    P22 = 1; P23 = 1; P24 = 1; P25 = 1;
    TouchKeyInit();
    TouchKeyRestart();
}

// 每10ms调一次: 扫描+抬手检测
unsigned long drv_touchScan(void)
{
    unsigned long key_now, key_new;

    if ((SOCAPI_TouchKeyStatus & 0x80) == 0) {
        return g_keys_last;
    }
    SOCAPI_TouchKeyStatus &= 0x7f;
    key_now = TouchKeyScan();
    TouchKeyRestart();

    // 短按: 抬手触发
    if (g_keys_last && key_now == 0) {
        if (g_release_db == 0 && !g_long_fired) {
            g_fire_key   = g_keys_last;
            g_fire_combo = COM_SHORT;
            g_release_db = 2;
        }
        g_press_tick  = 0;
        g_long_fired  = 0;
    }

    // 新按下
    key_new = key_now & ~g_keys_last;
    if (key_new) {
        g_press_tick  = 1;
        g_release_db  = 0;
        g_long_fired  = 0;
    }

    // 长按: 按压中触发(300ms)
    if (key_now && key_now == g_keys_last) {
        if (g_press_tick < 65535) g_press_tick++;
        if (g_press_tick >= PRESS_LONG && !g_long_fired) {
            g_fire_key   = key_now;
            g_fire_combo = COM_LONG;
            g_long_fired = 1;
        }
    }

    // 释放去抖
    if (g_keys_last == 0 && key_now == 0) {
        if (g_release_db) g_release_db--;
    }

    g_keys_last = key_now;
    return key_now;
}

unsigned long drv_touchGetKey(void)
{
    unsigned long k = g_fire_key;
    g_fire_key = 0;
    return k;
}

unsigned char drv_touchGetCombo(void)
{
    unsigned char c = g_fire_combo;
    g_fire_combo = 0;
    return c;
}

unsigned long drv_touchGetRaw(void)
{
    return g_keys_last;
}
