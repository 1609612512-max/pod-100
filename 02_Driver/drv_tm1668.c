#include "SC_Init.h"
#include "drv_tm1668.h"
#include <intrins.h>

xdata unsigned char g_tm1668_buf[TM1668_RAM_SIZE];

static unsigned char code s_digit_table[10] = {
    0x3F, 0x06, 0x5B, 0x4F, 0x66,
    0x6D, 0x7D, 0x07, 0x7F, 0x6F
};

/* 标准7段码 bit→物理SEG映射: a(0)→SEG1, b(1)→SEG2, c(2)→SEG3,
   d(3)→SEG10, e(4)→SEG9, f(5)→SEG8, g(6)→SEG7 */
static unsigned char code s_digit_seg_net[7] = {
    1, 2, 3, 10, 9, 8, 7
};

/* LED逻辑编号→物理SEG映射 (SEG4~10反转) */
static unsigned char code s_led_seg_map[11] = {
    0, 1, 2, 3, 10, 9, 8, 7, 6, 5, 4
};

static void tm1668_delay(void)
{
    unsigned char i;
    for (i = 0; i < 40; i++) { _nop_(); }
}

static void tm1668_gpio_init(void)
{
    P0PH &= (unsigned char)(~0x07);
    P0CON |= 0x07;
    TM1668_STB = 1; TM1668_CLK = 1; TM1668_DIO = 1;
}

static void tm1668_write_byte(unsigned char dat)
{
    unsigned char i;
    for (i = 0; i < 8; i++) {
        TM1668_CLK = 0;
        TM1668_DIO = (dat & 0x01) ? 1 : 0;
        tm1668_delay();
        TM1668_CLK = 1;
        tm1668_delay();
        dat >>= 1;
    }
    TM1668_CLK = 0;
}

static void tm1668_write_cmd(unsigned char cmd)
{
    TM1668_STB = 0; tm1668_delay();
    tm1668_write_byte(cmd);
    TM1668_STB = 1; tm1668_delay();
}

static void tm1668_write_addr(unsigned char addr, unsigned char dat)
{
    TM1668_STB = 0; tm1668_delay();
    tm1668_write_byte((unsigned char)(TM1668_CMD_ADDR + addr));
    tm1668_write_byte(dat);
    TM1668_STB = 1; tm1668_delay();
}

static unsigned char g_brightness = 7;

void drv_tm1668_set_brightness(unsigned char brightness)
{
    if (brightness > 7) brightness = 7;
    g_brightness = brightness;
    tm1668_write_cmd((unsigned char)(TM1668_CMD_DISPLAY | brightness));
}

void drv_tm1668_display(unsigned char on)
{
    if (on != 0) drv_tm1668_set_brightness(g_brightness);
    else         tm1668_write_cmd(TM1668_CMD_OFF);
}

void drv_tm1668_flush(void)
{
    unsigned char i;
    tm1668_write_cmd(TM1668_CMD_WRITE);
    for (i = 0; i < TM1668_RAM_SIZE; i++) {
        tm1668_write_addr(i, g_tm1668_buf[i]);
    }
    drv_tm1668_set_brightness(g_brightness);  // 保留当前亮度
}

void drv_tm1668_clear(void)
{
    unsigned char i;
    for (i = 0; i < TM1668_RAM_SIZE; i++) g_tm1668_buf[i] = 0x00;
    drv_tm1668_flush();
}

void drv_tm1668_all_on(void)
{
    unsigned char i;
    for (i = 0; i < TM1668_RAM_SIZE; i++) g_tm1668_buf[i] = 0xFF;
    drv_tm1668_flush();
}

void drv_tm1668_set_ram(unsigned char addr, unsigned char dat)
{
    if (addr >= TM1668_RAM_SIZE) return;
    g_tm1668_buf[addr] = dat;
}

void drv_tm1668_set_segment(unsigned char grid, unsigned char seg, unsigned char on)
{
    unsigned char addr, mask;
    if ((grid > 7) || (seg == 0) || (seg > 16)) return;
    addr = (unsigned char)(grid * 2);
    if (seg > 8) { addr++; seg = (unsigned char)(seg - 8); }
    if (addr >= TM1668_RAM_SIZE) return;
    mask = (unsigned char)(1 << (seg - 1));
    if (on != 0) g_tm1668_buf[addr] |= mask;
    else         g_tm1668_buf[addr] &= (unsigned char)(~mask);
}

void drv_tm1668_set_digit_raw(unsigned char pos, unsigned char seg_bits)
{
    unsigned char i, grid;
    grid = (pos == TM1668_DIGIT_LEFT) ? TM1668_GRID_COM2 : TM1668_GRID_COM1;
    for (i = 0; i < 7; i++) {
        drv_tm1668_set_segment(grid, s_digit_seg_net[i],
            (unsigned char)(seg_bits & (1 << i)));
    }
}

void drv_tm1668_set_digit(unsigned char pos, unsigned char value)
{
    if (value > 9) { drv_tm1668_set_digit_raw(pos, 0x00); return; }
    drv_tm1668_set_digit_raw(pos, s_digit_table[value]);
}

void drv_tm1668_set_led(unsigned char index, unsigned char on)
{
    if ((index == 0) || (index > TM1668_LED_COUNT)) return;
    drv_tm1668_set_segment(TM1668_GRID_COM3, s_led_seg_map[index], on);
}

void drv_tm1668_init(void)
{
    tm1668_gpio_init();
    tm1668_write_cmd(TM1668_CMD_MODE);   // MODE命令只发一次
    drv_tm1668_clear();
}
