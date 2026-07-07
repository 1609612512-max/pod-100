# POD-100 开发日志

> 时间: 2026-07-05 ~ 2026-07-07 | MCU: SC95F8673X | 工具链: C51 V9.60

---

## 第一天 — L0/L1/L2 驱动层

### L0: SDK搬运+编译
- 易码魔盒工程全量搬入工作区
- 砍掉DHT11/BTM_STOPWake/WiFi等多余文件
- 修复#include路径: `..\Drivers\xxx.h` → `xxx.h`
- 修改C51编译脚为逐文件编译(避for循环括号冲突)
- 链接3个LIB: 触控/IAP/CRC

**关键问题:**
- LX51偶发非零退出: 改错误检测为解析输出文本
- Timer2 ISR重定义: 从main.c移到SC_it.c

### L1: 时钟链验证
- Timer0 32MHz/1 → 1ms ISR
- Timer2 32MHz/12 → 37.5μs触控扫描
- 三引脚互验: P0.7/1Hz, P0.6/~1Hz, P2.0/5Hz

### L2: 逐外设驱动验证
顺序: 蜂鸣器→TM1668→触摸→NTC→SHT40→水位→水箱→风扇→压缩机→全联调

**关键问题(按出现顺序):**
1. 触摸长按无反应→`drv_touchGetCombo()`调了两次消耗事件
2. LED全亮不退→缺`drv_tm1668_clear()`
3. 触摸全联调无效→`drv_touchScan()`没在10ms槽调用
4. 风扇不转→漏P1.6(DJKZ)电源脚
5. 水箱丢失LED不亮→clear后重设LED6
6. 蜂鸣器沙哑→主循环阻塞→移入Timer0 ISR

---

## 第二天 — L3 SMC状态机

### Phase 0: 地基
- product_config.h: 13模块使能
- g_sys.h: 四层状态结构体(无g_req)
- main.c + app_scheduler: 10ms/100ms/200ms调度
- powerup/display/buzzer: 上电88+LED2s

### Layer 1-4: 核心状态机
- power: 开关机+风干+压机保护
- mode: 干衣/睡眠/CO循环
- constwet: 恒湿40-80%+自动风速+达湿停机
- timer: 定时0-24H+查询+重设
- lock: 童锁+闪烁
- sensor: NTC/SHT40/水位/水箱

**关键问题:**
- 保护计时单位算错: 把秒当成100ms tick, 导致3分钟=18秒
- 6分钟保护位置错: 放在can_stop里挡住达湿停机
- NTC换算瞎猜: `raw/40`→改成10K B3950查表

### Layer 5: WiFi+故障
- USCI0 9600初始化+LVR 1.9V+IDLE让电
- cloud_protocol: DP下发+状态上报
- fault: E1/E2检测+L3/L4保护
- DPID硬编码值错误: 湿度550→55

### Layer 6: 场景编排
- 蜂鸣器频率: 500Hz→1000Hz→2000Hz
- Timer0: 1ms→0.5ms→0.25ms(half固定)
- 全功能验证

**关键问题:**
- 化霜/L3/L4被其他模块覆盖: 加emergency_stop/defrost_is_active检查
- 睡眠唤醒COMBO穿透: 加wake_skip+else-if链
- 睡眠中其他模块覆盖显示: 加main.c覆写
- 长按童锁可进化霜: 加defrost键拦截

---

## 第三天 — 测试+修复

### 故障测试
| 故障 | 方法 | 结果 |
|:---|:---|:---:|
| E1 | 改阈值>20°C(室温触发) | ✅ |
| E2 | 改阈值>50%湿度(室温触发) | ✅ |
| L3 | 改阈值≥25°C(30s触发) | ✅ |
| L4 | 改阈值≤30°C(60s触发) | ✅ |

### 化霜测试
| 条件 | 方法 | 结果 |
|:---|:---|:---:|
| ① | 压机跑5s+NTC≤30°C+0.5s | ✅ |
| ③ | 压机跑5s+NTC在25-30°C+0.5s | ✅ |
| ② | 室温无法测温度变化率 | 跳过 |

### 最终参数
| 参数 | 值 | 备注 |
|:---|:---|:---|
| FAN_STARTUP_SEC | 10 | 风机高档10s |
| BEEP_ON | 600×0.25ms=150ms | 2000Hz蜂鸣 |
| half | 2 | TimerFlag_1ms每2次ISR |
| FAULT_CYCLE | 18000/6000(30min/10min) | E1/E2 |
| DEFROST | 12000/5100(20min/8.5min) | 化霜 |
