/**
 ******************************************************************************
 * @file    sc95f_uart0.c
 * @author  SOC AE Team
 * @version V1.1.0
 * @date    2026-2-28
 * @brief   UART0 function module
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

/* Includes ------------------------------------------------------------------*/
#include "sc95f_uart0.h"

/** @addtogroup sc92f_StdPeriph_Driver
 * @{
 */

/** @defgroup UART0
 * @brief UART0 driver modules
 * @{
 */

/** @defgroup UART0_Functions
 * @{
 */
 
#if !defined (SC95R751)
/** @defgroup UART0_Group1 Configuration of the UART0 computation unit functions
 *  @brief   Configuration of the UART0 computation unit functions
 *
@verbatim
 ===============================================================================
                     ##### UART0 configuration functions #####
 ===============================================================================
@endverbatim
  * @{
  */
 
 /**
 * @brief  DeInitializes the UART0 peripheral 
 * @param  None
 * @retval None
 */ 
void UART0_DeInit(void)
{
  SCON = 0X00;
  SBUF = 0X00;
  PCON &= 0X7F;
  IE &= 0XEF;
  IP &= 0XEF;
}

/**
 * @brief  Initialize the UART0 peripheral registers.
 * @param  Uart0Fsys[in]:System Clock Frequency
 * @param  BaudRate[in]:Baud Rate
 * @param  Mode[in]: UART0 Working Mode
 *          - UART0_Mode_8B:UART Working Mode:8-bit Half-Duplex
 *          - UART0_Mode_10B:UART Working Mode:10-bit Full-Duplex
 *          - UART0_Mode_11B:UART Working Mode:11-bit Full-Duplex
 * @param  ClockMode[in]:Baud Rate Clock Source（TIMER1/TIMER2）
 *          - UART0_CLOCK_TIMER1:TIMER1 is used as a baud rate generator
 *          - UART0_CLOCK_TIMER2:TIMER2 is used as a baud rate generator
 * @param  RxMode[in]:Receive Enable Selection
 *          - UART0_RX_ENABLE:ENABLE Receiving Data
 *          - UART0_RX_DISABLE:DISABLE Receiving Data
 * @retval None
 */
void UART0_Init(uint32_t Uart0Fsys, uint32_t BaudRate, UART0_Mode_Typedef Mode,
				UART0_Clock_Typedef ClockMode, UART0_RX_Typedef RxMode)
{

  /* Set UART Working Mode, Set Receive Enable Bit */
  SCON = SCON & 0X2F | Mode | RxMode;
  /* UART Working Mode is Mode 0: 8-bit Half-Duplex Synchronous Communication Mode */
  if(Mode == UART0_Mode_8B)	
  {
	/* In Mode 0, the clock source is either the system clock or the system clock divided by 12 */
	if(BaudRate == UART0_BaudRate_FsysDIV12)
	{
	  SCON &= 0XDF;
	}
	else if(BaudRate == UART0_BaudRate_FsysDIV4)
	{
	  SCON |= 0X20;
	}
  }
  /* UART Working Mode is Mode 1 or Mode 3 */
  else
  {

	/* Use Timer 1 as a Baud Rate Generator */
	if(ClockMode == UART0_CLOCK_TIMER1)
	{
	  TH1 = (Uart0Fsys / BaudRate) / 256;
	  TL1 = (Uart0Fsys / BaudRate) % 256;
	  TR1 = 0;
	}
	/* Use Timer 2 as a Baud Rate Generator */
	else if(ClockMode == UART0_CLOCK_TIMER2)
	{
	  /* TIMx Register Group Points to Timer 2 */		
	  TXINX = 0X02;		
	  RCAPXH = (Uart0Fsys / BaudRate) / 256;
	  RCAPXL = (Uart0Fsys / BaudRate) % 256;
	  TRX = 1;
	}
	TXCON = (TXCON & 0xCF) | ClockMode; 
  }
}
/**
 * @}
 */
/* End of UART0_Group1.	*/

/** @defgroup UART0_Group2 Base functions
 *  @brief   UART0 functions
 *
@verbatim
 ===============================================================================
                     ##### Base functions #####
 ===============================================================================
@endverbatim
  * @{
  */


/**
 * @brief  UART0 Sends 8-bit Data
 * @param  Data[in]:UART0 Transmits 8-bit Data
 * @retval None
 */
void UART0_SendData8(uint8_t Data)
{
  SBUF = Data;
}

/**
 * @brief  Read the Value from SBUF
 * @param  None
 * @retval 8-bit Data Received by UART
 */
uint8_t UART0_ReceiveData8(void)
{
  return SBUF;
}

/**
 * @brief  UART0 Sends 9-bit Data
 * @param  Data[in]:UART0 Transmits 9-bit Data
 * @retval None
 */
void UART0_SendData9(uint16_t Data)
{
  uint8_t Data_9Bit;
  Data_9Bit = (Data >> 8);

  /* The 9th bit of data is placed in the 3rd bit of the SCON register */
  if(Data_9Bit)
  {
	SCON |= 0X08;
  }
  else
  {
	SCON &= 0XF7;
  }

  SBUF = (uint8_t)Data;
}

/**
 * @brief  Obtain the value from SBUF and the 9th bit's value
 * @param  None
 * @retval The value in SBUF and the value of the 9th bit
 */
uint16_t UART0_ReceiveData9(void)
{
  uint16_t Data9;
  /* The 9th bit of data is placed in the 3rd bit of the SCON register */
  Data9 = SBUF + (((uint16_t)(SCON & 0X04) & 0x00FF) << 6);
  SCON &= 0XFB;
  return Data9;
}

/**
 * @brief  UART0 Interrupt Initialization
 * @param  NewState[in]:new state of the TIMER4 interrupts.
 *                  - DISABLE:Function disable
 *                  - ENABLE:Function enable
 * @param  Priority[in]: Interrupt Priority Selection.
 *          - LOW:LOW
 *          - HIGH:HIGH
 * @retval None
 */ 
void UART0_ITConfig(FunctionalState NewState, PriorityStatus Priority)
{
  if(NewState == DISABLE)
  {
	EUART = 0;
  }
  else
  {
	EUART = 1;
  }

  /* Set UART Working Mode, Set Receive Enable Bit */
  if(Priority == LOW)
  {
	IPUART = 0;
  }
  else
  {
	IPUART = 1;
  }
}

/**
 * @brief  UART Sends a Large Amount of Data in Polling Mode
 * @param  UART_HANDLE[out]:Pointer to structure UART0_HandleInfoDef
 * @param  pData[out]:Storage Area for Received Data
 * @param  Size[in]:Amount of Data to be Received
 * @param  timeout[in]:Timeout Time Setting
 * @retval SSI state
 *          - Status_ERROR:ERROR
 *          - Status_OK:OK
 *          - Status_BUSY:BUSY
 *          - Status_TIMEOUT:TIMEOUT
 */
StatusTypeDef UART0_Transmit(UART0_HandleInfoDef* UART_HANDLE, uint8_t* pData, uint8_t Size, uint32_t Timeout)
{
  uint32_t TimeoutCnt;
  /* Check if a transmission process is ongoing */
  if(UART_HANDLE->TxState == UART0_STATE_READY)
  {
	/* The length of data to be sent must be greater than 0, otherwise an error status is returned */
	if(Size == 0U)
	{
	  return  Status_ERROR;
	}

	/* The transmission process is busy */
	UART_HANDLE->TxState = UART0_STATE_BUSY;	
	/* Clear the send flag before transmitting */
	TI = 0; 
	/* Pointer to the address of the data to be senty */
	UART_HANDLE->pTxBuffPtr.Size_u8 = pData;	
	/* Update the amount of data to be sent */
	UART_HANDLE->TxXferSize = Size;	
	/* Reset the send counter to zero */
	UART_HANDLE->TxXferCount = 0;

	/* Determine whether all data has been received */
    while(UART_HANDLE->TxXferCount < UART_HANDLE->TxXferSize)
    {
      if((((SCON & 0xC0))) == UART0_Mode_11B)
      {
        SCON &= ~0x08;
				/* Set the 9th bit parity bit */
        SCON |= (*(UART_HANDLE->pTxBuffPtr.Size_u16 + UART_HANDLE->TxXferCount) >> 5);
        SBUF = *(UART_HANDLE->pTxBuffPtr.Size_u16 + UART_HANDLE->TxXferCount);
      }
      else
      {
        SBUF = *(UART_HANDLE->pTxBuffPtr.Size_u8 + UART_HANDLE->TxXferCount);
      }
      /* Wait for the transmission to complete */
      while(!TI) 
      {
        if(TimeoutCnt++ > Timeout)
        {
	      /* WTransmission Timeout */
          UART_HANDLE->TxState = UART0_STATE_TIMEOUT;
          return Status_TIMEOUT;
        }
				/* Feed the watchdog to prevent an excessive wait time that could lead to a WDT reset */
        WDTCON |= 0x10;		
      }
			/* Clear the transmission interrupt flag by writing 1 or writing 0 to zero */	
      UART0_ClearFlag(UART0_FLAG_TI);
			TimeoutCnt = 0;
			/* Count of Data Sent */
			UART_HANDLE->TxXferCount ++;
	}

	if(UART_HANDLE->TxXferCount == UART_HANDLE->TxXferSize)
	{
	  /* Transmission Complete */
	  UART_HANDLE->TxState = UART0_STATE_READY;
	  return Status_OK;
	}
	else
	{
	  /* Transmission Error Occurred */
	  UART_HANDLE->TxState = UART0_STATE_ERROR;
	  return Status_ERROR;
	}
  }
  else
  {
		/* Return to Busy State */
		return Status_BUSY; 
  }
}

/**
 * @brief  When sending a large amount of data in UART interrupt mode, call this function first in the main function
 * @param  UART_HANDLE[out]:Pointer to structure UART0_HandleInfoDef
 * @param  pData[out]:Storage Area for Received Data
 * @param  Size[in]:Amount of Data to be Received
 * @param  timeout[in]:Timeout Time Setting
 * @retval Function Execution Status
 *          - Status_ERROR:ERROR
 *          - Status_OK:OK
 *          - Status_BUSY:BUSY
 *          - Status_TIMEOUT:TIMEOUT
 */
StatusTypeDef UART0_Transmit_IT(UART0_HandleInfoDef* UART_HANDLE, uint8_t* pData, uint8_t Size)
{
	/* Check if a Send Process is Ongoing */
	if (UART_HANDLE->TxState == UART0_STATE_READY)
	{
		/* If UART0 interrupt is not enabled or the send data size is 0, return error */
		if ((EUART == 0) || (Size == 0U))
		{
			return Status_ERROR;
		}
		/* The send process is busy */
		UART_HANDLE->TxState = UART0_STATE_BUSY;
		/* Clear the send flag before sending */	
		TI = 0; 
		/* Pointer to the address of the data to be sent */
		UART_HANDLE->pTxBuffPtr.Size_u8 = pData;
			/* Update the amount of data to be sent */		
		UART_HANDLE->TxXferSize = Size;	
			/* Reset the send counter to zero */			
		UART_HANDLE->TxXferCount = 0;			


	/* Send the first frame of data */
	if((SCON & 0xC0) == UART0_Mode_11B)
	{
	  /* Set the 9th bit parity bit */
	  SCON |= (*(UART_HANDLE->pTxBuffPtr.Size_u16 + UART_HANDLE->TxXferCount) >> 5) & 0x08;
	  SBUF = *(UART_HANDLE->pTxBuffPtr.Size_u16 + UART_HANDLE->TxXferCount);
	}
	else
	{
	  SBUF = *(UART_HANDLE->pTxBuffPtr.Size_u8 + UART_HANDLE->TxXferCount);
	}
	return Status_OK;
  }
  else
  {
	/* Return flag bit */
	return Status_BUSY;
  }
}

/**
 * @brief  In interrupt mode, when sending a large amount of UART data, call in the interrupt service function
 * @param  UART_HANDLE[out]:Pointer to structure UART0_HandleInfoDef
 * @retval Function Execution Status
 *          - Status_ERROR:ERROR
 *          - Status_OK:OK
 *          - Status_BUSY:BUSY
 *          - Status_TIMEOUT:TIMEOUT
 */
StatusTypeDef UART0_Transmit_IRQHandler(UART0_HandleInfoDef* UART_HANDLE)
{
	/* In the sending thread */
	if (UART_HANDLE->TxState == UART0_STATE_BUSY)
	{
		UART_HANDLE->TxXferCount++;
		/* Determine if the last transmission was the final one */
		if (UART_HANDLE->TxXferCount < UART_HANDLE->TxXferSize)
		{
			/* If the data to be sent is not 0, continue to send */
			if((SCON & 0xC0) == UART0_Mode_11B)
			{
				/* Set the 9th bit check bit */
				SCON |= (*(UART_HANDLE->pTxBuffPtr.Size_u16 + UART_HANDLE->TxXferCount) >> 5) & 0x08;
				SBUF = *(UART_HANDLE->pTxBuffPtr.Size_u16 + UART_HANDLE->TxXferCount);
			}
			else
			{
				SBUF = *(UART_HANDLE->pTxBuffPtr.Size_u8 + UART_HANDLE->TxXferCount);
			}
			return Status_BUSY;
		}
		else if (UART_HANDLE->TxXferCount == UART_HANDLE->TxXferSize)
		{
			/* Transmission Complete */
			UART_HANDLE->TxState = UART0_STATE_READY;
			return Status_OK;
		}
		else
		{
			/* Return error if the data amount to be sent is 0 and still trying to send data */
			UART_HANDLE->TxState = UART0_STATE_ERROR;
			return Status_ERROR;
		}
	}
	else
	{
		return Status_ERROR;
	}
}

/**
 * @brief  UART Receives a Large Amount of Data in Polling Mode
 * @param  UART_HANDLE[out]:Pointer to structure UART0_HandleInfoDef
 * @param  pData[out]:Storage Area for Received Data
 * @param  Size[in]:Amount of Data to be Received
 * @param  timeout[in]:Timeout Time Setting
 * @retval Function Execution Status
 *          - Status_ERROR:ERROR
 *          - Status_OK:OK
 *          - Status_BUSY:BUSY
 *          - Status_TIMEOUT:TIMEOUT
 */
StatusTypeDef UART0_Receive(UART0_HandleInfoDef* UART_HANDLE, uint8_t* pData, uint8_t Size, uint32_t Timeout)
{
  uint32_t TimeoutCnt = 0;
  /* Check if the receive process is running */
  if(UART_HANDLE->RxState == UART0_STATE_READY)
  {
    /* Check the size of the received data and whether the receive enable is activated. */
    if((Size == 0U) || ((SCON & 0x10) != UART0_RX_ENABLE))
    {
      return  Status_ERROR;
    }
		/* Check the size of the received data and whether the receive enable is activated */
		UART_HANDLE->RxState = UART0_STATE_BUSY;			
		/* Clear the receive interrupt flag before receiving */
		RI = 0;			 
		/* Pointer to the address of the data to be sent. */
		UART_HANDLE->pRxBuffPtr.Size_u8 = pData;			
		/* Update the amount of data to be sent */
		UART_HANDLE->RxXferSize = Size;		
		/* Reset the send counter to zero */	
		UART_HANDLE->RxXferCount = 0;			

		/* Determine whether all data has been received */
    while(UART_HANDLE->RxXferCount < UART_HANDLE->RxXferSize) 
    {
	  /* Judge the receive flag bit */
      if(RI) 
      {
        if((SCON & 0xC0) == UART0_Mode_11B)
        {
          *(UART_HANDLE->pRxBuffPtr.Size_u16 + UART_HANDLE->RxXferCount) = SBUF + ((uint16_t)(SCON & 0X04) << 6); //接收数据
        }
        else
        {
					/* Receive data */
          *(UART_HANDLE->pRxBuffPtr.Size_u8 + UART_HANDLE->RxXferCount) = SBUF;			
        }
				/* Clear the receive flag bit */
				RI = 0;			
				/* Increment the receive data count by 1 */
				UART_HANDLE->RxXferCount++;	
				/* Upon receiving data, reset the timeout count to zero */
				TimeoutCnt = 0;
				}
				else
				{
					/* Timing overflow */
					if(TimeoutCnt++ > Timeout)
				{
					/* Transmission timeout */
					UART_HANDLE->RxState = UART0_STATE_TIMEOUT;
					return Status_TIMEOUT;
				}
						/* Feed the watchdog to prevent an excessive wait time that could lead to a WDT reset */
						WDTCON |= 0x10;			
				}
	}

	if(UART_HANDLE->RxXferCount == UART_HANDLE->RxXferSize)
	{
	  /* Receiving complete */
	  UART_HANDLE->RxState = UART0_STATE_READY;	
	  return Status_OK;
	}
	else
	{
      /* Receiving error */
	  UART_HANDLE->RxState = UART0_STATE_ERROR;
	  return Status_ERROR;
	}
  }
  else
  {
		/* Return flag bit */
		return Status_BUSY;
  }
}

/**
 * @brief  When receiving a large amount of data in UART interrupt mode, call this function first in the main function
 * @param  UART_HANDLE[out]:Pointer to structure UART0_HandleInfoDef
 * @param  pData[out]:Storage Area for Received Data
 * @param  Size[in]:Amount of Data to be Received
 * @retval Function Execution Status
 *          - Status_ERROR:ERROR
 *          - Status_OK:OK
 *          - Status_BUSY:BUSY
 *          - Status_TIMEOUT:TIMEOUT
 */
StatusTypeDef UART0_Receive_IT(UART0_HandleInfoDef* UART_HANDLE, uint8_t* pData, uint8_t Size)
{
	/* Check if a receive process is ongoing */
	if (UART_HANDLE->RxState == UART0_STATE_READY)
	{
		/* Check if UART0 interrupt is enabled, or if the send data size is 0, or if the receive enable is activated; return error if any condition is not met */
		if ((EUART == 0) || (Size == 0U) || ((SCON & 0x10) != UART0_RX_ENABLE))
		{
			return UART0_STATE_ERROR;
		}

	UART_HANDLE->RxState = UART0_STATE_BUSY;
	/* Point to the storage address for receiving data */	
	UART_HANDLE->pRxBuffPtr.Size_u8 = pData;			
	/* Update the amount of data to be received */		
	UART_HANDLE->RxXferSize = Size;			
	/* Reset the receive counter to zero */		
	UART_HANDLE->RxXferCount = 0;			

	return Status_OK;
  }
  else
  {
		/* Return flag bit */
		return Status_BUSY;
  }
}

/**
 * @brief  When receiving a large amount of data in UART interrupt mode, call this function in the interrupt service function. Note: The function call needs to determine whether the interrupt flag is set
 * @param  UART_HANDLE[out]:Pointer to structure UART0_HandleInfoDef
 * @retval Function Execution Status
 *          - Status_ERROR:ERROR
 *          - Status_OK:OK
 *          - Status_BUSY:BUSY
 *          - Status_TIMEOUT:TIMEOUT
 */
StatusTypeDef UART0_Receive_IRQHandler(UART0_HandleInfoDef* UART_HANDLE)
{
	/* Check if a receive process is ongoing */
	if (UART_HANDLE->RxState == UART0_STATE_BUSY)
	{
		/* In the receive thread, check if the amount of data to be received is 0 */
		if (UART_HANDLE->RxXferCount < UART_HANDLE->RxXferSize)
		{
			if((SCON & 0xC0) == UART0_Mode_11B)
			{
				/* Receive data */
				*(UART_HANDLE->pRxBuffPtr.Size_u16 + UART_HANDLE->RxXferCount) = SBUF + ((uint16_t)(SCON & 0X04) << 6); 
			}
			else
			{
				/* Receive data */
				*(UART_HANDLE->pRxBuffPtr.Size_u8 + UART_HANDLE->RxXferCount) = SBUF;			
			}
			UART_HANDLE->RxXferCount++;
			/* Determine if the last transmission was the final one */
			if (UART_HANDLE->RxXferCount == UART_HANDLE->RxXferSize)
			{
				/* Receive complete */
				UART_HANDLE->RxState = UART0_STATE_READY;
				return Status_OK;
			}
			return Status_BUSY;
			
		}
		else
		{
			/* Return an error if the received data amount is 0 but still receiving data */
			UART_HANDLE->RxState = UART0_STATE_ERROR;
			return Status_ERROR;
		}
	}
	else
	{
		return Status_BUSY;
	}
}

/**
 * @}
 */
/* End of UART0_Group2.	*/

#endif
/**
 * @}
 */

/**
 * @}
 */

/**
 * @}
 */
/******************* (C) COPYRIGHT 2025 SinOne Microelectronics *****END OF FILE****/