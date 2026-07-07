/**
 ******************************************************************************
 * @file    sc95f_usci1.h
 * @author  SOC AE Team
 * @version V1.1.0
 * @date    2026-2-28
 * @brief   Header file of UASI1 module.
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
 *  COPYRIGHT 2025 SinOne Microelectronics
 */
/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef _sc95f_USCI1_H_
#define _sc95f_USCI1_H_
/* Includes ------------------------------------------------------------------*/
#include "sc95f.h"
/** @addtogroup sc95f_StdPeriph_Driver
 * @{
 */

/** @addtogroup USCI1
 * @{
 */

#define USCI1_UART_BaudRate_FsysDIV12 0X00 /*!< Only mode 0 is available, serial port operates at system clock divided by 12 */
#define USCI1_UART_BaudRate_FsysDIV4 0X01  /*!< Only mode 0 is available, serial port operates at system clock divided by 4 */
/** @defgroup USCI1_Enumerations USCI1 Enumerations
 * @{
 */
 /** @brief USCI1_CommunicationMode_TypeDef USCI1 Communication Mode
 * @{
 */
typedef enum
{
  USCI1_Mode_SPI = (uint8_t)0x01, /*!< SPI */
  USCI1_Mode_TWI = (uint8_t)0x02, /*!< TWI */
  USCI1_Mode_UART = (uint8_t)0x03 /*!< UART */
} USCI1_CommunicationMode_TypeDef;
/**
 * @}
 */

/** @brief USCI1_SPI_FirstBit_TypeDef SPI FirstBit
 * @{
 */
typedef enum
{
  USCI1_SPI_FIRSTBIT_MSB = (uint8_t)0x00, /*!< MSB first sent */
  USCI1_SPI_FIRSTBIT_LSB = (uint8_t)0x04  /*!< LSB first sent */
} USCI1_SPI_FirstBit_TypeDef;
/**
 * @}
 */

/** @brief USCI1_SPI_BaudRatePrescaler_TypeDef SPI BaudRate Prescaler
 * @{
 */
typedef enum
{
  USCI1_SPI_BAUDRATEPRESCALER_1 = (uint8_t)0x00,  /*!< SPI clock rate is system clock divided by 1 */
  USCI1_SPI_BAUDRATEPRESCALER_2 = (uint8_t)0x01,  /*!< SPI clock rate is system clock divided by 2 */
  USCI1_SPI_BAUDRATEPRESCALER_4 = (uint8_t)0x02,  /*!< SPI clock rate is system clock divided by 4 */
  USCI1_SPI_BAUDRATEPRESCALER_8 = (uint8_t)0x03,  /*!< SPI clock rate is system clock divided by 8 */
  USCI1_SPI_BAUDRATEPRESCALER_16 = (uint8_t)0x04, /*!< SPI clock rate is system clock divided by 16 */
  USCI1_SPI_BAUDRATEPRESCALER_32 = (uint8_t)0x05, /*!< SPI clock rate is system clock divided by 32 */
  USCI1_SPI_BAUDRATEPRESCALER_64 = (uint8_t)0x06, /*!< SPI clock rate is system clock divided by 64 */
  USCI1_SPI_BAUDRATEPRESCALER_128 = (uint8_t)0x07 /*!< SPI clock rate is system clock divided by 128 */
} USCI1_SPI_BaudRatePrescaler_TypeDef;
/**
 * @}
 */

/** @brief USCI1_SPI_Mode_TypeDef SPI Mode
 * @{
 */
typedef enum
{
  USCI1_SPI_MODE_MASTER = (uint8_t)0x20, /*!< SPI as master device */
  USCI1_SPI_MODE_SLAVE = (uint8_t)0x00   /*!< SPI as slave device */
} USCI1_SPI_Mode_TypeDef;
/**
 * @}
 */

/** @brief USCI1_SPI_ClockPolarity_TypeDef SPI Clock Polarity
 * @{
 */
typedef enum
{
  USCI1_SPI_CLOCKPOLARITY_LOW = (uint8_t)0x00, /*!< SCK is low in idle state */
  USCI1_SPI_CLOCKPOLARITY_HIGH = (uint8_t)0x10 /*!< SCK is high in idle state */
} USCI1_SPI_ClockPolarity_TypeDef;
/**
 * @}
 */

/** @brief USCI1_SPI_ClockPhase_TypeDef SPI Mode
 * @{
 */
typedef enum
{
  USCI1_SPI_CLOCKPHASE_1EDGE = (uint8_t)0x00, /*!< Data sampled on the first edge of SCK */
  USCI1_SPI_CLOCKPHASE_2EDGE = (uint8_t)0x08  /*!< Data sampled on the second edge of SCK */
} USCI1_SPI_ClockPhase_TypeDef;
/**
 * @}
 */

/** @brief SPI_TXE_INT_TypeDef SPI TXE_INT
 * @{
 */
typedef enum
{
  USCI1_SPI_TXE_DISINT = (uint8_t)0x00, /*!< Disable transmit interrupt when TBIE = 0 */
  USCI1_SPI_TXE_ENINT = (uint8_t)0x08   /*!< Enable transmit interrupt when TBIE = 1 */
} USCI1_SPI_TXE_INT_TypeDef;
/**
 * @}
 */

/** @brief USCI1_TransmissionMode_TypeDef UART Transmission Mode
 * @{
 */
typedef enum
{
  USCI1_SPI_DATA8 = (uint8_t)0x00, /*!< SPI 8-bit transmission mode */
  USCI1_SPI_DATA16 = (uint8_t)0x02 /*!< SPI 16-bit transmission mode */
} USCI1_TransmissionMode_TypeDef;
/**
 * @}
 */

/** @brief USCI1_TWI_MasterCommunicationRate_TypeDef TWI Communication Rate
 * @{
 */
typedef enum
{
  USCI1_TWI_1024 = (uint8_t)0x00, /*!< TWI communication rate is Fhrc/1024 */
  USCI1_TWI_512 = (uint8_t)0x01,  /*!< TWI communication rate is Fhrc/512 */
  USCI1_TWI_256 = (uint8_t)0x02,  /*!< TWI communication rate is Fhrc/256 */
  USCI1_TWI_128 = (uint8_t)0x03,  /*!< TWI communication rate is Fhrc/128 */
  USCI1_TWI_64 = (uint8_t)0x04,   /*!< TWI communication rate is Fhrc/64 */
  USCI1_TWI_32 = (uint8_t)0x05,   /*!< TWI communication rate is Fhrc/32 */
  USCI1_TWI_16 = (uint8_t)0x06,   /*!< TWI communication rate is Fhrc/16 */
} USCI1_TWI_MasterCommunicationRate_TypeDef;
/**
 * @}
 */

/** @brief USCI1_TWIState_TypeDef TWI State
 * @{
 */
typedef enum
{
  /* As slave */
  USCI1_TWI_SlaveIdle = 0x00,           /*!< The slave is in idle state */
  USCI1_TWI_SlaveReceivedaAddress = 0x01,
  USCI1_TWI_SlaveReceivedaData = 0x02,
  USCI1_TWI_SlaveSendData = 0x03,
  USCI1_TWI_SlaveReceivedaUACK = 0x04,
  USCI1_TWI_SlaveDisableACK = 0x05,
  USCI1_TWI_SlaveAddressError = 0x06,
  /* As master */
  USCI1_TWI_MasterIdle = 0x00,          /*!< The master is in idle state */
  USCI1_TWI_MasterSendAddress = 0x01,
  USCI1_TWI_MasterSendData = 0x02,
  USCI1_TWI_MasterReceivedaData = 0x03,
  USCI1_TWI_MasterReceivedaUACK = 0x04,
} USCI1_TWIState_TypeDef;
/**
 * @}
 */

/** @brief USCI1_UART_Mode_TypeDef UART Mode
 * @{
 */
typedef enum
{
  USCI1_UART_Mode_8B = 0X00,  /*!< UART is set to 8-bit mode */
  USCI1_UART_Mode_10B = 0X40, /*!< UART is set to 10-bit mode */
  USCI1_UART_Mode_11B = 0XC0  /*!< UART is set to 11-bit mode */
} USCI1_UART_Mode_TypeDef;
/**
 * @}
 */

/** @brief USCI1_UART_RX_TypeDef UART RX
 * @{
 */
typedef enum
{
  USCI1_UART_RX_ENABLE = 0X10, /*!< UART allows reception */
  USCI1_UART_RX_DISABLE = 0X00 /*!< UART prohibits reception */
} USCI1_UART_RX_TypeDef;
/**
 * @}
 */

/** @brief USCI1_Flag_TypeDef Flag
 * @{
 */
typedef enum
{
  USCI1_SPI_FLAG_SPIF = (uint8_t)0x80, /*!< SPI data transfer flag SPIF */
  USCI1_SPI_FLAG_WCOL = (uint8_t)0x40, /*!< SPI write conflict flag WCOL */
  USCI1_SPI_FLAG_TXE = (uint8_t)0x08,  /*!< SPI transmit buffer empty flag TXE */
  USCI1_TWI_FLAG_TWIF = (uint8_t)0x40, /*!< TWI interrupt flag TWIF */
  USCI1_TWI_FLAG_GCA = (uint8_t)0x10,  /*!< TWI general address response flag GCA */
  USCI1_TWI_FLAG_MSTR = (uint8_t)0x20, /*!< TWI master/slave flag MSTR */
  USCI1_TWI_FLAG_TXRXnE = (uint8_t)0x80,
  USCI1_UART_FLAG_RI = (uint8_t)0x01, /*!< UART receive interrupt flag RI */
  USCI1_UART_FLAG_TI = (uint8_t)0x02, /*!< UART transmit interrupt flag TI */
} USCI1_Flag_TypeDef;
/**
 * @}
 */

/** @brief USCI1_TWI_RWType TWI RW
 * @{
 */
typedef enum
{
  USCI1_TWI_Write = 0x00, /*!< Write operation */
  USCI1_TWI_Read = 0x01,  /*!< Read operation */
} USCI1_TWI_RWType;
/**
 * @}
 */


typedef enum
{
  USCI1_STATE_READY = 0x00,   /*!< Ready flag */
  USCI1_STATE_BUSY = 0x01,    /*!< Busy flag */
  USCI1_STATE_ERROR = 0x02,   /*!< Error flag */      
  USCI1_STATE_TIMEOUT = 0x03,  /*!< Timeout flag */
	USCI1_STATE_WAIT = 0x04,   /*!< Wait flag */  
} USCI1_StatusTypeDef;
/**
 * @}
 */
/* End of enumerations -----------------------------------------------------*/

typedef struct __USCI1_HandleInfoDef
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
  USCI1_StatusTypeDef TxState;      /*!< Transmission status */
  USCI1_StatusTypeDef RxState;      /*!< Reception status */
} USCI1_HandleInfoDef;


void USCI1_DeInit(void);

/********************************* SPI **************************************************/
void USCI1_SPI_Init(USCI1_SPI_FirstBit_TypeDef FirstBit,
                    USCI1_SPI_BaudRatePrescaler_TypeDef BaudRatePrescaler, USCI1_SPI_Mode_TypeDef Mode,
                    USCI1_SPI_ClockPolarity_TypeDef ClockPolarity, USCI1_SPI_ClockPhase_TypeDef ClockPhase,
                    USCI1_SPI_TXE_INT_TypeDef SPI_TXE_INT, USCI1_TransmissionMode_TypeDef TransmissionMode);
void USCI1_TransmissionMode(USCI1_TransmissionMode_TypeDef TransmissionMode);
void USCI1_SPI_Cmd(FunctionalState NewState);
void USCI1_SPI_SendData_8(uint8_t Data);
uint8_t USCI1_SPI_ReceiveData_8(void);
void USCI1_SPI_SendData_16(uint16_t Data);
uint16_t USCI1_SPI_ReceiveData_16(void);

StatusTypeDef USCI1_SPI_Receive(USCI1_HandleInfoDef* USCI1_HANDLE, uint8_t *pData, uint8_t Size, uint32_t Timeout);
StatusTypeDef USCI1_SPI_Transmit(USCI1_HandleInfoDef* USCI1_HANDLE, uint8_t *pData, uint8_t Size, uint32_t Timeout);
StatusTypeDef USCI1_SPI_TransmitReceive(USCI1_HandleInfoDef* USCI1_HANDLE, uint8_t* pTxData, uint8_t* pRxData, uint8_t Size, uint32_t Timeout);

StatusTypeDef USCI1_SPI_IRQHandler(USCI1_HandleInfoDef* USCI1_HANDLE);
StatusTypeDef USCI1_SPI_Receive_IT(USCI1_HandleInfoDef* USCI1_HANDLE, uint8_t *pData, uint8_t Size);
StatusTypeDef USCI1_SPI_Transmit_IT(USCI1_HandleInfoDef* USCI1_HANDLE, uint8_t *pData, uint8_t Size);
StatusTypeDef USCI1_SPI_TransmitReceive_IT(USCI1_HandleInfoDef* USCI1_HANDLE, uint8_t* pTxData, uint8_t* pRxData, uint8_t Size);

/********************************* TWI **************************************************/
void USCI1_TWI_Slave_Init(uint8_t TWI_Address);
void USCI1_TWI_MasterCommunicationRate(USCI1_TWI_MasterCommunicationRate_TypeDef
                                       TWI_MasterCommunicationRate);
void USCI1_TWI_Start(void);
void USCI1_TWI_MasterModeStop(void);
void USCI1_TWI_SendAddr(uint8_t Addr, USCI1_TWI_RWType RW);
void USCI1_TWI_SlaveClockExtension(FunctionalState NewState);
void USCI1_TWI_AcknowledgeConfig(FunctionalState NewState);
void USCI1_TWI_GeneralCallCmd(FunctionalState NewState);
FlagStatus USCI1_GetTWIStatus(USCI1_TWIState_TypeDef USCI1_TWIState);
void USCI1_TWI_Cmd(FunctionalState NewState);
void USCI1_TWI_SendData(uint8_t Data);
uint8_t USCI1_TWI_ReceiveData(void);
StatusTypeDef USCI1_TWI_Wait_TWIF(USCI1_HandleInfoDef* USCI1_HANDLE, uint32_t Timeout);

StatusTypeDef USCI1_TWI_Master_Transmit(USCI1_HandleInfoDef* USCI1_HANDLE, uint8_t slaveAddr, uint8_t* pData, uint8_t Size, uint32_t Timeout);
StatusTypeDef USCI1_TWI_Slave_Transmit(USCI1_HandleInfoDef* USCI1_HANDLE, uint8_t* pData, uint8_t Size, uint32_t Timeout);

StatusTypeDef USCI1_TWI_Master_Transmit_IT(USCI1_HandleInfoDef* USCI1_HANDLE, uint8_t slaveAddr, uint8_t* pData, uint8_t Size);
StatusTypeDef USCI1_TWI_Master_Transmit_IRQHandler(USCI1_HandleInfoDef* USCI1_HANDLE);

StatusTypeDef USCI1_TWI_Slave_Transmit_IT(USCI1_HandleInfoDef* USCI1_HANDLE, uint8_t* pData, uint8_t Size);
StatusTypeDef USCI1_TWI_Slave_Transmit_IRQHandler(USCI1_HandleInfoDef* USCI1_HANDLE);

StatusTypeDef USCI1_TWI_Master_Receive(USCI1_HandleInfoDef* USCI1_HANDLE, uint8_t slaveAddr, uint8_t* pData, uint8_t Size, uint32_t Timeout);
StatusTypeDef USCI1_TWI_Slave_Receive(USCI1_HandleInfoDef* USCI1_HANDLE, uint8_t* pData, uint8_t Size, uint32_t Timeout);

StatusTypeDef USCI1_TWI_Master_Receive_IT(USCI1_HandleInfoDef* USCI1_HANDLE, uint8_t slaveAddr, uint8_t* pData, uint8_t Size);
StatusTypeDef USCI1_TWI_Master_Receive_IRQHandler(USCI1_HandleInfoDef* USCI1_HANDLE);

StatusTypeDef USCI1_TWI_Slave_Receive_IT(USCI1_HandleInfoDef* USCI1_HANDLE, uint8_t* pData, uint8_t Size);
StatusTypeDef USCI1_TWI_Slave_Receive_IRQHandler(USCI1_HandleInfoDef* USCI1_HANDLE);

/********************************* UART **************************************************/
void USCI1_UART_Init(uint32_t UART1Fsys, uint32_t BaudRate, USCI1_UART_Mode_TypeDef Mode,
                     USCI1_UART_RX_TypeDef RxMode);
void USCI1_UART_SendData8(uint8_t Data);
uint8_t USCI1_UART_ReceiveData8(void);
void USCI1_UART_SendData9(uint16_t Data);
uint16_t USCI1_UART_ReceiveData9(void);

StatusTypeDef USCI1_UART_Transmit(USCI1_HandleInfoDef* USCI1_HANDLE, uint8_t *pData, uint8_t Size, uint32_t Timeout);
StatusTypeDef USCI1_UART_Transmit_IT(USCI1_HandleInfoDef *USCI1_HANDLE, uint8_t *pData, uint8_t Size);
StatusTypeDef USCI1_UART_Transmit_IRQHandler(USCI1_HandleInfoDef *USCI1_HANDLE);
StatusTypeDef USCI1_UART_Receive(USCI1_HandleInfoDef *USCI1_HANDLE, uint8_t *pData, uint8_t Size, uint32_t Timeout);
StatusTypeDef USCI1_UART_Receive_IT(USCI1_HandleInfoDef *USCI1_HANDLE, uint8_t *pData, uint8_t Size);
StatusTypeDef USCI1_UART_Receive_IRQHandler(USCI1_HandleInfoDef *USCI1_HANDLE);

/********************************* Interrupt **************************************************/
void USCI1_ITConfig(FunctionalState NewState, PriorityStatus Priority);
FlagStatus USCI1_GetFlagStatus(USCI1_Flag_TypeDef USCI1_FLAG);
void USCI1_ClearFlag(USCI1_Flag_TypeDef USCI1_FLAG);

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


