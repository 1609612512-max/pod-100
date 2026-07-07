/**
 ******************************************************************************
 * @file    sc95f_usci0.h
 * @author  SOC AE Team
 * @version V1.1.0
 * @date    2026-2-28
 * @brief   Header file of UASI0 module.
 *          -This document is for the SinOne 95F series microcontrollers.
 ******************************************************************************
 * @attention
 *
 *1.This software is supplied by SinOne Microelectronics Co.,Ltd. and is only 
 *intended for use with SinOne products. No other uses are authorized. This 
 *software is owned by SinOne Microelectronics Co.,Ltd. and is protected under 
 *all applicable laws, including copyright laws. 
 *2.The software which is for guidance only aims at providing customers with 
 *coding information regarding their products in order for them to save time. 
 *As a result, SinOne shall not be held liable for any direct, indirect or 
 *consequential damages with respect to any claims arising from the content of 
 *such software and/or the use made by customers of the coding information 
 *contained herein in connection with their products.
 *
 *  COPYRIGHT 2025 SinOne Microelectronicss
 */
/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef _sc95f_USCI0_H_
#define _sc95f_USCI0_H_
/* Includes ------------------------------------------------------------------*/
#include "sc95f.h"
/** @addtogroup sc95f_StdPeriph_Driver
 * @{
 */

/** @addtogroup USCI0
 * @{
 */
 
#define USCI0_UART_BaudRate_FsysDIV12 0X00 /*!<Only mode 0 is available,UART baud rate setting is equal to system clock divided by 12 */
#define USCI0_UART_BaudRate_FsysDIV4 0X01  /*!<Only mode 0 is available,UART baud rate setting is equal to system clock divided by 4 */

/** @defgroup USCI0_Enumerations USCI0 Enumerations
 * @{
 */
#if defined(SC95F8x2x) || defined(SC95F7x2x) || defined(SC95F8x3x) || defined(SC95F7x3x) || defined (SC95F8x6x) || defined (SC95F7x6x)\
	|| defined (SC95F8x1xB) || defined (SC95F7x1xB) || defined(SC95FS52x) || defined (SC95R602)  || defined (SC95R605)
/** @brief USCI0_CommunicationMode_TypeDef USCI0 Communication Mode
 * @{
 */
typedef enum
{
  USCI0_Mode_SC = (uint8_t)0x00,  /*!<SmartCard */
  USCI0_Mode_SPI = (uint8_t)0x01, /*!<SPI */
  USCI0_Mode_TWI = (uint8_t)0x02, /*!<TWI */
  USCI0_Mode_UART = (uint8_t)0x03 /*!<UART */
} USCI0_CommunicationMode_TypeDef;
#else
typedef enum
{
  USCI0_Mode_SPI = (uint8_t)0x01, /*!<SPI */
  USCI0_Mode_TWI = (uint8_t)0x02, /*!<TWI */
  USCI0_Mode_UART = (uint8_t)0x03 /*!<UART */
} USCI0_CommunicationMode_TypeDef;
#endif
/**
 * @}
 */

/** @brief USCI0_SPI_FirstBit_TypeDef SPI FirstBit
 * @{
 */
typedef enum
{
  USCI0_SPI_FIRSTBIT_MSB = (uint8_t)0x00, /*!<Data transmission starts with the MSB */
  USCI0_SPI_FIRSTBIT_LSB = (uint8_t)0x04  /*!<Data transmission starts with the LSB */
} USCI0_SPI_FirstBit_TypeDef;
/**
 * @}
 */

/** @brief USCI0_SPI_BaudRatePrescaler_TypeDef SPI BaudRate Prescaler
 * @{
 */
typedef enum
{
  USCI0_SPI_BAUDRATEPRESCALER_1 = (uint8_t)0x00,  /*!<The SPI baud rate prescaler is set to 1 */
  USCI0_SPI_BAUDRATEPRESCALER_2 = (uint8_t)0x01,  /*!<The SPI baud rate prescaler is set to 2 */
  USCI0_SPI_BAUDRATEPRESCALER_4 = (uint8_t)0x02,  /*!<The SPI baud rate prescaler is set to 4 */
  USCI0_SPI_BAUDRATEPRESCALER_8 = (uint8_t)0x03,  /*!<The SPI baud rate prescaler is set to 8 */
  USCI0_SPI_BAUDRATEPRESCALER_16 = (uint8_t)0x04, /*!<The SPI baud rate prescaler is set to 16 */
  USCI0_SPI_BAUDRATEPRESCALER_32 = (uint8_t)0x05, /*!<The SPI baud rate prescaler is set to 32 */
  USCI0_SPI_BAUDRATEPRESCALER_64 = (uint8_t)0x06, /*!<The SPI baud rate prescaler is set to 64 */
  USCI0_SPI_BAUDRATEPRESCALER_128 = (uint8_t)0x07 /*!<The SPI baud rate prescaler is set to 128 */
} USCI0_SPI_BaudRatePrescaler_TypeDef;
/**
 * @}
 */

/** @brief USCI0_SPI_Mode_TypeDef SPI Mode
 * @{
 */
typedef enum
{
  USCI0_SPI_MODE_MASTER = (uint8_t)0x20, /*!<SPI master mode */
  USCI0_SPI_MODE_SLAVE = (uint8_t)0x00   /*!<SPI slave mode */
} USCI0_SPI_Mode_TypeDef;
/**
 * @}
 */

/** @brief USCI0_SPI_ClockPolarity_TypeDef SPI Clock Polarity
 * @{
 */
typedef enum
{
  USCI0_SPI_CLOCKPOLARITY_LOW = (uint8_t)0x00, /*!<The clock polarity is low */
  USCI0_SPI_CLOCKPOLARITY_HIGH = (uint8_t)0x10 /*!<The clock polarity is high */
} USCI0_SPI_ClockPolarity_TypeDef;
/**
 * @}
 */

/** @brief USCI0_SPI_ClockPhase_TypeDef SPI Mode
 * @{
 */
typedef enum
{
  USCI0_SPI_CLOCKPHASE_1EDGE = (uint8_t)0x00, /*!<Data is sampled on the first edge */
  USCI0_SPI_CLOCKPHASE_2EDGE = (uint8_t)0x08  /*!<Data is sampled on the second edge */
} USCI0_SPI_ClockPhase_TypeDef;
/**
 * @}
 */

/** @brief SPI_TXE_INT_TypeDef SPI TXE_INT
 * @{
 */
typedef enum
{
  USCI0_SPI_TXE_DISINT = (uint8_t)0x00, /*!<when TBIE = 0 Disable transmit interrupt */
  USCI0_SPI_TXE_ENINT = (uint8_t)0x08   /*!<WHEN TBIE = 1Enable transmit interrupt */
} USCI0_SPI_TXE_INT_TypeDef;
/**
 * @}
 */

/** @brief USCI0_TransmissionMode_TypeDef UART Transmission Mode
 * @{
 */
typedef enum
{
  USCI0_SPI_DATA8 = (uint8_t)0x00, /*!<SPI 8-bit transmission mode */
  USCI0_SPI_DATA16 = (uint8_t)0x02 /*!<SPI 16-bit transmission mode */
} USCI0_TransmissionMode_TypeDef;
/**
 * @}
 */

/** @brief USCI0_TWI_MasterCommunicationRate_TypeDef TWI Communication Rate
 * @{
 */
typedef enum
{
  USCI0_TWI_1024 = (uint8_t)0x00, /*!<TWI master communication rate is Fhrc/1024 */
  USCI0_TWI_512 = (uint8_t)0x01,  /*!<TWI master communication rate is Fhrc/512 */
  USCI0_TWI_256 = (uint8_t)0x02,  /*!<TWI master communication rate is Fhrc/256 */
  USCI0_TWI_128 = (uint8_t)0x03,  /*!<TWI master communication rate is Fhrc/128 */
  USCI0_TWI_64 = (uint8_t)0x04,   /*!<TWI master communication rate is Fhrc/64 */
  USCI0_TWI_32 = (uint8_t)0x05,   /*!<TWI master communication rate is Fhrc/32 */
  USCI0_TWI_16 = (uint8_t)0x06,   /*!<TWI master communication rate is Fhrc/16 */
} USCI0_TWI_MasterCommunicationRate_TypeDef;
/**
 * @}
 */

/** @brief USCI0_TWIState_TypeDef TWI State
 * @{
 */
typedef enum
{
  /* Slave state */
  USCI0_TWI_SlaveIdle = 0x00,           /*!<Slave idle state */
  USCI0_TWI_SlaveReceivedaAddress = 0x01,
  USCI0_TWI_SlaveReceivedaData = 0x02,
  USCI0_TWI_SlaveSendData = 0x03,
  USCI0_TWI_SlaveReceivedaUACK = 0x04,
  USCI0_TWI_SlaveDisableACK = 0x05,
  USCI0_TWI_SlaveAddressError = 0x06,
  /* Master state */
  USCI0_TWI_MasterIdle = 0x00,          /*!<Master idle state */
  USCI0_TWI_MasterSendAddress = 0x01,
  USCI0_TWI_MasterSendData = 0x02,
  USCI0_TWI_MasterReceivedaData = 0x03,
  USCI0_TWI_MasterReceivedaUACK = 0x04,
} USCI0_TWIState_TypeDef;
/**
 * @}
 */

/** @brief USCI0_UART_Mode_TypeDef UART Mode
 * @{
 */
typedef enum
{
  USCI0_UART_Mode_8B = 0X00,  /*!<UART data format is 8-bit */
  USCI0_UART_Mode_10B = 0X40, /*!<UART data format is 10-bit */
  USCI0_UART_Mode_11B = 0XC0  /*!<UART data format is 11-bit */
} USCI0_UART_Mode_TypeDef;
/**
 * @}
 */

/** @brief USCI0_UART_RX_TypeDef UART RX
 * @{
 */
typedef enum
{
  USCI0_UART_RX_ENABLE = 0X10, /*!<UART receiver is enabled */
  USCI0_UART_RX_DISABLE = 0X00 /*!<UART receiver is disabled */
} USCI0_UART_RX_TypeDef;
/**
 * @}
 */

/** @brief USCI0_Flag_TypeDef Flag
 * @{
 */
typedef enum
{
  USCI0_SPI_FLAG_SPIF = (uint8_t)0x80, /*!<SPI transfer complete flag */
  USCI0_SPI_FLAG_WCOL = (uint8_t)0x40, /*!<SPI write collision flag */
  USCI0_SPI_FLAG_TXE = (uint8_t)0x08,  /*!<SPI transmit buffer empty flag */
  USCI0_TWI_FLAG_TWIF = (uint8_t)0x40, /*!<TWI transfer complete flag */
  USCI0_TWI_FLAG_GCA = (uint8_t)0x10,  /*!<TWI general call address flag */
  USCI0_TWI_FLAG_MSTR = (uint8_t)0x20, /*!<TWI Master/Slave flag  */
  USCI0_TWI_FLAG_TXRXnE = (uint8_t)0x80,
  USCI0_UART_FLAG_RI = (uint8_t)0x01, /*!<UART receive interrupt flag */
  USCI0_UART_FLAG_TI = (uint8_t)0x02, /*!<UART transmit interrupt flag */
} USCI0_Flag_TypeDef;
/**
 * @}
 */

/** @brief USCI0_TWI_RWType TWI RW
 * @{
 */
typedef enum
{
  USCI0_TWI_Write = 0x00, /*!<Write operation */
  USCI0_TWI_Read = 0x01,  /*!<Read operation */
} USCI0_TWI_RWType;
/**
 * @}
 */

typedef enum
{
  USCI0_STATE_READY = 0x00,   /*!<Ready state */
  USCI0_STATE_BUSY = 0x01,    /*!<Busy state */
  USCI0_STATE_ERROR = 0x02,   /*!<Error state */
  USCI0_STATE_TIMEOUT = 0x03,  /*!<Timeout state */
  USCI0_STATE_WAIT = 0x04,   /*!<Wait state */
} USCI0_StatusTypeDef;

typedef struct __USCI0_HandleInfoDef
{
  union
  {
    uint8_t* Size_u8;              /*!<8-bit data buffer pointer for transmission */
    uint16_t* Size_u16;           /*!<16-bit data buffer pointer for transmission */
  } pTxBuffPtr;
  uint8_t TxXferSize;              /*!<Transmission data size */
  uint8_t TxXferCount;            /*!<Transmission data counter */
  union
  {
    uint8_t* Size_u8;              /*!<8-bit data buffer pointer for reception */
    uint16_t* Size_u16;           /*!<16-bit data buffer pointer for reception */
  } pRxBuffPtr;
  uint8_t RxXferSize;              /*!<Reception data size */
  uint8_t RxXferCount;              /*!<Reception data counter size */
  USCI0_StatusTypeDef TxState;      /*!<Transmission state */
  USCI0_StatusTypeDef RxState;      /*!<Reception state */
} USCI0_HandleInfoDef;


#if defined(SC95F8x2x) || defined(SC95F7x2x) || defined(SC95FS52x)

typedef enum
{
  USCI0_SC_FLAG_TC = (uint8_t)0x40,    /*!<Transmission complete flag, Hardware sets to 1 upon transmission complete, software reset required */
  USCI0_SC_FLAG_RC = (uint8_t)0x20,    /*!<Reception complete flag, Hardware sets to 1 upon reception complete, software reset required */
  USCI0_SC_FLAG_WTRT = (uint8_t)0x10,  /*!<Wait to respond flag */
  USCI0_SC_FLAG_TBUSY = (uint8_t)0x08, /*!<Transmission busy flag */
  USCI0_SC_FLAG_RBUSY = (uint8_t)0x04, /*!<Reception busy flag */
  USCI0_SC_FLAG_WTER = (uint8_t)0x02,  /*!<Timeout wait flag */
  USCI0_SC_FLAG_FER = (uint8_t)0x01,   /*!<Frame error flag */
  USCI0_SC_FLAG_TPER = (uint8_t)0x88,  /*!<Transmission parity error flag */
  USCI0_SC_FLAG_RPER = (uint8_t)0x84,  /*!<Reception parity error flag */
  USCI0_SC_FLAG_ROVF = (uint8_t)0x81   /*!<Reception overflow flag */
} USCI0_SC_Flag_TypeDef;

typedef enum
{
  USCI0_SC_RECE = (uint8_t)0x00, /*!<Receive enabled, transmit disabled */
  USCI0_SC_SEND = (uint8_t)0x20, /*!<Transmit enabled, receive disabled */
} USCI0_SC_TREN_TypeDef;

typedef enum
{
  USCI0_SC_Cons_Forward = (uint8_t)0x00, /*!<Forward agreement method, logical level is consistent with the actual */
  USCI0_SC_Cons_Reverse = (uint8_t)0x04  /*!<Reverse agreement method, logical level is opposite to the actual */
} USCI0_SC_CONS_TypeDef;

typedef enum
{
  USCI0_SC_PRESSEL_FSYS_D2 = (uint8_t)0x00,  /*!<Baud rate setting is equal to system clock divided by 2 */
  USCI0_SC_PRESSEL_FSYS_D4 = (uint8_t)0x01,  /*!<Baud rate setting is equal to system clock divided by 4 */
  USCI0_SC_PRESSEL_FSYS_D6 = (uint8_t)0x02,  /*!<Baud rate setting is equal to system clock divided by 6 */
  USCI0_SC_PRESSEL_FSYS_D8 = (uint8_t)0x03,  /*!<Baud rate setting is equal to system clock divided by 8 */
  USCI0_SC_PRESSEL_FSYS_D10 = (uint8_t)0x04, /*!<Baud rate setting is equal to system clock divided by 10 */
  USCI0_SC_PRESSEL_FSYS_D12 = (uint8_t)0x05, /*!<Baud rate setting is equal to system clock divided by 12 */
  USCI0_SC_PRESSEL_FSYS_D14 = (uint8_t)0x06, /*!<Baud rate setting is equal to system clock divided by 14 */
  USCI0_SC_PRESSEL_FSYS_D16 = (uint8_t)0x07, /*!<Baud rate setting is equal to system clock divided by 16 */
  USCI0_SC_PRESSEL_FSYS_D18 = (uint8_t)0x08, /*!<Baud rate setting is equal to system clock divided by 18 */
  USCI0_SC_PRESSEL_FSYS_D20 = (uint8_t)0x09, /*!<Baud rate setting is equal to system clock divided by 20 */
  USCI0_SC_PRESSEL_FSYS_D22 = (uint8_t)0x0a, /*!<Baud rate setting is equal to system clock divided by 22 */
  USCI0_SC_PRESSEL_FSYS_D24 = (uint8_t)0x0b, /*!<Baud rate setting is equal to system clock divided by 24 */
  USCI0_SC_PRESSEL_FSYS_D26 = (uint8_t)0x0c, /*!<Baud rate setting is equal to system clock divided by 26 */
  USCI0_SC_PRESSEL_FSYS_D28 = (uint8_t)0x0d, /*!<Baud rate setting is equal to system clock divided by 28 */
  USCI0_SC_PRESSEL_FSYS_D30 = (uint8_t)0x0e, /*!<Baud rate setting is equal to system clock divided by 30 */
  USCI0_SC_PRESSEL_FSYS_D32 = (uint8_t)0x0f  /*!<Baud rate setting is equal to system clock divided by 32 */
} USCI0_SC_PresSel_TypeDef;

typedef enum
{
  USCI0_SC_ERS_2_ETU = 0x00,   /*!<Stop signal error rate is 2 ETU */
  USCI0_SC_ERS_1P5_ETU = 0x02, /*!<Stop signal error rate is 1.5 ETU */
  USCI0_SC_ERS_1_ETU = 0x03    /*!<Stop signal error rate is 1 ETU */
} USCI0_SC_ERS_TypeDef;

typedef enum
{
  USCI0_SC_NoCheck = 0x00,  /*!<No parity check */
  USCI0_SC_EvenCheck = 0x01 /*!<Even parity check */
} USCI0_SC_Check_TypeDef;

#endif
/**
 * @}
 */
/* End of enumerations -----------------------------------------------------*/



void USCI0_DeInit(void);

/********************************* SPI **************************************************/
void USCI0_SPI_Init(USCI0_SPI_FirstBit_TypeDef FirstBit,
                    USCI0_SPI_BaudRatePrescaler_TypeDef BaudRatePrescaler, USCI0_SPI_Mode_TypeDef Mode,
                    USCI0_SPI_ClockPolarity_TypeDef ClockPolarity, USCI0_SPI_ClockPhase_TypeDef ClockPhase,
                    USCI0_SPI_TXE_INT_TypeDef SPI_TXE_INT, USCI0_TransmissionMode_TypeDef TransmissionMode);
void USCI0_TransmissionMode(USCI0_TransmissionMode_TypeDef TransmissionMode);
void USCI0_SPI_Cmd(FunctionalState NewState);
void USCI0_SPI_SendData_8(uint8_t Data);
uint8_t USCI0_SPI_ReceiveData_8(void);
void USCI0_SPI_SendData_16(uint16_t Data);
uint16_t USCI0_SPI_ReceiveData_16(void);

StatusTypeDef USCI0_SPI_Receive(USCI0_HandleInfoDef* USCI0_HANDLE, uint8_t* pData, uint8_t Size, uint32_t Timeout);
StatusTypeDef USCI0_SPI_Transmit(USCI0_HandleInfoDef* USCI0_HANDLE, uint8_t* pData, uint8_t Size, uint32_t Timeout);
StatusTypeDef USCI0_SPI_TransmitReceive(USCI0_HandleInfoDef* USCI0_HANDLE, uint8_t* pTxData, uint8_t* pRxData, uint8_t Size, uint32_t Timeout);

StatusTypeDef USCI0_SPI_IRQHandler(USCI0_HandleInfoDef* USCI0_HANDLE);
StatusTypeDef USCI0_SPI_Receive_IT(USCI0_HandleInfoDef* USCI0_HANDLE, uint8_t* pData, uint8_t Size);
StatusTypeDef USCI0_SPI_Transmit_IT(USCI0_HandleInfoDef* USCI0_HANDLE, uint8_t* pData, uint8_t Size);
StatusTypeDef USCI0_SPI_TransmitReceive_IT(USCI0_HandleInfoDef* USCI0_HANDLE, uint8_t* pTxData, uint8_t* pRxData, uint8_t Size);

#if defined(SC95F8x2x) || defined(SC95F7x2x) || defined(SC95F8x3x) || defined(SC95F7x3x) || defined (SC95F8x6x) || defined (SC95F7x6x)\
	|| defined (SC95F8x1xB) || defined (SC95F7x1xB) || defined(SC95FS52x) || defined (SC95R602)  || defined (SC95R605)\
	|| defined(SC95F8x7x) || defined(SC95F7x7x)|| defined(SC95R503)|| defined(SC95R506)
uint8_t USCI0_SPI_WriteFIFO(uint16_t* sbuf, uint8_t length);
void USCI0_SPIFIFO_IRQHandler(USCI0_HandleInfoDef* USCI0_HANDLE);
USCI0_StatusTypeDef USCI0_SPI_Receive_FIFO(USCI0_HandleInfoDef* USCI0_HANDLE);
USCI0_StatusTypeDef USCI0_SPI_TransmitReceive_FIFO(USCI0_HandleInfoDef* USCI0_HANDLE);
#endif

/********************************* TWI **************************************************/
void USCI0_TWI_Slave_Init(uint8_t TWI_Address);
void USCI0_TWI_MasterCommunicationRate(USCI0_TWI_MasterCommunicationRate_TypeDef
                                       TWI_MasterCommunicationRate);
void USCI0_TWI_Start(void);
void USCI0_TWI_MasterModeStop(void);
void USCI0_TWI_SendAddr(uint8_t Addr, USCI0_TWI_RWType RW);
void USCI0_TWI_SlaveClockExtension(FunctionalState NewState);
void USCI0_TWI_AcknowledgeConfig(FunctionalState NewState);
void USCI0_TWI_GeneralCallCmd(FunctionalState NewState);
FlagStatus USCI0_GetTWIStatus(USCI0_TWIState_TypeDef USCI0_TWIState);
void USCI0_TWI_Cmd(FunctionalState NewState);
void USCI0_TWI_SendData(uint8_t Data);
uint8_t USCI0_TWI_ReceiveData(void);
StatusTypeDef USCI0_TWI_Wait_TWIF(USCI0_HandleInfoDef* USCI0_HANDLE, uint32_t Timeout);

StatusTypeDef USCI0_TWI_Master_Transmit(USCI0_HandleInfoDef* USCI0_HANDLE, uint8_t slaveAddr, uint8_t* pData, uint8_t Size, uint32_t Timeout);
StatusTypeDef USCI0_TWI_Slave_Transmit(USCI0_HandleInfoDef* USCI0_HANDLE, uint8_t* pData, uint8_t Size, uint32_t Timeout);

StatusTypeDef USCI0_TWI_Master_Transmit_IT(USCI0_HandleInfoDef* USCI0_HANDLE, uint8_t slaveAddr, uint8_t* pData, uint8_t Size);
StatusTypeDef USCI0_TWI_Master_Transmit_IRQHandler(USCI0_HandleInfoDef* USCI0_HANDLE);

StatusTypeDef USCI0_TWI_Slave_Transmit_IT(USCI0_HandleInfoDef* USCI0_HANDLE, uint8_t* pData, uint8_t Size);
StatusTypeDef USCI0_TWI_Slave_Transmit_IRQHandler(USCI0_HandleInfoDef* USCI0_HANDLE);

StatusTypeDef USCI0_TWI_Master_Receive(USCI0_HandleInfoDef* USCI0_HANDLE, uint8_t slaveAddr, uint8_t* pData, uint8_t Size, uint32_t Timeout);
StatusTypeDef USCI0_TWI_Slave_Receive(USCI0_HandleInfoDef* USCI0_HANDLE, uint8_t* pData, uint8_t Size, uint32_t Timeout);

StatusTypeDef USCI0_TWI_Master_Receive_IT(USCI0_HandleInfoDef* USCI0_HANDLE, uint8_t slaveAddr, uint8_t* pData, uint8_t Size);
StatusTypeDef USCI0_TWI_Master_Receive_IRQHandler(USCI0_HandleInfoDef* USCI0_HANDLE);

StatusTypeDef USCI0_TWI_Slave_Receive_IT(USCI0_HandleInfoDef* USCI0_HANDLE, uint8_t* pData, uint8_t Size);
StatusTypeDef USCI0_TWI_Slave_Receive_IRQHandler(USCI0_HandleInfoDef* USCI0_HANDLE);

/********************************* UART **************************************************/
void USCI0_UART_Init(uint32_t UART1Fsys, uint32_t BaudRate, USCI0_UART_Mode_TypeDef Mode,
                     USCI0_UART_RX_TypeDef RxMode);
void USCI0_UART_SendData8(uint8_t Data);
uint8_t USCI0_UART_ReceiveData8(void);
void USCI0_UART_SendData9(uint16_t Data);
uint16_t USCI0_UART_ReceiveData9(void);

StatusTypeDef USCI0_UART_Transmit(USCI0_HandleInfoDef* USCI0_HANDLE, uint8_t* pData, uint8_t Size, uint32_t Timeout);
StatusTypeDef USCI0_UART_Transmit_IT(USCI0_HandleInfoDef* USCI0_HANDLE, uint8_t* pData, uint8_t Size);
StatusTypeDef USCI0_UART_Transmit_IRQHandler(USCI0_HandleInfoDef* USCI0_HANDLE);
StatusTypeDef USCI0_UART_Receive(USCI0_HandleInfoDef* USCI0_HANDLE, uint8_t* pData, uint8_t Size, uint32_t Timeout);
StatusTypeDef USCI0_UART_Receive_IT(USCI0_HandleInfoDef* USCI0_HANDLE, uint8_t* pData, uint8_t Size);
StatusTypeDef USCI0_UART_Receive_IRQHandler(USCI0_HandleInfoDef* USCI0_HANDLE);

/********************************* Interrupt **************************************************/
void USCI0_ITConfig(FunctionalState NewState, PriorityStatus Priority);
FlagStatus USCI0_GetFlagStatus(USCI0_Flag_TypeDef USCI0_FLAG);
void USCI0_ClearFlag(USCI0_Flag_TypeDef USCI0_FLAG);

/********************************* SC **************************************************/
#if defined(SC95F8x2x) || defined(SC95F7x2x) || defined(SC95FS52x)
void USCI0_SC_Init(FunctionalState ClockEnable,
                   USCI0_SC_ERS_TypeDef ErrorSignal,
                   USCI0_SC_TREN_TypeDef TrenMode,
                   USCI0_SC_CONS_TypeDef ConsMode,
                   FunctionalState ReSend,
                   USCI0_SC_Check_TypeDef CheckType);
void USCI0_SC_EGT(uint8_t EgtCount);
void USCI0_SC_Cmd(FunctionalState NewState);
void USCI0_SC_ETU_SET(USCI0_SC_PresSel_TypeDef SC_PrescalerSelection, uint16_t EtuCk);
FlagStatus USCI0_SC_GetFlagStatus(USCI0_SC_Flag_TypeDef USCI0_SC_FLAG);
void USCI0_SC_SendData(uint8_t Data);
uint8_t USCI0_SC_ReceiveData(void);

#endif
/**
 * @}
 */
/* End of functions --------------------------------------------------*/
#endif
/**
 * @}
 */

/**
 * @}
 */
/******************* (C) COPYRIGHT 2025 SinOne Microelectronics *****END OF FILE****/




