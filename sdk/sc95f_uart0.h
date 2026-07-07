/**
 ******************************************************************************
 * @file    sc95f_uart0.h
 * @author  SOC AE Team
 * @version V1.1.0
 * @date    2026-2-28
 * @brief   Header file of UART0 module.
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
#ifndef _sc95f_UART0_H_
#define _sc95f_UART0_H_
/* Includes ------------------------------------------------------------------*/
#include "sc95f.h"
/** @addtogroup sc95f_StdPeriph_Driver
 * @{
 */

/** @addtogroup UART0
 * @{
 */
#if !defined (SC95R751)
#define UART0_BaudRate_FsysDIV12 0X00 /*!< Only mode 0 is available, the serial port operates at 1/12 of the system clock */
#define UART0_BaudRate_FsysDIV4 0X01  /*!< Only mode 0 is available, the serial port operates at 1/4 of the system clock */

/** @brief UART0_Clock_Typedef UART0 Clock
 * @{
 */
typedef enum
{
  UART0_CLOCK_TIMER1 = (uint8_t)0X00, /*!< TIMER1 is used as a baud rate generator */
  UART0_CLOCK_TIMER2 = (uint8_t)0X30  /*!< TIMER2 is used as a baud rate generator */
} UART0_Clock_Typedef;
/**
 * @}
 */

/** @brief UART0_Mode_Typedef UART0 Mode
 * @{
 */
typedef enum
{
  UART0_Mode_8B = 0X00,  /*!< UART operates in 8-bit half-duplex mode */
  UART0_Mode_10B = 0X40, /*!< UART operates in 10-bit full-duplex mode */
  UART0_Mode_11B = 0XC0  /*!< UART operates in 11-bit full-duplex mode */
} UART0_Mode_Typedef;
/**
 * @}
 */

/** @brief UART0_RX_Typedef UART0 RX
 * @{
 */
typedef enum
{
  UART0_RX_ENABLE = 0x10, /*!< Receiving data is allowed */
  UART0_RX_DISABLE = 0x00 /*!< Receiving data is not allowed */
} UART0_RX_Typedef;
/**
 * @}
 */

/** @brief UART0_Flag_Typedef UART0 Flag
 * @{
 */
typedef enum
{
  UART0_FLAG_RI = 0X01, /*!< Receive interrupt flag bit RI */
  UART0_FLAG_TI = 0X02  /*!< Transmit interrupt flag bit TI */
} UART0_Flag_Typedef;
/**
 * @}
 */

/** @brief UART0_StatusTypeDef UART0 Status
 * @{
 */
typedef enum
{
  UART0_STATE_READY = 0x00,   /*!< Ready flag */
  UART0_STATE_BUSY = 0x01,    /*!< BUSY flag */
  UART0_STATE_ERROR = 0x02,   /*!< ERROR flag */
  UART0_STATE_TIMEOUT = 0x03  /*!< TIMEOUT flag */
} UART0_StatusTypeDef;
/**
 * @}
 */

/** @brief UART0_HandleInfoDef UART0 Handle
 * @{
 */
typedef struct __UART0_HandleInfoDef
{
  union
  {
    uint8_t* Size_u8;             /*!< 8-bit data transmission buffer */
    uint16_t* Size_u16;           /*!< 16-bit data transmission buffer */
  } pTxBuffPtr;					  /*!< Pointer to the UART0 Tx transmission buffer */
  uint8_t TxXferSize;             /*!< Data transmission quantity size */
  uint8_t TxXferCount;            /*!< Data transmission counter */
  union
  {
    uint8_t* Size_u8;             /*!< 8-bit data reception buffer */
    uint16_t* Size_u16;           /*!< 16-bit data reception buffer */
  } pRxBuffPtr;					  /*!< Pointer to the UART0 Rx transmission buffer */
  uint8_t RxXferSize;             /*!< Data reception quantity */
  uint8_t RxXferCount;            /*!< Data reception counter size */
  UART0_StatusTypeDef TxState;    /*!< Transmission status */
  UART0_StatusTypeDef RxState;    /*!< Reception status */
} UART0_HandleInfoDef;
/**
 * @}
 */

/**
 * @}
 */
/* End of enumerations -----------------------------------------------------*/


/** @addtogroup BTM_Exported_Functions BTM Exported Functions
 * @{
 */

/*macro function********************************************************/
/**
 * @brief  Get the UART0 interrupt flag status
 * @param  UART0_Flag[in]:Selecting the interrupt flag bit
 *          - UART0_FLAG_RI:Receive interrupt flag bit RI
 *          - UART0_FLAG_TI:Transmit interrupt flag bit TI 
 * @retval UART0 Interrupt Flag Status.
 *              - RESET
 *              - SET
 */ 
#define UART0_GetFlagStatus(UART0_Flag) ((UART0_Flag == UART0_FLAG_TI) ? (TI):(RI))

/**
 * @brief  Clear the UART0 interrupt flag status
 * @param  UART0_Flag[in]:UART0
 *          - UART0_FLAG_RI:Receive interrupt flag bit RI
 *          - UART0_FLAG_TI:Transmit interrupt flag bit TI 
 * @retval None
 */
#define UART0_ClearFlag(UART0_Flag) CLEAR_BIT(SCON,UART0_Flag)

void UART0_DeInit(void);
void UART0_Init(uint32_t Uart0Fsys, uint32_t BaudRate, UART0_Mode_Typedef Mode,
                UART0_Clock_Typedef ClockMode, UART0_RX_Typedef RxMode);
/* UART0 Base functions ********************************************************/
void UART0_SendData8(uint8_t Data);
uint8_t UART0_ReceiveData8(void);
void UART0_SendData9(uint16_t Data);
uint16_t UART0_ReceiveData9(void);
StatusTypeDef UART0_Transmit(UART0_HandleInfoDef* UART_HANDLE, uint8_t* pData, uint8_t Size, uint32_t Timeout);
StatusTypeDef UART0_Transmit_IT(UART0_HandleInfoDef* UART_HANDLE, uint8_t* pData, uint8_t Size);
StatusTypeDef UART0_Transmit_IRQHandler(UART0_HandleInfoDef* UART_HANDLE);

StatusTypeDef UART0_Receive(UART0_HandleInfoDef* UART_HANDLE, uint8_t* pData, uint8_t Size, uint32_t Timeout);
StatusTypeDef UART0_Receive_IT(UART0_HandleInfoDef* UART_HANDLE, uint8_t* pData, uint8_t Size);
StatusTypeDef UART0_Receive_IRQHandler(UART0_HandleInfoDef* UART_HANDLE);
/* Interrupts and flags management functions  **********************************************/
void UART0_ITConfig(FunctionalState NewState, PriorityStatus Priority);
/**
 * @}
 */
/* End of UART0 Functions.	*/
#endif


#endif
/**
 * @}
 */

/**
 * @}
 */
/******************* (C) COPYRIGHT 2025 SinOne Microelectronics *****END OF FILE****/