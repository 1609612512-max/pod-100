// product_config.h — 模块开关 + 全部参数
#ifndef PRODUCT_CONFIG_H
#define PRODUCT_CONFIG_H

// === 模块使能 (1=启用 0=砍掉) ===
#define SMC_ENABLE_POWERUP      1
#define SMC_ENABLE_STANDBY      1
#define SMC_ENABLE_POWER        1
#define SMC_ENABLE_MODE         1
#define SMC_ENABLE_DRY          1
#define SMC_ENABLE_SLEEP        1
#define SMC_ENABLE_CONTINUOUS   1
#define SMC_ENABLE_CONSTWET     1
#define SMC_ENABLE_LOCK         1
#define SMC_ENABLE_TIMER        1
#define SMC_ENABLE_DEFROST      1   // 化霜
#define SMC_ENABLE_PUMP         0   // 无水泵
#define SMC_ENABLE_WIFI         1   // WiFi款
#define SMC_ENABLE_SELFTEST     1   // 自检模式
#define SMC_ENABLE_ENGINEER     1   // 工程模式
#define SMC_ENABLE_FAULT        1
#define SMC_ENABLE_SENSOR       1
#define SMC_ENABLE_DISPLAY      1
#define SMC_ENABLE_BUZZER       1
#define SMC_ENABLE_ARBITRATE    1
#define SMC_ENABLE_NOPOT        0   // 无无桶模式
#define SMC_ENABLE_REFRIGERANT  1   // 制冷系统自检

// === 产品参数 (美规) ===
#define HUM_DEFAULT      55      // 出厂默认湿度 %
#define HUM_MIN          40      // 可设湿度下限 %
#define HUM_MAX          80      // 可设湿度上限 %
#define HUM_STEP         5       // 调节步进 %

#define FAN_DUTY_HIGH    72      // 高档风量 %
#define FAN_DUTY_MID     56      // 中档风量 %
#define FAN_DUTY_LOW     49      // 低档风量 %

#define COMP_MIN_RUN_SEC  360    // 压缩机最少运行秒
#define COMP_RESTART_SEC  180    // 停机后延时秒
#define COMP_8H_RUN_SEC   28800  // 8小时秒数
#define COMP_8H_REST_SEC  480    // 8小时后休息秒数

#define FAN_DRY_SEC       99     // 风干持续秒数
#define REACHED_FAN_SEC   20     // 达湿风机低档20s
#define REACHED_WAIT_SEC  14400  // 达湿等待4h
#define FAN_STARTUP_SEC   10    // 风机启动高档秒数
#define COMP_DELAY_SEC    10     // 压机延时启动秒数

// === 模式码 ===
#define MODE_DRY        0
#define MODE_SLEEP      1
#define MODE_CONTINUOUS 2
#define MODE_CONSTWET   3

// === 故障码 ===
#define FAULT_NONE      0
#define FAULT_E1        1
#define FAULT_E2        2
#define FAULT_L3        3
#define FAULT_L4        4

#define SMC_ENABLE_SW_QUERY     1   // 软件查询 (NA)

// === 显示编码 ===
#define DISP_CODE_NONE    0
#define DISP_CODE_FAULT   1
#define DISP_CODE_DEFROST 2
#define DISP_CODE_WATER   3

#endif
