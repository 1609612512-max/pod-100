// Include.h — 条件加载头文件
#ifndef INCLUDE_H
#define INCLUDE_H

// SDK
#include "SC95F8x7x_C.H"
#include "sc95f_conf.h"

// App base
#include "Data_Type.h"
#include "Gpio_Define.h"
#include "product_config.h"
#include "g_sys.h"

// HAL
#include "SC_Init.h"
#include "SC_it.h"

// Drivers
#include "SCDriver_list.h"
#include "TKDriver.h"
#include "drv_buzzer.h"
#include "drv_tm1668.h"
#include "drv_touch.h"
#include "drv_ntc.h"
#include "drv_water.h"
#include "drv_tank.h"
#include "drv_fan.h"
#include "drv_comp.h"
#include "drv_humidity.h"

// Services
#include "srv_eeprom.h"

// SMC modules
#if SMC_ENABLE_POWERUP
#include "smc/smc_powerup.h"
#endif
#if SMC_ENABLE_STANDBY
#include "smc/smc_standby.h"
#endif
#if SMC_ENABLE_POWER
#include "smc/smc_power.h"
#endif
#if SMC_ENABLE_MODE
#include "smc/smc_mode.h"
#endif
#if SMC_ENABLE_CONSTWET
#include "smc/smc_constwet.h"
#endif
#if SMC_ENABLE_LOCK
#include "smc/smc_lock.h"
#endif
#if SMC_ENABLE_TIMER
#include "smc/smc_timer.h"
#endif
#if SMC_ENABLE_FAULT
#include "smc/smc_fault.h"
#endif
#if SMC_ENABLE_SENSOR
#include "smc/smc_sensor.h"
#endif
#if SMC_ENABLE_DISPLAY
#include "smc/smc_display.h"
#endif
#if SMC_ENABLE_BUZZER
#include "smc/smc_buzzer.h"
#endif
#if SMC_ENABLE_ARBITRATE
#include "smc/smc_arbitrate.h"
#endif
#if SMC_ENABLE_WIFI
#include "smc/smc_wifi.h"
#endif
#if SMC_ENABLE_SELFTEST
#include "smc/smc_selftest.h"
#endif
#if SMC_ENABLE_DEFROST
#include "smc/smc_defrost.h"
#endif
#if SMC_ENABLE_ENGINEER
#include "smc/smc_engineer.h"
#endif
#if SMC_ENABLE_REFRIGERANT
#include "smc/smc_refrigerant.h"
#endif

#endif
