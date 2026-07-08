// g_sys.h — 四层状态结构体 (无 g_req, 模块直接调 drv_*)
#ifndef G_SYS_H
#define G_SYS_H

#include "SC_Init.h"

// 子状态
#define SUB_NONE          0
#define SUB_TIMER_SET     1
#define SUB_CONSTWET_SET  2
#define SUB_WIFI_PAIR     3

// ── 传感器层 ──
typedef struct {
    unsigned char hum_current;      // 环境湿度 (SHT40)
    unsigned char temp_current;     // 环境温度 (SHT40)
    signed int   coil_temp;         // 盘管温度 (NTC)
    unsigned char water_full  :1;   // 1=水满
    unsigned char tank_absent :1;   // 1=水箱不在位
    unsigned char sht40_fault :1;   // 1=SHT40开路/短路
    unsigned char _pad1       :5;
} g_sensors_t;

// ── 模块状态层 ──
typedef struct {
    unsigned char mode        :3;   // 0=干衣 1=睡眠 2=CO 3=恒湿
    unsigned char locked      :1;   // 童锁
    unsigned char sleeping    :1;   // 睡眠屏保
    unsigned char _rsvd1      :2;
    unsigned char fault       :4;   // 故障码
    unsigned char powered     :1;   // 已开机
    unsigned char dry_mode    :1;   // 风干中
    unsigned char _pad2       :2;
    unsigned char sub_state;        // SUB_NONE / SUB_TIMER_SET / SUB_CONSTWET_SET / SUB_WIFI_PAIR
    unsigned char hum_target;       // 目标湿度 40-80
    unsigned char timer_hours  :6;  // 定时小时 0-24
    unsigned char timer_dir    :1;  // 0=定时关 1=定时开
    unsigned char timer_active :1;  // 定时运行中
} g_states_t;

// ── 输出层 (仅调试用) ──
typedef struct {
    unsigned char comp_run   :1;
    unsigned char fan_duty;
    unsigned char _pad3      :7;
} g_outputs_t;

// ── 保护/时序 ──
typedef struct {
    unsigned long comp_run_sec;
    unsigned int  comp_off_sec;
    unsigned char comp_protect_ok :1;
    unsigned char emergency_stop  :1;
    unsigned char _pad4           :6;
} g_protect_t;

extern g_sensors_t  g_sens;
extern g_states_t   g_stat;
extern g_outputs_t  g_out;
extern g_protect_t  g_prot;

extern unsigned char g_compress;    // 0=正常 1=缩时(自检模式)

// 缩时宏: 自检模式下所有计时 /10+1
#define ST(x)  (g_compress ? ((unsigned int)(x) / 60u + 1u) : (unsigned int)(x))

#endif
