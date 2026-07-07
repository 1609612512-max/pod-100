#ifndef __CLOUD_PROTOCOL_H_
#define __CLOUD_PROTOCOL_H_

#include "cloud_config.h"
/******************************************************************************
                        1:dp数据点序列号重新定义
          **此为自动生成代码,如在开发平台有相关修改请重新下载MCU_SDK**         
******************************************************************************/
//故障状态控制(只上报)
//备注:
#define DPID_ERRORCTL 34
//风干功能启动(只上报)
//备注:
#define DPID_DRY_START 45
//故障码(只上报)
//备注:
#define DPID_ERROR 13
//除湿值(可上报可下发)
//备注:
#define DPID_DEHUMIDIFY_SET_VALUE 35
//风干功能启动倒计时(只上报)
//备注:
#define DPID_DRY_TIMER 46
//风速(只上报)
//备注:
#define DPID_FAN_SPEED_ENUM 36
//室内温度(只上报)
//备注:
#define DPID_TEMP_INDOOR 47
//工作模式(可上报可下发)
//备注:
#define DPID_MODE 37
//盘管温度(只上报)
//备注:
#define DPID_TEMP_COIL 48
//室内湿度(只上报)
//备注:
#define DPID_HUMIDITY_INDOOR 38
//开关机(可上报可下发)
//备注:
#define DPID_STANDBY 1
//童锁(可上报可下发)
//备注:
#define DPID_CHILD_LOCK 40
//水满状态(只上报)
//备注:
#define DPID_FULL_STA 51
//水泵(可上报可下发)
//备注:仅水泵款
#define DPID_WATER_PUMP 52
//水箱状态(只上报)
//备注:
#define DPID_WATER_TANK_STA 53
//定时时间(可上报可下发)
//备注:
#define DPID_TIMER_SET 54

//=============================================================================
//dp数据点类型
//=============================================================================
#define         DP_TYPE_BOOL                    0x01        //bool 类型  	布尔型	bool	定义布尔属性，只有2个值1-真，0-假
#define         DP_TYPE_VALUE                   0x02        //value 类型 	数值型	value	定义整数类型属性
#define         DP_TYPE_STRING                  0x03        //string 类型 	字符串型	string	定义字符串属性
#define         DP_TYPE_ENUM                    0x04        //enum 类型		枚举型	enum	定义枚举属性
#define         DP_TYPE_FAULT                  	0x05        //fault 类型	故障型	fault	定义故障码属性，内容为同枚举
#define         DP_TYPE_RAW                     0x06        //RAW 类型		透传型	raw	定义原始二进制数据属性，内容为十六进制字符串格式
#define         DP_TYPE_FLOAT                   0x07 		//float 类型	单精度浮点型	float	定义单精度浮点数属性
#define         DP_TYPE_DOUBLE                  0x08 		//double 类型	双精度浮点型	double	定义双精度浮点数属性
#define         DP_TYPE_DATE                  	0x09 		//date 类型		日期型	date	定义日期属性
#define         DP_TYPE_STRUCT                   0x0A 		//struct 类型	结构型	struct	定义结构型属性
#define         DP_TYPE_ARRAY                  	0x0B 		//array 类型	数组型	array	定义相同类型多值属性

//=============================================================================
//WIFI工作状态
//=============================================================================
#define         START_CONFIG_STATE              0x00 //上电已有路由器信息进入联网状态
#define         AP_STATE                        0x01 //热点配网状态
#define         WIFI_NOT_CONNECTED              0x02 //WIFI配置成功但未连上路由器
#define         WIFI_CONNECTED                  0x03 //WIFI配置成功且连上路由器
#define         WIFI_CONN_CLOUD                 0x04 //WIFI已经连接上云服务器
#define         WIFI_LOW_POWER                  0x05 //处于低功耗模式
#define         BLE_AND_AP_STATE              	0x06 //热点和蓝牙配网状态
#define         WIFI_SATE_UNKNOW                0xff //没获取到WiFi工作状态或者未知状态

//=============================================================================
//wifi复位状态
//=============================================================================
#define         RESET_WIFI_ERROR                0
#define         RESET_WIFI_SUCCESS              1

//=============================================================================
//wifi配置复位状态
//=============================================================================
#define         SET_WIFICONFIG_ERROR            0
#define         SET_WIFICONFIG_SUCCESS          1

#if (SUPPORT_MCU_FIRM_UPDATE==1)
//=============================================================================
//MCU固件升级状态
//=============================================================================
#define         FIRM_STATE_UN_SUPPORT           0x00                            //不支持 MCU 升级
#define         FIRM_STATE_WIFI_UN_READY        0x01                            //模块未就绪
#define         FIRM_STATE_GET_ERROR            0x02                            //云端升级信息查询失败
#define         FIRM_STATE_NO                   0x03                            //无需升级（云端无更新版本）
#define         FIRM_STATE_START                0x04                            //需升级，等待模块发起升级操作
#endif

/**
 * @brief  系统所有dp点信息上传,实现APP和muc数据同步
 * @param  Null
 * @return Null
 * @note   MCU必须实现该函数内数据上报功能
 */
void all_data_update(void);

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
unsigned char dp_download_handle(unsigned char dpid,const unsigned char value[], unsigned short length);

/**
 * @brief  获取所有dp命令总和
 * @param[in] Null
 * @return 下发命令总和
 * @note   该函数用户不能修改
 */
unsigned char get_download_cmd_total(void);

#if (SUPPORT_MCU_FIRM_UPDATE==1)
/**
 * @brief  升级包大小选择
 * @param[in] {package_sz} 升级包大小
 * @ref           0x00: 256byte (默认)
 * @ref           0x01: 512byte
 * @ref           0x02: 1024byte
 * @return Null
 * @note   MCU需要自行实现该功能
 */
void upgrade_package_choose(unsigned char package_sz);

/**
 * @brief  MCU进入固件升级模式
 * @param[in] {value} 固件缓冲区
 * @param[in] {position} 当前数据包在于固件位置
 * @param[in] {length} 当前固件包长度(固件包长度为0时,表示固件包发送完成)
 * @return Null
 * @note   MCU需要自行实现该功能
 */
unsigned char mcu_firm_update_handle(const unsigned char value[],unsigned long position,unsigned short length);
#endif

#if (SUPPORT_GREEN_TIME==1)
/**
 * @brief  获取到的格林时间
 * @param[in] {time} 获取到的格林时间数据
 * @return Null
 * @note   MCU需要自行实现该功能
 */
void mcu_get_greentime(unsigned char time[]);
#endif

#if (SUPPORT_MCU_RTC_CHECK==1)
/**
 * @brief  MCU校对本地RTC时钟
 * @param[in] {time} 获取到的格林时间数据
 * @return Null
 * @note   MCU需要自行实现该功能
 */
void mcu_write_rtctime(unsigned char time[]);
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
void wifi_test_result(unsigned char result,unsigned char rssi);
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
void get_wifi_status(unsigned char result);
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
void wifi_connect_test_result(unsigned char result);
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
void mcu_get_mac(unsigned char mac[]);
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
void mcu_get_rssi(unsigned char result[]);
#endif

#if (SUPPORT_MCU_UART_115200_ENABLE==1)
/**
 * @brief  应答模组mcu串口支持115200
 * @param  Null
 * @return Null
 * @note
 */
void mcu_ack_uart_bps(void);
#endif

/**
 * @brief  复位WiFi
 * @param  Null
 * @return Null
 * @note
 */
void mcu_send_reset_wifi(void);

#endif
