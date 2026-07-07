#include "SC_Init.h"
#include "drv_tank.h"

void drv_tankInit(void)
{
    // P1.1 磁控开关 — 检查外部上拉, 如无则加GPIO_MODE_IN_PU
    GPIO_Init(GPIO1, GPIO_PIN_1, GPIO_MODE_IN_PU);
}

unsigned char drv_tankIsAbsent(void)
{
    return (P11 != 0) ? 1 : 0;
}
