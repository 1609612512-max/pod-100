#ifndef SRV_EEPROM_H
#define SRV_EEPROM_H

void srv_eepromInit(void);
void srv_eepromSave(void);
unsigned char srv_eepromLoad(void);  // 返回1=魔数有效(有记忆), 0=首次上电
void srv_eepromMarkDirty(void);
void srv_eepromFactoryReset(void);  // 擦除EEPROM, 恢复出厂

#endif
