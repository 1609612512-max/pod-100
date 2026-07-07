/**
 *******************************************************************************
 * @file    sc95f_USCI1.c
 * @author  SOC AE Team
 * @version V1.1.0
 * @date    2026-2-28
 * @brief   usci1 function module
 *          -This document is for the SinOne 95F series microcontrollers.
 *******************************************************************************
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
#include "sc95f_usci1.h"

/** @addtogroup sc95f_StdPeriph_Driver
 * @{
 */
 
/** @defgroup USCI1
 * @brief USCI1 driver modules
 * @{
 */

/** @defgroup USCI1_Functions
 * @{
 */
 
/** @defgroup USCI1_Group1 Initialization and Configuration functions
 *  @brief Initialization and Configuration functions
 *
@verbatim
 ====================================================================================================
                     ##### USCI1 SPI Initialization and Configuration functions #####
 ====================================================================================================
 @endverbatim
  * @{
  */
  
  /**
 * @brief  Initialize the USCI1 peripheral registers. 
 * @param  None
 * @retval None
 */ 
void USCI1_DeInit(void)
{
  OTCON &= 0X3F;
  US1CON0 = 0X00;
  US1CON1 = 0X00;
  US1CON2 = 0X00;
  US1CON3 = 0X00;
  IE2 &= (~0X01);
  IP2 &= (~0X01);
}
/******************************* SPI function *************************************/
/**
 * @brief  Initialize the SPI peripheral registers. 
 * @param  FirstBit[in]:Priority bit transmission selection£¨MSB/LSB£©
 *          - USCI1_SPI_FIRSTBIT_MSB:MSB is transmitted first
 *          - USCI1_SPI_FIRSTBIT_LSB:LSB is transmitted first
 * @param  BaudRatePrescaler[in]:SPI Clock Frequency Selection.
 *          - USCI1_SPI_BAUDRATEPRESCALER_1:SPI clock rate is set to the system clock divided by 1
 *          - USCI1_SPI_BAUDRATEPRESCALER_2:SPI clock rate is set to the system clock divided by 2
 *          - USCI1_SPI_BAUDRATEPRESCALER_4:SPI clock rate is set to the system clock divided by 4
 *          - USCI1_SPI_BAUDRATEPRESCALER_8:SPI clock rate is set to the system clock divided by 8
 *          - USCI1_SPI_BAUDRATEPRESCALER_16:SPI clock rate is set to the system clock divided by 16
 *          - USCI1_SPI_BAUDRATEPRESCALER_32:SPI clock rate is set to the system clock divided by 32
 *          - USCI1_SPI_BAUDRATEPRESCALER_64:SPI clock rate is set to the system clock divided by 64
 *          - USCI1_SPI_BAUDRATEPRESCALER_128:SPI clock rate is set to the system clock divided by 128
 * @param  Mode[in]:SPI Work Mode Selection
 *          - USCI1_SPI_MODE_MASTER:SPI Master Mode Selected
 *          - USCI1_SPI_MODE_SLAVE:SPI slave  Mode Selected
 * @param  ClockPolarity[in]:SPI Clock Polarity Selection
 *          - USCI1_SPI_CLOCKPOLARITY_LOW:SPI Clock Polarity is set to low level during idle state
 *          - USCI1_SPI_CLOCKPOLARITY_HIGH:SPI Clock Polarity is set to high level during idle state
 * @param  ClockPhase[in]:SPI Clock Phase Selection
 *          - USCI1_SPI_CLOCKPHASE_1EDGE:Data is captured on the first SCK edge
 *          - USCI1_SPI_CLOCKPHASE_2EDGE:Data is captured on the second SCK edge
 * @param  SPI_TXE_INT[in]:SPI Transmit Buffer Interrupt Enable Selection
 *          - USCI1_SPI_TXE_DISINT:Transmit interrupt is not allowed
 *          - USCI1_SPI_TXE_ENINT:Transmit interrupt is allowed
 * @param  TransmissionMode[in]:TransmissionMode
 *          - USCI1_SPI_DATA8:SPI 8-bit transmission mode
 *          - USCI1_SPI_DATA16:SPI 16-bit transmission mode
 * @retval None
 */
void USCI1_SPI_Init(USCI1_SPI_FirstBit_TypeDef FirstBit,
                    USCI1_SPI_BaudRatePrescaler_TypeDef BaudRatePrescaler, USCI1_SPI_Mode_TypeDef Mode,
                    USCI1_SPI_ClockPolarity_TypeDef ClockPolarity, USCI1_SPI_ClockPhase_TypeDef ClockPhase,
                    USCI1_SPI_TXE_INT_TypeDef SPI_TXE_INT, USCI1_TransmissionMode_TypeDef TransmissionMode)
{

  OTCON = (OTCON & 0X3F) | 0X40;
  /* The SPI_TXE_INT feature is invalid on the SC95FXX1X chip	*/	
  SPI_TXE_INT = USCI1_SPI_TXE_DISINT;
  US1CON1 = US1CON1 & (~0X06) | FirstBit  | TransmissionMode;
  US1CON0 = US1CON0 & 0X80 | BaudRatePrescaler | Mode | ClockPolarity | ClockPhase;
}


/**
 * @}
 */
/* End of USCI1_Group1.	*/

/** @defgroup USCI1_Group2 Base functions
 *  @brief   USCI1 functions
 *
@verbatim
 ===============================================================================
                     ##### USCI1_SPI Base functions #####
 ===============================================================================
 @endverbatim
  * @{
  */

/**
 * @brief  SPI Transmission Mode Configuration Function
 * @param  TransmissionMode[in]:Transmission Mode
 *          - USCI1_SPI_DATA8:SPI 8-bit transmission mode
 *          - USCI1_SPI_DATA16:SPI 16-bit transmission mode
 * @retval None
 */  
void USCI1_TransmissionMode(USCI1_TransmissionMode_TypeDef TransmissionMode)
{
  if(TransmissionMode == USCI1_SPI_DATA8)
  {
    US1CON1 &= 0xFD;
  }
  else
  {
    US1CON1 |= 0x02;
  }
}

/**
 * @brief  SPI Function Switching Function
 * @param  NewState[in]:new state of the SPI peripheral.
 *                  - DISABLE:Function disable
 *                  - ENABLE:Function enable
 * @retval None
 */
void USCI1_SPI_Cmd(FunctionalState NewState)
{
  OTCON = (OTCON & 0X3F) | 0X40;

  if(NewState != DISABLE)
  {
    US1CON0 |= 0X80;
  }
  else
  {
    US1CON0 &= (~0X80);
  }
}

/**
 * @brief  USCI1 SPI Send Data Function
 * @param  Data[in]:Data to be sent
 * @retval None
 */
void USCI1_SPI_SendData_8(uint8_t Data)
{
  US1CON2 = Data;
}

/**
 * @brief  Get the value from US1CON2
 * @param  None
 * @retval The 8-bit data received by SPI
 */
uint8_t USCI1_SPI_ReceiveData_8(void)
{
  return US1CON2;
}

/**
 * @brief  SPI Send Data via US1CON2
 * @param  Data[in]: Data to be sent
 * @retval None
 */
void USCI1_SPI_SendData_16(uint16_t Data)
{
  US1CON3 = (uint8_t)(Data >> 8);
  US1CON2 = (uint8_t)Data;
}

/**
 * @brief  Get the value from the US1CON2 register.
 * @param  None
 * @retval The 16-bit data received by SPI.
 */
uint16_t USCI1_SPI_ReceiveData_16(void)
{
  uint16_t SPI_data;
	SPI_data = ((uint16_t)US1CON3 << 8) | US1CON2;
  return SPI_data;
}

/**
 * @brief  SPI0 Interrupt Handling
 * @param  USCI1_HANDLE[in]:Pointer to structure UART1_HandleInfoDef
 * @retval Function Execution Status
 *          - Status_ERROR:ERROR
 *          - Status_OK:OK
 *          - Status_BUSY:BUSY
 *          - Status_TIMEOUT:TIMEOUT
 */
StatusTypeDef USCI1_SPI_IRQHandler(USCI1_HandleInfoDef* USCI1_HANDLE)
{
  StatusTypeDef TempStatus = Status_ERROR;

  if(USCI1_HANDLE->RxState == USCI1_STATE_BUSY)
  {
    /* When the data has not been completely received */
    if(USCI1_HANDLE->RxXferCount < USCI1_HANDLE->RxXferSize)
    {
      /* SPI is in 16-bit communication mode */
      if((US1CON1 & USCI1_SPI_DATA16) != 0)
      {
				/* Read 16-bit data */
				*(USCI1_HANDLE->pRxBuffPtr.Size_u16 + USCI1_HANDLE->RxXferCount) = USCI1_SPI_ReceiveData_16();
      }
      /* SPI is in 8-bit communication mode */
      else
      {
				/* Read 16-bit data */
				*(USCI1_HANDLE->pRxBuffPtr.Size_u8 + USCI1_HANDLE->RxXferCount) = USCI1_SPI_ReceiveData_8();
      }

      TempStatus = Status_BUSY;
			/* Upon receiving data, increment the counter by 1 */
			USCI1_HANDLE->RxXferCount++;			

      /* After data transmission is complete, modify the status bit */
      if(USCI1_HANDLE->RxXferCount == USCI1_HANDLE->RxXferSize)
      {
        USCI1_HANDLE->RxState = USCI1_STATE_READY;
        TempStatus =  Status_OK;
      }
    }

    if(USCI1_HANDLE->TxState == USCI1_STATE_BUSY)
    {
      /* Upon receiving data, increment the counter by 1 */
      USCI1_HANDLE->TxXferCount++;			
      /* When the data has not been completely sent */
      if(USCI1_HANDLE->TxXferCount < USCI1_HANDLE->TxXferSize)
      {
        /* SPI is in 16-bit communication mode */
        if((US1CON1 & USCI1_SPI_DATA16) != 0)
        {
					/* Send 16-bit data */
					USCI1_SPI_SendData_16(*(USCI1_HANDLE->pTxBuffPtr.Size_u16 + USCI1_HANDLE->TxXferCount));
        }
        /* SPI is in 8-bit communication mode */
        else
        {
					/* Send 16-bit data */
					USCI1_SPI_SendData_8(*(USCI1_HANDLE->pTxBuffPtr.Size_u8 + USCI1_HANDLE->TxXferCount));
        }
        TempStatus = Status_BUSY;
      }
      /*  After data transmission is complete, modify the status bit */
      else if(USCI1_HANDLE->TxXferCount == USCI1_HANDLE->TxXferSize)
      {
				USCI1_HANDLE->TxState = USCI1_STATE_READY;
				TempStatus = Status_OK;
      }
    }
    /* When SPI is in master mode, SPI needs to send data to receive data synchronously */
    else if(USCI1_HANDLE->RxXferSize)
    {
      USCI1_SPI_SendData_8(0x00);
    }
  }
  return TempStatus;
}

/**
 * @brief  SPI Polling Mode for Receiving Large Amounts of Data
 * @param  USCI1_HANDLE[in]:Pointer to structure UART1_HandleInfoDef
 * @param  pData[out]:Storage Area for Received Data
 * @param  Size[in]:Amount of Data to be Received
 * @param  timeout[in]:Timeout Time Setting
 * @retval Function Execution Status
 *          - USCI1_STATE_ERROR:USCI1_ERROR
 *          - Status_ERROR:ERROR
 *          - Status_OK:OK
 *          - Status_BUSY:BUSY
 *          - USCI1_STATE_TIMEOUT:USCI1_TIMEOUT
 *          - Status_TIMEOUT:TIMEOUT
 */
StatusTypeDef USCI1_SPI_Receive(USCI1_HandleInfoDef* USCI1_HANDLE, uint8_t* pData, uint8_t Size, uint32_t Timeout)
{
  uint32_t TimeoutCnt = 0;

  if(USCI1_HANDLE->RxState == USCI1_STATE_READY)
  {
    /* The length of the data to be sent must be greater than 0, otherwise return an error status */
    if(((IE2 & 0x01) != 0) || (Size == 0U))
    {
      return USCI1_STATE_ERROR;
    }

    /* When SPI acts as a master, receiving data must be preceded by sending data */
    if((US1CON0 & USCI1_SPI_MODE_MASTER) != 0)
    { /* Jump to the blocking mode data transmission and reception function */
      return USCI1_SPI_TransmitReceive(USCI1_HANDLE, pData, pData, Size, Timeout);			
    }
		/* Transmission process is busy */
		USCI1_HANDLE->RxState = USCI1_STATE_BUSY;			
		/* Clear the receive interrupt flag before receiving */
		USCI1_ClearFlag(USCI1_SPI_FLAG_SPIF);			
		/* Point to the address of the data to be sent */
		USCI1_HANDLE->pRxBuffPtr.Size_u8 = pData;			
		/* Update the amount of data to be sent */
		USCI1_HANDLE->RxXferSize = Size;			
		/* Reset the send counter to zero */
		USCI1_HANDLE->RxXferCount = 0;			

    while(USCI1_HANDLE->RxXferCount < USCI1_HANDLE->RxXferSize)
    {
      /* Wait for the SPI interrupt flag to be set */
      if(USCI1_GetFlagStatus(USCI1_SPI_FLAG_SPIF))
      {
        /* SPI is in 16-bit communication mode */
        if((US1CON1 & USCI1_SPI_DATA16) != 0)
        {
					/* Read 16-bit data and increment address */
					*(USCI1_HANDLE->pRxBuffPtr.Size_u16 + USCI1_HANDLE->RxXferCount) = USCI1_SPI_ReceiveData_16();
        }
        /* SPI is in 8-bit communication mode */
        else
        {
					/* Read 16-bit data and increment address */
					*(USCI1_HANDLE->pRxBuffPtr.Size_u8 + USCI1_HANDLE->RxXferCount) = USCI1_SPI_ReceiveData_8();
        }
			/* Clear the flag bit */
			USCI1_ClearFlag(USCI1_SPI_FLAG_SPIF);				
			/* Upon receiving data, increment the counter by 1 */
			USCI1_HANDLE->RxXferCount++;	
			/* Reset the timeout counter to zero */
			TimeoutCnt = 0;			
      }
      else
      {
        /* The timeout counter continuously accumulates until it exceeds the set timeout period */
        if((TimeoutCnt++) > Timeout)
        {
					if(Timeout == 0)
					{
						/* Receive error */			
            USCI1_HANDLE-> RxState = USCI1_STATE_TIMEOUT;					
						/* Return a timeout error */
						return USCI1_STATE_TIMEOUT;	
					}						
        }
			/* Feed the watchdog function to prevent watchdog resetr */
			WDTCON |= 0x10;          
      }
    }

    if(USCI1_HANDLE->RxXferCount == USCI1_HANDLE->RxXferSize)
    {
			/* Reception complete */
			USCI1_HANDLE->RxState = USCI1_STATE_READY;	
			return Status_OK;
    }
    else
    {
			/* Receive error */
			USCI1_HANDLE->RxState = USCI1_STATE_ERROR;
			return Status_ERROR;
    }
  }
  else
  {
		/* Return to a busy state */
		return Status_BUSY;
  }
}

/**
 * @brief  Receive a certain amount of data in interrupt mode
 * @param  USCI1_HANDLE[in]:Pointer to structure UART1_HandleInfoDef
 * @param  pData[out]:Storage Area for Received Data
 * @param  Size[in]:Amount of Data to be Received
 * @retval Function Execution Status
 *          - USCI1_STATE_ERROR:USCI1_ERROR
 *          - Status_OK:OK
 *          - Status_BUSY:BUSY
 */
StatusTypeDef USCI1_SPI_Receive_IT(USCI1_HandleInfoDef* USCI1_HANDLE, uint8_t* pData, uint8_t Size)
{
  /* Check if a reception process is ongoing */
  if(USCI1_HANDLE->RxState == USCI1_STATE_READY)
  {
    if(((IE2 & 0x01) == 0) || (Size == 0U))
    {
      return USCI1_STATE_ERROR;
    }

    /* When SPI acts as a master, receiving data must follow sending data */
    if((US1CON0 & USCI1_SPI_MODE_MASTER) != 0)
    {
			/* Jump to the interrupt mode data transmission and reception function */
			return USCI1_SPI_TransmitReceive_IT(USCI1_HANDLE, pData, pData, Size);
    }

	/* Update status to receiving busy */
	USCI1_HANDLE->RxState = USCI1_STATE_BUSY;
	/* Clear interrupt flag */
	USCI1_ClearFlag(USCI1_SPI_FLAG_SPIF);
	/* Point to the address of the data to be sent */
	USCI1_HANDLE->pRxBuffPtr.Size_u8 = pData;
	/* Update the amount of data to be sent */
	USCI1_HANDLE->RxXferSize = Size;
	/* Reset the send counter to zero */
	USCI1_HANDLE->RxXferCount = 0;

	return Status_OK;
  }
  else
  {
/* Return to a busy state */
return Status_BUSY;
  }
}

/**
 * @brief  SPI Polling Mode for Sending a Large Amount of Data
 * @param  USCI1_HANDLE[in]:Pointer to structure UART1_HandleInfoDef
 * @param  pData[in]:Storage Area for Data to be Sent
 * @param  Size[in]:Amount of Data to be Sent
 * @param  timeout[in]:Timeout Time Setting
 * @retval Function Execution Status
 *          - Status_ERROR:ERROR
 *          - Status_OK:OK
 *          - Status_BUSY:BUSY
 *          - Status_TIMEOUT:TIMEOUT
 */
StatusTypeDef USCI1_SPI_Transmit(USCI1_HandleInfoDef* USCI1_HANDLE, uint8_t* pData, uint8_t Size, uint32_t Timeout)
{
  uint32_t TimeoutCnt = 0;
  /* Check if a transmission process is ongoing */
  if(USCI1_HANDLE->TxState == USCI1_STATE_READY)
  {
    if(((IE2 & 0x01) != 0) || (Size == 0U))
    {
      return Status_ERROR;
    }
		/* The transmission process is busy */
			USCI1_HANDLE->TxState = USCI1_STATE_BUSY;	
		/* Clear the flag before sending */
			USCI1_ClearFlag(USCI1_SPI_FLAG_SPIF);			 
		/* Point to the address of the data to be sent */
		USCI1_HANDLE->pTxBuffPtr.Size_u8 = pData;
		/* Update the amount of data to be sent */
		USCI1_HANDLE->TxXferSize = Size;
		/* Reset the send counter to zero */
		USCI1_HANDLE->TxXferCount = 0;

    while(USCI1_HANDLE->TxXferCount < USCI1_HANDLE->TxXferSize)/* Check if all data has been received */
    {
      if((US1CON1 & USCI1_SPI_DATA16) != 0)/* SPI is in 16-bit communication mode */
      {
				/* Send 16-bit data and increment address */
				USCI1_SPI_SendData_16(*(USCI1_HANDLE->pTxBuffPtr.Size_u16 + USCI1_HANDLE->TxXferCount));
      }
      else/* SPI is in 8-bit communication mode */
      {
				/* Send 8-bit data and increment address */
				USCI1_SPI_SendData_8(*(USCI1_HANDLE->pTxBuffPtr.Size_u8 + USCI1_HANDLE->TxXferCount));
      }

      while(!USCI1_GetFlagStatus(USCI1_SPI_FLAG_SPIF))			/* Wait for transmission to complete */
      {
        /* The timeout counter continuously accumulates until it exceeds the set timeout period */
        if(TimeoutCnt++ > Timeout)
        {
					/* Transmission timeout */
					USCI1_HANDLE->TxState = USCI1_STATE_TIMEOUT;
					return Status_TIMEOUT;
        }
			/* Feed the watchdog to prevent WDT reset due to excessive waiting */
			WDTCON |= 0x10;
      }

		/* Clear the flag before sending */
		USCI1_ClearFlag(USCI1_SPI_FLAG_SPIF);
		/* Reset the timeout counter to zero */
		TimeoutCnt = 0;
		/* Increment the count of sent data */
		USCI1_HANDLE->TxXferCount ++;
    }
    if(USCI1_HANDLE->TxXferCount == USCI1_HANDLE->TxXferSize)
    {
			/* Transmission complete */
			USCI1_HANDLE->TxState = USCI1_STATE_READY;
			return Status_OK;
    }
    else
    {
			/* Transmission error occurred */
			USCI1_HANDLE->TxState = USCI1_STATE_ERROR;
			return Status_ERROR;
    }
  }
  else
  {
		/* Return to a busy state */
		return Status_BUSY;
  }
}

/**
 * @brief  Send a certain amount of data in interrupt mode
 * @param  USCI1_HANDLE[in]:Pointer to structure UART1_HandleInfoDef
 * @param  pData[in]:Storage Area for Data to be Sent
 * @param  Size[in]:Amount of Data to be Sent
 * @retval Function Execution Status
 *          - Status_ERROR:ERROR
 *          - Status_OK:OK
 *          - Status_BUSY:BUSY
 */
StatusTypeDef USCI1_SPI_Transmit_IT(USCI1_HandleInfoDef* USCI1_HANDLE, uint8_t* pData, uint8_t Size)
{
  /* Check if a transmission process is ongoing */
  if(USCI1_HANDLE->TxState == USCI1_STATE_READY)
  {
    /* If USCI1 interrupt not enabled or size of data to be sent is 0, return error */
    if(((IE2 & 0x01) == 0) || (Size == 0U))
    {
      return Status_ERROR;
    }
	/* The transmission process is busy */
	USCI1_HANDLE->TxState = USCI1_STATE_BUSY;			
	/* Clear interrupt flag */
	USCI1_ClearFlag(USCI1_SPI_FLAG_SPIF);
	/* Point to the address of the data to be sent */
	USCI1_HANDLE->pTxBuffPtr.Size_u8 = pData;
	/* Update the amount of data to be sent */
	USCI1_HANDLE->TxXferSize = Size;
	/* Reset the send counter to zero */
	USCI1_HANDLE->TxXferCount = 0;

    /* Send the first byte of data */
    /* SPI is in 16-bit communication mode */
    if((US1CON1 & USCI1_SPI_DATA16) != 0)
    {
      USCI1_SPI_SendData_16(*(USCI1_HANDLE->pTxBuffPtr.Size_u16));
    }
    /* SPI is in 8-bit communication mode */
    else
    {
      USCI1_SPI_SendData_8(*(USCI1_HANDLE->pTxBuffPtr.Size_u8));
    }

    return Status_OK;
  }
  else
  {
		/* Modify the status to busy */
		return  Status_BUSY;
  }
}

/**
 * @brief  Transmit and receive a certain amount of data in blocking mode
 * @param  USCI1_HANDLE[in]:Pointer to structure UART1_HandleInfoDef
 * @param  pTxData[in]:Pointer to the transmit data buffer
 * @param  pRxData[out]:Pointer to the receive data buffer
 * @param  Size[in]:Amount of Data to be Transferred
 * @param  timeout[in]:Timeout Time Setting
 * @retval Function Execution Status
 *          - Status_ERROR:ERROR
 *          - Status_OK:OK
 *          - Status_TIMEOUT:TIMEOUT
 *          - USCI1_STATE_TIMEOUT:USCI1_TIMEOUT
 */
StatusTypeDef USCI1_SPI_TransmitReceive(USCI1_HandleInfoDef* USCI1_HANDLE, uint8_t* pTxData, uint8_t* pRxData, uint8_t Size, uint32_t Timeout)
{
  uint32_t TimeoutCnt = 0;
  /* Check if a transmission process is ongoing */
  if((USCI1_HANDLE->TxState == USCI1_STATE_READY) && (USCI1_HANDLE->RxState == USCI1_STATE_READY))
  {

    /* The length of data to be sent and received must be greater than 0, otherwise return error status */
    if(((IE2 & 0x01) != 0) || (Size == 0U))
    {
      return  Status_ERROR;
    }
		/* The transmission process is busy */
		USCI1_HANDLE->TxState = USCI1_HANDLE->RxState = USCI1_STATE_BUSY;			
		/* Clear interrupt flag */
		USCI1_ClearFlag(USCI1_SPI_FLAG_SPIF);
		/* Point to the address of the data to be sent */
		USCI1_HANDLE->pTxBuffPtr.Size_u8 = pTxData;
		USCI1_HANDLE->pRxBuffPtr.Size_u8 = pRxData;
		/* Update the amount of data to be sent */
		USCI1_HANDLE->TxXferSize = USCI1_HANDLE->RxXferSize = Size;
		/* Reset the send counter to zero */
		USCI1_HANDLE->TxXferCount = USCI1_HANDLE->RxXferCount = 0;

    while(USCI1_HANDLE->TxXferCount < USCI1_HANDLE->TxXferSize)
    {
      if((US1CON1 & USCI1_SPI_DATA16) != 0)
      {
				/* Send 16-bit data and increment address */
				USCI1_SPI_SendData_16(*(USCI1_HANDLE->pTxBuffPtr.Size_u16 + USCI1_HANDLE->TxXferCount));
        while(!USCI1_GetFlagStatus(USCI1_SPI_FLAG_SPIF))			/* Wait for transmission to complete */
        {
          /* Check if timeout occurred during waiting */
          if(TimeoutCnt++ > Timeout)
          {
						/*receive error*/
						USCI1_HANDLE -> RxState = USCI1_STATE_TIMEOUT;
						/* Return a timeout error */
						return USCI1_STATE_TIMEOUT;				
          }
					/* Feed the watchdog to prevent WDT reset due to excessive waiting */
					WDTCON |= 0x10;
        }
			/* Clear the flag before sending */
			USCI1_ClearFlag(USCI1_SPI_FLAG_SPIF);
			*(USCI1_HANDLE->pRxBuffPtr.Size_u16 + USCI1_HANDLE->RxXferCount) = USCI1_SPI_ReceiveData_16();
      }
      else
      {
				/* Send 8-bit data and increment address */
				USCI1_SPI_SendData_8(*(USCI1_HANDLE->pTxBuffPtr.Size_u8 + USCI1_HANDLE->TxXferCount));
        while(!USCI1_GetFlagStatus(USCI1_SPI_FLAG_SPIF))			/* Wait for transmission to complete */
        {
          /* Check if timeout occurred during waiting */
          if(TimeoutCnt++ > Timeout)
          {
						/*receive error*/
						USCI1_HANDLE -> RxState = USCI1_STATE_TIMEOUT;
						/* Return a timeout error */
						return USCI1_STATE_TIMEOUT;				
          }
					/* Feed the watchdog to prevent WDT reset due to excessive waiting */
					WDTCON |= 0x10;
        }
				/* Clear the flag before sending */
				USCI1_ClearFlag(USCI1_SPI_FLAG_SPIF);
				*(USCI1_HANDLE->pRxBuffPtr.Size_u8 + USCI1_HANDLE->RxXferCount) = USCI1_SPI_ReceiveData_8();
      }
		/* Reset the timeout counter */
		TimeoutCnt = 0;
		/* Increment the data count value */
		USCI1_HANDLE->TxXferCount++;
		/* Increment the data count value */
		USCI1_HANDLE->RxXferCount++;
    }
    if(USCI1_HANDLE->TxXferCount == USCI1_HANDLE->TxXferSize)
    {
			/* Transmission complete */
			USCI1_HANDLE->TxState = USCI1_HANDLE->RxState = USCI1_STATE_READY;
			return Status_OK;
    }
    else
    {
			/* Transmission error occurred */
			USCI1_HANDLE->TxState = USCI1_STATE_ERROR;
			return Status_ERROR;
    }
  }
  else
  {
    return Status_ERROR;
  }

}

/**
 * @brief  When sending and receiving a large amount of data in SPI interrupt mode, call this function first in the main function.
 * @param  USCI1_HANDLE[in]:Pointer to structure UART1_HandleInfoDef
 * @param  pTxData[in]:Pointer to the transmit data buffer
 * @param  pRxData[out]:Pointer to the receive data buffer
 * @param  Size[in]:Amount of Data to be Transferred
 * @retval Function Execution Status
 *          - Status_ERROR:ERROR
 *          - Status_OK:OK
 */
StatusTypeDef USCI1_SPI_TransmitReceive_IT(USCI1_HandleInfoDef* USCI1_HANDLE, uint8_t* pTxData, uint8_t* pRxData, uint8_t Size)
{
  if((USCI1_HANDLE->TxState == USCI1_STATE_READY) && (USCI1_HANDLE->RxState == USCI1_STATE_READY))
  {

    /* The length of data to be sent and received must be greater than 0, otherwise return error status */
    if(((IE2 & 0x01) == 0) || (Size == 0U))
    {
      return  Status_ERROR;
    }
		USCI1_SPI_Cmd(DISABLE);
		/* The sending process is busy */
		USCI1_HANDLE->TxState = USCI1_HANDLE->RxState = USCI1_STATE_BUSY;			
		/* Clear interrupt flag */
		USCI1_ClearFlag(USCI1_SPI_FLAG_SPIF);
		USCI1_HANDLE->pTxBuffPtr.Size_u8 = pTxData;
		/* Point to the address of the data to be sent */
		USCI1_HANDLE->pRxBuffPtr.Size_u8 = pRxData;
		/* Update the amount of data to be sent */
		USCI1_HANDLE->TxXferSize = USCI1_HANDLE->RxXferSize = Size;
		/* Reset the send counter to zero */
		USCI1_HANDLE->TxXferCount = USCI1_HANDLE->RxXferCount = 0;
		USCI1_SPI_Cmd(ENABLE);

    /* Send the first byte of data */
    /* SPI is in 16-bit communication mode */
    if((US1CON1 & USCI1_SPI_DATA16) != 0)
    {
			/* Send 16-bit data */
			USCI1_SPI_SendData_16(*(USCI1_HANDLE->pTxBuffPtr.Size_u16));
    }
    /* SPI is in 8-bit communication mode */
    else
    {
			/* Send 8-bit data */
			USCI1_SPI_SendData_8(*(USCI1_HANDLE->pTxBuffPtr.Size_u8));
    }
    /* The status is set to busy */

    return  Status_OK;
  }
  else
  {
    return Status_ERROR;
  }
}

/******************************* TWI Function *************************************/
/**
 * @brief  USCI1 TWI Slave Initialization Configuration Function
 * @param  TWI_Address[in]: 7-bit slave address configuration when TWI operates as a slave
 * @retval None
 */
void USCI1_TWI_Slave_Init(uint8_t TWI_Address)
{
  OTCON = OTCON & 0X3F | 0X80;
  US1CON2 = TWI_Address << 1;
}

/**
 * @brief  Set the communication rate in USCI1 TWI Master mode
 * @param  TWI_MasterCommunicationRate[in]: Communication rate in TWI Master mode
 *              - USCI1_TWI_1024: TWI communication rate Fsys/1024
 *              - USCI1_TWI_512: TWI communication rate Fsys/512
 *              - USCI1_TWI_256: TWI communication rate Fsys/256
 *              - USCI1_TWI_128: TWI communication rate Fsys/128
 *              - USCI1_TWI_64: TWI communication rate Fsys/64
 *              - USCI1_TWI_32: TWI communication rate Fsys/32
 *              - USCI1_TWI_16: TWI communication rate Fsys/16
 * @retval None
 */
void USCI1_TWI_MasterCommunicationRate(USCI1_TWI_MasterCommunicationRate_TypeDef 
TWI_MasterCommunicationRate)
{
  OTCON = OTCON & 0X3F | 0X80;
  US1CON1 |= TWI_MasterCommunicationRate;
}

/**
 * @brief  USCI1 TWI Generate Start Condition
 * @param  None
 * @retval None
 */
void USCI1_TWI_Start(void)
{
  US1CON1 |= 0x20;
}

/**
 * @brief  USCI1 TWI Master mode stop condition generation
 * @param  None
 * @retval None
 */
void USCI1_TWI_MasterModeStop(void)
{
  US1CON1 |= 0x10;
}

/**
 * @brief  USCI1 TWI Slave Clock Stretching Feature
 * @param  NewState[in]:new state of the TWI Slave Clock Stretching.
 *                  - DISABLE:Function disable
 *                  - ENABLE:Function enable
 * @retval None
 */
void USCI1_TWI_SlaveClockExtension(FunctionalState NewState)
{
  OTCON = OTCON & 0X3F | 0X80;

  if(NewState != DISABLE)
  {
    US1CON1 |= 0x40;
  }
  else
  {
    US1CON1 &= 0XBF;
  }
}


/**
 * @brief  USCI1 TWI Receive Acknowledge Enable Function
 * @param  NewState[in]:new state of the TWI Acknowledge.
 *                  - DISABLE:Function disable
 *                  - ENABLE:Function enable
 * @retval None
 */
void USCI1_TWI_AcknowledgeConfig(FunctionalState NewState)
{
  OTCON = OTCON & 0X3F | 0X80;

  if(NewState != DISABLE)
  {
    US1CON0 |= 0X08;
  }
  else
  {
    US1CON0 &= 0XF7;
  }
}

/**
 * @brief  TWI General Address Response Enable Function
 * @param  NewState[in]:new state of the TWI General Address Response.
 *                  - DISABLE:Function disable
 *                  - ENABLE:Function enable
 * @retval None
 */
void USCI1_TWI_GeneralCallCmd(FunctionalState NewState)
{
  OTCON = OTCON & 0X3F | 0X80;

  if(NewState != DISABLE)
  {
    US1CON2 |= 0X01;
  }
  else
  {
    US1CON2 &= 0XFE;
  }
}

/**
 * @brief  Read TWI Status
 * @param  USCI1_TWIState[in]: TWI state machine status
 *              - USCI1_TWI_SlaveIdle: Slave is in idle state
 *              - USCI1_TWI_SlaveReceivedAddress: Slave received address
 *              - USCI1_TWI_SlaveReceivedData: Slave received data
 *              - USCI1_TWI_SlaveSendData: Slave sends data
 *              - USCI1_TWI_SlaveReceivedNACK: Slave received NACK
 *              - USCI1_TWI_SlaveDisableACK: Slave disables ACK
 *              - USCI1_TWI_SlaveAddressError: Slave received address error
 *              - USCI1_TWI_MasterIdle: Master is in idle state
 *              - USCI1_TWI_MasterSendAddress: Master sends address
 *              - USCI1_TWI_MasterReceivedData: Master received data
 *              - USCI1_TWI_MasterSendData: Master sends data
 *              - USCI1_TWI_MasterReceivedNACK: Master received NACK
 * @retval USCI1_TWI Flag Status
 *              - RESET: Operation not successful
 *              - SET: Operation successful
 */
FlagStatus USCI1_GetTWIStatus(USCI1_TWIState_TypeDef USCI1_TWIState)
{
  if((US1CON0 & 0x07) == USCI1_TWIState)
    return SET;
  else
    return RESET;
}

/**
 * @brief  TWI Function Control Switch Function
 * @param  NewState[in]:new state of the TWI interrupts.
 *                  - DISABLE:Function disable
 *                  - ENABLE:Function enable
 * @retval None
 */
void USCI1_TWI_Cmd(FunctionalState NewState)
{
  OTCON = OTCON & 0X3F | 0X80;

  if(NewState != DISABLE)
  {
    US1CON0 |= 0X80;
  }
  else
  {
    US1CON0 &= (~0X80);
  }
}

/**
 * @brief  TWI Send Address and Read/Write Type
 * @param  Addr[in]: Address to be sent 0~127
 * @param  RW[in]: Read/Write Type
 *              - USCI1_TWI_Write: Write operation
 *              - USCI1_TWI_Read: Read operation
 * @retval None
 */
void USCI1_TWI_SendAddr(uint8_t Addr, USCI1_TWI_RWType RW)
{
  US1CON3 = (Addr << 1) | RW;
}

/**
 * @brief  TWI Send Data
 * @param  Data[in]: Data to be sent
 * @retval None
 */
void USCI1_TWI_SendData(uint8_t Data)
{
  US1CON3 = Data;
}

/**
 * @brief  Get the value from US1CON3 register
 * @param  None
 * @retval 8-bit data received by TWI
 */
uint8_t USCI1_TWI_ReceiveData(void)
{
  return US1CON3;
}

/**
 * @brief  Wait for the TWIF flag to be set
 * @param  USCI1_HANDLE[in]:Pointer to structure UART1_HandleInfoDef
 * @param  timeout[in]:Timeout Time Setting
 * @retval Function Execution Status
 *          - Status_OK:OK
 *          - Status_TIMEOUT:TIMEOUT
 */
StatusTypeDef USCI1_TWI_Wait_TWIF(USCI1_HandleInfoDef* USCI1_HANDLE, uint32_t Timeout)
{
  uint32_t TimeoutCnt = 0;
  while(!(USCI1_GetFlagStatus(USCI1_TWI_FLAG_TWIF)))			/* Wait for the start signal to be sent completely */
  {
    TimeoutCnt++;
    if(TimeoutCnt > Timeout)
    {
			/* Update status on timeout */
			if(USCI1_HANDLE->TxState == USCI1_STATE_BUSY)
			USCI1_HANDLE->TxState = USCI1_STATE_TIMEOUT;
			if(USCI1_HANDLE->RxState == USCI1_STATE_BUSY)
			USCI1_HANDLE->RxState = USCI1_STATE_TIMEOUT;
			return Status_TIMEOUT;
    }
  }
	/* Clear the flag */
	USCI1_ClearFlag(USCI1_TWI_FLAG_TWIF);
  return Status_OK;
}


/**
 * @brief  Send 8-bit data in master polling mode when sending a large amount of data
 * @param  USCI1_HANDLE[in]:Pointer to structure USCI1_HandleInfoDef
 * @param  slaveAddr[in]:Slave address
 * @param  pData[in]:Storage Area for Data to be Sent
 * @param  Size[in]:Amount of Data to be Sent
 * @param  timeout[in]:Timeout Time Setting
 * @retval Function Execution Status
 *          - Status_ERROR:ERROR
 *          - Status_OK:OK
 *          - Status_BUSY:BUSY
 *          - Status_TIMEOUT:TIMEOUT
 */
StatusTypeDef USCI1_TWI_Master_Transmit(USCI1_HandleInfoDef* USCI1_HANDLE, uint8_t slaveAddr, uint8_t* pData, uint8_t Size, uint32_t Timeout)
{
  /* Check if a transmission process is ongoing */
  if(USCI1_HANDLE->TxState == USCI1_STATE_READY)
  {
    if((IE2 & 0x01 != 0) || (Size == 0U))
    {
      return Status_ERROR;
    }
		/* The transmission process is busy */
			USCI1_HANDLE->TxState = USCI1_STATE_BUSY;	
		/* Clear the flag before sending */
			USCI1_ClearFlag(USCI1_TWI_FLAG_TWIF);			 
		/* Point to the address of the data to be sent */
		USCI1_HANDLE->pTxBuffPtr.Size_u8 = pData;
		/* Update the amount of data to be sent */
		USCI1_HANDLE->TxXferSize = Size;
		/* Reset the send counter to zero */
		USCI1_HANDLE->TxXferCount = 0;

		/* Send start signal */
		USCI1_TWI_Start();
    if(USCI1_TWI_Wait_TWIF(USCI1_HANDLE, Timeout) == Status_TIMEOUT)           /* Wait for the start signal to be sent completely */
    {
      /* Whether or not the signal is sent, an end signal needs to be sent to prevent the master from occupying the bus */
      USCI1_TWI_MasterModeStop();
      return Status_TIMEOUT;
    }

    if(USCI1_GetTWIStatus(USCI1_TWI_MasterSendAddress) == RESET)          /* Check the status of the state machine */
    {
      USCI1_HANDLE->TxState = USCI1_STATE_ERROR;
      /* Whether or not the signal is sent, an end signal needs to be sent to prevent the master from occupying the bus */
      USCI1_TWI_MasterModeStop();
      return Status_ERROR;
    }

		/* Send address and read/write bit */
		US1CON3 = (slaveAddr << 1) & 0xFE;
    if(USCI1_TWI_Wait_TWIF(USCI1_HANDLE, Timeout) == Status_TIMEOUT)           /* Wait for the signal to be sent completely */
    {
      /* Whether or not the signal is sent, an end signal needs to be sent to prevent the master from occupying the bus */
      USCI1_TWI_MasterModeStop();
      return Status_TIMEOUT;
    }

    do
    {
      if(USCI1_GetTWIStatus(USCI1_TWI_MasterSendData) == RESET)          /* Check the status of the state machine */
      {
        USCI1_HANDLE->TxState = USCI1_STATE_ERROR;
        /* Whether or not the signal is sent, an end signal needs to be sent to prevent the master from occupying the bus */
        USCI1_TWI_MasterModeStop();
        return Status_ERROR;
      }
			/* TWI sends data */
			US1CON3 = *(USCI1_HANDLE->pTxBuffPtr.Size_u8  + USCI1_HANDLE->TxXferCount);
      if(USCI1_TWI_Wait_TWIF(USCI1_HANDLE, Timeout) == Status_TIMEOUT)           /* Wait for the signal to be sent completely */
      {
        /* Whether or not the signal is sent, an end signal needs to be sent to prevent the master from occupying the bus */
        USCI1_TWI_MasterModeStop();
        return Status_TIMEOUT;
      }
      USCI1_HANDLE->TxXferCount++;
    }
    while(USCI1_HANDLE->TxXferCount < USCI1_HANDLE->TxXferSize);

    /* Whether or not the signal is sent, an end signal needs to be sent to prevent the master from occupying the bus */
    USCI1_TWI_MasterModeStop();

    if(USCI1_HANDLE->TxXferCount == USCI1_HANDLE->TxXferSize)
    {
			/* Transmission complete */
			USCI1_HANDLE->TxState = USCI1_STATE_READY;
			return Status_OK;
    }
    else
    {
			/* Transmission error occurred */
			USCI1_HANDLE->TxState = USCI1_STATE_ERROR;
			return Status_ERROR;
    }

  }
  else
  {
    return Status_BUSY;
  }
}

/**
 * @brief  Send 8-bit data in slave polling mode when sending a large amount of data
 * @Note   Enable Clock Stretching Mode by Default
 * @param  USCI1_HANDLE[in]:Pointer to structure UART1_HandleInfoDef
 * @param  pData[in]:Storage Area for Data to be Sent
 * @param  Size[in]:Amount of Data to be Sent
 * @param  timeout[in]:Timeout Time Setting
 * @retval Function Execution Status
 *          - Status_ERROR:ERROR
 *          - Status_OK:OK
 *          - Status_TIMEOUT:TIMEOUT
 */
StatusTypeDef USCI1_TWI_Slave_Transmit(USCI1_HandleInfoDef* USCI1_HANDLE, uint8_t* pData, uint8_t Size, uint32_t Timeout)
{
  /* Check if a transmission process is ongoing */
  if(USCI1_HANDLE->TxState == USCI1_STATE_READY)
  {
    if((IE2 & 0x01 != 0) || (Size == 0U))
    {
      return Status_ERROR;
    }
    else
    {
		/* The sending process is busy */
		USCI1_HANDLE->TxState = USCI1_STATE_BUSY;			
		/* Clear the flag before sending */
		USCI1_ClearFlag(USCI1_TWI_FLAG_TWIF);	
		/* Point to the address of the data to be sent */
		USCI1_HANDLE->pTxBuffPtr.Size_u8 = pData;
		/* Update the amount of data to be sent */
		USCI1_HANDLE->TxXferSize = Size;
		/* Reset the send counter to zero */
		USCI1_HANDLE->TxXferCount = 0;

		/* Enable Clock Stretching */
		USCI1_TWI_SlaveClockExtension(ENABLE);
		/* Enable Acknowledge */
		USCI1_TWI_AcknowledgeConfig(ENABLE);
      if(USCI1_TWI_Wait_TWIF(USCI1_HANDLE, Timeout) == Status_TIMEOUT)            /* Wait for address matching */
      {
		/* Disable Acknowledge */
		USCI1_TWI_AcknowledgeConfig(DISABLE);
		return Status_TIMEOUT;
      }

      do
      {
        if(USCI1_GetTWIStatus(USCI1_TWI_SlaveSendData) == SET)           /* Check the status of the state machine */
        {

					/* TWI sends data */
					US1CON3 = *(USCI1_HANDLE->pTxBuffPtr.Size_u8 + USCI1_HANDLE->TxXferCount);

          if(USCI1_TWI_Wait_TWIF(USCI1_HANDLE, Timeout) == Status_TIMEOUT)             /* Wait for the start signal to be sent completely */
          {
						/* Disable Acknowledge */
						USCI1_TWI_AcknowledgeConfig(DISABLE);
            return Status_TIMEOUT;
          }
          USCI1_HANDLE->TxXferCount++;

          if(USCI1_HANDLE->TxXferCount == USCI1_HANDLE->TxXferSize - 1)

					/* Disable Acknowledge */
					USCI1_TWI_AcknowledgeConfig(DISABLE);

        }
        else if(USCI1_GetTWIStatus(USCI1_TWI_SlaveDisableACK) == SET)
        {

          USCI1_HANDLE->TxXferCount++;
        }
        else
        {
          USCI1_HANDLE->TxState = USCI1_STATE_ERROR;
          return Status_ERROR;
        }
      }
      while(USCI1_HANDLE->TxXferCount < USCI1_HANDLE->TxXferSize);

      if(USCI1_GetTWIStatus(USCI1_TWI_SlaveDisableACK) == RESET)           /* Check the status of the state machine */
      {
        USCI1_HANDLE->TxState = USCI1_STATE_ERROR;
        return Status_ERROR;
      }

      if(USCI1_HANDLE->TxXferCount == USCI1_HANDLE->TxXferSize)
      {
				/* Transmission complete */
				USCI1_HANDLE->TxState = USCI1_STATE_READY;
				return Status_OK;
      }
      else
      {
				/* Transmission error occurred */
				USCI1_HANDLE->TxState = USCI1_STATE_ERROR;
				return Status_ERROR;
      }
    }
  }
  else
  {
    return Status_BUSY;
  }
}

/**
 * @brief  when the master sends a large amount of data using interrupt mode£¬Call this function in the main function
 * @param  USCI1_HANDLE[in]:Pointer to structure UART1_HandleInfoDef
 * @param  slaveAddr[in]:Slave address
 * @param  pData[in]:Storage Area for Data to be Sent
 * @param  Size[in]:Amount of Data to be Sent
 * @retval Function Execution Status
 *          - Status_ERROR:ERROR
 *          - Status_OK:OK
 *          - Status_BUSY:BUSY
 *          - Status_TIMEOUT:TIMEOUT
 */
StatusTypeDef USCI1_TWI_Master_Transmit_IT(USCI1_HandleInfoDef* USCI1_HANDLE, uint8_t slaveAddr, uint8_t* pData, uint8_t Size)
{
  if(USCI1_HANDLE->TxState == USCI1_STATE_READY)
  {
    if(((IE2 & 0x01) == 0) || (Size == 0U))
    {
      return Status_ERROR;
    }
    else
    {
    /* Disable interrupt */
		IE2 &= ~0x01;			
		/* The sending process is busy */
		USCI1_HANDLE->TxState = USCI1_STATE_WAIT;			
		/* Clear the flag before sending */
		USCI1_ClearFlag(USCI1_TWI_FLAG_TWIF);	
		/* Point to the address of the data to be sent */
		USCI1_HANDLE->pTxBuffPtr.Size_u8 = pData;
		/* Update the amount of data to be sent */
		USCI1_HANDLE->TxXferSize = Size;
		/* Reset the send counter to zero */
		USCI1_HANDLE->TxXferCount = 0;

		/* Send start signal */
		USCI1_TWI_Start();

      if(USCI1_TWI_Wait_TWIF(USCI1_HANDLE, 0xFFFFFFFF) == Status_TIMEOUT)            /* Wait for the start signal to be sent completely */
      {
				/* Whether or not the signal is sent, an end signal needs to be sent to prevent the master from occupying the bus */
				USCI1_TWI_MasterModeStop();
				/* Enable interrupt */
				IE2 |= 0x01;
        return Status_TIMEOUT;
      }

      if(USCI1_GetTWIStatus(USCI1_TWI_MasterSendAddress) == RESET)           /* Check the status of the state machine */
      {
				USCI1_HANDLE->TxState = USCI1_STATE_ERROR;
				/* Whether or not the signal is sent, an end signal needs to be sent to prevent the master from occupying the bus */
				USCI1_TWI_MasterModeStop();
				/* Enable interrupt */
				IE2 |= 0x01;
        return Status_ERROR;
      }

	/* Enable interrupt */
	IE2 |= 0x01;
	/* Send address and write bit */
	US1CON3 = (slaveAddr << 1) & 0xFE;

	return Status_OK;
    }
  }
  else
  {
    return Status_BUSY;
  }
}

/**
 * @brief  Send 8-bit data in master interrupt mode when sending a large amount of data
 * @param  USCI1_HANDLE[in]:Pointer to structure UART1_HandleInfoDef
 * @retval Function Execution Status
 *          - Status_ERROR:ERROR
 *          - Status_OK:OK
 *          - Status_BUSY:BUSY
 */
StatusTypeDef USCI1_TWI_Master_Transmit_IRQHandler(USCI1_HandleInfoDef* USCI1_HANDLE)
{
  if(USCI1_HANDLE->TxState == USCI1_STATE_BUSY)
  {
    if(USCI1_GetTWIStatus(USCI1_TWI_MasterSendData) == SET)
    {
      if(USCI1_HANDLE->TxXferCount < USCI1_HANDLE->TxXferSize)
      {
				/* Address frame is also counted as data */
				USCI1_HANDLE->TxXferCount++;
				/* TWI sends data */
				US1CON3 = *(USCI1_HANDLE->pTxBuffPtr.Size_u8 + USCI1_HANDLE->TxXferCount);
        return Status_BUSY;
      }
      else if(USCI1_HANDLE->RxXferCount == USCI1_HANDLE->RxXferSize)
      {
        /* Whether or not the signal is sent, an end signal needs to be sent to prevent the master from occupying the bus */
        USCI1_TWI_MasterModeStop();
        USCI1_HANDLE->TxState = USCI1_STATE_READY;
        return Status_OK;
      }
      else
      {
        /* Whether or not the signal is sent, an end signal needs to be sent to prevent the master from occupying the bus */
        USCI1_TWI_MasterModeStop();
        USCI1_HANDLE->TxState = USCI1_STATE_ERROR;
        return Status_OK;
      }
    }
    else if(USCI1_GetTWIStatus(USCI1_TWI_MasterReceivedaUACK) == SET)
    {
      /* Whether or not the signal is sent, an end signal needs to be sent to prevent the master from occupying the bus */
      USCI1_HANDLE->TxXferCount++;
      USCI1_TWI_MasterModeStop();
      if(USCI1_HANDLE->TxXferCount == USCI1_HANDLE->TxXferSize)
      {
        USCI1_HANDLE->TxState = USCI1_STATE_READY;
        return Status_OK;
      }
      else
      {
        USCI1_HANDLE->TxState = USCI1_STATE_ERROR;
        return Status_ERROR;
      }
    }
    else
    {
      USCI1_TWI_MasterModeStop();
      USCI1_HANDLE->TxState = USCI1_STATE_ERROR;
      return Status_ERROR;
    }
  }
  else if(USCI1_HANDLE->TxState == USCI1_STATE_WAIT)
  {
    /* Address successfully responded */
    USCI1_HANDLE->TxState = USCI1_STATE_BUSY;
    US1CON3 = *(USCI1_HANDLE->pTxBuffPtr.Size_u8 + USCI1_HANDLE->TxXferCount);
    return Status_BUSY;
  }
  else
  {
		/* Return flag */
		return Status_ERROR;
  }
}

/**
 * @brief  Call this function in the main function when the slave sends a large amount of data using interrupt mode
 * @param  USCI1_HANDLE[in]:Pointer to structure USCI1_HandleInfoDef
 * @param  pData[out]:Storage Area for sent Data
 * @param  Size[in]:Amount of Data to be sent
 * @retval Function Execution Status
 *          - Status_ERROR:ERROR
 *          - Status_OK:OK
 */
StatusTypeDef USCI1_TWI_Slave_Transmit_IT(USCI1_HandleInfoDef* USCI1_HANDLE, uint8_t* pData, uint8_t Size)
{
  /* Check if a transmission process is ongoing */
  if(USCI1_HANDLE->TxState == USCI1_STATE_READY)
  {
    if(((IE2 & 0x01) == 0) || (Size == 0U))
    {
      return Status_ERROR;
    }
    else
    {
      
		/* Disable AA */
		USCI1_TWI_AcknowledgeConfig(DISABLE);
		/* Clear the flag before sending */
		USCI1_ClearFlag(USCI1_TWI_FLAG_TWIF);	
		/* Enable clock stretching */
		USCI1_TWI_SlaveClockExtension(ENABLE);
		/* The sending process is busy */
		USCI1_HANDLE->TxState = USCI1_STATE_WAIT;			
		/* Point to the address of the data to be sent */
		USCI1_HANDLE->pTxBuffPtr.Size_u8 = pData;
		/* Update the amount of data to be sent */
		USCI1_HANDLE->TxXferSize = Size;
		/* Reset the send counter */
		USCI1_HANDLE->TxXferCount = 0;

		/* Enable AA */
		USCI1_TWI_AcknowledgeConfig(ENABLE);

		return Status_OK;
    }
  }
  else
  {
    return Status_ERROR;
  }
}

/**
 * @brief  Send 8-bit data in slave interrupt mode when sending a large amount of data
 * @param  USCI1_HANDLE[in]:Pointer to structure UART1_HandleInfoDef
 * @retval Function Execution Status
 *          - Status_ERROR:ERROR
 *          - Status_OK:OK
 *          - Status_BUSY:BUSY
 */
StatusTypeDef USCI1_TWI_Slave_Transmit_IRQHandler(USCI1_HandleInfoDef* USCI1_HANDLE)
{
  if(USCI1_HANDLE->TxState == USCI1_STATE_BUSY)
  {

    if(USCI1_GetTWIStatus(USCI1_TWI_SlaveSendData) == SET)
    {
      if(USCI1_HANDLE->TxXferCount < USCI1_HANDLE->TxXferSize)
      {
				/* The first interrupt is receiving the address */
				USCI1_HANDLE->TxXferCount++;
				US1CON3 = *(USCI1_HANDLE->pTxBuffPtr.Size_u8 + USCI1_HANDLE->TxXferCount);
        if(USCI1_HANDLE->TxXferCount == USCI1_HANDLE->TxXferSize - 1)
        {
					/* Disable AA bit */
					USCI1_TWI_AcknowledgeConfig(DISABLE);
        }
        return Status_BUSY;
      }
      else
      {
				/* Disable AA bit */
				USCI1_TWI_AcknowledgeConfig(DISABLE);
        USCI1_HANDLE->TxState = USCI1_STATE_ERROR;
        return Status_ERROR;
      }
    }
    /*
    1.If the AA control bit is modified by other programs during the data transmission process
    2.Receiving a NACK from the master */
    else if((USCI1_GetTWIStatus(USCI1_TWI_SlaveDisableACK) == SET) || (USCI1_GetTWIStatus(USCI1_TWI_SlaveReceivedaUACK) == SET))
    {
		/* Disable AA bit */
		USCI1_TWI_AcknowledgeConfig(DISABLE);
		USCI1_HANDLE->TxXferCount++;
      if(USCI1_HANDLE->TxXferCount == USCI1_HANDLE->TxXferSize)			/* All data has been sent */
      {
        USCI1_HANDLE->TxState = USCI1_STATE_READY;
        return Status_OK;
      }
      else
      {
        USCI1_HANDLE->TxState = USCI1_STATE_ERROR;
        return Status_ERROR;
      }
    }
    else
    {
			/* Disable AA bit */
			USCI1_TWI_AcknowledgeConfig(DISABLE);
      /* The following situations indicate an error in the sending process
      1.Receiving a NACK after data transmission
      2.TWI is not operating in slave send state */
      USCI1_HANDLE->TxState = USCI1_STATE_ERROR;
      return Status_ERROR;
    }
  }
  else if(USCI1_HANDLE->TxState == USCI1_STATE_WAIT)
  {
    if(USCI1_GetTWIStatus(USCI1_TWI_SlaveSendData) == SET)
    {
      US1CON3 = *(USCI1_HANDLE->pTxBuffPtr.Size_u8 + USCI1_HANDLE->TxXferCount);
      USCI1_HANDLE->TxState = USCI1_STATE_BUSY;
    }
    return Status_BUSY;
  }
  else
  {
		/* Return flag */
		return Status_ERROR;
  }
}

/**
 * @brief  Receive 8-bit data in master polling mode when receiving a large amount of data
 * @param  USCI1_HANDLE[in]:Pointer to structure UART1_HandleInfoDef
 * @param  slaveAddr[in]:Slave Address
 * @param  pData[out]:Storage Area for Received Data
 * @param  Size[in]:Amount of Data to be Received
 * @param  timeout[in]:Timeout Time Setting
 * @retval Function Execution Status
 *          - Status_ERROR:ERROR
 *          - Status_OK:OK
 *          - Status_BUSY:BUSY
 *          - Status_TIMEOUT:TIMEOUT
 */
StatusTypeDef USCI1_TWI_Master_Receive(USCI1_HandleInfoDef* USCI1_HANDLE, uint8_t slaveAddr, uint8_t* pData, uint8_t Size, uint32_t Timeout)
{
  /* Check if a reception process is ongoing */
  if(USCI1_HANDLE->RxState == USCI1_STATE_READY)
  {
    if((IE2 & 0x01 != 0) || (Size == 0U))
    {
      return Status_ERROR;
    }
		/* The receiving process is busy */
		USCI1_HANDLE->RxState = USCI1_STATE_BUSY;			
		/* Clear the flag before sending */
		USCI1_ClearFlag(USCI1_TWI_FLAG_TWIF);	
		/* Enable AA bit */
		USCI1_TWI_AcknowledgeConfig(ENABLE);
		/* Point to the address of the data to be sent */
		USCI1_HANDLE->pRxBuffPtr.Size_u8 = pData;
		/* Update the amount of data to be received */
		USCI1_HANDLE->RxXferSize = Size;
		/* Reset the receive counter */
		USCI1_HANDLE->RxXferCount = 0;

		/* Send start signal */
		USCI1_TWI_Start();
    if(USCI1_TWI_Wait_TWIF(USCI1_HANDLE, Timeout) == Status_TIMEOUT)            /* Wait for the start signal to be sent */
    {
      USCI1_TWI_AcknowledgeConfig(DISABLE);
      return Status_TIMEOUT;
    }

    if(USCI1_GetTWIStatus(USCI1_TWI_MasterSendAddress) == RESET)           /* Check the status of the state machine */
    {
      USCI1_HANDLE->RxState = USCI1_STATE_ERROR;
      USCI1_TWI_AcknowledgeConfig(DISABLE);
      return Status_ERROR;
    }

		/* Send address frame process */
		/* Send address and read/write bit */
		US1CON3 = (slaveAddr << 1) | 0x01;
    if(USCI1_TWI_Wait_TWIF(USCI1_HANDLE, Timeout) == Status_TIMEOUT)            /* Wait for the signal to be sent */
    {
			/* Whether or not it is received, it is necessary to send the end signal to prevent the master from occupying the bus */
			/* Disable AA bit */
			USCI1_TWI_AcknowledgeConfig(DISABLE);
      USCI1_TWI_MasterModeStop();
      return Status_TIMEOUT;
    }

    if(USCI1_GetTWIStatus(USCI1_TWI_MasterReceivedaData) == RESET)           /* Check the status of the state machine */
    {
			USCI1_HANDLE->RxState = USCI1_STATE_ERROR;
			/* Whether or not it is received, it is necessary to send the end signal to prevent the master from occupying the bus */
			/* Disable AA bit */
			USCI1_TWI_AcknowledgeConfig(DISABLE);
			USCI1_TWI_MasterModeStop();
			return Status_ERROR;
    }

    /* Data reception process */
    do
    {
      if(USCI1_TWI_Wait_TWIF(USCI1_HANDLE, Timeout) == Status_TIMEOUT)            /* Wait for the signal to be sent */
      {
				/* Whether or not it is received, it is necessary to send the end signal to prevent the master from occupying the bus */
				/* Disable AA bit */
				USCI1_TWI_AcknowledgeConfig(DISABLE);
        USCI1_TWI_MasterModeStop();
        return Status_TIMEOUT;
      }

      if(USCI1_GetTWIStatus(USCI1_TWI_MasterReceivedaData) == RESET)           /* Check the status of the state machine */
      {
				USCI1_HANDLE->RxState = USCI1_STATE_ERROR;
				/* Whether or not it is received, it is necessary to send the end signal to prevent the master from occupying the bus */
				/* Disable AA bit */
				USCI1_TWI_AcknowledgeConfig(DISABLE);
				USCI1_TWI_MasterModeStop();
				return Status_ERROR;
      }

			/* TWI receive data */
			*(USCI1_HANDLE->pRxBuffPtr.Size_u8 + USCI1_HANDLE->RxXferCount) = US1CON3;
      USCI1_HANDLE->RxXferCount++;
      if(USCI1_HANDLE->RxXferCount == USCI1_HANDLE->RxXferSize - 1)
      {
				/* Disable AA */
				USCI1_TWI_AcknowledgeConfig(DISABLE);
        if(USCI1_TWI_Wait_TWIF(USCI1_HANDLE, Timeout) == Status_TIMEOUT)            /* Wait for the signal to be sent */
        {
					/* Whether or not it is sent, it is necessary to send the end signal to prevent the master from occupying the bus */
					/* Disable AA bit */
					USCI1_TWI_AcknowledgeConfig(DISABLE);
					USCI1_TWI_MasterModeStop();
					return Status_TIMEOUT;
        }
        if(USCI1_GetTWIStatus(USCI1_TWI_MasterReceivedaUACK) == RESET)           /* Check the status of the state machine */
        {
					USCI1_HANDLE->RxState = USCI1_STATE_ERROR;
					/* Whether or not it is sent, it is necessary to send the end signal to prevent the master from occupying the bus */
					/* Disable AA bit */
					USCI1_TWI_AcknowledgeConfig(DISABLE);
					USCI1_TWI_MasterModeStop();
					return Status_ERROR;
        }

			/* TWI receive data */
			*(USCI1_HANDLE->pRxBuffPtr.Size_u8 + USCI1_HANDLE->RxXferCount) = US1CON3;
			USCI1_HANDLE->RxXferCount++;
      }
    }
    while(USCI1_HANDLE->RxXferCount < USCI1_HANDLE->RxXferSize);
		/* Whether or not it is sent, it is necessary to send the end signal to prevent the master from occupying the bus */
		/* Disable AA bit */
		USCI1_TWI_AcknowledgeConfig(DISABLE);
		USCI1_TWI_MasterModeStop();

    if(USCI1_HANDLE->RxXferCount == USCI1_HANDLE->RxXferSize)
    {
			/* Transmission complete */
			USCI1_HANDLE->RxState = USCI1_STATE_READY;
			return Status_OK;
    }
    else
    {
			/* Transmission error occurred */
			USCI1_HANDLE->RxState = USCI1_STATE_ERROR;
			return Status_ERROR;
    }
  }
  else
  {
    return Status_BUSY;
  }
}

/**
 * @brief  Receive 8-bit data in slave polling mode when receiving a large amount of data
 * @param  USCI1_HANDLE[in]:Pointer to structure UART1_HandleInfoDef
 * @param  pData[out]:Storage Area for Received Data
 * @param  Size[in]:Amount of Data to be Received
 * @param  timeout[in]:Timeout Time Setting
 * @retval Function Execution Status
 *          - Status_ERROR:ERROR
 *          - Status_OK:OK
 *          - Status_BUSY:BUSY
 *          - Status_TIMEOUT:TIMEOUT
 */
StatusTypeDef USCI1_TWI_Slave_Receive(USCI1_HandleInfoDef* USCI1_HANDLE, uint8_t* pData, uint8_t Size, uint32_t Timeout)
{
  if(USCI1_HANDLE->RxState == USCI1_STATE_READY)
  {
    if((IE2 & 0x01 != 0) || (Size == 0U))
    {
      return Status_ERROR;
    }
		/* The receiving process is busy */
		USCI1_HANDLE->RxState = USCI1_STATE_BUSY;			
		/* Clear the flag before receiving */
		USCI1_ClearFlag(USCI1_TWI_FLAG_TWIF);	
		/* Enable AA */
		USCI1_TWI_AcknowledgeConfig(ENABLE);
		/* Point to the address of the data to be received */
		USCI1_HANDLE->pRxBuffPtr.Size_u8 = pData;
		/* Update the amount of data to be received */
		USCI1_HANDLE->RxXferSize = Size;
		/* Reset the receive counter */
		USCI1_HANDLE->RxXferCount = 0;

    /* Receive address process */
    if(USCI1_TWI_Wait_TWIF(USCI1_HANDLE, Timeout) == Status_TIMEOUT)            /* Wait for the address to be received */
    {
			/* Whether or not it is received, it is necessary to send the end signal to prevent the master from occupying the bus */
			/* Disable AA */
			USCI1_TWI_AcknowledgeConfig(DISABLE);
			return Status_TIMEOUT;
    }

    if(USCI1_GetTWIStatus(USCI1_TWI_SlaveReceivedaData) == RESET)           /* Check the status of the state machine */
    {
			USCI1_HANDLE->RxState = USCI1_STATE_ERROR;
			/* Whether or not it is received, it is necessary to send the end signal to prevent the master from occupying the bus */
			/* Disable AA */
			USCI1_TWI_AcknowledgeConfig(DISABLE);
			return Status_ERROR;
    }

    /* Data reception process */
    do
    {
      if(USCI1_TWI_Wait_TWIF(USCI1_HANDLE, Timeout) == Status_TIMEOUT)            /* Wait for the data to be received */
      {
        return Status_TIMEOUT;
      }

      if(USCI1_GetTWIStatus(USCI1_TWI_SlaveReceivedaData) == SET)           /* Check the status of the state machine */
      {
				/* TWI receive data */
				*(USCI1_HANDLE->pRxBuffPtr.Size_u8 + USCI1_HANDLE->RxXferCount) = US1CON3;
        USCI1_HANDLE->RxXferCount++;
        if(USCI1_HANDLE->RxXferCount == USCI1_HANDLE->RxXferSize - 1)
				/* Disable AA, send NACK to master */
				USCI1_TWI_AcknowledgeConfig(DISABLE);
      }
      else if(USCI1_GetTWIStatus(USCI1_TWI_SlaveIdle) == SET)
      {
        if(USCI1_HANDLE->RxXferCount == USCI1_HANDLE->RxXferSize - 1)
        {
          *(USCI1_HANDLE->pRxBuffPtr.Size_u8 + USCI1_HANDLE->RxXferCount) = US1CON3;
          USCI1_HANDLE->RxXferCount++;
        }
        else
        {
					USCI1_HANDLE->RxState = USCI1_STATE_ERROR;
					/* Disable AA */
					USCI1_TWI_AcknowledgeConfig(DISABLE);
					return Status_ERROR;
        }
      }
      else
      {
				USCI1_HANDLE->RxState = USCI1_STATE_ERROR;
				/* Disable AA */
				USCI1_TWI_AcknowledgeConfig(DISABLE);
				return Status_ERROR;
      }

    }
    while(USCI1_HANDLE->RxXferCount < USCI1_HANDLE->RxXferSize);

    if(USCI1_HANDLE->RxXferCount == USCI1_HANDLE->RxXferSize)
    {
			/* Reception complete */
			USCI1_HANDLE->RxState = USCI1_STATE_READY;
			return Status_OK;
    }
    else
    {
			/* Reception error occurred */
			USCI1_HANDLE->RxState = USCI1_STATE_ERROR;
			return Status_ERROR;
    }
  }
  else
  {
    return Status_BUSY;
  }
}

/**
 * @brief  Call this function in the main function when the master is about to receive a large amount of data using interrupt mode
 * @param  USCI1_HANDLE[in]:Pointer to structure UART1_HandleInfoDef
 * @param  slaveAddr[in]:Slave Address
 * @param  pData[out]:Storage Area for Received Data
 * @param  Size[in]:Amount of Data to be Received
 * @retval Function Execution Status
 *          - Status_ERROR:ERROR
 *          - Status_OK:OK
 *          - Status_BUSY:BUSY
 *          - Status_TIMEOUT:TIMEOUT
 */
StatusTypeDef USCI1_TWI_Master_Receive_IT(USCI1_HandleInfoDef* USCI1_HANDLE, uint8_t slaveAddr, uint8_t* pData, uint8_t Size)
{
  /* Check if a reception process is ongoing */
  if(USCI1_HANDLE->RxState == USCI1_STATE_READY)
  {
    if(((IE2 & 0x01) == 0) || (Size == 0U))
    {
      return Status_ERROR;
    }
    
	/* Disable interrupt */
	IE2 &= ~0x01;
	/* The receiving process is waiting */
	USCI1_HANDLE->RxState = USCI1_STATE_WAIT;			
	/* Clear the flag before sending */
	USCI1_ClearFlag(USCI1_TWI_FLAG_TWIF);	
	/* Point to the address of the data to be received */
	USCI1_HANDLE->pRxBuffPtr.Size_u8 = pData;
	/* Update the amount of data to be received */
	USCI1_HANDLE->RxXferSize = Size;
	/* Reset the receive counter */
	USCI1_HANDLE->RxXferCount = 0;
	/* Enable AA */
	USCI1_TWI_AcknowledgeConfig(ENABLE);
	/* Send start signal */
	USCI1_TWI_Start();

    if(USCI1_TWI_Wait_TWIF(USCI1_HANDLE, 0xFFFF) == Status_TIMEOUT)            /* Wait for the start signal to be sent */
    {
			/* Whether or not it is sent, it is necessary to send the end signal to prevent the master from occupying the bus */
			/* Disable AA */
			USCI1_TWI_AcknowledgeConfig(DISABLE);
			USCI1_TWI_MasterModeStop();
			/* Enable interrupt */
			IE2 |= 0x01;
			return Status_TIMEOUT;
    }

    if(USCI1_GetTWIStatus(USCI1_TWI_MasterSendAddress) == RESET)           /* Check the status of the state machine */
    {
			USCI1_HANDLE->TxState = USCI1_STATE_ERROR;
			/* Whether or not it is sent, it is necessary to send the end signal to prevent the master from occupying the bus */
			/* Disable AA */
			USCI1_TWI_AcknowledgeConfig(DISABLE);
			USCI1_TWI_MasterModeStop();
			/* Enable interrupt */
			IE2 |= 0x01;
			return Status_ERROR;
    }

		/* Send address frame process */
		/* Enable interrupt */
		IE2 |= 0x01;
		/* Send address and read/write bit */
		US1CON3 = (slaveAddr << 1) | 0x01;

    return Status_OK;
  }
  else
  {
    return Status_BUSY;
  }
}

/**
 * @brief  Receive 8-bit data in master interrupt mode when receiving a large amount of data
 * @param  USCI1_HANDLE[in]:Pointer to structure UART1_HandleInfoDef
 * @retval Function Execution Status
 *          - Status_ERROR:ERROR
 *          - Status_OK:OK
 *          - Status_BUSY:BUSY
 */
StatusTypeDef USCI1_TWI_Master_Receive_IRQHandler(USCI1_HandleInfoDef* USCI1_HANDLE)
{
  if(USCI1_HANDLE->RxState == USCI1_STATE_BUSY)
  {
    if(USCI1_GetTWIStatus(USCI1_TWI_MasterReceivedaData) == SET)           /* Check the state machine status */
    {
      if(USCI1_HANDLE->RxXferCount < USCI1_HANDLE->RxXferSize)
      {
				/* TWI receive data */
				*(USCI1_HANDLE->pRxBuffPtr.Size_u8 + USCI1_HANDLE->RxXferCount) = US1CON3;
        USCI1_HANDLE->RxXferCount++;
        if(USCI1_HANDLE->RxXferCount == USCI1_HANDLE->RxXferSize)
        {
					/* Whether or not it is received, it is necessary to send the end signal to prevent the master from occupying the bus */
					/* Disable AA */
					USCI1_TWI_AcknowledgeConfig(DISABLE);
					USCI1_TWI_MasterModeStop();
					/* Reception complete */
					USCI1_HANDLE->RxState = USCI1_STATE_READY;
					return Status_OK;
        }
        return Status_BUSY;
      }
      else
      {
				/* Disable AA */
				USCI1_TWI_AcknowledgeConfig(DISABLE);
				USCI1_TWI_MasterModeStop();
				/* Reception error occurred */
				USCI1_HANDLE->RxState = USCI1_STATE_ERROR;
				return Status_ERROR;
      }
    }
  }
  else if(USCI1_HANDLE->RxState == USCI1_STATE_WAIT)
  {
    if(USCI1_GetTWIStatus(USCI1_TWI_MasterReceivedaData) == SET)
    {
      USCI1_HANDLE->RxState = USCI1_STATE_BUSY;
    }
    return Status_BUSY;
  }
  return Status_ERROR;
}

/**
 * @brief  Call this function in the main function when the slave is about to receive a large amount of data using interrupt mode
 * @param  USCI1_HANDLE[in]:Pointer to structure UART1_HandleInfoDef
 * @param  pData[out]:Storage Area for Received Data
 * @param  Size[in]:Amount of Data to be Received
 * @retval Function Execution Status
 *          - Status_ERROR:ERROR
 *          - Status_OK:OK
 *          - Status_BUSY:BUSY
 */
StatusTypeDef USCI1_TWI_Slave_Receive_IT(USCI1_HandleInfoDef* USCI1_HANDLE, uint8_t* pData, uint8_t Size)
{
  if(USCI1_HANDLE->RxState == USCI1_STATE_READY)
  {
    if(((IE2 & 0x01) == 0) || (Size == 0U))
    {
      return Status_ERROR;
    }
    
		/* Disable AA */
		USCI1_TWI_AcknowledgeConfig(DISABLE);
		/* Clear the flag before receiving */
		USCI1_ClearFlag(USCI1_TWI_FLAG_TWIF);	
		/* The receiving process is waiting */
		USCI1_HANDLE->RxState = USCI1_STATE_WAIT;			
		/* Point to the address of the data to be received */
		USCI1_HANDLE->pRxBuffPtr.Size_u8 = pData;
		/* Update the amount of data to be received */
		USCI1_HANDLE->RxXferSize = Size;
		/* Reset the receive counter */
		USCI1_HANDLE->RxXferCount = 0;
		/* Enable AA */
		USCI1_TWI_AcknowledgeConfig(ENABLE);

    return Status_OK;
  }
  else
  {
    return Status_BUSY;
  }
}

/**
 * @brief  Receive 8-bit data in slave interrupt mode when receiving a large amount of data
 * @param  USCI1_HANDLE[in]:Pointer to structure UART1_HandleInfoDef
 * @retval Function Execution Status
 *          - Status_ERROR:ERROR
 *          - Status_OK:OK
 *          - Status_BUSY:BUSY
 */
StatusTypeDef USCI1_TWI_Slave_Receive_IRQHandler(USCI1_HandleInfoDef* USCI1_HANDLE)
{
  if(USCI1_HANDLE->RxState == USCI1_STATE_BUSY)
  {
    if(USCI1_GetTWIStatus(USCI1_TWI_SlaveReceivedaData) == SET)           /* Check the state machine status */
    {
      if(USCI1_HANDLE->RxXferCount < USCI1_HANDLE->RxXferSize)
      {
				/* TWI send data */
				*(USCI1_HANDLE->pRxBuffPtr.Size_u8 + USCI1_HANDLE->RxXferCount) = US1CON3;
				USCI1_HANDLE->RxXferCount++;
        if(USCI1_HANDLE->RxXferCount == USCI1_HANDLE->RxXferSize - 1)
        {
				/* Disable AA, send NACK to master */
				USCI1_TWI_AcknowledgeConfig(DISABLE);
        }
      }
      else
      {
        USCI1_TWI_AcknowledgeConfig(DISABLE);
        return Status_ERROR;
      }
      return Status_BUSY;
    }
    else if(USCI1_GetTWIStatus(USCI1_TWI_SlaveIdle) == SET)
    {
      if(USCI1_HANDLE->RxXferCount == USCI1_HANDLE->RxXferSize - 1)
      {
				*(USCI1_HANDLE->pRxBuffPtr.Size_u8 + USCI1_HANDLE->RxXferCount) = US1CON3;
				USCI1_HANDLE->RxXferCount++;
				/* Disable AA, send NACK to master */
				USCI1_TWI_AcknowledgeConfig(DISABLE);
				USCI1_HANDLE->RxState = USCI1_STATE_READY;
				return Status_OK;
      }
      else
      {
				/* Disable AA */
				USCI1_TWI_AcknowledgeConfig(DISABLE);
				USCI1_HANDLE->RxState = USCI1_STATE_ERROR;
				return Status_ERROR;
      }
    }
    else
    {
			USCI1_HANDLE->RxState = USCI1_STATE_ERROR;
			/* Disable AA */
			USCI1_TWI_AcknowledgeConfig(DISABLE);
			return Status_ERROR;
    }
  }
  else if(USCI1_HANDLE->RxState == USCI1_STATE_WAIT)
  {
    USCI1_HANDLE->RxState = USCI1_STATE_BUSY;
    return Status_BUSY;
  }
  else
  {
    return Status_ERROR;
  }
}

/******************************* UART function *************************************/
/**
 * @brief  UART Initialization Configuration Function
 * @param  UARTFsys[in]: System clock frequency
 * @param  BaudRate[in]: Baud rate
 * @param  Mode[in]: UART1 working mode
 *          - USCI1_UART_Mode_8B: UART is set to 8-bit mode
 *          - USCI1_UART_Mode_10B: UART is set to 10-bit mode
 *          - USCI1_UART_Mode_11B: UART is set to 11-bit mode
 * @param  RxMode[in]: Receive enable selection
 *          - USCI1_UART_RX_ENABLE: UART allows reception
 *          - USCI1_UART_RX_DISABLE: UART prohibits reception
 * @retval None
 */
void USCI1_UART_Init(uint32_t UARTFsys, uint32_t BaudRate, USCI1_UART_Mode_TypeDef Mode,
                     USCI1_UART_RX_TypeDef RxMode)
{
  OTCON |= 0xC0;
  US1CON0 = US1CON0 & 0X0F | Mode | RxMode;

  if(Mode == USCI1_UART_Mode_8B)
  {
    if(BaudRate == USCI1_UART_BaudRate_FsysDIV12)
    {
      US1CON0 &= 0XDF;
    }
    else if(BaudRate == USCI1_UART_BaudRate_FsysDIV4)
    {
      US1CON0 |= 0X20;
    }
  }
  else
  {
    US1CON2 = UARTFsys / BaudRate / 256;
    US1CON1 = UARTFsys / BaudRate % 256;
  }
}


/**
 * @brief  USCI1 UART1 Send 8-bit Data
 * @param  Data[in]:Data to be sent
 * @retval None
 */
void USCI1_UART_SendData8(uint8_t Data)
{
  US1CON3 = Data;
}

/**
 * @brief  Get the value from US1CON3
 * @param  None
 * @retval 8-bit data received by UART
 */
uint8_t USCI1_UART_ReceiveData8(void)
{
  return US1CON3;
}

/**
 * @brief  UART Send 9-bit Data
 * @param  Data[in]: Data to be sent
 * @retval None
 */
void USCI1_UART_SendData9(uint16_t Data)
{
  uint8_t Data_9Bit;
  Data_9Bit = (Data >> 8);

  if(Data_9Bit)
  {
    US1CON0 |= 0x08;
  }
  else
  {
    US1CON0 &= 0xf7;
  }

  US1CON3 = (uint8_t)Data;
}


/**
 * @brief  Get the value from US1CON3 and the ninth bit
 * @param  None
 * @retval Received data
 */
uint16_t USCI1_UART_ReceiveData9(void)
{
  uint16_t Data9;
  Data9 = US1CON3 + (((uint16_t)(US1CON0 & 0X04) & 0x00FF) << 6);
  return Data9;
}

/**
 * @brief  Send a large amount of data in UART polling mode
 * @param  USCI1_HANDLE[in]:Pointer to structure UART1_HandleInfoDef
 * @param  pData[out]:Storage Area for Received Data
 * @param  Size[in]:Amount of Data to be Received
 * @param  timeout[in]:Timeout Time Setting
 * @retval Function Execution Status
 *          - Status_ERROR:ERROR
 *          - Status_OK:OK
 *          - Status_BUSY:BUSY
 *          - Status_TIMEOUT:TIMEOUT
 */
StatusTypeDef USCI1_UART_Transmit(USCI1_HandleInfoDef* USCI1_HANDLE, uint8_t* pData, uint8_t Size, uint32_t Timeout)
{
  uint32_t delaytime = 0;
  /* Check if a transmission process is ongoing */
  if(USCI1_HANDLE->TxState == USCI1_STATE_READY)
  {
    /* Check if the amount of data to be sent is 0 */
    if(((IE2 & 0x01) != 0) || (Size == 0U))
    {
      return  Status_ERROR;
    }
		/* The transmission process is busy */
		USCI1_HANDLE->TxState = USCI1_STATE_BUSY;			
		/* Clear the transmission interrupt flag before sending */
		USCI1_ClearFlag(USCI1_UART_FLAG_TI);
		/* Point to the address of the data to be sent */
		USCI1_HANDLE->pTxBuffPtr.Size_u8 = pData;
		/* Update the amount of data to be sent */
		USCI1_HANDLE->TxXferSize = Size;
		/* Reset the send counter */
		USCI1_HANDLE->TxXferCount = 0;

    while(USCI1_HANDLE->TxXferCount < USCI1_HANDLE->TxXferSize)/* Check if all data has been received */
    {
      if((US1CON0 & 0xC0) == USCI1_UART_Mode_11B)
      {
        /* Send 9-bit data */
        USCI1_UART_SendData9(*(USCI1_HANDLE->pTxBuffPtr.Size_u16 + USCI1_HANDLE->TxXferCount));
      }
      else
      {
        /* Send 8-bit data */
        USCI1_UART_SendData8(*(USCI1_HANDLE->pTxBuffPtr.Size_u8 + USCI1_HANDLE->TxXferCount));
      }

      /* Wait for transmission to complete */
      delaytime = 0;
      while(!(US1CON0 & 0x02))
      {
        if(delaytime++ > Timeout)
        {
			/* Transmission timeout */
			USCI1_HANDLE->TxState = USCI1_STATE_TIMEOUT;
			return Status_TIMEOUT;
        }
      }

		/* Clear the transmission interrupt flag */
		USCI1_ClearFlag(USCI1_UART_FLAG_TI);
		/* Count the amount of data sent */
		USCI1_HANDLE->TxXferCount ++;
    }

    if(USCI1_HANDLE->TxXferCount == USCI1_HANDLE->TxXferSize)
    {
			/* Transmission complete */
			USCI1_HANDLE->TxState = USCI1_STATE_READY;
			return Status_OK;
    }
    else
    {
			/* Transmission error occurred */
			USCI1_HANDLE->TxState = USCI1_STATE_ERROR;
			return Status_ERROR;
    }
  }
  else
  {
		/* Return flag */
		return Status_BUSY;
  }
}

/**
 * @brief  Call this function in the main function when sending a large amount of data in UART interrupt mode
 * @param  USCI1_HANDLE[in]:Pointer to structure UART1_HandleInfoDef
 * @param  pData[out]:Storage Area for Received Data
 * @param  Size[in]:Amount of Data to be Received
 * @retval Function Execution Status
 *          - Status_ERROR:ERROR
 *          - Status_OK:OK
 *          - Status_BUSY:BUSY
 */
StatusTypeDef USCI1_UART_Transmit_IT(USCI1_HandleInfoDef* USCI1_HANDLE, uint8_t* pData, uint8_t Size)
{
  /* Check if a transmission process is ongoing */
  if(USCI1_HANDLE->TxState == USCI1_STATE_READY)
  {
    /* If USCI1 interrupt is not enabled or the size of the data to be sent is 0, return error */
    if(((IE2 & 0x01) == 0) || (Size == 0U))
    {
      return Status_ERROR;
    }

	USCI1_HANDLE->TxState = USCI1_STATE_BUSY;
	/* Point to the address of the data to be sent */
	USCI1_HANDLE->pTxBuffPtr.Size_u8 = pData;
	/* Update the amount of data to be sent */
	USCI1_HANDLE->TxXferSize = Size;
	/* Reset the send counter */
	USCI1_HANDLE->TxXferCount = 0;

    /* Send the first frame of data */
    if((US1CON0 & 0xC0) == USCI1_UART_Mode_11B)
    {
      /* Send 9-bit data */
      USCI1_UART_SendData9(*(USCI1_HANDLE->pTxBuffPtr.Size_u16 + USCI1_HANDLE->TxXferCount));
    }
    else
    {
      /* Send 8-bit data */
      USCI1_UART_SendData8(*(USCI1_HANDLE->pTxBuffPtr.Size_u8 + USCI1_HANDLE->TxXferCount));
    }
    return Status_OK;
  }
  else
  {
		/* Return flag */
		return Status_BUSY;
  }
}

/**
 * @brief  Call this function in the interrupt service function when sending a large amount of data in UART interrupt mode
 * @note   The function call needs to check whether the interrupt flag is set
 * @param  USCI1_HANDLE[in]:Pointer to structure UART1_HandleInfoDef
 * @retval Function Execution Status
 *          - Status_ERROR:ERROR
 *          - Status_OK:OK
 *          - Status_BUSY:BUSY
 */
StatusTypeDef USCI1_UART_Transmit_IRQHandler(USCI1_HandleInfoDef* USCI1_HANDLE)
{
  /* In the transmission thread */
  if(USCI1_HANDLE->TxState == USCI1_STATE_BUSY)
  {
    USCI1_HANDLE->TxXferCount++;
    /* Check if the last transmission was the last one */
    if(USCI1_HANDLE->TxXferCount < USCI1_HANDLE->TxXferSize)
    {
      /* If the amount of data to be sent is not zero, continue sending */
      if((US1CON0 & 0xC0) == USCI1_UART_Mode_11B)
      {
        /* Send 9-bit data */
        USCI1_UART_SendData9(*(USCI1_HANDLE->pTxBuffPtr.Size_u16 + USCI1_HANDLE->TxXferCount));
      }
      else
      {
        /* Send 8-bit data */
        USCI1_UART_SendData8(*(USCI1_HANDLE->pTxBuffPtr.Size_u8 + USCI1_HANDLE->TxXferCount));
      }
      return Status_BUSY;
    }
    else if(USCI1_HANDLE->TxXferCount == USCI1_HANDLE->TxXferSize)
    {
      /* Transmission complete */
      USCI1_HANDLE->TxState = USCI1_STATE_READY;
      return Status_OK;
    }
    else
    {
      /* If the amount of data to be sent is zero and data is still being sent, return error */
      USCI1_HANDLE->TxState = USCI1_STATE_ERROR;
      return Status_ERROR;
    }
  }
  else
  {
    return Status_BUSY;
  }
}

/**
 * @brief  UART receives a large amount of data in polling mode
 * @param  USCI1_HANDLE[in]:Pointer to structure UART1_HandleInfoDef
 * @param  pData[out]:Storage Area for Received Data
 * @param  Size[in]:Amount of Data to be Received
 * @param  timeout[in]:Timeout Time Setting
 * @retval Function Execution Status
 *          - Status_ERROR:ERROR
 *          - Status_OK:OK
 *          - Status_BUSY:BUSY
 *          - Status_TIMEOUT:TIMEOUT
 */
StatusTypeDef USCI1_UART_Receive(USCI1_HandleInfoDef* USCI1_HANDLE, uint8_t* pData, uint8_t Size, uint32_t Timeout)
{
  uint32_t delaytime = 0;
  /* Check if a reception process is ongoing */
  if(USCI1_HANDLE->RxState == USCI1_STATE_READY)
  {
    /* Check the size of the received data and whether the reception is enabled */
    if(((IE2 & 0x01) != 0) || (Size == 0U) || ((US1CON0 & 0x10) != USCI1_UART_RX_ENABLE))
    {
      return  Status_ERROR;
    }
		/* The reception process is busy */
		USCI1_HANDLE->RxState = USCI1_STATE_BUSY;			
		/* Clear the reception interrupt flag before receiving */
		USCI1_ClearFlag(USCI1_UART_FLAG_RI);
		/* Point to the address where the received data will be stored */
		USCI1_HANDLE->pRxBuffPtr.Size_u8 = pData;
		/* Update the amount of data to be received */
		USCI1_HANDLE->RxXferSize = Size;
		/* Reset the receive counter */
		USCI1_HANDLE->RxXferCount = 0;

    while(USCI1_HANDLE->RxXferCount < USCI1_HANDLE->RxXferSize) /* Check if all data has been received */
    {
      if(USCI1_GetFlagStatus(USCI1_UART_FLAG_RI)) /* Check if the receive flag is set */
      {
				/* Clear the receive flag */
				USCI1_ClearFlag(USCI1_UART_FLAG_RI);

        /* If the amount of data to be received is not zero, continue receiving */
        if((US1CON0 & 0xC0) == USCI1_UART_Mode_11B)
        {
          /* Receive 9-bit data */
          *(USCI1_HANDLE->pRxBuffPtr.Size_u16 + USCI1_HANDLE->RxXferCount) = USCI1_UART_ReceiveData9();
        }
        else
        {
          /* Receive 8-bit data */
          *(USCI1_HANDLE->pRxBuffPtr.Size_u8 + USCI1_HANDLE->RxXferCount) = USCI1_UART_ReceiveData8();
        }

		/* Count the amount of data received */
		USCI1_HANDLE->RxXferCount++;
		/* Data received, reset the timeout counter */
		delaytime = 0;
      }
      if(delaytime++ > Timeout)/* If the counter overflows */
      {
				/* Reception timeout */
				USCI1_HANDLE->RxState = USCI1_STATE_TIMEOUT;
        return Status_TIMEOUT;
      }
    }

    if(USCI1_HANDLE->RxXferCount == USCI1_HANDLE->RxXferSize)
    {
			/* Reception complete */
			USCI1_HANDLE->RxState = USCI1_STATE_READY;
			return Status_OK;
    }
    else
		{
			/* Reception error occurred */
			USCI1_HANDLE->RxState = USCI1_STATE_ERROR;
			return Status_ERROR;
    }
  }
  else
  {
		/* Return flag */
		return Status_BUSY;
  }
}

/**
 * @brief  Call this function in the main function when receiving a large amount of data in UART interrupt mode
 * @param  USCI1_HANDLE[in]:Pointer to structure UART1_HandleInfoDef
 * @param  pData[out]:Storage Area for Received Data
 * @param  Size[in]:Amount of Data to be Received
 * @retval Function Execution Status
 *          - Status_ERROR:ERROR
 *          - Status_OK:OK
 *          - Status_BUSY:BUSY
 */
StatusTypeDef USCI1_UART_Receive_IT(USCI1_HandleInfoDef* USCI1_HANDLE, uint8_t* pData, uint8_t Size)
{
  /* Check if a reception process is ongoing */
  if(USCI1_HANDLE->RxState == USCI1_STATE_READY)
  {
    /* If USCI1_UART interrupt is not enabled or the size of the data to be received is 0 or reception is disabled, return error */
    if(((IE2 & 0x01) == 0) || (Size == 0U) || ((US1CON0 & 0x10) != USCI1_UART_RX_ENABLE))
    {
      return Status_ERROR;
    }

		USCI1_HANDLE->RxState = USCI1_STATE_BUSY;
		/* Point to the address where the received data will be stored */
		USCI1_HANDLE->pRxBuffPtr.Size_u8 = pData;
		/* Update the amount of data to be received */
		USCI1_HANDLE->RxXferSize = Size;
		/* Reset the receive counter */
		USCI1_HANDLE->RxXferCount = 0;

    return Status_OK;
  }
  else
  {
	/* Return flag */
	return Status_BUSY;
  }
}

/**
 * @brief  Call this function in the interrupt service function when receiving a large amount of data in UART interrupt mode
 * @note   The function call needs to check whether the interrupt flag is set
 * @param  USCI1_HANDLE[in]:Pointer to structure UART1_HandleInfoDef
 * @retval Function Execution Status
 *          - Status_ERROR:ERROR
 *          - Status_OK:OK
 *          - Status_BUSY:BUSY
 */
StatusTypeDef USCI1_UART_Receive_IRQHandler(USCI1_HandleInfoDef* USCI1_HANDLE)
{
  /* Check if a reception process is ongoing */
  if(USCI1_HANDLE->RxState == USCI1_STATE_BUSY)
  {
    /* In the reception thread, check if the amount of data to be received is 0 */
    if(USCI1_HANDLE->RxXferCount < USCI1_HANDLE->RxXferSize)
    {
      /* If the amount of data to be received is not zero, continue receiving */
      if((US1CON0 & 0xC0) == USCI1_UART_Mode_11B)
      {
        /* Receive 9-bit data */
        *(USCI1_HANDLE->pRxBuffPtr.Size_u16 + USCI1_HANDLE->RxXferCount) = USCI1_UART_ReceiveData9();
      }
      else
      {
        /* Receive 8-bit data */
        *(USCI1_HANDLE->pRxBuffPtr.Size_u8 + USCI1_HANDLE->RxXferCount) = USCI1_UART_ReceiveData8();
	  }
      USCI1_HANDLE->RxXferCount++;
      /* Check if the last reception was the last one */
      if(USCI1_HANDLE->RxXferCount == USCI1_HANDLE->RxXferSize)
      {
        /* Reception complete */
        USCI1_HANDLE->RxState = USCI1_STATE_READY;
        return Status_OK;
      }
      return Status_BUSY;
    }
    else
    {
      /* If the amount of data to be received is zero and data is still being received, return error */
      USCI1_HANDLE->RxState = USCI1_STATE_ERROR;
      return Status_ERROR;
    }
  }
  else
  {
    return Status_BUSY;
  }
}

/********************************* Interrupt-related function for UART operations **************************************************/
/**
 * @brief  USCI1 Interrupt Initialization
 * @param  NewState[in]:new state of the USCI1 interrupts.
 *                  - DISABLE:Function disable
 *                  - ENABLE:Function enable
 * @param  Priority[in]: Interrupt Priority Selection.
 *          - LOW:LOW
 *          - HIGH:HIGH
 * @retval None
 */
void USCI1_ITConfig(FunctionalState NewState, PriorityStatus Priority)
{
  if(NewState != DISABLE)
  {
    IE2 |= 0x01;
  }
  else
  {
    IE2 &= 0xFE;
  }

  /************************************************************/
  if(Priority != LOW)
  {
    IP2 |= 0x01;
  }
  else
  {
    IP2 &= 0xFE;
  }
}

/**
 * @brief  Get USCI1 Flag Status
 * @param  USCI1_FLAG[in]: The flag bit to be obtained
 *              - USCI1_SPI_FLAG_SPIF: SPI data transfer flag SPIF
 *              - USCI1_SPI_FLAG_WCOL: SPI write collision flag WCOL
 *              - USCI1_SPI_FLAG_TXE: SPI transmit buffer empty flag TXE
 *              - USCI1_TWI_FLAG_TWIF: TWI interrupt flag TWIF
 *              - USCI1_TWI_FLAG_GCA: TWI general call address flag GCA
 *              - USCI1_TWI_FLAG_MSTR: TWI master/slave flag MSTR
 *              - USCI1_TWI_FLAG_TXRXnE: TWI transmit/receive flag
 *              - USCI1_UART_FLAG_RI: UART receive interrupt flag RI
 *              - USCI1_UART_FLAG_TI: UART transmit interrupt flag TI
 * @retval USCI1 Interrupt Flag Status.
 *          - RESET
 *          - SET
 */
FlagStatus USCI1_GetFlagStatus(USCI1_Flag_TypeDef USCI1_FLAG)
{
  FlagStatus bitstatus = RESET;
  if((OTCON & 0xC0)==0x40)      /* SPI mode */
  {
#if defined(SC95F8x1x) || defined(SC95F7x1x) || defined(SC95FWxx)    
    if((USCI1_FLAG == USCI1_SPI_FLAG_SPIF) || (USCI1_FLAG == USCI1_SPI_FLAG_WCOL))
    
#elif   defined(SC95F8x2x) || defined(SC95F7x2x) || defined(SC95F8x3x) || defined(SC95F7x3x) || defined (SC95F8x6x) || defined (SC95F7x6x) \
    || defined (SC95F8x1xB) || defined (SC95F7x1xB)  || defined (SC95F7619B) || defined(SC95FS52x) || defined (SC95R602)  || defined (SC95R605) \
    || defined  (SC95F8x7x) || defined(SC95F7x7x)|| defined(SC95R503)  || defined	(SC95R506) 
    
    if((USCI1_FLAG == USCI1_SPI_FLAG_SPIF) || (USCI1_FLAG == USCI1_SPI_FLAG_WCOL) || (USCI1_FLAG == USCI1_SPI_FLAG_TXE))
#endif    
    {
      if((USCI1_FLAG & US1CON1) != (uint8_t)RESET)
      {
        bitstatus = SET;
      }
      else
      {
        bitstatus = RESET;
      }      
    }    
  }else if((OTCON & 0xC0)==0x80)  /* TWI mode */
  {
    if(USCI1_FLAG == USCI1_TWI_FLAG_TXRXnE)
    {
      if((USCI1_FLAG & US1CON1) != (uint8_t)RESET)
      {
        bitstatus = SET;
      }
      else
      {
        bitstatus = RESET;
      }
    }
    else
    {
      if((USCI1_FLAG & US1CON0) != (uint8_t)RESET)
      {
        bitstatus = SET;
      }
      else
      {
        bitstatus = RESET;
      }
    }
  }else if((OTCON & 0xC0)==0xC0)  /* UART mode */
  {
    if((USCI1_FLAG & US1CON0) != (uint8_t)RESET)
    {
      bitstatus = SET;
    }
    else
    {
      bitstatus = RESET;
    }
  }
  return bitstatus;
}

/**
 * @brief  Clear USCI1 Flag Status
 * @param  USCI1_FLAG[in]: The flag bit to be cleared
 *              - USCI1_SPI_FLAG_SPIF: SPI data transfer flag SPIF
 *              - USCI1_SPI_FLAG_WCOL: SPI write collision flag WCOL
 *              - USCI1_SPI_FLAG_TXE: SPI transmit buffer empty flag TXE
 *              - USCI1_TWI_FLAG_TWIF: TWI interrupt flag TWIF
 *              - USCI1_TWI_FLAG_GCA: TWI general call address flag GCA
 *              - USCI1_TWI_FLAG_MSTR: TWI master/slave flag MSTR
 *              - USCI1_TWI_FLAG_TXRXnE: TWI transmit/receive flag
 *              - USCI1_UART_FLAG_RI: UART receive interrupt flag RI
 *              - USCI1_UART_FLAG_TI: UART transmit interrupt flag TI
 * @retval None
 */
void USCI1_ClearFlag(USCI1_Flag_TypeDef USCI1_FLAG)
{
  if((OTCON & 0xC0)==0x40)      /* SPI mode */
  {
#if defined(SC95F8x1x) || defined(SC95F7x1x) || defined(SC95FWxx)
    
    if((USCI1_FLAG == USCI1_SPI_FLAG_SPIF) || (USCI1_FLAG == USCI1_SPI_FLAG_WCOL))

#elif   defined(SC95F8x2x) || defined(SC95F7x2x) || defined(SC95F8x3x) || defined(SC95F7x3x) || defined (SC95F8x6x) || defined (SC95F7x6x) \
    || defined (SC95F8x1xB) || defined (SC95F7x1xB)  || defined (SC95F7619B) || defined(SC95FS52x) || defined (SC95R602)  || defined (SC95R605) \
    || defined  (SC95F8x7x) || defined(SC95F7x7x)|| defined(SC95R503)  || defined	(SC95R506) 
    
    if((USCI1_FLAG == USCI1_SPI_FLAG_SPIF) || (USCI1_FLAG == USCI1_SPI_FLAG_WCOL) || (USCI1_FLAG == USCI1_SPI_FLAG_TXE))
#endif
    {
		/* Operate the register US1CON1 */
		US1CON1 &= (~USCI1_FLAG);
    }        
  }else if((OTCON & 0xC0)==0x80)  /* TWI mode */
  {
    if(USCI1_FLAG == USCI1_TWI_FLAG_TXRXnE)
    {
			/* Operate the register US1CON1 */
			US1CON1 &= (~USCI1_FLAG);
    }
    else
    {
			/* Operate the register US1CON0 */
			US1CON0 &= (~USCI1_FLAG);
    }    
  }else if((OTCON & 0xC0)==0xC0)  /* UART mode */
  {
    if((USCI1_FLAG == USCI1_UART_FLAG_TI) || (USCI1_FLAG == USCI1_UART_FLAG_RI))
    {
#if defined(SC95F8x3x) || defined(SC95F7x3x) || defined (SC95F8x6x) || defined (SC95F7x6x)  || defined (SC95F8x1xB) || defined (SC95F7x1xB)\
  || defined (SC95R602)  || defined (SC95R605) || defined (SC95F8x7x) || defined (SC95F7x7x)|| defined(SC95R503)  || defined	(SC95R506) 
      if(((USCI1_FLAG & USCI1_UART_FLAG_TI)&US1CON0))
      {
        US1CON0 &=0xFE;
      }
      if(((USCI1_FLAG & USCI1_UART_FLAG_RI)&US1CON0))
      {
        US1CON0 &=0xFD;
      }
#else
		/* Write 0 to clear */
		US1CON0 &= (~USCI1_FLAG);
#endif
    }
  }
}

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

