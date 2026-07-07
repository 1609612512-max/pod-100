#ifndef SMC_POWER_H
#define SMC_POWER_H

void smc_power_init(void);
void smc_power_tick100ms(void);
unsigned char smc_power_on_key(unsigned long key);
unsigned char smc_power_get_dry_sec(void);
unsigned char smc_power_can_start_comp(void);
unsigned char smc_power_can_stop_comp(void);
void smc_power_auto_on(void);               // 掉电记忆: 直接进工作状态
unsigned char smc_power_is_startup(void);   // 1=风机初始高速10s阶段
unsigned char smc_power_in_startup_phase(void); // 1=启动阶段(风机10s+压机延时10s)

#endif
