# SMC_BUILD_PLAN.md — POD-100 WiFi款

> 生成: 2026-07-05 | 需求书: 美国标准尺寸开发电控开发需求-WiFi+水泵-260609.docx
> 确认范围: WiFi款, 无水泵, 无化霜, 无工厂调试功能

---

## S1、模块选择 (需求功能 → 模板)

| # | 模块 | 模板 | 使能 | 说明 |
|:--:|:---|:---|:--:|:---|
| 1 | smc_powerup | powerup.c.tmpl | ✅ | 上电自检: 88+LED全亮2s+蜂鸣1声 |
| 2 | smc_standby | standby.c.tmpl | ✅ | 待机, 响应电源键开机 |
| 3 | smc_power | power.c.tmpl | ✅ | 开关机+风干99s+压机3min保护 |
| 4 | smc_mode | mode.c.tmpl | ✅ | 干衣→睡眠→CO循环, LED图标 |
| 5 | smc_constwet | constwet.c.tmpl | ✅ | 恒湿40-80%, 步进5%, 自动风速 |
| 6 | smc_lock | lock.c.tmpl | ✅ | 童锁(模式键长按3s), 锁所有键 |
| 7 | smc_timer | timer.c.tmpl | ✅ | 定时0-24H, 待机/开机两种模式 |
| 8 | smc_sensor | sensor.c.tmpl | ✅ | NTC/水位/水箱/SHT40 → g_sens |
| 9 | smc_display | display.c.tmpl | ✅ | 唯一写数码管, 优先级: 故障>水满>定时>CO>恒湿>湿度 |
| 10 | smc_fault | fault.c.tmpl | ✅ | E1/E2/L3/L4 检测 |
| 11 | smc_buzzer | buzzer.c.tmpl | ✅ | 蜂鸣代理(空壳, 各模块直接调drv_buzzerBeep) |
| 12 | smc_wifi | wifi.c.tmpl | ✅ | WiFi配网+LED指示 |
| 13 | smc_arbitrate | arbitrate.c.tmpl | ✅(修改) | 水满仲裁+CO显示计时(无化霜分支) |

### 砍掉的模块

| 模块 | 理由 |
|:---|:---|
| 化霜 | 用户确认: 无法测试, 不做 |
| 水泵 | WiFi款无水泵 |
| 自检模式 | 工厂功能, 不做 |
| 工程模式 | 工厂功能, 不做 |
| 无桶模式 | 工厂功能, 不做 |
| 盘管显示 | 工厂功能, 不做 |
| 恢复出厂 | 工厂功能, 不做 |
| 软件查询 | 工厂功能, 不做 |

---

## S2、构建层序 (不可逆)

### Phase 0: 地基 — 让框架跑起来

| 步骤 | 文件 | 操作 | 验证标准 |
|:--:|:---|:---|:---|
| 0.1 | product_config.h | 从模板复制, 设 WIFI=1 DEFROST=0 PUMP=0 | 编译通过 |
| 0.2 | g_sys.h + g_sys.c | 从模板复制, 改 g_sys.h 去掉 defrosting bit | 编译通过 |
| 0.3 | main.c | 从模板复制, 替换 init 链和循环 | 编译通过 |
| 0.4 | Include.h / Gpio_Define.h / Data_Type.h | 从模板复制 | 编译通过 |
| 0.5 | app_scheduler.c | 从模板复制, 10ms/100ms/200ms 槽 | 编译通过 |
| 0.6 | smc_powerup.c/h | 从模板复制, 设自检2秒 | 烧录: 88+LED亮2s+嘀1声→灭 |
| 0.7 | smc_display.c/h | 从模板复制, 填充显示优先级逻辑 | 烧录: 数码管按优先级显示 |
| 0.8 | smc_buzzer.c/h | 从模板复制(空壳) | 编译通过 |

**验证:** 烧录后看到 88 和 LED 亮 2 秒 → 熄灭 → 待机

### Layer 1: 开关机

| 步骤 | 文件 | 操作 | 验证标准 |
|:--:|:---|:---|:---|
| 1.1 | smc_power.c/h | 从模板复制, 配 K_POWER 开关机+风干 | 编译通过 |
| 1.2 | smc_power.c | 加入压机3min保护/6min最小运行 | 编译通过 |
| 1.3 | smc_standby.c/h | 从模板复制, 待机显示+电源键响应 | 编译通过 |

**验证:** 按电源 → 开机(风扇转), 再按 → 风干99s倒计时 → 关机

### Layer 2: 模式循环

| 步骤 | 文件 | 操作 | 验证标准 |
|:--:|:---|:---|:---|
| 2.1 | smc_mode.c/h | 从模板复制, 干衣→睡眠→CO循环, LED索引10/9 | 编译通过 |

**验证:** 按MODE → 干衣LED亮 → 睡眠LED亮 → CO显示3秒→湿度

### Layer 3: 传感器

| 步骤 | 文件 | 操作 | 验证标准 |
|:--:|:---|:---|:---|
| 3.1 | smc_sensor.c/h | 从模板复制, 填NTC/SHT40/水位/水箱 | 编译通过 |

**验证:** 数码管显示真实温湿度, 水满→FL, 水箱不在位→LED6亮

### Layer 4: 功能模块

| 步骤 | 文件 | 操作 | 验证标准 |
|:--:|:---|:---|:---|
| 4.1 | smc_constwet.c/h | 从模板复制, 40-80%步进5%, 自动风速 | 编译通过 |
| 4.2 | smc_timer.c/h | 从模板复制, 0-24H定时 | 编译通过 |
| 4.3 | smc_lock.c/h | 从模板复制, LED7童锁 | 编译通过 |

**验证:** 每个功能独立可用, 图标正确

### Layer 5: WiFi + 故障

| 步骤 | 文件 | 操作 | 验证标准 |
|:--:|:---|:---|:---|
| 5.1 | smc_wifi.c/h | 从模板复制, LED1指示 | 编译通过 |
| 5.2 | 02_Driver/wifi/* | 复制WiFi驱动(cloud_config修改KEY) | 编译通过 |
| 5.3 | 01_HAL/SC_Init.c | 加SC_USCI0_Init(), SC_OPTION_Init(LVR_1.9V) | 编译通过 |
| 5.4 | 01_HAL/SC_it.c | 加USCI0Interrupt() cross-clear | 编译通过 |
| 5.5 | smc_fault.c/h | 从模板复制, 填E1/E2/L3/L4判断条件 | 编译通过 |

**验证:** 配网流程: 05→06→04, 故障码显示E1/E2

### Layer 6: 场景整合

| 步骤 | 操作 | 验证标准 |
|:--:|:---|:---|
| 6.1 | app_scheduler.c 整合所有模块 | 所有功能共存不冲突 |
| 6.2 | 水满场景: water_full → FL显示 + 压机停 | 水满时正确显示 |
| 6.3 | 定时完成: 蜂鸣6声 + 关机/开机 | 定时正确触发 |
| 6.4 | 掉电记忆: srv_eepromLoad() | mode/hum_target记忆 |
| 6.5 | 触摸蜂鸣: 按键响应 | BEEP_OK反馈 |

---

## S3、场景清单

### 场景 1: 上电自检
| 字段 | 值 |
|:---|:---|
| 触发 | 接通电源 |
| 进入表现 | 蜂鸣1声, 双8显示88, LED 3-10全亮2秒 |
| 退出表现 | LED全灭, 进入待机(数码管灭) |
| 时序 | 2秒后自动退出 |

### 场景 2: 待机
| 字段 | 值 |
|:---|:---|
| 触发 | 上电自检完成 / 关机完成 |
| 进入表现 | 数码管灭, LED全灭, 触摸待机功耗<0.8W |
| 退出表现 | 按POWER → 开机 |
| 时序 | — |

### 场景 3: 开机
| 字段 | 值 |
|:---|:---|
| 触发 | 待机时按POWER |
| 进入表现 | 蜂鸣1声, 恢复上次工作状态, 美规默认干衣模式 |
| 动作 | 风机高档启动(10秒) → 切模式档位 → 延时10秒后压机启动 |
| 退出表现 | 按POWER → 风干99s(或强制关机) |
| 时序 | 高档10s → 压机延时10s |

### 场景 4: 关机 / 风干
| 字段 | 值 |
|:---|:---|
| 触发 | 开机时按POWER |
| 条件分支 | 压机运行>10秒 → 风干99s; 否则 → 直接关 |
| 进入表现 | 压机停, 风机按设定档运行, 数码管显示 99→98→...→01 |
| 退出表现 | 风干倒计时结束 → 风机关, 全灭; 再次按POWER → 强制关机 |
| 时序 | 最多99秒 |

### 场景 5: 模式循环
| 字段 | 值 |
|:---|:---|
| 触发 | 开机时按MODE |
| 进入表现 | 干衣→睡眠→CO→干衣循环, 对应LED亮, 自动设风速 |
| 特殊 | 睡眠模式下5秒无操作: LED半亮, 其他灯灭, 不发声不显示故障 |
| 退出表现 | 在CO模式下按MODE → 回到干衣 |
| 时序 | 按键即时切换 |

### 场景 6: 恒湿设定
| 字段 | 值 |
|:---|:---|
| 触发 | 开机时按HUMID(短按) |
| 进入表现 | 进入恒湿模式(若不在), LED8+LED4亮, 数码管闪烁显示目标值 |
| 动作 | 短按步进5%(40→45→...→80→40), 长按连续加减(0.5s步进) |
| 自动风速 | ΔRH≥20%→高档, 5<ΔRH<19%→中档, ≤5%→低档 |
| 达湿停机 | 湿度≤设定值+5% → 压机停, 风机低档20s → 停4h → 重启20s(美规) |
| 退出表现 | 3秒无操作确认, 数码管显示设定值 |
| 时序 | 3秒确认窗口 |

### 场景 7: WiFi配网
| 字段 | 值 |
|:---|:---|
| 触发 | 开机时长按HUMID 3s |
| 进入表现 | WiFi LED亮(已配网则开机即亮), 长按后发0x03配网 |
| 配网中 | WiFi LED慢闪(1s1次) |
| SmartConfig | WiFi LED快闪(1s2次) |
| 配网成功 | WiFi LED常亮 |
| 配网失败 | 3分钟超时 → WiFi LED灭 |
| 退出表现 | 配网成功/失败自动退出 |

### 场景 8: 定时
| 字段 | 值 |
|:---|:---|
| 触发 | 待机时按TIMER→定时开机; 开机时按TIMER→定时关机 |
| 设定 | 数码管闪烁, LED3+LED5亮, 短按步进1H(0-24), 长按连续加减 |
| 确认 | 3秒无操作确认, LED3+LED5常亮 |
| 取消 | 调到00后3秒无操作 → 00闪烁2下 → 熄灭 |
| 定时完成 | 蜂鸣6声, 自动开机/关机 |
| 时序 | 最多24小时 |

### 场景 9: 童锁
| 字段 | 值 |
|:---|:---|
| 触发 | 开机时长按MODE 3s |
| 进入表现 | LED7(童锁)亮, 所有键被拦截 |
| 锁态表现 | 按任何键 → 蜂鸣2声 + LED7闪烁3下 |
| 退出表现 | 再长按MODE 3s → LED7灭; 断电自动解除 |
| 时序 | — |

### 场景 10: 水满/水箱不在位
| 字段 | 值 |
|:---|:---|
| 触发 | drv_waterGetLevel()=1 或 drv_tankIsAbsent()=1 |
| 进入表现 | LED6(水满)亮, 数码管FL, 压机停, 风机继续, 蜂鸣3声(睡眠不发声) |
| 水满判断 | 连续3秒检测到→确认水满 |
| 水满恢复 | 连续1秒检测不到→恢复, 压机3分钟保护 |
| 退出表现 | LED6灭, 恢复之前状态工作 |

### 场景 11: 故障码
| 字段 | 值 |
|:---|:---|
| E1 | 盘管温度>80℃ → 显示E1, 开30分/停10分, 关机消 |
| E2 | 温湿度传感器故障 → 显示E2, 显示55%湿度, 开30分/停10分 |
| L3 | 环境温度≥45℃≥30s → 显示L3, 所有负载关, 重上电恢复 |
| L4 | 环境温度≤0℃≥60s → 显示L4, 所有负载关, 重上电恢复 |

### 场景 12: 掉电记忆
| 字段 | 值 |
|:---|:---|
| 记忆 | mode + hum_target + fan_duty |
| 不记忆 | timer + lock |
| 出厂默认 | 定时取消, 童锁关, 美规默认干衣 |

---

## S4、架构说明

### 数据流 (无 g_req)

```
触摸按键 → app_scheduler → on_key → 模块直接调 drv_*
传感器   → smc_sensor  → g_sens → smc_display 读 g_sens 显示
保护计时  → smc_power   → g_prot
```

### 模块间关系

```
smc_powerup(自检2s) → 标记 active → display跳过刷新 → 2s后active=0
smc_lock → 拦截所有on_key(locked时)
smc_mode → 管理 g_stat.mode, 设风速, LED
smc_constwet → g_stat.mode=MODE_CONSTWET, 管理风速+压机
smc_timer → 管理定时计时, 到点触发开关机
smc_sensor → 每200ms读一次, 写 g_sens
smc_display → 读 g_sens + g_stat, 决定数码管显示内容
smc_fault → 读 g_sens.coil_temp/hum_current/temp_current, 判故障
smc_power → 管理风干倒计时, 压机启动时序, 3分钟保护
smc_wifi → LED1指示, 配网触发
```

### 显示优先级 (display 实现)

```
1. smc_powerup 自检期间 → 跳过所有其他显示
2. smc_fault → 故障码 E1/E2/L3/L4
3. 水满/水箱不在位 → FL (sensor 直接写 TM1668)
4. smc_timer 设定中 → 闪烁显示定时小时
5. smc_mode CO显示3秒 → CO
6. smc_constwet 设定中 → 闪烁显示目标湿度
7. 恒湿模式 → 显示目标湿度
8. 默认 → 环境湿度(30-90%)
```

### 引脚/LED/参数索引

| 参数 | 值 | 来源 |
|:---|:---|:---|
| 风扇高档 | 72% | product_config.h |
| 风扇中档 | 56% | product_config.h |
| 风扇低档 | 49% | product_config.h |
| 恒湿默认 | 55% | product_config.h |
| 恒湿范围 | 40-80% | product_config.h |
| 恒湿步进 | 5% | product_config.h |
| 风干时长 | 99s | product_config.h |
| 压机延时 | 10s | product_config.h |
| 风机高档时长 | 10s | product_config.h |
| 压机最小运行 | 360s | product_config.h |
| 压机延时重启 | 180s | product_config.h |
| 压机8h休息 | 28800s/480s | product_config.h |
| LED1 | WiFi | led_index.md |
| LED3 | 小时 | led_index.md |
| LED4 | % | led_index.md |
| LED5 | 定时 | led_index.md |
| LED6 | 水满 | led_index.md |
| LED7 | 童锁 | led_index.md |
| LED8 | 恒湿 | led_index.md |
| LED9 | 睡眠 | led_index.md |
| LED10 | 干衣 | led_index.md |
| K_POWER | 0x0400 | drv_touch.h |
| K_MODE | 0x0800 | drv_touch.h |
| K_HUMID | 0x1000 | drv_touch.h |
| K_TIMER | 0x2000 | drv_touch.h |

---

## S5、待确认项

| 优先级 | 项 | 状态 |
|:--:|:---|:---:|
| P0 | 水泵做不做? | ✅ 确认: 不做 |
| P0 | 化霜做不做? | ✅ 确认: 不做 |
| P1 | 美规达湿停机: 低档20s→4h重启20s | ✅ 美规 |
| P1 | 自检/工程/无桶模式? | ✅ 确认: 不做 |
| P1 | 半亮=多少? 睡眠半亮亮度? | 🤔 暂用 brightness=3 |
| P2 | 快闪/慢闪频率 | ✅ WiFi技能定义: 慢闪1s, 快闪0.5s |
