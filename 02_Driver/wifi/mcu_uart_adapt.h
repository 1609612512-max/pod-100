#ifndef __MCU_UART_ADAPT_H_
#define __MCU_UART_ADAPT_H_


#include "cloud_config.h"

#define MCU_UART_EXTERN   extern

#define         HEAD_FIRST                      0
#define         HEAD_SECOND                     1
#define         FRAME_TYPE                      2
#define         LENGTH_HIGH                     3
#define         LENGTH_LOW                      4
#define         DATA_START                      5

//=============================================================================
#define PROTOCOL_HEAD           0x06                                            //6-byte header
#define FRAME_FIRST             0x55                                            //帧头第一字节
#define FRAME_SECOND            0xaa                                            //帧头第二字节
//=============================================================================

//=============================================================================
//Data frame type

#define         HEAT_BEAT_CMD                   0x00                            //心跳包
#define         PRODUCT_INFO_CMD                0x01                            //产品信息
#define         WIFI_STATE_CMD                  0x02                            //wifi工作状态
#define         WIFI_RESET_CMD                  0x03                            //重置wifi
#define         DATA_QUERT_CMD                  0x04                            //命令下发
#define         STATE_UPLOAD_CMD                0x05                            //状态上报
#define         STATE_QUERY_CMD                 0x06                            //状态查询
#define         GET_WIFI_STATUS_CMD             0x07                            //获取当前wifi联网状态
#define         UPDATE_START_CMD                0x08                            //升级开始
#define         UPDATE_TRANS_CMD                0x09                            //升级传输
#define         GET_ONLINE_TIME_CMD             0x0a                            //获取系统时间(格林威治时间)
#define         WIFI_TEST_CMD                   0x0b                            //wifi功能测试
#define         GET_LOCAL_TIME_CMD              0x0c                            //获取本地时间
#define         WIFI_CONNECT_TEST_CMD           0x0d                            //wifi功能测试(连接指定路由)
#define         GET_MAC_CMD                     0x0e                            //获取模块mac
#define         GET_RSSI_CMD                    0x0f                            //获取当前 Wi-Fi 信号强度
#define         QUEST_BPS_CMD                   0x10                           	//模组波特率确认
#define         RESET_WIFI_CMD                  0x12
//=============================================================================


MCU_UART_EXTERN volatile unsigned char wifi_data_process_buf[PROTOCOL_HEAD + WIFI_DATA_PROCESS_LMT];     //串口数据处理缓存
MCU_UART_EXTERN volatile unsigned char wifi_uart_rx_buf[PROTOCOL_HEAD + WIFI_UART_RECV_BUF_LMT];         //串口接收缓存
MCU_UART_EXTERN volatile unsigned char wifi_uart_tx_buf[PROTOCOL_HEAD + WIFIR_UART_SEND_BUF_LMT];        //串口发送缓存
//
MCU_UART_EXTERN volatile unsigned char *rx_buf_in;
MCU_UART_EXTERN volatile unsigned char *rx_buf_out;

MCU_UART_EXTERN volatile unsigned char stop_update_flag;                                                 //ENABLE:停止一切数据上传  DISABLE:恢复一切数据上传


/**
 * @brief  写wifi_uart字节
 * @param[in] {dest} 缓存区其实地址
 * @param[in] {byte} 写入字节值
 * @return 写入完成后的总长度
 */
unsigned short set_wifi_uart_byte(unsigned short dest, unsigned char byte);

/**
 * @brief  写wifi_uart_buffer
 * @param[in] {dest} 目标地址
 * @param[in] {src} 源地址
 * @param[in] {len} 数据长度
 * @return 写入结束的缓存地址
 */
unsigned short set_wifi_uart_buffer(unsigned short dest, const unsigned char *src, unsigned short len);

/**
 * @brief  计算校验和
 * @param[in] {pack} 数据源指针
 * @param[in] {pack_len} 计算校验和长度
 * @return 校验和
 */
unsigned char get_check_sum(unsigned char *pack, unsigned short pack_len);

/**
 * @brief  向wifi串口发送一帧数据
 * @param[in] {fr_type} 帧类型
 * @param[in] {fr_ver} 帧版本
 * @param[in] {len} 数据长度
 * @return Null
 */
void wifi_uart_write_frame(unsigned char fr_type, unsigned short len);
/**
 * @brief  判断串口接收缓存中是否有数据
 * @param  Null
 * @return 是否有数据
 */
unsigned char with_data_rxbuff(void);

/**
 * @brief  读取队列1字节数据
 * @param  Null
 * @return Read the data
 */
unsigned char take_byte_rxbuff(void);

/**
 * @brief  串口发送数据
 * @param[in] {value} 串口要发送的1字节数据
 * @return Null
 */
void uart_transmit_output(unsigned char value);

/**
 * @brief  串口接收数据暂存处理
 * @param[in] {value} 串口收到的1字节数据
 * @return Null
 * @note   在MCU串口处理函数中调用该函数,并将接收到的数据作为参数传入
 */
void uart_receive_input(unsigned char value);

/**
 * @brief  串口接收多个字节数据暂存处理
 * @param[in] {value} 串口要接收的数据的源地址
 * @param[in] {data_len} 串口要接收的数据的数据长度
 * @return Null
 * @note   如需要支持一次多字节缓存，可调用该函数
 */
void uart_receive_buff_input(unsigned char value[], unsigned short data_len);

/**
 * @brief  wifi串口数据处理服务
 * @param  Null
 * @return Null
 * @note   在MCU主函数while循环中调用该函数
 */
void wifi_uart_service(void);

/**
 * @brief  协议串口初始化函数
 * @param  Null
 * @return Null
 * @note   在MCU初始化代码中调用该函数
 */
void wifi_protocol_init(void);

#endif
