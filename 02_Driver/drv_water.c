#include "SC_Init.h"
#include "drv_water.h"

void drv_waterInit(void)
{
    // SC_GPIO_Init 设了输入高阻, 改为上拉输入 (浮子开关断开时读高)
    GPIO_Init(GPIO1, GPIO_PIN_5, GPIO_MODE_IN_PU);
}

unsigned char drv_waterGetLevel(void)
{
    // 上拉输入: 磁铁靠近 → 开关闭合 → GND → 读0=水满
    return (P15 == 0) ? 1 : 0;
}
