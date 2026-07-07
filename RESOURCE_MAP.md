# RESOURCE_MAP — POD-100 WiFi款 (SC95F8673X)

> 生成: 2026-07-05 | 来源: MCP KB + 资料包

---

## 一、驱动文件速查

| 外设 | 驱动文件 | 来源路径 |
|:---|:---|:---|
| 蜂鸣器 | drv_buzzer.c/h | sinone-drivers Skill (已验证烧录通过) |
| TM1668数码管 | drv_tm1668.c/h | sinone-drivers Skill |
| 触摸按键 ×4 | drv_touch.c/h | sinone-drivers Skill |
| NTC盘管温度 | drv_ntc.c/h | sinone-drivers Skill |
| 水位检测 | drv_water.c/h | sinone-drivers Skill |
| 水箱检测 | drv_tank.c/h | sinone-drivers Skill |
| 风扇 PWM | drv_fan.c/h | sinone-drivers Skill |
| 压缩机 | drv_comp.c/h | sinone-drivers Skill |
| SHT40温湿度 | drv_humidity.c/h | sinone-drivers Skill |
| TKDriver | TKDriver.C/.h | `D:\test2\资料包\20260622005127\Keil_C\Drivers\TKDriver\C\` |
| SCDriver_list.h | SCDriver_list.h | `D:\test2\资料包\20260622005127\Keil_C\Drivers\SCDriver_List.h` |

## 二、模板文件速查

| 模块 | 模板路径 | 备注 |
|:---|:---|:---|
| product_config.h | `mcu/sinOne/templates/product_config.h.tmpl` | 15模块开关 |
| g_sys.h | `mcu/sinOne/templates/g_sys.h.tmpl` | 五层共享状态 |
| g_sys.c | `mcu/sinOne/templates/g_sys.c.tmpl` | 全局变量定义 |
| Include.h | `mcu/sinOne/templates/Include.h.tmpl` | 条件加载头文件 |
| main.c | `mcu/sinOne/templates/main.c.tmpl` | 主循环(双计数器方案) |
| app_scheduler.c | `mcu/sinOne/templates/app_scheduler.c.tmpl` | 调度器+按键分发 |
| Gpio_Define.h | `mcu/sinOne/templates/Gpio_Define.h.tmpl` | 引脚宏 |
| Data_Type.h | `mcu/sinOne/templates/Data_Type.h.tmpl` | 类型定义 |
| smc/powerup | `mcu/sinOne/templates/smc/powerup.c.tmpl` | 上电自检 |
| smc/standby | `mcu/sinOne/templates/smc/standby.c.tmpl` | 待机 |
| smc/power | `mcu/sinOne/templates/smc/power.c.tmpl` | 开关机+风干+保护 |
| smc/mode | `mcu/sinOne/templates/smc/mode.c.tmpl` | 模式循环 |
| smc/constwet | `mcu/sinOne/templates/smc/constwet.c.tmpl` | 恒湿模式 |
| smc/lock | `mcu/sinOne/templates/smc/lock.c.tmpl` | 童锁 |
| smc/timer | `mcu/sinOne/templates/smc/timer.c.tmpl` | 定时开关 |
| smc/sensor | `mcu/sinOne/templates/smc/sensor.c.tmpl` | 传感器读数 |
| smc/display | `mcu/sinOne/templates/smc/display.c.tmpl` | 显示渲染 |
| smc/arbitrate | `mcu/sinOne/templates/smc/arbitrate.c.tmpl` | 唯一裁决者 |
| smc/fault | `mcu/sinOne/templates/smc/fault.c.tmpl` | 故障检测 |
| smc/buzzer | `mcu/sinOne/templates/smc/buzzer.c.tmpl` | 蜂鸣代理 |
| smc/wifi | `mcu/sinOne/templates/smc/wifi.c.tmpl` | WiFi配网+同步 |
| smc/module.h | `mcu/sinOne/templates/smc/module.h.tmpl` | .h通用模板 |
| drv_sht40.c | `mcu/sinOne/templates/drv_sht40.c.tmpl` | SHT40驱动(备选) |
| cloud_config.h | `mcu/sinOne/templates/wifi/cloud_config.h.tmpl` | WiFi云配置 |
| cloud_protocol.c/h | `mcu/sinOne/templates/wifi/cloud_protocol.c.tmpl` | WiFi协议 |
| HAL_wifi_add.c | `mcu/sinOne/templates/wifi/HAL_wifi_add.c.tmpl` | WiFi HAL适配 |
| main_wifi_pairing.c | `mcu/sinOne/templates/wifi/main_wifi_pairing.c.tmpl` | WiFi配网主循环 |

## 三、文档速查

| 文档 | 路径 | 用途 |
|:---|:---|:---|
| 需求书(完整提取) | → 见BUILD_PLAN.md | L3阶段必读 |
| 配网步骤说明 | `D:\test2\资料包\SC95R503\配网步骤说明.docx` | WiFi配网流程 |
| 代码框架说明 | `D:\test2\资料包\SC95R503\代码_框架说明V1.1_20250328.(1).docx` | 开发参考 |
| HY11P数据手册 | `D:\test2\资料包\SC95R503\SC95R503开发包_240130\SC95R503v0.2cn.pdf` | 芯片手册 |
| MCU应用指南 | `D:\test2\资料包\SC95R503\SC95R503开发包_240130\赛元SC95F系列MCU应用指南V1.8.pdf` | 应用参考 |

## 四、库文件速查 (sdk/)

| 文件 | 来源路径 | 用途 |
|:---|:---|:---|
| SC95F8x7x_C.H | `Keil_C\FWLib\SC95F_Lib\inc\SC95F8x7x_C.H` | 芯片寄存器定义 |
| sc95f_conf.h | `Keil_C\FWLib\SC95F_Lib\inc\sc95f_conf.h` | 外设API头文件 |
| sc95f_*.h (26个) | `Keil_C\FWLib\SC95F_Lib\inc\` | FWLib外设头文件 |
| STARTUP.A51 | `Keil_C\Project\STARTUP.A51` | 启动文件 |
| S_TouchKeyCFG.h | `POD-100_已验证驱动\sdk\S_TouchKeyCFG.h` | ⛔ 触控实测参数(必须用此版!) |
| SC95F8X7X_HighSensitive_lib_T1_L_V2.2.0.LIB | `Keil_C\Drivers\TKDriver\C\` | 触控库 |
| SC95FXX7X_IAP_L_lib_V1.5.0.LIB | `Keil_C\FWLib\SC95F_Lib\src\` | IAP/EEPROM库 |
| SC95FXX7X_CRC_L_lib_V1.0.0.LIB | `Keil_C\FWLib\SC95F_Lib\src\` | CRC库 |

## 五、MCP KB 资源速查

| 资源 | KB ID | 用途 |
|:---|:---|:---|
| SC95F8673 MCU Header | KB 3291 | 芯片头文件(已通过资料包获取) |
| SC95F8673 STARTUP.A51 | KB 3292 | 启动文件(已通过资料包获取) |
| SC95F8673 HAL (26外设) | KB 3293-3313 | FWLib外设驱动源码 |
| SC95F8673 WiFi IOT | KB 3305-3313 | WiFi云协议/系统API |

## 六、关键路径

| 用途 | 绝对路径 |
|:---|:---|
| 工作区根 | `D:\Projects\c51-agent-workspace\firmware\pod100\` |
| 资料包根 | `D:\test2\资料包\` |
| C51编译器 | `D:\C51\BIN\` |
| 易码魔盒工程 | `D:\test2\资料包\20260622005127\Keil_C\` |
| 已验证驱动 | `D:\test2\资料包\POD-100_已验证驱动\02_Driver\` |
| sinOne规则 | `D:\Projects\c51-agent-claude\mcu\sinOne\` |
| sinOne模板 | `D:\Projects\c51-agent-claude\mcu\sinOne\templates\` |
| sinOne Skill | `D:\Projects\c51-agent-claude\mcu\sinOne\.claude\skills\` |
