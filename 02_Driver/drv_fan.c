#include "SC_Init.h"
#include "drv_fan.h"

void drv_fanInit(void)
{
    PWM_Init(PWM0_PRESSEL_FOSC_D1, 100);
    PWM_IndependentModeConfig(PWM06, 0);
    PWM_OutputStateConfig(PWM06, PWM_OUTPUTSTATE_ENABLE);
    PWM_Cmd(ENABLE);
}

void drv_fanSetDuty(unsigned char duty)
{
    if (duty > 100) duty = 100;
    PWM_IndependentModeConfig(PWM06, (unsigned int)duty);
}
