#include "system_api.h"
#include "mcu_uart_adapt.h"

/**
 * @brief  hex转bcd
 * @param[in] {Value_H} 高字�? * @param[in] {Value_L} 低字�? * @return 转换完成后数�? */
unsigned char hex_to_bcd(unsigned char Value_H,unsigned char Value_L)
{
    unsigned char bcd_value;

    if((Value_H >= '0') && (Value_H <= '9'))
        Value_H -= '0';
    else if((Value_H >= 'A') && (Value_H <= 'F'))
        Value_H = Value_H - 'A' + 10;
    else if((Value_H >= 'a') && (Value_H <= 'f'))
        Value_H = Value_H - 'a' + 10;

    bcd_value = Value_H & 0x0f;

    bcd_value <<= 4;
    if((Value_L >= '0') && (Value_L <= '9'))
        Value_L -= '0';
    else if((Value_L >= 'A') && (Value_L <= 'F'))
        Value_L = Value_L - 'a' + 10;
    else if((Value_L >= 'a') && (Value_L <= 'f'))
        Value_L = Value_L - 'a' + 10;

    bcd_value |= Value_L & 0x0f;

    return bcd_value;
}

/**
 * @brief  求字符串长度
 * @param[in] {str} 字符串地址
 * @return 数据长度
 */
unsigned long my_strlen(unsigned char *str)
{
    unsigned long len = 0;
    if(str == NULL)
    {
        return 0;
    }

    for(len = 0; *str ++ != '\0'; )
    {
        len ++;
    }

    return len;
}

/**
 * @brief  把src所指内存区域的前count个字节设置成字符c
 * @param[out] {src} 待设置的内存首地址
 * @param[in] {ch} 设置的字�? * @param[in] {count} 设置的内存长�? * @return 待设置的内存首地址
 */
void *my_memset(void *src,unsigned char ch,unsigned short count)
{
    unsigned char *tmp = (unsigned char *)src;

    if(src == NULL)
    {
        return NULL;
    }

    while(count --)
    {
        *tmp ++ = ch;
    }

    return src;
}

/**
 * @brief  内存拷贝
 * @param[out] {dest} 目标地址
 * @param[in] {src} 源地址
 * @param[in] {count} 拷贝数据个数
 * @return 数据处理完后的源地址
 */
void *my_memcpy(void *dest, const void *src, unsigned short count)
{
    unsigned char *pdest = (unsigned char *)dest;
    const unsigned char *psrc  = (const unsigned char *)src;
    unsigned short i;

    if(dest == NULL || src == NULL)
    {
        return NULL;
    }

    if((pdest <= psrc) || (pdest > psrc + count))
    {
        for(i = 0; i < count; i ++)
        {
            pdest[i] = psrc[i];
        }
    }
    else
    {
        for(i = count; i > 0; i --)
        {
            pdest[i - 1] = psrc[i - 1];
        }
    }
    return dest;
}

/**
 * @brief  字符串拷�? * @param[in] {dest} 目标地址
 * @param[in] {src} 源地址
 * @return 数据处理完后的源地址
 */
char *my_strcpy(char *dest, const char *src)
{
    char *p;

    if((NULL == dest) || (NULL == src))
    {
        return NULL;
    }

    p = dest;
    while(*src!='\0')
    {
        *dest++ = *src++;
    }
    *dest = '\0';
    return p;
}

/**
 * @brief  字符串比�? * @param[in] {s1} 字符�?1
 * @param[in] {s2} 字符�?2
 * @return 大小比较�? * -         0:s1=s2
 * -         <0:s1<s2
 * -         >0:s1>s2
 */
int my_strcmp(char *s1 , char *s2)
{
    while( *s1 && *s2 && *s1 == *s2 )
    {
        s1++;
        s2++;
    }
    return *s1 - *s2;
}

/**
 * @brief  将int类型拆分四个字节
 * @param[in] {number} 4字节原数�? * @param[out] {value} 处理完成�?字节数据
 * @return Null
 */
void int_to_byte(unsigned long number,unsigned char value[4])
{
    value[0] = number >> 24;
    value[1] = number >> 16;
    value[2] = number >> 8;
    value[3] = number & 0xff;
}

/**
 * @brief  �?字节合并�?�?2bit变量
 * @param[in] {value} 4字节数组
 * @return 合并完成后的32bit变量
 */
unsigned long byte_to_int(const unsigned char value[4])
{
    unsigned long nubmer = 0;

    nubmer = (unsigned long)value[0];
    nubmer <<= 8;
    nubmer |= (unsigned long)value[1];
    nubmer <<= 8;
    nubmer |= (unsigned long)value[2];
    nubmer <<= 8;
    nubmer |= (unsigned long)value[3];

    return nubmer;
}

/**
 * @brief  �?字节合并�?�?4bit变量
 * @param[in] {value} 8字节数组
 * @return 合并完成后的64bit变量
 */
unsigned long byte_to_long(const unsigned char value[8])
{
    unsigned long nubmer = 0;

    nubmer = (unsigned long)value[0];
    nubmer <<= 8;
    nubmer |= (unsigned long)value[1];
    nubmer <<= 8;
    nubmer |= (unsigned long)value[2];
    nubmer <<= 8;
    nubmer |= (unsigned long)value[3];

    nubmer <<= 8;
    nubmer |= (unsigned long)value[4];
    nubmer <<= 8;
    nubmer |= (unsigned long)value[5];
    nubmer <<= 8;
    nubmer |= (unsigned long)value[6];
    nubmer <<= 8;
    nubmer |= (unsigned long)value[7];

    return nubmer;
}

/**
 * @brief  将float类型拆分四个字节
 * @param[in] {number} 4字节原数�? * @param[out] {value} 处理完成�?字节数据
 * @return Null
 */
void float_to_byte(float number, unsigned char *value)
{
    unsigned char *p;
    unsigned char i;

    p = (unsigned char *)&number;
    for (i = 0; i < sizeof(float); i++)
    {
         value[i] = p[i];
    }
}

/**
 * @brief  �?字节合并为float变量
 * @param[in] {value} 4字节数组
 * @return 合并完成后的float变量
 */
float byte_to_float(const unsigned char *value)
{
    float result;
    unsigned char *p;
    unsigned char i;

    p = (unsigned char *)&result;
    for (i = 0; i < sizeof(float); i++)
    {
        p[i] = value[i];
    }

    return result;
}

/**
 * @brief  raw型dp数据上传
 * @param[in] {dpid} dpid�? * @param[in] {value} 当前dp值指�? * @param[in] {len} 数据长度
 * @return Null
 * @note   Null
 */
unsigned char mcu_dp_raw_update(unsigned char dpid,const unsigned char value[],unsigned short len)
{
    unsigned short send_len = 0;

    if(stop_update_flag == ENABLE)
    {
        return SUCCESS;
    }
    //
    send_len = set_wifi_uart_byte(send_len,dpid);
    send_len = set_wifi_uart_byte(send_len,DP_TYPE_RAW);
    //
    send_len = set_wifi_uart_byte(send_len,len / 0x100);
    send_len = set_wifi_uart_byte(send_len,len % 0x100);
    //
    send_len = set_wifi_uart_buffer(send_len,(unsigned char *)value,len);

    wifi_uart_write_frame(STATE_UPLOAD_CMD,send_len);

    return SUCCESS;
}

/**
 * @brief  bool型dp数据上传
 * @param[in] {dpid} dpid�? * @param[in] {value} 当前dp�? * @return Null
 * @note   Null
 */
unsigned char mcu_dp_bool_update(unsigned char dpid,unsigned char value)
{
    unsigned short send_len = 0;

    if(stop_update_flag == ENABLE)
    {
        return SUCCESS;
    }

    send_len = set_wifi_uart_byte(send_len,dpid);
    send_len = set_wifi_uart_byte(send_len,DP_TYPE_BOOL);
    //
    send_len = set_wifi_uart_byte(send_len,0);
    send_len = set_wifi_uart_byte(send_len,1);
    //
    if(value == FALSE)
    {
        send_len = set_wifi_uart_byte(send_len,0);
    }
    else
    {
        send_len = set_wifi_uart_byte(send_len,1);
    }

    wifi_uart_write_frame(STATE_UPLOAD_CMD, send_len);

    return SUCCESS;
}

/**
 * @brief  value型dp数据上传
 * @param[in] {dpid} dpid�? * @param[in] {value} 当前dp�? * @return Null
 * @note   Null
 */
unsigned char mcu_dp_value_update(unsigned char dpid,unsigned long value)
{
    unsigned short send_len = 0;

    if(stop_update_flag == ENABLE)
    {
        return SUCCESS;
    }

    send_len = set_wifi_uart_byte(send_len,dpid);
    send_len = set_wifi_uart_byte(send_len,DP_TYPE_VALUE);
    //
    send_len = set_wifi_uart_byte(send_len,0);
    send_len = set_wifi_uart_byte(send_len,4);
    //
    send_len = set_wifi_uart_byte(send_len,value >> 24);
    send_len = set_wifi_uart_byte(send_len,value >> 16);
    send_len = set_wifi_uart_byte(send_len,value >> 8);
    send_len = set_wifi_uart_byte(send_len,value & 0xff);

    wifi_uart_write_frame(STATE_UPLOAD_CMD,send_len);

    return SUCCESS;
}

/**
 * @brief  string型dp数据上传
 * @param[in] {dpid} dpid�? * @param[in] {value} 当前dp值指�? * @param[in] {len} 数据长度
 * @return Null
 * @note   Null
 */
unsigned char mcu_dp_string_update(unsigned char dpid,const unsigned char value[],unsigned short len)
{
    unsigned short send_len = 0;

    if(stop_update_flag == ENABLE)
    {
        return SUCCESS;
    }
    //
    send_len = set_wifi_uart_byte(send_len,dpid);
    send_len = set_wifi_uart_byte(send_len,DP_TYPE_STRING);
    //
    send_len = set_wifi_uart_byte(send_len,len / 0x100);
    send_len = set_wifi_uart_byte(send_len,len % 0x100);
    //
    send_len = set_wifi_uart_buffer(send_len,(unsigned char *)value,len);

    wifi_uart_write_frame(STATE_UPLOAD_CMD,send_len);

    return SUCCESS;
}

/**
 * @brief  enum型dp数据上传
 * @param[in] {dpid} dpid�? * @param[in] {value} 当前dp�? * @return Null
 * @note   Null
 */
unsigned char mcu_dp_enum_update(unsigned char dpid,unsigned char value)
{
    unsigned short send_len = 0;

    if(stop_update_flag == ENABLE)
    {
        return SUCCESS;
    }

    send_len = set_wifi_uart_byte(send_len,dpid);
    send_len = set_wifi_uart_byte(send_len,DP_TYPE_ENUM);
    //
    send_len = set_wifi_uart_byte(send_len,0);
    send_len = set_wifi_uart_byte(send_len,1);
    //
    send_len = set_wifi_uart_byte(send_len,value);

    wifi_uart_write_frame(STATE_UPLOAD_CMD,send_len);

    return SUCCESS;
}

/**
 * @brief  fault型dp数据上传
 * @param[in] {dpid} dpid�? * @param[in] {value} 当前dp�? * @return Null
 * @note   Null
 */
unsigned char mcu_dp_fault_update(unsigned char dpid,unsigned long value)
{
    unsigned short send_len = 0;

    if(stop_update_flag == ENABLE)
    {
        return SUCCESS;
    }

    send_len = set_wifi_uart_byte(send_len,dpid);
    send_len = set_wifi_uart_byte(send_len,DP_TYPE_FAULT);
    //
    send_len = set_wifi_uart_byte(send_len,0);

    if((value | 0xff) == 0xff)
    {
        send_len = set_wifi_uart_byte(send_len,1);
        send_len = set_wifi_uart_byte(send_len,value);
    }
    else if((value | 0xffff) == 0xffff)
    {
        send_len = set_wifi_uart_byte(send_len,2);
        send_len = set_wifi_uart_byte(send_len,value >> 8);
        send_len = set_wifi_uart_byte(send_len,value & 0xff);
    }
    else
    {
        send_len = set_wifi_uart_byte(send_len,4);
        send_len = set_wifi_uart_byte(send_len,value >> 24);
        send_len = set_wifi_uart_byte(send_len,value >> 16);
        send_len = set_wifi_uart_byte(send_len,value >> 8);
        send_len = set_wifi_uart_byte(send_len,value & 0xff);
    }

    wifi_uart_write_frame(STATE_UPLOAD_CMD, send_len);

    return SUCCESS;
}

/**
 * @brief  float型dp数据上传
 * @param[in] {dpid} dpid�? * @param[in] {value} 当前dp�? * @return Null
 * @note   Null
 */
unsigned char mcu_dp_float_update(unsigned char dpid,float value)
{
    unsigned short send_len = 0;
    unsigned char value_tmp[4];

    if(stop_update_flag == ENABLE)
    {
        return SUCCESS;
    }

    send_len = set_wifi_uart_byte(send_len,dpid);
    send_len = set_wifi_uart_byte(send_len,DP_TYPE_FLOAT);
    //
    send_len = set_wifi_uart_byte(send_len,0);
    send_len = set_wifi_uart_byte(send_len,4);
    //
    float_to_byte(value,&value_tmp[0]);
    send_len = set_wifi_uart_byte(send_len,value_tmp[0]);
    send_len = set_wifi_uart_byte(send_len,value_tmp[1]);
    send_len = set_wifi_uart_byte(send_len,value_tmp[2]);
    send_len = set_wifi_uart_byte(send_len,value_tmp[3]);

    wifi_uart_write_frame(STATE_UPLOAD_CMD,send_len);

    return SUCCESS;
}

/**
 * @brief  date型dp数据上传
 * @param[in] {dpid} dpid�? * @param[in] {value} 当前dp�? * @return Null
 * @note   Null
 */
unsigned char mcu_dp_date_update(unsigned char dpid,unsigned long value)
{
    unsigned short send_len = 0;

    if(stop_update_flag == ENABLE)
    {
        return SUCCESS;
    }

    send_len = set_wifi_uart_byte(send_len,dpid);
    send_len = set_wifi_uart_byte(send_len,DP_TYPE_DATE);
    //
    send_len = set_wifi_uart_byte(send_len,0);
    send_len = set_wifi_uart_byte(send_len,4);
    //
    send_len = set_wifi_uart_byte(send_len,value >> 56);
    send_len = set_wifi_uart_byte(send_len,value >> 48);
    send_len = set_wifi_uart_byte(send_len,value >> 40);
    send_len = set_wifi_uart_byte(send_len,value >> 32);
    send_len = set_wifi_uart_byte(send_len,value >> 24);
    send_len = set_wifi_uart_byte(send_len,value >> 16);
    send_len = set_wifi_uart_byte(send_len,value >> 8);
    send_len = set_wifi_uart_byte(send_len,value & 0xff);

    wifi_uart_write_frame(STATE_UPLOAD_CMD,send_len);

    return SUCCESS;
}

/**
 * @brief  mcu获取bool型下发dp�? * @param[in] {value} dp数据缓冲区地址
 * @param[in] {len} dp数据长度
 * @return 当前dp�? * @note   Null
 */
unsigned char mcu_get_dp_download_bool(const unsigned char value[],unsigned short len)
{
    return(value[0]);
}

/**
 * @brief  mcu获取enum型下发dp�? * @param[in] {value} dp数据缓冲区地址
 * @param[in] {len} dp数据长度
 * @return 当前dp�? * @note   Null
 */
unsigned char mcu_get_dp_download_enum(const unsigned char value[],unsigned short len)
{
    return(value[0]);
}

/**
 * @brief  mcu获取value型下发dp�? * @param[in] {value} dp数据缓冲区地址
 * @param[in] {len} dp数据长度
 * @return 当前dp�? * @note   Null
 */
unsigned long mcu_get_dp_download_value(const unsigned char value[],unsigned short len)
{
    return(byte_to_int(value));
}

/**
 * @brief  mcu获取float型下发dp�? * @param[in] {value} dp数据缓冲区地址
 * @param[in] {len} dp数据长度
 * @return 当前dp�? * @note   Null
 */
float mcu_get_dp_download_float(const unsigned char value[],unsigned short len)
{
    return(byte_to_float(value));
}

/**
 * @brief  mcu获取date型下发dp�? * @param[in] {value} dp数据缓冲区地址
 * @param[in] {len} dp数据长度
 * @return 当前dp�? * @note   Null
 */
unsigned long mcu_get_dp_download_date(const unsigned char value[],unsigned short len)
{
    return(byte_to_long(value));
}

