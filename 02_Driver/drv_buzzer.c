/* 蜂鸣器驱动 — 1000Hz (P07 GPIO翻转, Timer0每0.5ms调用)
 *
 * 鸣叫: BEEP_ON_MS=300 ticks×0.5ms=150ms响, BEEP_GAP_MS=200×0.5ms=100ms停
 *       1声=150ms, 2声=400ms, 3声=650ms, 6声=1400ms
 */
#include "SC_Init.h"
#include "drv_buzzer.h"

#define BEEP_ON_MS  600   /* 150ms (300 ticks × 0.5ms) */
#define BEEP_GAP_MS 400   /* 100ms (200 ticks × 0.5ms) */

static unsigned int  timer;
static unsigned char remain;
static unsigned char phase;   /* 0=idle, 1=ON, 2=GAP */

void drv_buzzerInit(void)
{
    timer = 0; remain = 0; phase = 0;
    P07 = 0;
}

void drv_buzzerBeep(unsigned char count)
{
    if (count == 0 || remain > 0) return;
    remain = count;
    phase  = 1;
    timer  = BEEP_ON_MS;
}

void drv_buzzerStop(void)
{
    remain = 0; phase = 0;
    P07 = 0;
}

void drv_buzzerTick(void)
{
    if (remain == 0 && phase == 0) return;

    if (phase == 1) {
        P07 = ~P07;
        timer--;
        if (timer == 0) {
            remain--;
            if (remain > 0) { phase = 2; timer = BEEP_GAP_MS; P07 = 0; }
            else            { phase = 0; P07 = 0; }
        }
    } else {
        timer--;
        if (timer == 0) { phase = 1; timer = BEEP_ON_MS; }
    }
}

unsigned char drv_buzzerIsBusy(void)
{
    return (remain > 0 || phase != 0) ? 1 : 0;
}
