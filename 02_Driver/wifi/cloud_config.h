#ifndef __CLOUD_CONFIG_H_
#define __CLOUD_CONFIG_H_


/******************************************************************************
                           用户相关信息配置
******************************************************************************/

// <<< Use Configuration Wizard in Context Menu >>>

// <s> 产品的唯一标识
// <i> 开发平台创建产品后生成的字符产品唯一标识
#define PRODUCT_KEY "JNIBHNX0oXkt"

// <s> 设备类型
// <i> 开发平台创建产品后生成的设备类型标识
#define PRODUCT_TYPE "16"

// <s> 品牌标识
// <i> 开发平台产品所属品牌的品牌标识
#define BRAND_NAME "AK"

// <s> wifi热点名前缀
// <i> 开发平台创建产品，wifi热点名前缀，不能超过10字符
#define WIFI_HOTSPOT "POD-100"

// <o> 国家选择
// <i> wifi 2.4G信道地区选择 CN=中国 US=美国  CA=加拿大 SG=新加坡
// <i> EU=欧洲 AU=澳大利亚  KR=韩国  JP=日本 IL=以色列  OT=其他国家
// <0=> 中国
// <1=> 美国
// <2=> 加拿大
// <3=> 新加坡
// <4=> 欧洲
// <5=> 澳大利亚
// <6=> 韩国
// <7=> 日本
// <8=> 以色列
// <9=> 其他国家
#define COUNTRY 1

// <s> 固件版本
// <i> 用户的软件版本,用于MCU固件升级,MCU升级版本需修改
#define MCU_VER "1.0.0"

// <q> 开启MCU固件升级功能
#define SUPPORT_MCU_FIRM_UPDATE      0 //0：不开启;    1：开启
// <o>串口接收缓冲区包大小
// <i>串口接收缓冲区包大小0~3 ,默认0字节大小
// <0=> 包大小为0字节
// <1=> 包大小为256字节
// <2=> 包大小为512字节
// <4=> 包大小为1024字节
#define PACKAGE_SIZE 0

// <o> 发送缓存设置
// <i> 根据用户DP数据大小量定,必须大于48字节,默认128字节大小
#define WIFIR_UART_SEND_BUF_LMT         128

// <o> 接收缓存设置
// <i> 串口数据接收缓存区大小,如MCU的RAM不够,可缩小,默认128字节大小
#define WIFI_UART_RECV_BUF_LMT         128

// <o> 串口数据处理缓存设置
// <i> 串口数据接收缓存区大小，如需MCU固件升级,若单包大小选择256,则缓存必须大于260,若单包大小选择512,则缓存必须大于520,若单包大小选择1024,则缓存必须大于1030
#define WIFI_DATA_PROCESS_LMT          	(48+PACKAGE_SIZE*256)             //串口数据处理缓存大小

// <q> 开启校时功能
// <i> MCU是否需要支持校时功能
#define SUPPORT_MCU_RTC_CHECK      0 //0：不开启;    1：开启

// <q> 开启格林时间功能
// <i> MCU是否需要支持获取格林时间功能
#define SUPPORT_GREEN_TIME      0 //0：不开启;    1：开启
// <q> 开启wifi功能测试（扫描指定路由）
// <i> MCU是否需要支持wifi功能测试，开启WIFI产测功能（扫描指定路由）
#define WIFI_TEST_ENABLE      0 //0：不开启;    1：开启

// <q> 开启wifi产测功能(连接指定路由)
// <i> MCU是否需要支持wifi功能测试(连接指定路由)
#define WIFI_CONNECT_TEST_ENABLE      0 //0：不开启;    1：开启

// <q> 开启获取当前WIFI联网状态功能
// <i> MCU是否需要开启获取当前WIFI联网状态功能
#define GET_WIFI_STATUS_ENABLE      1 //0：不开启;    1：开启

// <q> 开启获取模块mac地址功能
// <i>MCU是否需要开启获取模块mac地址功能
#define GET_MODULE_MAC_ENABLE      0 //0：不开启;    1：开启


// <q> 开启获取模块RSSI信号值功能
// <i> MCU是否需要开启获取模块RSSI信号值功能
#define GET_MODULE_RSSI_ENABLE      0 //0：不开启;    1：开启

// <q> 开启串口115200使能功能
// <i> MCU串口是否需要支持115200
#define SUPPORT_MCU_UART_115200_ENABLE      0 //0：不开启;    1：开启

// <<< end of configuration section >>>

#endif
