// smc_engineer.h — 工程模式 (待机 TIMER+MODE+HUMID 5s 进入)
#ifndef SMC_ENGINEER_H
#define SMC_ENGINEER_H

void smc_engineer_init(void);
void smc_engineer_entry_check(unsigned long raw);  /* 10ms入口检测 */
unsigned char smc_engineer_on_key(unsigned long key);
unsigned char smc_engineer_is_active(void);
unsigned char smc_engineer_get_duty(void);

#endif
