#ifndef DRV_BUZZER_H
#define DRV_BUZZER_H

#define BEEP_OK          1
#define BEEP_WARN        2
#define BEEP_ALARM       3
#define BEEP_TIMER_DONE  6

void drv_buzzerInit(void);
void drv_buzzerBeep(unsigned char count);
void drv_buzzerStop(void);
void drv_buzzerTick(void);
unsigned char drv_buzzerIsBusy(void);

#endif
