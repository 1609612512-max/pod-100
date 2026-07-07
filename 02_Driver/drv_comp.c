#include "SC_Init.h"
#include "drv_comp.h"

// ⛔ P1.6(DJKZ)由smc_power统一管理, 压机只控P2.7(YJ)
void drv_compInit(void)
{
    P27 = 0;   // 压缩机关
}

void drv_compOn(void)
{
    P27 = 1;   // 压机继电器吸合
}

void drv_compOff(void)
{
    P27 = 0;   // 压机继电器释放
}
