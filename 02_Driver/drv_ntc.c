#include "SC_Init.h"
#include "drv_ntc.h"

/* NTC: 10K B3950, 上拉10K到5V, 12位ADC(0-4095)
 * 查表: ADC → 温度(°C), 线性插值
 * 表项: {ADC阈值, 温度×10} 降序
 */
static unsigned int code ntc_map[18][2] = {
    {3740, -200},   // -20.0°C
    {3634, -150},   // -15.0°C
    {3504, -100},   // -10.0°C
    {3349, -50},    // -5.0°C
    {3174, 0},      // 0.0°C
    {2972, 50},     // 5.0°C
    {2750, 100},    // 10.0°C
    {2520, 150},    // 15.0°C
    {2275, 200},    // 20.0°C
    {2048, 250},    // 25.0°C
    {1828, 300},    // 30.0°C
    {1615, 350},    // 35.0°C
    {1418, 400},    // 40.0°C
    {1243, 450},    // 45.0°C
    {1082, 500},    // 50.0°C
    {938,  550},    // 55.0°C
    {810,  600},    // 60.0°C
    {461,  800},    // 80.0°C
};

void drv_ntcInit(void)
{
    ADC_Init(ADC_PRESSEL_32CLOCK, ADC_Cycle_Null);
    ADC_ChannelConfig(ADC_CHANNEL_9, ENABLE);
    ADC_Cmd(ENABLE);
}

unsigned int drv_ntcReadRaw(void)
{
    ADC_StartConversion();
    while (ADC_GetFlagStatus() == RESET) { ; }
    return ADC_GetConversionValue();
}

/* 查表转温度, 返回 °C×10 */
signed int drv_ntcReadTemp(void)
{
    unsigned int adc;
    signed int t;
    unsigned char i;

    adc = drv_ntcReadRaw();

    /* 超出表范围 → 钳位 */
    if (adc >= ntc_map[0][0]) return ntc_map[0][1];      // ≤-20°C
    if (adc <= ntc_map[17][0]) return ntc_map[17][1];     // ≥80°C

    /* 线性查表 */
    for (i = 0; i < 17; i++) {
        if (adc <= ntc_map[i][0] && adc > ntc_map[i+1][0]) {
            unsigned int d_adc = ntc_map[i][0] - ntc_map[i+1][0];
            signed int d_temp = ntc_map[i+1][1] - ntc_map[i][1];
            t = ntc_map[i][1] + (signed long)d_temp * (ntc_map[i][0] - adc) / d_adc;
            return t;
        }
    }
    return ntc_map[17][1];
}
