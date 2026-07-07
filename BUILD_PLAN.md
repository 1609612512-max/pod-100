# BUILD_PLAN.md — POD-100 WiFi款 (SC95F8673X)

> 生成: 2026-07-05 | MCU: SC95F8673X (TSSOP28) | 变体: WiFi款, 无水泵/UV/负离子

---

## 一、产品标识

| 项 | 值 |
|:---|:---|
| 产品型号 | POD-100 WiFi款 |
| MCU | SC95F8673X (64KB Flash, 256B+4KB SRAM, TSSOP28) |
| 时钟 | 内部 32MHz HRC |
| 供电 | 120V/60Hz → BP86226E → 12V → LN5016 → 5V |
| 云平台 | 涂鸦 (PRODUCT_KEY=JNIBHNX0oXkt) |

## 二、外设开关清单

| 外设 | 启用? | 驱动文件 | 来源路径 | 状态 |
|:---|:--:|:---|:---|:---:|
| 蜂鸣器 | ✅ | drv_buzzer.c/h | sinone-drivers Skill | ✅ 已验证 |
| TM1668数码管+LED | ✅ | drv_tm1668.c/h | sinone-drivers Skill | ✅ 已验证 |
| 触摸按键 ×4 | ✅ | drv_touch.c/h + TKDriver.C/.h/.LIB | sinone-drivers + 资料包TKDriver | ✅ 已验证 |
| NTC盘管温度 | ✅ | drv_ntc.c/h | sinone-drivers Skill | ✅ 已验证 |
| 水位检测(磁控) | ✅ | drv_water.c/h | sinone-drivers Skill | ✅ 已验证 |
| 水箱检测(磁控) | ✅ | drv_tank.c/h | sinone-drivers Skill | ✅ 已验证 |
| 风扇 PWM | ✅ | drv_fan.c/h | sinone-drivers Skill | ✅ 已验证 |
| 压缩机 | ✅ | drv_comp.c/h | sinone-drivers Skill | ✅ 已验证 |
| SHT40温湿度 | ✅ | drv_humidity.c/h | sinone-drivers Skill | ✅ 已验证 |
| WiFi模组(USCI0) | ✅ | wifi/* + cloud_* | sinone-wifi templates | 待构建 |
| EEPROM掉电记忆 | ✅ | srv_eeprom.c/h | POD-100_已验证驱动/03_Service/ | ✅ 已验证 |
| 水泵 | ❌ | — | — | — |
| UV | ❌ | — | — | — |
| 负离子 | ❌ | — | — | — |
| 化霜 | ✅ | SMC层实现 | arbitrate + sensor | L3构建 |

## 三、引脚映射表 (TSSOP28)

| 脚 | GPIO | 功能 | IOCFG | 来源 |
|:--:|:---|:---|:---|:---|
| 1 | VDD | 5V | — | 原理图 |
| 2 | P1.0 | CMOD(触摸电容) | 推挽输出+高 | SCH 6.2 |
| 3 | VSS | GND | — | 原理图 |
| 4 | P5.0 | NC | — | 原理图 |
| 5 | P5.1 | NC | — | 原理图 |
| 6 | P1.1 | Tank水箱检测 | IN_PU (磁控→LOW=在位) | SCH 6.2 |
| 7 | P1.2 | tCK ICP烧录 | — | SCH 6.2 |
| 8 | P1.3 | tDIO ICP烧录 | — | SCH 6.2 |
| 9 | P1.4/AIN9 | NTC盘管温度 | ADC_IN9 | SCH 6.2 |
| 10 | P1.5 | Water水位检测 | IN_PU (磁控→LOW=水满) | SCH 6.2 |
| 11 | P1.6 | DJKZ(压缩机控) | 推挽输出 | SCH 6.2 |
| 12 | P1.7 | NC(水泵砍) | 未用 | 原理图 |
| 13 | P2.7 | YJ压缩机继电器 | 推挽输出 | SCH 6.2 |
| 14 | P2.6 | FAN-PWM(风扇调速) | PWM06输出 | SCH 6.2 |
| 15 | P2.5/TK13 | TK4定时键 | 触摸通道 | SCH 6.4 |
| 16 | P2.4/TK12 | TK3恒湿键+WiFi | 触摸通道 | SCH 6.4 |
| 17 | P2.3/TK11 | TK2模式键+童锁 | 触摸通道 | SCH 6.4 |
| 18 | P2.2/TK10 | TK1电源键 | 触摸通道 | SCH 6.4 |
| 19 | P2.1 | WiFi RX(USCI0,9600) | 输入(10K上拉) | SCH 6.7 |
| 20 | P2.0 | WiFi TX(USCI0,9600) | 输出 | SCH 6.7 |
| 21 | P0.7 | BUZ蜂鸣器 | 推挽输出 | SCH 6.2 |
| 22 | P0.6 | NC(UV砍) | 未用 | 原理图 |
| 23 | P0.5 | NC(负离子砍) | 未用 | 原理图 |
| 24 | P0.4 | SCL湿度I2C | 开漏(10K上拉) | SCH 6.6 |
| 25 | P0.3 | SDA湿度I2C | 开漏(10K上拉) | SCH 6.6 |
| 26 | P0.2 | DIO TM1668 | 推挽输出 | SCH 6.2 |
| 27 | P0.1 | CLK TM1668 | 推挽输出 | SCH 6.2 |
| 28 | P0.0 | STB TM1668 | 推挽输出 | SCH 6.2 |

特殊配置: P1.1/RST=Normal GPIO(禁用RST), P1.0/CMOD=推挽输出+高

## 四、SMC 模块对照 (需求功能 → 模板)

| 需求书功能 | 对应模块 | 模板文件 | 配置宏 |
|:---|:---|:---|:---|
| 上电自检(全灯2s+嘀1声+88) | smc_powerup | powerup.c.tmpl | SMC_ENABLE_POWERUP=1 |
| 待机(按键响应) | smc_standby | standby.c.tmpl | SMC_ENABLE_STANDBY=1 |
| 开关机+风干99s+3min保护 | smc_power | power.c.tmpl | SMC_ENABLE_POWER=1 |
| 模式循环(干衣→睡眠→CO) | smc_mode | mode.c.tmpl | SMC_ENABLE_MODE=1 |
| 恒湿(40-80%,步进5,自动风速) | smc_constwet | constwet.c.tmpl | SMC_ENABLE_CONSTWET=1 |
| 童锁(模式键长按3s) | smc_lock | lock.c.tmpl | SMC_ENABLE_LOCK=1 |
| 定时(0-24H,定时开/关) | smc_timer | timer.c.tmpl | SMC_ENABLE_TIMER=1 |
| 传感器(NTC/水位/水箱/SHT40) | smc_sensor | sensor.c.tmpl | SMC_ENABLE_SENSOR=1 |
| 显示渲染(湿度/CO/HS/数字/图标) | smc_display | display.c.tmpl | SMC_ENABLE_DISPLAY=1 |
| 唯一裁决者(保护/化霜/水满仲裁) | smc_arbitrate | arbitrate.c.tmpl | SMC_ENABLE_ARBITRATE=1 |
| 故障检测(E1/E2/L3/L4) | smc_fault | fault.c.tmpl | SMC_ENABLE_FAULT=1 |
| 蜂鸣代理(场景→Beep映射) | smc_buzzer | buzzer.c.tmpl | SMC_ENABLE_BUZZER=1 |
| WiFi配网+云同步 | smc_wifi | wifi.c.tmpl | SMC_ENABLE_WIFI=1 |
| 化霜(3条件→HS显示+高风8min) | → arbitrate | 化霜分支 | SMC_ENABLE_DEFROST=1 |
| 无桶模式(dr) | → smc_mode | 扩展 | SMC_ENABLE_NOPOT=1(待确认) |
| 自检模式 | → smc_powerup | 扩展 | SMC_ENABLE_SELFTEST=1(待确认) |
| 工程模式 | → smc_display | 扩展 | SMC_ENABLE_ENGINEER=1(待确认) |

## 五、经验库告警清单

| # | 坑 | 相关外设 | 处置方案 |
|:---|:---|:---|:---|
| 1 | P1.1/RST冲突→磁控拉低=芯片复位 | 水箱 | SOC Programming Tool→选项字节→P1.1=Normal GPIO(禁用RST) |
| 2 | P1.5悬空误读(ECC设高阻无上拉) | 水位 | drv_waterInit()加GPIO_MODE_IN_PU ✅(已验证驱动已含) |
| 3 | P1.1水箱误报(空函数) | 水箱 | drv_tankInit()必须加GPIO_MODE_IN_PU(如无外部上拉) |
| 4 | CMOD必须推挽输出(ECC默认错) | 触摸 | drv_touchInit()含P1CON/P1PH/P10=1 ✅(已验证驱动已含) |
| 5 | TouchKeyInit必须在EA=1之后 | 触摸 | 初始化顺序: IcResourceInit(EA=1)→各init→drv_touchInit最后 |
| 6 | S_TouchKeyCFG.h必须用PCB实测版 | 触摸 | 用已验证驱动sdk/S_TouchKeyCFG.h(8通道实测参数) |
| 7 | OPTIMIZE(8,SIZE)消除计数器变量 | 编译 | 用(6,SPEED)或单计数器+取模 |
| 8 | OHX51不是OH51→空HEX | 编译 | 链接用OHX51.EXE |
| 9 | C51 CWD=pod100根目录 | 编译 | INCDIR从CWD解析 |
| 10 | MODE命令只在init发一次 | TM1668 | drv_tm1668_init()发MODE(0x03) ✅(已验证驱动已处理) |
| 11 | 多处flush竞争→灭屏 | TM1668 | 只主循环500ms一处flush |
| 12 | IAP_Read逐字照搬Demo | EEPROM | srv_eeprom.c照搬Demo IAP_Init.c |
| 13 | NVR_BASE=0x70 | EEPROM | EEPROM起始偏移 |
| 14 | srv_eepromLoad在所有init之后 | EEPROM | 初始化顺序最后加载 |
| 15 | USCI0_Init需显式在SC_Init末尾调用 | WiFi | SC_Init()内加SC_USCI0_Init();(EA=1前) |
| 16 | 触控扫描内必须喂WDT | 触摸 | drv_touchScan()每调用都WDT_SetReload() |

## 六、编译自检 (当前=通过)

```
无 TODO/FIXME/stub/空壳 → 编译前再跑
无寄存器泄漏            → 编译前再跑
无{{替换}}残留          → 编译前再跑
```

## 七、L0→L1→L2→L3 构建步骤

### L0: SDK搬运 + 编译 → 1Hz嘀嗒

```
1. 创建目录: sdk/ 01_HAL/ 02_Driver/ 03_Service/ 04_App/04_App/smc/ Output/
2. 搬运SDK:
   - sdk/: SC95F8x7x_C.H + 26 sc95f_*.h + conf.h + SC95F8X7X_HighSensitive_lib_T1_L_V2.2.0.LIB
           + SC95FXX7X_IAP_L_lib_V1.5.0.LIB + SC95FXX7X_CRC_L_lib_V1.0.0.LIB
           + S_TouchKeyCFG.h(已验证版) + STARTUP.A51
   - 01_HAL/: 26 sc95f_*.c + SC_Init.c/h + SC_it.c/h + SysFunVarDefine.c/h 
              + CompCtrlDefine.c/h + CallBackFunction.c + putchar.c
   - 02_Driver/: 9个drv_*.c/h + TKDriver.C/h + SCDriver_list.h
   - 03_Service/: srv_eeprom.c/h
3. 修复include路径
4. 写main.c 测试P0.7 1Hz嘀嗒
5. 编译 → 烧录 → 验证
```

### L1: 时钟链验证

```
1. Timer0 1ms ISR → 主循环500计数 → P0.7 1Hz
2. Timer2 37.5us ISR → 26667计数 → P0.6 1Hz
3. 主循环100计数 → P2.0 5Hz
4. 三独立时钟源互验
5. 清理验证代码
```

### L2: 逐外设验证 (顺序固定)

```
蜂鸣器 → TM1668 → 触摸 → NTC → 水位 → 水箱 → 风扇 → 压缩机 → 全联调
每个外设: 写最小验证main.c → 编译→烧录→验证→保存为verify_L2_xxx.c
产出: L2_verified_facts.md
```

### L3: SMC状态机构建

```
⛔ 进入L3前: /compact → 加载/skill sinone-smc-build + /skill sinone-wifi

阶段A: 需求拆解(7步引擎→SMC_BUILD_PLAN.md)
阶段B: 全骨架(ALL模块空壳→编译通过→调度器链跑通)
阶段C: 场景细节(逐个模块按需求书填行为)
阶段D: 全功能验证(对照需求书逐条验)
```

## 八、待确认项清单

| # | 项 | 类型 | 说明 |
|:---|:---|:---|:---|
| 1 | 需求书是WiFi+水泵版，但工单砍了水泵 | 数据确认 | 已确认: 长按定时3s的水泵功能不实现 |
| 2 | 无桶模式(dr)是否要 | 需求确认 | 需求书有但工单没列 → 默认实现 |
| 3 | 自检/工程模式/制冷自检 | 需求确认 | 需求书有但工单没列 → 默认实现 |
| 4 | P1.1外部上拉电阻确认 | 硬件确认 | 如无外部上拉，drv_tankInit需加GPIO_MODE_IN_PU |
| 5 | SHT40 SCL/SDA外部上拉10K | 硬件确认 | 原理图标了10K上拉+R100 → I2C电平匹配确认 |

## 九、停工条件

```
□ SCH索引缺失条目 → 停
□ 需求书缺失 → 停(不进SMC)
□ 已验证驱动/资料包缺失 → 停
□ 编译3轮失败 → 停
□ L2验证任何一个外设失败 → 停
```
