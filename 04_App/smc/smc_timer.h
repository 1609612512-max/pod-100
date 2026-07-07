#ifndef SMC_TIMER_H
#define SMC_TIMER_H

void smc_timer_init(void);
void smc_timer_tick100ms(void);
unsigned char smc_timer_on_key(unsigned long key);
unsigned char smc_timer_is_setting(void);
unsigned char smc_timer_get_hours(void);

#endif
