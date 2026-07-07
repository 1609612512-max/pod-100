#ifndef SMC_DEFROST_H
#define SMC_DEFROST_H

void smc_defrost_init(void);
void smc_defrost_tick100ms(void);
unsigned char smc_defrost_is_active(void);

#endif
