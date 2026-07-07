#ifndef DRV_TOUCH_H
#define DRV_TOUCH_H

#define K_POWER   0x0400
#define K_MODE    0x0800
#define K_HUMID   0x1000
#define K_TIMER   0x2000
#define K_NONE    0x0000

#define COM_NONE   0
#define COM_SHORT  1
#define COM_LONG   2

void drv_touchInit(void);
unsigned long drv_touchScan(void);
unsigned long drv_touchGetKey(void);
unsigned char drv_touchGetCombo(void);
unsigned long drv_touchGetRaw(void);     /* 读当前键状态, 不消耗事件 */

#endif
