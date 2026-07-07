#include "cloud_config.h"
#include "system_api.h"
#include "g_sys.h"
#include "product_config.h"
#include "drv_fan.h"
#include "drv_touch.h"
#include "srv_eeprom.h"
#include "smc_power.h"
#include "smc_mode.h"
#include "smc_lock.h"

/******************************************************************************
                                移植须知:
1:MCU必须在while中直接调用mcu_uart_adapt.c内的wifi_uart_service()函数
2:程序正常初始化完成后,建议不进行关串口中断,如必须关中断,关中断时间必须短,关中断会引起串口数据包丢失
3:请勿在中断/定时器中断内调用上报函数
******************************************************************************/
/******************************************************************************
                              第一步:初始化
1:在需要使用到wifi相关文件的文件中include "cloud_config.h"
2:在MCU初始化中调用mcu_uart_adapt.c文件中的wifi_protocol_init()函数
3:将MCU串口单字节发送函数填入protocol.c文件中uart_transmit_output函数内,并删除#error
4:在MCU串口接收函数中调用mcu_uart_adapt.c文件内的uart_receive_input函数,并将接收到的字节作为参数传入
5:单片机进入while循环后调用mcu_uart_adapt.c文件内的wifi_uart_service()函数
******************************************************************************/

/******************************************************************************
                        1:dp数据点序列类型对照表
          **此为自动生成代码,如在开发平台有相关修改请重新下载MCU_SDK**         
******************************************************************************/
const DOWNLOAD_CMD_S download_cmd[] =
{
    {DPID_DEHUMIDIFY_SET_VALUE, DP_TYPE_VALUE},
    {DPID_MODE, DP_TYPE_ENUM},
    {DPID_STANDBY, DP_TYPE_BOOL},
    {DPID_CHILD_LOCK, DP_TYPE_BOOL},
    {DPID_WATER_PUMP, DP_TYPE_BOOL},
    {DPID_TIMER_SET, DP_TYPE_ENUM},
};

/******************************************************************************
                           第二步:实现具体用户函数
1:APP下发数据处理
2:数据上报处理
******************************************************************************/

/******************************************************************************
                            1:所有数据上报处理
当前函数处理全部数据上报(包括可下发/可上报和只上报)
  需要用户按照实际情况实现:
  1:需要实现可下发/可上报数据点上报
  2:需要实现只上报数据点上报
此函数为MCU内部必须调用
用户也可调用此函数实现全部数据上报
******************************************************************************/

//自动化生成数据上报函数

/**
 * @brief  系统所有dp点信息上传,实现APP和muc数据同步
 * @param  Null
 * @return Null
 * @note   此函数SDK内部需调用，MCU必须实现该函数内数据上报功能，包括只上报和可上报可下发型数据
 */
void all_data_update(void)
{
    /* ── 可下发可上报 DP (6个) ── */
    mcu_dp_bool_update(DPID_STANDBY, g_stat.powered);            /* 开关机 */
    mcu_dp_enum_update(DPID_MODE, g_stat.mode);                  /* 模式 */
    mcu_dp_value_update(DPID_DEHUMIDIFY_SET_VALUE, g_stat.hum_target); /* 除湿目标 */
    mcu_dp_bool_update(DPID_CHILD_LOCK, g_stat.locked);          /* 童锁 */
    mcu_dp_bool_update(DPID_WATER_PUMP, 0);                      /* 水泵=关(砍) */
    mcu_dp_enum_update(DPID_TIMER_SET, g_stat.timer_hours);      /* 定时小时 */

    /* ── 只上报 DP ── */
    mcu_dp_bool_update(DPID_ERRORCTL, (g_stat.fault != FAULT_NONE) ? 1 : 0);
    mcu_dp_fault_update(DPID_ERROR, g_stat.fault);               /* 故障码 */
    mcu_dp_bool_update(DPID_DRY_START, g_stat.dry_mode);         /* 风干中 */
    mcu_dp_value_update(DPID_DRY_TIMER, smc_power_get_dry_sec());// 风干倒计时
    mcu_dp_enum_update(DPID_FAN_SPEED_ENUM, g_out.fan_duty);     /* 风速 */
    mcu_dp_value_update(DPID_TEMP_INDOOR, g_sens.temp_current);  /* 温度(℃) */
    mcu_dp_value_update(DPID_TEMP_COIL, (unsigned long)g_sens.coil_temp / 10);       /* 盘管温度 */
    mcu_dp_value_update(DPID_HUMIDITY_INDOOR, g_sens.hum_current);                  /* 湿度(%) */
    mcu_dp_bool_update(DPID_FULL_STA, g_sens.water_full);        /* 水满 */
    mcu_dp_bool_update(DPID_WATER_TANK_STA, !g_sens.tank_absent);/* 水箱在位 */
}

/******************************************************************************
                                WARNING!!!    
                            2:所有数据上报处理
自动化代码模板函数,具体请用户自行实现数据处理
******************************************************************************/
/*****************************************************************************
函数名称 : dp_download_dehumidify_set_value_value_handle
功能描述 : 针对DPID_DEHUMIDIFY_SET_VALUE的处理函数
输入参数 : value:数据源数据
        : length:数据长度
返回参数 : 成功返回:SUCCESS/失败返回:ERROR
使用说明 : 可下发可上报类型,需要在处理完数据后上报处理结果至app
*****************************************************************************/
static unsigned char dp_download_dehumidify_set_value_value_handle(const unsigned char value[], unsigned short length)
{
    unsigned char ret;
    unsigned long dehumidify_set_value;

    dehumidify_set_value = mcu_get_dp_download_value(value, length);
    if (dehumidify_set_value >= HUM_MIN && dehumidify_set_value <= HUM_MAX) {
        g_stat.hum_target = (unsigned char)dehumidify_set_value;
        g_stat.mode = MODE_CONSTWET;
        srv_eepromMarkDirty();
    }
    ret = mcu_dp_value_update(DPID_DEHUMIDIFY_SET_VALUE, g_stat.hum_target);
    return (ret == SUCCESS) ? SUCCESS : ERROR;
}
/*****************************************************************************
函数名称 : dp_download_mode_enum_handle
功能描述 : 针对DPID_MODE的处理函数
输入参数 : value:数据源数据
        : length:数据长度
返回参数 : 成功返回:SUCCESS/失败返回:ERROR
使用说明 : 可下发可上报类型,需要在处理完数据后上报处理结果至app
*****************************************************************************/
static unsigned char dp_download_mode_enum_handle(const unsigned char value[], unsigned short length)
{
    unsigned char ret;
    unsigned char mode;
    unsigned char old_mode;

    mode = mcu_get_dp_download_enum(value, length);
    if (mode > 3) return ERROR;

    old_mode = g_stat.mode;
    g_stat.mode = mode;

    // 设置风速
    if (mode <= MODE_CONTINUOUS) {
        if (mode == MODE_DRY)       drv_fanSetDuty(FAN_DUTY_HIGH);
        else if (mode == MODE_SLEEP) drv_fanSetDuty(FAN_DUTY_LOW);
        else if (mode == MODE_CONTINUOUS) drv_fanSetDuty(FAN_DUTY_MID);
    }

    srv_eepromMarkDirty();
    ret = mcu_dp_enum_update(DPID_MODE, g_stat.mode);
    return (ret == SUCCESS) ? SUCCESS : ERROR;
}
/*****************************************************************************
函数名称 : dp_download_standby_bool_handle
功能描述 : 针对DPID_STANDBY的处理函数
输入参数 : value:数据源数据
        : length:数据长度
返回参数 : 成功返回:SUCCESS/失败返回:ERROR
使用说明 : 可下发可上报类型,需要在处理完数据后上报处理结果至app
*****************************************************************************/
static unsigned char dp_download_standby_bool_handle(const unsigned char value[], unsigned short length)
{
    unsigned char ret;
    unsigned char standby;

    standby = mcu_get_dp_download_bool(value,length);
    if (standby == 0 && g_stat.powered) {
        smc_power_on_key(K_POWER);
    } else if (standby == 1 && !g_stat.powered) {
        smc_power_on_key(K_POWER);
    }
    ret = mcu_dp_bool_update(DPID_STANDBY, g_stat.powered);
    return (ret == SUCCESS) ? SUCCESS : ERROR;
}
/*****************************************************************************
函数名称 : dp_download_child_lock_bool_handle
功能描述 : 针对DPID_CHILD_LOCK的处理函数
输入参数 : value:数据源数据
        : length:数据长度
返回参数 : 成功返回:SUCCESS/失败返回:ERROR
使用说明 : 可下发可上报类型,需要在处理完数据后上报处理结果至app
*****************************************************************************/
static unsigned char dp_download_child_lock_bool_handle(const unsigned char value[], unsigned short length)
{
    unsigned char ret;
    unsigned char child_lock;

    child_lock = mcu_get_dp_download_bool(value, length);
    if (child_lock != g_stat.locked) {
        smc_lock_toggle();
    }
    ret = mcu_dp_bool_update(DPID_CHILD_LOCK, g_stat.locked);
    return (ret == SUCCESS) ? SUCCESS : ERROR;
}
/*****************************************************************************
函数名称 : dp_download_water_pump_bool_handle
功能描述 : 针对DPID_WATER_PUMP的处理函数
输入参数 : value:数据源数据
        : length:数据长度
返回参数 : 成功返回:SUCCESS/失败返回:ERROR
使用说明 : 可下发可上报类型,需要在处理完数据后上报处理结果至app
*****************************************************************************/
static unsigned char dp_download_water_pump_bool_handle(const unsigned char value[], unsigned short length)
{
    //示例:当前DP类型为BOOL
    unsigned char ret;
    //0:关,1:开
    unsigned char water_pump;

    water_pump = mcu_get_dp_download_bool(value,length);
    if(water_pump == 0)
    {
        //bool off
    }
    else
    {
        //bool on
    }
    //There should be a report after processing the DP
    ret = mcu_dp_bool_update(DPID_WATER_PUMP,water_pump);
    if(ret == SUCCESS)
        return SUCCESS;
    else
        return ERROR;
}
/*****************************************************************************
函数名称 : dp_download_timer_set_enum_handle
功能描述 : 针对DPID_TIMER_SET的处理函数
输入参数 : value:数据源数据
        : length:数据长度
返回参数 : 成功返回:SUCCESS/失败返回:ERROR
使用说明 : 可下发可上报类型,需要在处理完数据后上报处理结果至app
*****************************************************************************/
static unsigned char dp_download_timer_set_enum_handle(const unsigned char value[], unsigned short length)
{
    //示例:当前DP类型为ENUM
    unsigned char ret;
    unsigned char timer_set;

    timer_set = mcu_get_dp_download_enum(value,length);

    switch(timer_set)
    {
        // 第1个元素：0H - 取消
        case 0:
            // 这里可以添加与0H相关的具体逻辑，如果需要
        break;
        // 第2个元素：1H - 1H
        case 1:
            // 这里可以添加与1H相关的具体逻辑，如果需要
        break;
        // 第3个元素：2H - 2H
        case 2:
            // 这里可以添加与2H相关的具体逻辑，如果需要
        break;
        // 第4个元素：3H - 3H
        case 3:
            // 这里可以添加与3H相关的具体逻辑，如果需要
        break;
        // 第5个元素：4H - 4H
        case 4:
            // 这里可以添加与4H相关的具体逻辑，如果需要
        break;
        // 第6个元素：5H - 5H
        case 5:
            // 这里可以添加与5H相关的具体逻辑，如果需要
        break;
        // 第7个元素：6H - 6H
        case 6:
            // 这里可以添加与6H相关的具体逻辑，如果需要
        break;
        // 第8个元素：7H - 7H
        case 7:
            // 这里可以添加与7H相关的具体逻辑，如果需要
        break;
        // 第9个元素：8H - 8H
        case 8:
            // 这里可以添加与8H相关的具体逻辑，如果需要
        break;
        // 第10个元素：9H - 9H
        case 9:
            // 这里可以添加与9H相关的具体逻辑，如果需要
        break;
        // 第11个元素：10H - 10H
        case 10:
            // 这里可以添加与10H相关的具体逻辑，如果需要
        break;
        // 第12个元素：11H - 11H
        case 11:
            // 这里可以添加与11H相关的具体逻辑，如果需要
        break;
        // 第13个元素：12H - 12H
        case 12:
            // 这里可以添加与12H相关的具体逻辑，如果需要
        break;
        // 第14个元素：13H - 13H
        case 13:
            // 这里可以添加与13H相关的具体逻辑，如果需要
        break;
        // 第15个元素：14H - 14H
        case 14:
            // 这里可以添加与14H相关的具体逻辑，如果需要
        break;
        // 第16个元素：15H - 15H
        case 15:
            // 这里可以添加与15H相关的具体逻辑，如果需要
        break;
        // 第17个元素：16H - 16H
        case 16:
            // 这里可以添加与16H相关的具体逻辑，如果需要
        break;
        // 第18个元素：17H - 17H
        case 17:
            // 这里可以添加与17H相关的具体逻辑，如果需要
        break;
        // 第19个元素：18H - 18H
        case 18:
            // 这里可以添加与18H相关的具体逻辑，如果需要
        break;
        // 第20个元素：19H - 19H
        case 19:
            // 这里可以添加与19H相关的具体逻辑，如果需要
        break;
        // 第21个元素：20H - 20H
        case 20:
            // 这里可以添加与20H相关的具体逻辑，如果需要
        break;
        // 第22个元素：21H - 21H
        case 21:
            // 这里可以添加与21H相关的具体逻辑，如果需要
        break;
        // 第23个元素：22H - 22H
        case 22:
            // 这里可以添加与22H相关的具体逻辑，如果需要
        break;
        // 第24个元素：23H - 23H
        case 23:
            // 这里可以添加与23H相关的具体逻辑，如果需要
        break;
        // 第25个元素：24H - 24H
        case 24:
            // 这里可以添加与24H相关的具体逻辑，如果需要
        break;
        default:
            //其他情况对应的具体逻辑，如果需要
        break;
    }
    //There should be a report after processing the DP
    ret = mcu_dp_enum_update(DPID_TIMER_SET,timer_set);
    if(ret == SUCCESS)
        return SUCCESS;
    else
        return ERROR;
}
/******************************************************************************
                                WARNING!!!                     
此部分函数用户请勿修改!!
******************************************************************************/
/**
 * @brief  dp下发处理函数
 * @param[in] {dpid} dpid 序号
 * @param[in] {value} dp数据缓冲区地址
 * @param[in] {length} dp数据长度
 * @return dp处理结果
 * -           0(ERROR): 失败
 * -           1(SUCCESS): 成功
 * @note   该函数用户不能修改
 */
unsigned char dp_download_handle(unsigned char dpid,const unsigned char value[], unsigned short length)
{
    /*********************************
    当前函数处理可下发/可上报数据调用                    
    具体函数内需要实现下发数据处理
    完成用需要将处理结果反馈至APP端,否则APP会认为下发失败
    ***********************************/
    unsigned char ret;
    switch(dpid)
    {
        case DPID_DEHUMIDIFY_SET_VALUE:
            //除湿值处理函数
            ret = dp_download_dehumidify_set_value_value_handle(value,length);
        break;
        case DPID_MODE:
            //工作模式处理函数
            ret = dp_download_mode_enum_handle(value,length);
        break;
        case DPID_STANDBY:
            //开关机处理函数
            ret = dp_download_standby_bool_handle(value,length);
        break;
        case DPID_CHILD_LOCK:
            //童锁处理函数
            ret = dp_download_child_lock_bool_handle(value,length);
        break;
        case DPID_WATER_PUMP:
            //水泵处理函数
            ret = dp_download_water_pump_bool_handle(value,length);
        break;
        case DPID_TIMER_SET:
            //定时时间处理函数
            ret = dp_download_timer_set_enum_handle(value,length);
        break;
        default:
        break;
    }
    return ret;
}


/**
 * @brief  获取所有dp命令总和
 * @param[in] Null
 * @return 下发命令总和
 * @note   该函数用户不能修改
 */
unsigned char get_download_cmd_total(void)
{
    return(sizeof(download_cmd) / sizeof(download_cmd[0]));
}

/******************************************************************************
                                WARNING!!!                     
此代码为SDK内部调用,请按照实际dp数据实现函数内部数据
******************************************************************************/
#if (SUPPORT_MCU_FIRM_UPDATE==1)
/**
 * @brief  升级包大小选择
 * @param[in] {package_sz} 升级包大小
 * @ref           0x00: 0byte
 * @ref           0x01: 256byte (默认)
 * @ref           0x02: 512byte
 * @ref           0x04: 1024byte
 * @return Null
 * @note   MCU需要自行实现该功能
 */
void upgrade_package_choose(unsigned char package_sz)
{
    #error "请自行实现请自行实现升级包大小选择代码,完成后请删除该行"
    unsigned short send_len = 0;
    send_len = set_wifi_uart_byte(send_len, package_sz);
    wifi_uart_write_frame(UPDATE_START_CMD, send_len);
}

/**
 * @brief  MCU进入固件升级模式
 * @param[in] {value} 固件缓冲区
 * @param[in] {position} 当前数据包在于固件位置
 * @param[in] {length} 当前固件包长度(固件包长度为0时,表示固件包发送完成)
 * @return Null
 * @note   MCU需要自行实现该功能
 */
unsigned char mcu_firm_update_handle(const unsigned char value[],unsigned long position,unsigned short length)
{
    #error "请自行完成MCU固件升级代码,完成后请删除该行"
    if(length == 0) 
    {
        //固件数据发送完成
      
    }
    else
    {
        //固件数据处理      
    }   
    return SUCCESS;
}
#endif

#if (SUPPORT_GREEN_TIME==1)
/**
 * @brief  获取到的格林时间
 * @param[in] {time} 获取到的格林时间数据
 * @return Null
 * @note   MCU需要自行实现该功能
 */
void mcu_get_greentime(unsigned char time[])
{
    #error "请自行完成相关代码,并删除该行"
    /*
    time[0] 为是否获取时间成功标志，为 0 表示失败，为 1表示成功
    time[1] 为年份，0x00 表示 2000 年
    time[2] 为月份，从 1 开始到12 结束
    time[3] 为日期，从 1 开始到31 结束
    time[4] 为时钟，从 0 开始到23 结束
    time[5] 为分钟，从 0 开始到59 结束
    time[6] 为秒钟，从 0 开始到59 结束
    */
    if(time[0] == 1) 
    {
        //正确接收到wifi模块返回的格林数据
    }
    else
    {
        //获取格林时间出错,有可能是当前wifi模块未联网
    }
}
#endif

#if (SUPPORT_MCU_RTC_CHECK==1)
/**
 * @brief  MCU校对本地RTC时钟
 * @param[in] {time} 获取到的格林时间数据
 * @return Null
 * @note   MCU需要自行实现该功能
 */
void mcu_write_rtctime(unsigned char time[])
{
    #error "请自行完成RTC时钟写入代码,并删除该行"
    /*
    Time[0] 为是否获取时间成功标志，为 0 表示失败，为 1表示成功
    Time[1] 为年份，0x00 表示 2000 年
    Time[2] 为月份，从 1 开始到12 结束
    Time[3] 为日期，从 1 开始到31 结束
    Time[4] 为时钟，从 0 开始到23 结束
    Time[5] 为分钟，从 0 开始到59 结束
    Time[6] 为秒钟，从 0 开始到59 结束
    Time[7] 为星期，从 1 开始到 7 结束，1代表星期一
   */
    if(time[0] == 1) 
    {
        //正确接收到wifi模块返回的本地时钟数据
    }
    else
    {
        //获取本地时钟数据出错,有可能是当前wifi模块未联网
    }
}
#endif

#if (WIFI_TEST_ENABLE==1)
/**
 * @brief  wifi功能测试反馈
 * @param[in] {result} wifi功能测试结果
 * @ref       0: 失败
 * @ref       1: 成功
 * @param[in] {rssi} 测试成功表示wifi信号强度/测试失败表示错误类型
 * @return Null
 * @note   MCU需要自行实现该功能
 */
void wifi_test_result(unsigned char result,unsigned char rssi)
{
    #error "请自行实现wifi功能测试成功/失败代码,完成后请删除该行"
    if(result == 0) 
    {
        //测试失败
        if(rssi == 0x00) 
        {
            //未扫描到名称为tuya_mdev_test路由器,请检查
        }
        else if(rssi == 0x01)
        {
            //模块未授权
        }
    }
    else
    {
        //测试成功
        //rssi为信号强度(0-100, 0信号最差，100信号最强)
    }
}
#endif

#if (GET_WIFI_STATUS_ENABLE==1)
/**
 * @brief  获取 WIFI 状态结果
 * @param[in] {result} 指示 WIFI 工作状态
 * @ref       0x00: wifi状态 1 WIFI 上电已有路由器信息进入联网状态
 * @ref       0x01: wifi状态 2 WIFI 热点配网状态
 * @ref       0x02: wifi状态 3 WIFI 配置成功但未连上路由器
 * @ref       0x03: wifi状态 4 WIFI 配置成功且连上路由器
 * @ref       0x04: wifi状态 5 WIFI 已经连接上云服务器
 * @ref       0x05: wifi状态 6 WIFI 处于低功耗模式
 * @ref       0x06: wifi状态 7 WIFI 热点和蓝牙配网状态
 * @ref       0xff: wifi状态 8 WIFI 没获取到WiFi工作状态或者未知状态
 * @return Null
 * @note   MCU需要自行实现该功能
 */
void get_wifi_status(unsigned char result)
{
    wifi_work_state = result;
    switch(result) 
    {
        case 0:
            //wifi工作状态1
        break;
    
        case 1:
            //wifi工作状态2
        break;
        
        case 2:
            //wifi工作状态3
        break;
        
        case 3:
            //wifi工作状态4
        break;
        
        case 4:
            //wifi工作状态5
        break;
        
        case 5:
            //wifi工作状态6
        break;
      
        case 6:
            //wifi工作状态7
        break;
        case 0xff:
            //wifi工作状态8
        break;        
        default:break;
    }
}
#endif

#if (WIFI_CONNECT_TEST_ENABLE==1)
/**
 * @brief  路由信息接收结果通知
 * @param[in] {result} 模块是否成功接收到正确的路由信息
 * @ref       0x00: 失败
 * @ref       0x01: 成功
 * @return Null
 * @note   MCU需要自行实现该功能
 */
void wifi_connect_test_result(unsigned char result)
{
    #error "请自行实现wifi功能测试成功/失败代码,完成后请删除该行"
    if(result == 0) 
    {
        //路由信息接收失败，请检查发出的路由信息包是否是完整的JSON数据包
    }
    else
    {
        //路由信息接收成功，产测结果请注意WIFI_STATE_CMD指令的wifi工作状态
    }
}
#endif

#if (GET_MODULE_MAC_ENABLE==1)
/**
 * @brief  获取模块mac结果
 * @param[in] {mac} 模块 MAC 数据
 * @ref       mac[0]: 为是否获取mac成功标志，0x00 表示成功，0x01 表示失败
 * @ref       mac[1]~mac[6]: 当获取 MAC地址标志位如果mac[0]为成功，则表示模块有效的MAC地址
 * @return Null
 * @note   MCU需要自行实现该功能
 */
void mcu_get_mac(unsigned char mac[])
{
    #error "请自行完成mac获取代码,并删除该行"
    /*
    mac[0]为是否获取mac成功标志，0x00 表示成功，为0x01表示失败
    mac[1]~mac[6]:当获取 MAC地址标志位如果mac[0]为成功，则表示模块有效的MAC地址
   */
   
    if(mac[0] == 1) {
        //获取mac出错
    }else {
        //正确接收到wifi模块返回的mac地址
    }
}
#endif

#if (GET_MODULE_RSSI_ENABLE==1)
/**
 * @brief  获取模块rssi结果
 * @param[in] {result} 模块是否成功接收到正确的路由信息
 * @ref       result[0]: 为是否获取rssi成功标志，0x00 表示成功，0x01 表示失败
 * @ref       result[1]:wifi的rssi信号强度
 * @return Null
 * @note   MCU需要自行实现该功能
 */
void mcu_get_rssi(unsigned char result[])
{
    #error "请自行完成mac获取代码,并删除该行"
    if(result[0] == 1) 
    {
        //获取rssi出错
    }
    else
    {
        //正确接收到wifi模块返回的rssi地址
    }
}
#endif

/**
 * @brief  复位WiFi
 * @param  Null
 * @return Null
 * @note
 */
void mcu_send_reset_wifi(void)
{
    wifi_uart_write_frame(RESET_WIFI_CMD, 0);
}

#if (SUPPORT_MCU_UART_115200_ENABLE==1)
/**
 * @brief  应答模组mcu串口支持115200
 * @param  Null
 * @return Null
 * @note
 */
void mcu_ack_uart_bps(void)
{
    wifi_uart_write_frame(QUEST_BPS_CMD, 0);
}
#endif