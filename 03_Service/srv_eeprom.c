#include "sc95f_iap.h"
#include "sc95f_wdt.h"
#include "srv_eeprom.h"
#include "g_sys.h"
#include "product_config.h"

#define NVR_MAGIC0  0xAA
#define NVR_MAGIC1  0x55
#define NVR_BASE    0x70

// ⚠️ IAP_Read 来自 Demo IAP_Init.obj, 此处仅 extern 声明
#define IAP_EEPROM  0x02
extern unsigned char IAP_Read(unsigned long IAP_IapAddr, unsigned char area);

static unsigned char need_save;
static unsigned char save_tick;

void srv_eepromInit(void)
{
    need_save = 0;
    save_tick = 0;
}

void srv_eepromSave(void)
{
    bit tmp_ea;

    if (!need_save) return;
    save_tick++;
    if (save_tick < 50) return;

    need_save = 0;
    save_tick = 0;

    tmp_ea = EA;
    EA = 0;
    WDT_SetReload();  // 喂狗后再做 IAP (EA=0 期间 WDT 不喂)
    IAP_EEPROMSectorEraseOption(NVR_BASE);
    IAP_EEPROMProgramByteOption(NVR_BASE + 0, NVR_MAGIC0);
    IAP_EEPROMProgramByteOption(NVR_BASE + 1, NVR_MAGIC1);
    IAP_EEPROMProgramByteOption(NVR_BASE + 2, g_stat.mode);
    IAP_EEPROMProgramByteOption(NVR_BASE + 3, g_stat.hum_target);
    IAP_EEPROMProgramByteOption(NVR_BASE + 4, g_stat.powered);
    EA = tmp_ea;
}

unsigned char srv_eepromLoad(void)
{
    unsigned char m0, m1, mode, hum, pw;

    m0   = IAP_Read(NVR_BASE + 0, IAP_EEPROM);
    m1   = IAP_Read(NVR_BASE + 1, IAP_EEPROM);
    mode = IAP_Read(NVR_BASE + 2, IAP_EEPROM);
    hum  = IAP_Read(NVR_BASE + 3, IAP_EEPROM);
    pw   = IAP_Read(NVR_BASE + 4, IAP_EEPROM);

    if (m0 == NVR_MAGIC0 && m1 == NVR_MAGIC1) {
        if (mode <= MODE_CONSTWET) g_stat.mode = mode;
        if (hum >= HUM_MIN && hum <= HUM_MAX) g_stat.hum_target = hum;
        if (pw) g_stat.powered = 1;            // 恢复开机状态
        return g_stat.powered;                  // 返回1=需要auto-on
    } else {
        // 首次上电或EEPROM被擦: 同步写默认初始化
        bit tmp_ea = EA;
        EA = 0;
        IAP_EEPROMSectorEraseOption(NVR_BASE);
        IAP_EEPROMProgramByteOption(NVR_BASE + 0, NVR_MAGIC0);
        IAP_EEPROMProgramByteOption(NVR_BASE + 1, NVR_MAGIC1);
        IAP_EEPROMProgramByteOption(NVR_BASE + 2, g_stat.mode);
        IAP_EEPROMProgramByteOption(NVR_BASE + 3, g_stat.hum_target);
        IAP_EEPROMProgramByteOption(NVR_BASE + 4, 0);  // 默认待机
        EA = tmp_ea;
        return 0;  // 首次上电
    }
}

void srv_eepromMarkDirty(void)
{
    need_save = 1;
    save_tick = 0;
}

void srv_eepromFactoryReset(void)
{
    // 擦除 EEPROM 扇区 → 魔数消失 → 下次启动 auto-init 写默认值
    bit tmp_ea = EA;
    EA = 0;
    IAP_EEPROMSectorEraseOption(NVR_BASE);
    EA = tmp_ea;
}
