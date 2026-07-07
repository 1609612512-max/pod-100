#ifndef SMC_LOCK_H
#define SMC_LOCK_H

void smc_lock_init(void);
void smc_lock_tick100ms(void);
void smc_lock_toggle(void);
unsigned char smc_lock_on_key(unsigned long key);

#endif
