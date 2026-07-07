#ifndef SMC_POWERUP_H
#define SMC_POWERUP_H

void smc_powerup_init(void);
void smc_powerup_tick100ms(void);
unsigned char smc_powerup_is_active(void);

#endif
