#ifndef SMC_MODE_H
#define SMC_MODE_H

void smc_mode_init(void);
void smc_mode_tick100ms(void);
unsigned char smc_mode_on_key(unsigned long key);
unsigned char smc_mode_co_active(void);
void smc_mode_wake(void);
unsigned char smc_mode_is_sleeping(void);
unsigned char smc_mode_consume_wake(void);  /* 1=刚唤醒, 消费并清标志 */

#endif
