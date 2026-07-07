#ifndef DRV_TM1668_H
#define DRV_TM1668_H

#include "sc95f.h"

#define TM1668_RAM_SIZE     14
#define TM1668_LED_COUNT    10

#define TM1668_STB          P00
#define TM1668_CLK          P01
#define TM1668_DIO          P02

#define TM1668_CMD_MODE     0x03
#define TM1668_CMD_WRITE    0x40
#define TM1668_CMD_ADDR     0xC0
#define TM1668_CMD_DISPLAY  0x88
#define TM1668_CMD_OFF      0x80

#define TM1668_GRID_COM1    0
#define TM1668_GRID_COM2    1
#define TM1668_GRID_COM3    2

#define TM1668_DIGIT_LEFT   0
#define TM1668_DIGIT_RIGHT  1

extern unsigned char xdata g_tm1668_buf[TM1668_RAM_SIZE];

void drv_tm1668_init(void);
void drv_tm1668_flush(void);
void drv_tm1668_clear(void);
void drv_tm1668_all_on(void);
void drv_tm1668_display(unsigned char on);
void drv_tm1668_set_brightness(unsigned char brightness);
void drv_tm1668_set_ram(unsigned char addr, unsigned char dat);
void drv_tm1668_set_segment(unsigned char grid, unsigned char seg, unsigned char on);
void drv_tm1668_set_digit_raw(unsigned char pos, unsigned char seg_bits);
void drv_tm1668_set_digit(unsigned char pos, unsigned char value);
void drv_tm1668_set_led(unsigned char index, unsigned char on);

#endif
