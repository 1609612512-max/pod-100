#ifndef SMC_SELFTEST_H
#define SMC_SELFTEST_H

void smc_selftest_init(void);
void smc_selftest_10ms(unsigned long keys);
void smc_selftest_tick100ms(void);
unsigned char smc_selftest_is_active(void);

#endif
