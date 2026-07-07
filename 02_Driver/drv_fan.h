#ifndef DRV_FAN_H
#define DRV_FAN_H

#define FAN_DUTY_HIGH   72
#define FAN_DUTY_MID    56
#define FAN_DUTY_LOW    49
#define FAN_DUTY_OFF    0

void drv_fanInit(void);
void drv_fanSetDuty(unsigned char duty);

#endif
