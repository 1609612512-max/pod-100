/**
 ******************************************************************************
 * @file    sc95f_USCI5.h
 * @author  SOC AE Team
 * @version V1.1.0
 * @date    2026-2-28
 * @brief   Header file of UASI5 module.
 *          -This document is for the SinOne SC95Fxx1x¡¢SC95Fxx2x series microcontrollers.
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
 *  COPYRIGHT 2025 SinOne Microelectronics
 */
/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef _sc95f_USCI5_H_
#define _sc95f_USCI5_H_
/* Includes ------------------------------------------------------------------*/
#include "sc95f.h"
/** @addtogroup sc95f_StdPeriph_Driver
 * @{
 */

/** @addtogroup USCI5
 * @{
 */

#define USCI5_UART_BaudRate_FsysDIV12 0X00 /*!< Only mode 0 is available, serial port operates at system clock divided by 12 */
#define USCI5_UART_BaudRate_FsysDIV4 0X01  /*!< Only mode 0 is available, serial port operates at system clock divided by 4 */
/** @defgroup USCI5_Enumerations USCI5 Enumerations
 * @{
 */
 /** @brief USCI5_CommunicationMode_TypeDef USCI5 Communication Mode
 * @{
 */
typedef enum
{
  USCI5_Mode_SPI = (uint8_t)0x01, /*!< SPI */
  USCI5_Mode_TWI = (uint8_t)0x02, /*!< TWI */
  USCI5_Mode_UART = (uint8_t)0x03 /*!< UART */
} USCI5_CommunicationMode_TypeDef;
/**
 * @}
 */

/** @brief USCI5_SPI_FirstBit_TypeDef SPI FirstBit
 * @{
 */
typedef enum
{
  USCI5_SPI_FIRSTBIT_MSB = (uint8_t)0x00, /*!< MSB first sent */
  USCI5_SPI_FIRSTBIT_LSB = (uint8_t)0x04  /*!< LSB first sent */
} USCI5_SPI_FirstBit_TypeDef;
/**
 * @}
 */

/** @brief USCI5_SPI_BaudRatePrescaler_TypeDef SPI BaudRate Prescaler
 * @{
 */
typedef enum
{
  USCI5_SPI_BAUDRATEPRESCALER_1 = (uint8_t)0x00,  /*!< SPI clock rate is system clock divided by 1 */
  USCI5_SPI_BAUDRATEPRESCALER_2 = (uint8_t)0x01,  /*!< SPI clock rate is system clock divided by 2 */
  USCI5_SPI_BAUDRATEPRESCALER_4 = (uint8_t)0x02,  /*!< SPI clock rate is system clock divided by 4 */
  USCI5_SPI_BAUDRATEPRESCALER_8 = (uint8_t)0x03,  /*!< SPI clock rate is system clock divided by 8 */
  USCI5_SPI_BAUDRATEPRESCALER_16 = (uint8_t)0x04, /*!< SPI clock rate is system clock divided by 16 */
  USCI5_SPI_BAUDRATEPRESCALER_32 = (uint8_t)0x05, /*!< SPI clock rate is system clock divided by 32 */
  USCI5_SPI_BAUDRATEPRESCALER_64 = (uint8_t)0x06, /*!< SPI clock rate is system clock divided by 64 */
  USCI5_SPI_BAUDRATEPRESCALER_128 = (uint8_t)0x07 /*!< SPI clock rate is system clock divided by 128 */
} USCI5_SPI_BaudRatePrescaler_TypeDef;
/**
 * @}
 */

/** @brief USCI5_SPI_Mode_TypeDef SPI Mode
 * @{
 */
typedef enum
{
  USCI5_SPI_MODE_MASTER = (uint8_t)0x20, /*!< SPI as master device */
  USCI5_SPI_MODE_SLAVE = (uint8_t)0x00    /*!< SPI as slave device */
} USCI5_SPI_Mode_TypeDef;
/**
 * @}
 */

/** @brief USCI5_SPI_ClockPolarity_TypeDef SPI Clock Polarity
 * @{
 */
typedef enum
{
  USCI5_SPI_CLOCKPOLARITY_LOW = (uint8_t)0x00, /*!< SCK is low in idle state */
  USCI5_SPI_CLOCKPOLARITY_HIGH = (uint8_t)0x10 /*!< SCK is high in idle state */
} USCI5_SPI_ClockPolarity_TypeDef;
/**
 * @}
 */

/** @brief USCI5_SPI_ClockPhase_TypeDef SPI Mode
 * @{
 */
typedef enum
{
  USCI5_SPI_CLOCKPHASE_1EDGE = (uint8_t)0x00, /*!< Data sampled on the first edge of SCK */
  USCI5_SPI_CLOCKPHASE_2EDGE = (uint8_t)0x08  /*!< Data sampled on the second edge of SCK */
} USCI5_SPI_ClockPhase_TypeDef;
/**
 * @}
 */

/** @brief SPI_TXE_INT_TypeDef SPI TXE_INT
 * @{
 */
typedef enum
{
  USCI5_SPI_TXE_DISINT = (uint8_t)0x00, /*!< Disable transmit interrupt when TBIE = 0 */
  USCI5_SPI_TXE_ENINT = (uint8_t)0x08    /*!< Enable transmit interrupt when TBIE = 1 */
} USCI5_SPI_TXE_INT_TypeDef;
/**
 * @}
 */

/** @brief USCI5_TransmissionMode_TypeDef UART Transmission Mode
 * @{
 */
typedef enum
{
  USCI5_SPI_DATA8 = (uint8_t)0x00, /*!< SPI 8-bit transmission mode */
  USCI5_SPI_DATA16 = (uint8_t)0x02 /*!< SPI 16-bit transmission mode */
} USCI5_TransmissionMode_TypeDef;
/**
 * @}
 */

/** @brief USCI5_TWI_MasterCommunicationRate_TypeDef TWI Communication Rate
 * @{
 */
typedef enum
{
  USCI5_TWI_1024 = (uint8_t)0x00, /*!< TWI communication rate is Fhrc/1024 */
  USCI5_TWI_512 = (uint8_t)0x01,  /*!< TWI communication rate is Fhrc/512 */
  USCI5_TWI_256 = (uint8_t)0x02,  /*!< TWI communication rate is Fhrc/256 */
  USCI5_TWI_128 = (uint8_t)0x03,  /*!< TWI communication rate is Fhrc/128 */
  USCI5_TWI_64 = (uint8_t)0x04,   /*!< TWI communication rate is Fhrc/64 */
  USCI5_TWI_32 = (uint8_t)0x05,   /*!< TWI communication rate is Fhrc/32 */
  USCI5_TWI_16 = (uint8_t)0x06,   /*!< TWI communication rate is Fhrc/16 */
} USCI5_TWI_MasterCommunicationRate_TypeDef;
/**
 * @}
 */

/** @brief USCI5_TWIState_TypeDef TWI State
 * @{
 */
typedef enum
{
  USCI5_TWI_SlaveIdle = 0x00,           /*!< The slave is in idle state */
  USCI5_TWI_SlaveReceivedaAddress = 0x01,
  USCI5_TWI_SlaveReceivedaData = 0x02,
  USCI5_TWI_SlaveSendData = 0x03,
  USCI5_TWI_SlaveReceivedaUACK = 0x04,
  USCI5_TWI_SlaveDisableACK = 0x05,
  USCI5_TWI_SlaveAddressError = 0x06,
  USCI5_TWI_MasterIdle = 0x00,          /*!< The master is in idle state */
  USCI5_TWI_MasterSendAddress = 0x01,
  USCI5_TWI_MasterSendData = 0x02,
  USCI5_TWI_MasterReceivedaData = 0x03,
  USCI5_TWI_MasterReceivedaUACK = 0x04,
} USCI5_TWIState_TypeDef;
/**
 * @}
 */

/** @brief USCI5_UART_Mode_TypeDef UART Mode
 * @{
 */
typedef enum
{
  USCI5_UART_Mode_8B = 0X00,  /*!< UART is set to 8-bit mode */
  USCI5_UART_Mode_10B = 0X40, /*!< UART is set to 10-bit mode */
  USCI5_UART_Mode_11B = 0XC0  /*!< UART is set to 11-bit mode */
} USCI5_UART_Mode_TypeDef;
/**
 * @}
 */

/** @brief USCI5_UART_RX_TypeDef UART RX
 * @{
 */
typedef enum
{
  USCI5_UART_RX_ENABLE = 0X10, /*!< UART allows reception */
  USCI5_UART_RX_DISABLE = 0X00 /*!< UART prohibits reception */
} USCI5_UART_RX_TypeDef;
/**
 * @}
 */

/** @brief USCI5_Flag_TypeDef Flag
 * @{
 */
typedef enum
{
  USCI5_SPI_FLAG_SPIF = (uint8_t)0x80, /*!< SPI data transfer flag SPIF */
  USCI5_SPI_FLAG_WCOL = (uint8_t)0x40, /*!< SPI write conflict flag WCOL */
  USCI5_SPI_FLAG_TXE = (uint8_t)0x08,  /*!< SPI transmit buffer empty flag TXE */
  USCI5_TWI_FLAG_TWIF = (uint8_t)0x40, /*!< TWI interrupt flag TWIF */
  USCI5_TWI_FLAG_GCA = (uint8_t)0x10,  /*!< TWI general address response flag GCA */
  USCI5_TWI_FLAG_MSTR = (uint8_t)0x20, /*!< TWI master/slave flag MSTR */
  USCI5_TWI_FLAG_TXRXnE = (uint8_t)0x80,
  USCI5_UART_FLAG_RI = (uint8_t)0x01, /*!< UART receive interrupt flag RI */
  USCI5_UART_FLAG_TI = (uint8_t)0x02, /*!< UART transmit interrupt flag TI */
} USCI5_Flag_TypeDef;
/**
 * @}
 */

/** @brief USCI5_TWI_RWType TWI RW
 * @{
 */
typedef enum
{
  USCI5_TWI_Write = 0x00, /*!< Write operation */
  USCI5_TWI_Read = 0x01,  /*!< Read operation */
} USCI5_TWI_RWType;
/**
 * @}
 */

typedef enum
{
  USCI5_STATE_READY = 0x00,    /*!< Ready flag */
  USCI5_STATE_BUSY = 0x01,     /*!< Busy flag */
  USCI5_STATE_ERROR = 0x02,    /*!< Error flag */
  USCI5_STATE_TIMEOUT = 0x03,  /*!< Timeout flag */
  USCI5_STATE_WAIT = 0x04,    /*!< Wait flag */
} USCI5_StatusTypeDef;
/**
 * @}
 */
/* End of enumerations -----------------------------------------------------*/

typedef struct __USCI5_HandleInfoDef
{
  union
  {
    uint8_t* Size_u8;              /*!< 8-bit data transmission buffer area */
    uint16_t* Size_u16;           /*!< 16-bit data transmission buffer area */
  }pTxBuffPtr;
  uint8_t TxXferSize;              /*!< Data transmission quantity */
	uint8_t TxXferCount;            /*!< Data transmission counter */
  union
  {
    uint8_t* Size_u8;              /*!< 8-bit data reception buffer area */
    uint16_t* Size_u16;           /*!< 16-bit data reception buffer area */
  }pRxBuffPtr;
  uint8_t RxXferSize;              /*!< Data reception quantity */
	uint8_t RxXferCount;              /*!< Data reception counter size */
  USCI5_StatusTypeDef TxState;      /*!< Transmission status */
  USCI5_StatusTypeDef RxState;      /*!< Reception status */
} USCI5_HandleInfoDef;

void USCI5_DeInit(void);
/********************************* SPI **************************************************/
void USCI5_SPI_Init(USCI5_SPI_FirstBit_TypeDef FirstBit,
                    USCI5_SPI_BaudRatePrescaler_TypeDef BaudRatePrescaler, USCI5_SPI_Mode_TypeDef Mode,
                    USCI5_SPI_ClockPolarity_TypeDef ClockPolarity, USCI5_SPI_ClockPhase_TypeDef ClockPhase,
                    USCI5_SPI_TXE_INT_TypeDef SPI_TXE_INT, USCI5_TransmissionMode_TypeDef TransmissionMode);
void USCI5_TransmissionMode(USCI5_TransmissionMode_TypeDef TransmissionMode);
void USCI5_SPI_Cmd(FunctionalState NewState);
void USCI5_SPI_SendData_8(uint8_t Data);
uint8_t USCI5_SPI_ReceiveData_8(void);
void USCI5_SPI_SendData_16(uint16_t Data);
uint16_t USCI5_SPI_ReceiveData_16(void);
StatusTypeDef USCI5_SPI_Receive(USCI5_HandleInfoDef* USCI5_HANDLE, uint8_t* pData, uint8_t Size, uint32_t Timeout);
StatusTypeDef USCI5_SPI_Transmit(USCI5_HandleInfoDef* USCI5_HANDLE, uint8_t* pData, uint8_t Size, uint32_t Timeout);
StatusTypeDef USCI5_SPI_TransmitReceive(USCI5_HandleInfoDef* USCI5_HANDLE, uint8_t* pTxData, uint8_t* pRxData, uint8_t Size, uint32_t Timeout);

StatusTypeDef USCI5_SPI_IRQHandler(USCI5_HandleInfoDef* USCI5_HANDLE);
StatusTypeDef USCI5_SPI_Receive_IT(USCI5_HandleInfoDef* USCI5_HANDLE, uint8_t* pData, uint8_t Size);
StatusTypeDef USCI5_SPI_Transmit_IT(USCI5_HandleInfoDef* USCI5_HANDLE, uint8_t* pData, uint8_t Size);
StatusTypeDef USCI5_SPI_TransmitReceive_IT(USCI5_HandleInfoDef* USCI5_HANDLE, uint8_t* pTxData, uint8_t* pRxData, uint8_t Size);

/********************************* TWI **************************************************/
void USCI5_TWI_Slave_Init(uint8_t TWI_Address);
void USCI5_TWI_MasterCommunicationRate(USCI5_TWI_MasterCommunicationRate_TypeDef
                                       TWI_MasterCommunicationRate);
void USCI5_TWI_Start(void);
void USCI5_TWI_MasterModeStop(void);
void USCI5_TWI_SlaveClockExtension(FunctionalState NewState);
void USCI5_TWI_AcknowledgeConfig(FunctionalState NewState);
void USCI5_TWI_GeneralCallCmd(FunctionalState NewState);
FlagStatus USCI5_GetTWIStatus(USCI5_TWIState_TypeDef USCI5_TWIState);
void USCI5_TWI_Cmd(FunctionalState NewState);
void USCI5_TWI_SendAddr(uint8_t Addr, USCI5_TWI_RWType RW);
void USCI5_TWI_SendData(uint8_t Data);
uint8_t USCI5_TWI_ReceiveData(void);

StatusTypeDef USCI5_TWI_Master_Transmit(USCI5_HandleInfoDef* USCI5_HANDLE, uint8_t slaveAddr, uint8_t* pData, uint8_t Size, uint32_t Timeout);
StatusTypeDef USCI5_TWI_Slave_Transmit(USCI5_HandleInfoDef* USCI5_HANDLE, uint8_t* pData, uint8_t Size, uint32_t Timeout);

StatusTypeDef USCI5_TWI_Master_Transmit_IT(USCI5_HandleInfoDef* USCI5_HANDLE, uint8_t slaveAddr, uint8_t* pData, uint8_t Size);
StatusTypeDef USCI5_TWI_Master_Transmit_IRQHandler(USCI5_HandleInfoDef* USCI5_HANDLE);

StatusTypeDef USCI5_TWI_Slave_Transmit_IT(USCI5_HandleInfoDef* USCI5_HANDLE, uint8_t* pData, uint8_t Size);
StatusTypeDef USCI5_TWI_Slave_Transmit_IRQHandler(USCI5_HandleInfoDef* USCI5_HANDLE);

StatusTypeDef USCI5_TWI_Master_Receive(USCI5_HandleInfoDef* USCI5_HANDLE, uint8_t slaveAddr, uint8_t* pData, uint8_t Size, uint32_t Timeout);
StatusTypeDef USCI5_TWI_Slave_Receive(USCI5_HandleInfoDef* USCI5_HANDLE, uint8_t* pData, uint8_t Size, uint32_t Timeout);

StatusTypeDef USCI5_TWI_Master_Receive_IT(USCI5_HandleInfoDef* USCI5_HANDLE, uint8_t slaveAddr, uint8_t* pData, uint8_t Size);
StatusTypeDef USCI5_TWI_Master_Receive_IRQHandler(USCI5_HandleInfoDef* USCI5_HANDLE);

StatusTypeDef USCI5_TWI_Slave_Receive_IT(USCI5_HandleInfoDef* USCI5_HANDLE, uint8_t* pData, uint8_t Size);
StatusTypeDef USCI5_TWI_Slave_Receive_IRQHandler(USCI5_HandleInfoDef* USCI5_HANDLE);

/********************************* UART **************************************************/
void USCI5_UART_Init(uint32_t UART1Fsys, uint32_t BaudRate, USCI5_UART_Mode_TypeDef Mode,
                     USCI5_UART_RX_TypeDef RxMode);
void USCI5_UART_SendData8(uint8_t Data);
uint8_t USCI5_UART_ReceiveData8(void);
void USCI5_UART_SendData9(uint16_t Data);
uint16_t USCI5_UART_ReceiveData9(void);
uint16_t USCI5_UART_ReceiveData9(void);

StatusTypeDef USCI5_UART_Transmit(USCI5_HandleInfoDef* USCI5_HANDLE, uint8_t* pData, uint8_t Size, uint32_t Timeout);
StatusTypeDef USCI5_UART_Transmit_IT(USCI5_HandleInfoDef* USCI5_HANDLE, uint8_t* pData, uint8_t Size);
StatusTypeDef USCI5_UART_Transmit_IRQHandler(USCI5_HandleInfoDef* USCI5_HANDLE);
StatusTypeDef USCI5_UART_Receive(USCI5_HandleInfoDef* USCI5_HANDLE, uint8_t* pData, uint8_t Size, uint32_t Timeout);
StatusTypeDef USCI5_UART_Receive_IT(USCI5_HandleInfoDef* USCI5_HANDLE, uint8_t* pData, uint8_t Size);
StatusTypeDef USCI5_UART_Receive_IRQHandler(USCI5_HandleInfoDef* USCI5_HANDLE);

/********************************* Interrupt **************************************************/
void USCI5_ITConfig(FunctionalState NewState, PriorityStatus Priority);
FlagStatus USCI5_GetFlagStatus(USCI5_Flag_TypeDef USCI5_FLAG);
void USCI5_ClearFlag(USCI5_Flag_TypeDef USCI5_FLAG);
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



