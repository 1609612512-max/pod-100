#ifndef DRV_NTC_H
#define DRV_NTC_H

void drv_ntcInit(void);
unsigned int drv_ntcReadRaw(void);
signed int drv_ntcReadTemp(void);   /* 返回 °C×10, 查表插值 */

#endif
