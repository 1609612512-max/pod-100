#ifndef SMC_CONSTWET_H
#define SMC_CONSTWET_H

void smc_constwet_init(void);
void smc_constwet_tick100ms(void);
unsigned char smc_constwet_on_key(unsigned long key);
unsigned char smc_constwet_is_setting(void);
unsigned char smc_constwet_get_display(void);

#endif
