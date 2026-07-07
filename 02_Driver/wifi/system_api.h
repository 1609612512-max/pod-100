#ifndef __SYSTEM_API_H_
#define __SYSTEM_API_H_


/**************************************************************************
由于MCU类型和编译环境多种多样，所以此代码仅供参考，用户请自行把控最终代码质�?******************************************************************************/
//#include "py32t0xx_hal.h"
/* C51: stdio/string removed, use SC_Init.h */
#include "SC_Init.h"

#include "mcu_uart_adapt.h"
#include "cloud_protocol.h"
#include "cloud_system.h"
//=============================================================================
//定义常量
//如果编译发生错误: #40: expected an identifier  DISABLE = 0, 类似这样的错误提示，可以包含头文�?#include "stm32f1xx.h" 来解�?//=============================================================================
#ifndef TRUE
	#define      TRUE                1
#endif

#ifndef FALSE
	#define         FALSE            0
#endif

#ifndef NULL
	#define         NULL             ((void *) 0)
#endif

#ifndef SUCCESS
	#define         SUCCESS          1
#endif

#ifndef ERROR
	#define         ERROR            0
#endif

#ifndef INVALID
	#define         INVALID          0xFF
#endif

#ifndef ENABLE
	#define         ENABLE           1
#endif

#ifndef DISABLE
	#define         DISABLE          0
#endif


/**
 * @brief  hex转bcd
 * @param[in] {Value_H} 高字�? * @param[in] {Value_L} 低字�? * @return 转换完成后数�? */
unsigned char hex_to_bcd(unsigned char Value_H,unsigned char Value_L);

/**
 * @brief  求字符串长度
 * @param[in] {str} 字符串地址
 * @return 数据长度
 */
unsigned long my_strlen(unsigned char *str);

/**
 * @brief  把src所指内存区域的前count个字节设置成字符c
 * @param[out] {src} 待设置的内存首地址
 * @param[in] {ch} 设置的字�? * @param[in] {count} 设置的内存长�? * @return 待设置的内存首地址
 */
void *my_memset(void *src,unsigned char ch,unsigned short count);

/**
 * @brief  内存拷贝
 * @param[out] {dest} 目标地址
 * @param[in] {src} 源地址
 * @param[in] {count} 拷贝数据个数
 * @return 数据处理完后的源地址
 */
void *my_memcpy(void *dest, const void *src, unsigned short count);

/**
 * @brief  字符串拷�? * @param[in] {dest} 目标地址
 * @param[in] {src} 源地址
 * @return 数据处理完后的源地址
 */
char *my_strcpy(char *dest, const char *src);

/**
 * @brief  字符串比�? * @param[in] {s1} 字符�?1
 * @param[in] {s2} 字符�?2
 * @return 大小比较�? * -         0:s1=s2
 * -         <0:s1<s2
 * -         >0:s1>s2
 */
int my_strcmp(char *s1 , char *s2);

/**
 * @brief  将int类型拆分四个字节
 * @param[in] {number} 4字节原数�? * @param[out] {value} 处理完成�?字节数据
 * @return Null
 */
void int_to_byte(unsigned long number,unsigned char value[4]);

/**
 * @brief  �?字节合并�?�?4bit变量
 * @param[in] {value} 8字节数组
 * @return 合并完成后的64bit变量
 */
unsigned long byte_to_long(const unsigned char value[8]);

/**
 * @brief  �?字节合并�?�?2bit变量
 * @param[in] {value} 4字节数组
 * @return 合并完成后的32bit变量
 */
unsigned long byte_to_int(const unsigned char value[4]);

/**
 * @brief  将float类型拆分四个字节
 * @param[in] {number} 4字节原数�? * @param[out] {value} 处理完成�?字节数据
 * @return Null
 */
void float_to_byte(float number, unsigned char *value);
/**
 * @brief  �?字节合并为float变量
 * @param[in] {value} 4字节数组
 * @return 合并完成后的float变量
 */
float byte_to_float(const unsigned char *value);

/**
 * @brief  raw型dp数据上传
 * @param[in] {dpid} dpid�? * @param[in] {value} 当前dp值指�? * @param[in] {len} 数据长度
 * @return Null
 * @note   Null
 */
unsigned char mcu_dp_raw_update(unsigned char dpid,const unsigned char value[],unsigned short len);

/**
 * @brief  bool型dp数据上传
 * @param[in] {dpid} dpid�? * @param[in] {value} 当前dp�? * @return Null
 * @note   Null
 */
unsigned char mcu_dp_bool_update(unsigned char dpid,unsigned char value);

/**
 * @brief  value型dp数据上传
 * @param[in] {dpid} dpid�? * @param[in] {value} 当前dp�? * @return Null
 * @note   Null
 */
unsigned char mcu_dp_value_update(unsigned char dpid,unsigned long value);

/**
 * @brief  string型dp数据上传
 * @param[in] {dpid} dpid�? * @param[in] {value} 当前dp值指�? * @param[in] {len} 数据长度
 * @return Null
 * @note   Null
 */
unsigned char mcu_dp_string_update(unsigned char dpid,const unsigned char value[],unsigned short len);

/**
 * @brief  enum型dp数据上传
 * @param[in] {dpid} dpid�? * @param[in] {value} 当前dp�? * @return Null
 * @note   Null
 */
unsigned char mcu_dp_enum_update(unsigned char dpid,unsigned char value);

/**
 * @brief  fault型dp数据上传
 * @param[in] {dpid} dpid�? * @param[in] {value} 当前dp�? * @return Null
 * @note   Null
 */
unsigned char mcu_dp_fault_update(unsigned char dpid,unsigned long value);

/**
 * @brief  float型dp数据上传
 * @param[in] {dpid} dpid�? * @param[in] {value} 当前dp�? * @return Null
 * @note   Null
 */
unsigned char mcu_dp_float_update(unsigned char dpid,float value);

/**
 * @brief  date型dp数据上传
 * @param[in] {dpid} dpid�? * @param[in] {value} 当前dp�? * @return Null
 * @note   Null
 */
unsigned char mcu_dp_date_update(unsigned char dpid,unsigned long value);

/**
 * @brief  mcu获取bool型下发dp�? * @param[in] {value} dp数据缓冲区地址
 * @param[in] {len} dp数据长度
 * @return 当前dp�? * @note   Null
 */
unsigned char mcu_get_dp_download_bool(const unsigned char value[],unsigned short len);

/**
 * @brief  mcu获取enum型下发dp�? * @param[in] {value} dp数据缓冲区地址
 * @param[in] {len} dp数据长度
 * @return 当前dp�? * @note   Null
 */
unsigned char mcu_get_dp_download_enum(const unsigned char value[],unsigned short len);

/**
 * @brief  mcu获取value型下发dp�? * @param[in] {value} dp数据缓冲区地址
 * @param[in] {len} dp数据长度
 * @return 当前dp�? * @note   Null
 */
unsigned long mcu_get_dp_download_value(const unsigned char value[],unsigned short len);

/**
 * @brief  mcu获取float型下发dp�? * @param[in] {value} dp数据缓冲区地址
 * @param[in] {len} dp数据长度
 * @return 当前dp�? * @note   Null
 */
float mcu_get_dp_download_float(const unsigned char value[],unsigned short len);

/**
 * @brief  mcu获取date型下发dp�? * @param[in] {value} dp数据缓冲区地址
 * @param[in] {len} dp数据长度
 * @return 当前dp�? * @note   Null
 */
unsigned long mcu_get_dp_download_date(const unsigned char value[],unsigned short len);

#endif
