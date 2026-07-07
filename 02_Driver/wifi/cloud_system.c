#include "system_api.h"
#include "cloud_protocol.h"



volatile unsigned char reset_wifi_flag;
volatile unsigned char wifi_work_state;
volatile unsigned int  g_frame_count = 0;
volatile unsigned char g_last_cmd = 0xFF;       /* debug: last command received */

extern const DOWNLOAD_CMD_S download_cmd[];

/**
 * @brief  心跳包检测
 * @param  Null
 * @return Null
 */
static void heat_beat_check(void)
{
    unsigned char length = 0;
    static unsigned char mcu_reset_state = 0;

    if(mcu_reset_state < 5)          /* 仅首次=冷启动, 协议要求只一次 */
    {
        length = set_wifi_uart_byte(length, FALSE);
        mcu_reset_state++;
    }
    else
    {
        length = set_wifi_uart_byte(length, TRUE);
    }

    wifi_uart_write_frame(HEAT_BEAT_CMD, length);
}

/**
 * @brief  产品信息上传
 * @param  Null
 * @return Null
 */
void product_info_update(void)
{
    unsigned char length = 0;
    unsigned char buf_data[10] = {0};

    length = set_wifi_uart_buffer(length,(unsigned char *)"{\"p\":\"", my_strlen((unsigned char *)"{\"p\":\""));
    length = set_wifi_uart_buffer(length,(unsigned char *)PRODUCT_KEY,my_strlen((unsigned char *)PRODUCT_KEY));
    length = set_wifi_uart_buffer(length,(unsigned char *)"\",\"v\":\"", my_strlen((unsigned char *)"\",\"v\":\""));
    length = set_wifi_uart_buffer(length,(unsigned char *)MCU_VER,my_strlen((unsigned char *)MCU_VER));
    length = set_wifi_uart_buffer(length,(unsigned char *)"\",\"h\":\"", my_strlen((unsigned char *)"\",\"h\":\""));
    length = set_wifi_uart_buffer(length,(unsigned char *)WIFI_HOTSPOT,my_strlen((unsigned char *)WIFI_HOTSPOT));

    length = set_wifi_uart_buffer(length,(unsigned char *)"\",\"b\":\"", my_strlen((unsigned char *)"\",\"b\":\""));
    length = set_wifi_uart_buffer(length,(unsigned char *)BRAND_NAME,my_strlen((unsigned char *)BRAND_NAME));

    length = set_wifi_uart_buffer(length,(unsigned char *)"\",\"t\":", my_strlen((unsigned char *)"\",\"t\":"));
    length = set_wifi_uart_buffer(length,(unsigned char *)PRODUCT_TYPE, my_strlen((unsigned char *)PRODUCT_TYPE));



    /* Manual JSON: ,"c":0 (COUNTRY=0=China) — replaces sprintf for C51 */
    buf_data[0] = ','; buf_data[1] = '"'; buf_data[2] = 'c';
    buf_data[3] = '"'; buf_data[4] = ':'; buf_data[5] = '0';   /* COUNTRY=0 (CN) */
    length = set_wifi_uart_buffer(length, buf_data, 6);

    length = set_wifi_uart_buffer(length, (unsigned char *)"}", my_strlen((unsigned char *)"}"));

    wifi_uart_write_frame(PRODUCT_INFO_CMD, length);
}

/**
 * @brief  MCU获取复位wifi成功标志
 * @param  Null
 * @return 复位标志
 * -           0(RESET_WIFI_ERROR):失败
 * -           1(RESET_WIFI_SUCCESS):成功
 * @note   1:MCU主动调用mcu_reset_wifi()后调用该函数获取复位状态
 *         2:如果为模块自处理模式,MCU无须调用该函数
 */
unsigned char mcu_get_reset_wifi_flag(void)
{
    return reset_wifi_flag;
}

/**
 * @brief  MCU主动重置wifi工作模式
 * @param  Null
 * @return Null
 * @note   1:MCU主动调用,通过mcu_get_reset_wifi_flag()函数获取重置wifi是否成功
 *         2:如果为模块自处理模式,MCU无须调用该函数
 */
void mcu_reset_wifi(void)
{
    reset_wifi_flag = RESET_WIFI_ERROR;

    wifi_uart_write_frame(WIFI_RESET_CMD, 0);
}

/**
 * @brief  MCU主动获取当前wifi工作状态
 * @param  Null
 * @return wifi work state
 * -          SMART_CONFIG_STATE: smartconfig配置状态
 * -          AP_STATE: AP配置状态
 * -          WIFI_NOT_CONNECTED: WIFI配置成功但未连上路由器
 * -          WIFI_CONNECTED: WIFI配置成功且连上路由器
 * -          WIFI_CONN_CLOUD: WIFI已经连接上云服务器
 * -          WIFI_LOW_POWER: WIFI处于低功耗模式
 * -          SMART_AND_AP_STATE: WIFI smartconfig&AP 模式
 * @note   如果为模块自处理模式,MCU无须调用该函数
 */
unsigned char mcu_get_wifi_work_state(void)
{
    return wifi_work_state;
}

#if (SUPPORT_GREEN_TIME==1)
/**
 * @brief  MCU获取格林时间
 * @param  Null
 * @return Null
 * @note   MCU需要自行调用该功能
 */
void mcu_get_green_time(void)
{
    wifi_uart_write_frame(GET_ONLINE_TIME_CMD, 0);
}
#endif

#if (SUPPORT_MCU_RTC_CHECK==1)
/**
 * @brief  MCU获取系统时间,用于校对本地时钟
 * @param  Null
 * @return Null
 * @note   MCU主动调用完成后在mcu_write_rtctime函数内校对rtc时钟
 */
void mcu_get_system_time(void)
{
    wifi_uart_write_frame(GET_LOCAL_TIME_CMD, 0);
}
#endif

#if (WIFI_TEST_ENABLE==1)
/**
 * @brief  mcu发起wifi功能测试
 * @param  Null
 * @return Null
 * @note   MCU需要自行调用该功能
 */
void mcu_start_wifitest(void)
{
    wifi_uart_write_frame(WIFI_TEST_CMD, 0);
}
#endif

#if (GET_WIFI_STATUS_ENABLE==1)
/**
 * @brief  获取当前wifi联网状态
 * @param  Null
 * @return Null
 * @note   MCU需要自行调用该功能
 */
void mcu_get_wifi_connect_status(void)
{
    /* 协议 §5.8: MCU发送 55 aa 07 00 01 04 cksum, SDK原版缺数据字节 */
    unsigned short send_len = 0;
    send_len = set_wifi_uart_byte(send_len, 0x04);
    wifi_uart_write_frame(GET_WIFI_STATUS_CMD, send_len);
}
#endif

#if (WIFI_CONNECT_TEST_ENABLE==1)
/**
 * @brief  mcu发起wifi功能测试(连接指定路由)
 * @param[in] {ssid_buf} 存放路由器名称字符串数据的地址(ssid长度最大支持32个字节)
 * @param[in] {passwd_buffer} 存放路由器名称字符串数据的地址(passwd长度最大支持64个字节)
 * @return Null
 * @note   MCU需要自行调用该功能
 */
void mcu_start_connect_wifitest(unsigned char *ssid_buf,unsigned char *passwd_buffer)
{
    unsigned short send_len = 0;

    if( my_strlen(ssid_buf) > 32 || my_strlen(passwd_buffer) > 64) {
        //printf("ssid_buf or passwd_buffer is too long!");
        return;
    }

    send_len = set_wifi_uart_buffer(send_len, (unsigned char *)"{\"ssid\":\"", my_strlen((unsigned char *)"{\"ssid\":\""));
    send_len = set_wifi_uart_buffer(send_len,ssid_buf,my_strlen(ssid_buf));
    send_len = set_wifi_uart_buffer(send_len, (unsigned char *)"\",\"password\":\"", my_strlen((unsigned char *)"\",\"password\":\""));
    send_len = set_wifi_uart_buffer(send_len,passwd_buffer,my_strlen(passwd_buffer));
    send_len = set_wifi_uart_buffer(send_len, (unsigned char *)"\"}", my_strlen((unsigned char *)"\"}"));

    wifi_uart_write_frame(WIFI_CONNECT_TEST_CMD, send_len);
}
#endif

#if (GET_MODULE_MAC_ENABLE==1)
/**
 * @brief  获取模块MAC
 * @param  Null
 * @return Null
 * @note   MCU需要自行调用该功能
 */
void mcu_get_module_mac(void)
{
    wifi_uart_write_frame(GET_MAC_CMD, 0);
}
#endif

#if (GET_MODULE_RSSI_ENABLE==1)
/**
 * @brief  获取模块rssi
 * @param  Null
 * @return Null
 * @note   MCU需要自行调用该功能
 */
void mcu_get_module_rssi(void)
{
    wifi_uart_write_frame(GET_RSSI_CMD, 0);
}
#endif


/**
 * @brief  获取制定DPID在数组中的序号
 * @param[in] {dpid} dpid
 * @return dp序号
 */
static unsigned char get_dowmload_dpid_index(unsigned char dpid)
{
    unsigned char index;
    unsigned char total = get_download_cmd_total();

    for(index = 0; index < total; index ++)
    {
        if(download_cmd[index].dp_id == dpid)
        {
            break;
        }
    }
    return index;
}

/**
 * @brief  下发数据处理
 * @param[in] {value} 下发数据源指针
 * @return 返回数据处理结果
 */
static unsigned char data_point_handle(const unsigned char value[])
{
    unsigned char dp_id,index;
    unsigned char dp_type;
    unsigned char ret;
    unsigned short dp_len;

    dp_id = value[0];
    dp_type = value[1];
    dp_len = value[2] * 0x100;
    dp_len += value[3];

    index = get_dowmload_dpid_index(dp_id);

    if(dp_type != download_cmd[index].dp_type)
    {
        //错误提示
        return FALSE;
    }
    else
    {
        ret = dp_download_handle(dp_id,value + 4,dp_len);
    }

    return ret;
}

/**
 * @brief  数据帧处理
 * @param[in] {offset} 数据起始位
 * @return Null
 */
void data_handle(unsigned short offset)
{
    #if (SUPPORT_MCU_FIRM_UPDATE==1)
        unsigned char *firmware_addr = NULL;
        static unsigned short firm_size;
        static unsigned long firm_length;
        static unsigned char firm_update_flag = 0;
        unsigned long dp_len;
        unsigned char firm_flag;
    #else
        unsigned short dp_len;
    #endif

    unsigned char ret;
    unsigned short i,total_len;
    unsigned char cmd_type = wifi_data_process_buf[offset + FRAME_TYPE];
    #if (GET_WIFI_STATUS_ENABLE==1)
    unsigned char result;
    #endif
    #if (WIFI_TEST_ENABLE==1)
        unsigned char rssi;
    #endif

    g_frame_count++;  /* debug */
    g_last_cmd = cmd_type;  /* debug: track last command */

    switch(cmd_type)
    {
        case HEAT_BEAT_CMD:                                     //心跳包
            heat_beat_check();
        break;

        case PRODUCT_INFO_CMD:                                  //产品信息
            product_info_update();
        break;

        case WIFI_STATE_CMD:                                    //wifi工作状态
            wifi_work_state = wifi_data_process_buf[offset + DATA_START];
            wifi_uart_write_frame(WIFI_STATE_CMD, 0);
        break;

        case WIFI_RESET_CMD:                                    //重置wifi(wifi返回成功)
            reset_wifi_flag = RESET_WIFI_SUCCESS;
        break;

        case DATA_QUERT_CMD:                                    //命令下发
            total_len = (wifi_data_process_buf[offset + LENGTH_HIGH] << 8) | wifi_data_process_buf[offset + LENGTH_LOW];

            for(i = 0;i < total_len;)
            {
                dp_len = wifi_data_process_buf[offset + DATA_START + i + 2] * 0x100;
                dp_len += wifi_data_process_buf[offset + DATA_START + i + 3];
                //
                ret = data_point_handle((unsigned char *)wifi_data_process_buf + offset + DATA_START + i);

                if(SUCCESS == ret)
                {
                    //成功提示
                }
                else
                {
                    //错误提示
                }
                i += (dp_len + 4);
            }
        break;

        case STATE_QUERY_CMD:                                   //状态查询
            all_data_update();
        break;

        #if (GET_WIFI_STATUS_ENABLE==1)
        case GET_WIFI_STATUS_CMD:                               //获取当前wifi联网状态
            result = wifi_data_process_buf[offset + DATA_START];
            get_wifi_status(result);
        break;
        #endif

        #if (SUPPORT_MCU_FIRM_UPDATE==1)
        case UPDATE_START_CMD:                                  //升级开始
            //获取升级包大小全局变量
            firm_flag = PACKAGE_SIZE;
            if(firm_flag == 0)
            {
                firm_size = 0;
            }
            else if(firm_flag == 1)
            {
                firm_size = 256;
            }
            else if(firm_flag == 2)
            {
                firm_size = 512;
            }
            else if(firm_flag == 4)
            {
                firm_size = 1024;
            }

            firm_length = wifi_data_process_buf[offset + DATA_START];
            firm_length <<= 8;
            firm_length |= wifi_data_process_buf[offset + DATA_START + 1];
            firm_length <<= 8;
            firm_length |= wifi_data_process_buf[offset + DATA_START + 2];
            firm_length <<= 8;
            firm_length |= wifi_data_process_buf[offset + DATA_START + 3];

            upgrade_package_choose(PACKAGE_SIZE);
            firm_update_flag = UPDATE_START_CMD;
        break;

        case UPDATE_TRANS_CMD:                                  //升级传输
            if(firm_update_flag == UPDATE_START_CMD)
            {
                //停止一切数据上报
                stop_update_flag = ENABLE;

                total_len = (wifi_data_process_buf[offset + LENGTH_HIGH] << 8) | wifi_data_process_buf[offset + LENGTH_LOW];

                dp_len = wifi_data_process_buf[offset + DATA_START];
                dp_len <<= 8;
                dp_len |= wifi_data_process_buf[offset + DATA_START + 1];
                dp_len <<= 8;
                dp_len |= wifi_data_process_buf[offset + DATA_START + 2];
                dp_len <<= 8;
                dp_len |= wifi_data_process_buf[offset + DATA_START + 3];

                firmware_addr = (unsigned char *)wifi_data_process_buf;
                firmware_addr += (offset + DATA_START + 4);

                if((total_len == 4) && (dp_len == firm_length))
                {
                    //最后一包
                    ret = mcu_firm_update_handle(firmware_addr,dp_len,0);
                    firm_update_flag = 0;
                }
                else if((total_len - 4) <= firm_size)
                {
                    ret = mcu_firm_update_handle(firmware_addr,dp_len,total_len - 4);
                }
                else
                {
                    firm_update_flag = 0;
                    ret = ERROR;
                }

                if(ret == SUCCESS)
                {
                    wifi_uart_write_frame(UPDATE_TRANS_CMD, 0);
                }

                //恢复一切数据上报
                stop_update_flag = DISABLE;
            }
        break;
        #endif

        #if (SUPPORT_GREEN_TIME==1)
        case GET_ONLINE_TIME_CMD:                               //获取格林时间
            mcu_get_greentime((unsigned char *)(wifi_data_process_buf + offset + DATA_START));
        break;
        #endif

        #if (SUPPORT_MCU_RTC_CHECK==1)
        case GET_LOCAL_TIME_CMD:                               //获取本地时间
            mcu_write_rtctime((unsigned char *)(wifi_data_process_buf + offset + DATA_START));
        break;
        #endif

        #if (WIFI_TEST_ENABLE==1)
        case WIFI_TEST_CMD:                                     //wifi功能测试（扫描指定路由）
            result = wifi_data_process_buf[offset + DATA_START];
            rssi = wifi_data_process_buf[offset + DATA_START + 1];
            wifi_test_result(result, rssi);
        break;
        #endif

        #if (WIFI_CONNECT_TEST_ENABLE==1)
        case WIFI_CONNECT_TEST_CMD:                             //wifi功能测试（连接指定路由）
            result = wifi_data_process_buf[offset + DATA_START];
            wifi_connect_test_result(result);
        break;
        #endif

        #if (GET_MODULE_MAC_ENABLE==1)
        case GET_MAC_CMD:                                       //获取模块mac
            mcu_get_mac((unsigned char *)(wifi_data_process_buf + offset + DATA_START));
        break;
        #endif
        #if (GET_MODULE_RSSI_ENABLE==1)
        case GET_RSSI_CMD:                                       //获取模块rssi
            mcu_get_rssi((unsigned char *)(wifi_data_process_buf + offset + DATA_START));
        break;
        #endif
        #if (SUPPORT_MCU_UART_115200_ENABLE==1)
        case QUEST_BPS_CMD:                             //模组波特率确认
            mcu_ack_uart_bps();
        break;
        #endif
        default:break;
    }
}

