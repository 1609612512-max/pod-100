/* SHT40 — 照抄 Demo USCI1_Init.c 的 TWI 模式, 按数据手册协议 */
#include "SC_Init.h"
#include "drv_humidity.h"

#define TWI_FLAG  (US1CON0 & 0x40)

static void twi_start(void)   { US1CON1 |= 0x20; }
static void twi_stop(void)    { US1CON1 |= 0x10; }
static void twi_clear(void)   { US1CON0 &= 0xBF; }

static unsigned char twi_wait(unsigned int timeout)
{
    while (--timeout) { if (TWI_FLAG) return 1; }
    return 0;
}

void drv_humidityInit(void)
{
    OTCON  |= 0x80;   /* 选通 TWI1 */
    US1CON0 = 0x88;   /* 主模式, AA使能 */
    US1CON1 = 0x40;   /* 时钟分频 */
}

unsigned char drv_humidityRead(unsigned char *hum, signed int *temp)
{
    unsigned char t_msb, t_lsb, h_msb, h_lsb;
    unsigned int raw;
    signed long rh;

    /* 发送测量命令 0xFD */
    twi_start();
    if (!twi_wait(20000)) { twi_stop(); return 0; }
    twi_clear();
    US1CON3 = 0x88;  /* 写地址 */
    if (!twi_wait(20000)) { twi_stop(); return 0; }
    twi_clear();
    US1CON3 = 0xFD;  /* 测量命令 */
    if (!twi_wait(20000)) { twi_stop(); return 0; }
    twi_clear();
    twi_stop();

    /* 延时等测量完成 */
    { unsigned int i; for (i = 0; i < 50000; i++) { _nop_(); } }

    /* 读取 6 字节 */
    twi_start();
    if (!twi_wait(20000)) { twi_stop(); return 0; }
    twi_clear();
    US1CON3 = 0x89;  /* 读地址 */
    if (!twi_wait(20000)) { twi_stop(); return 0; }
    twi_clear();

    /* Byte 0: T_MSB (ACK) */
    if (!twi_wait(20000)) { twi_stop(); return 0; }
    twi_clear(); t_msb = US1CON3;

    /* Byte 1: T_LSB (ACK) */
    if (!twi_wait(20000)) { twi_stop(); return 0; }
    twi_clear(); t_lsb = US1CON3;

    /* Byte 2: T_CRC (ACK) */
    if (!twi_wait(20000)) { twi_stop(); return 0; }
    twi_clear(); (void)US1CON3;

    /* Byte 3: H_MSB (ACK) */
    if (!twi_wait(20000)) { twi_stop(); return 0; }
    twi_clear(); h_msb = US1CON3;

    /* Byte 4: H_LSB (ACK) */
    if (!twi_wait(20000)) { twi_stop(); return 0; }
    twi_clear(); h_lsb = US1CON3;

    /* Byte 5: H_CRC (NACK) */
    US1CON0 &= 0xF7;
    if (!twi_wait(20000)) { US1CON0 |= 0x08; twi_stop(); return 0; }
    twi_clear(); (void)US1CON3;
    US1CON0 |= 0x08;

    twi_stop();

    /* 温度: T = -45 + 175 × S_T / 65535 */
    raw   = ((unsigned int)t_msb << 8) | t_lsb;
    *temp = (signed int)((unsigned long)raw * 175 / 65535) - 45;

    /* 湿度: RH = -6 + 125 × S_RH / 65535 */
    raw = ((unsigned int)h_msb << 8) | h_lsb;
    rh  = (signed long)raw * 125 / 65535 - 6;
    if (rh < 0)   rh = 0;
    if (rh > 100) rh = 100;
    *hum = (unsigned char)rh;

    return 1;
}
