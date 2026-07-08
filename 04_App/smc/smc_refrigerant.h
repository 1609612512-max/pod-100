// smc_refrigerant.h — 制冷系统自检
#ifndef SMC_REFRIGERANT_H
#define SMC_REFRIGERANT_H

void smc_refrigerant_init(void);
void smc_refrigerant_entry_check(unsigned long raw);  // 10ms入口检测
unsigned char smc_refrigerant_is_active(void);
void smc_refrigerant_tick100ms(void);
void smc_refrigerant_power_key(void);  // 电源键按下时调用

#endif
