/* SHT40 温湿度传感器 — I2C USCI1, 0x44 */
#ifndef DRV_HUMIDITY_H
#define DRV_HUMIDITY_H

#define SHT40_ADDR  0x44

void drv_humidityInit(void);
unsigned char drv_humidityRead(unsigned char *hum, signed int *temp);
/* 返回: 1=OK, 0=I2C通信失败 */

#endif
