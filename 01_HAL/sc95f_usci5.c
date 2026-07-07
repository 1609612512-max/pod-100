/**
 ******************************************************************************
 * @file    sc95f_USCI5.c
 * @author  SOC AE Team
 * @version V1.1.0
 * @date    2026-2-28
 * @brief   USCI5 function module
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
#include "sc95f_usci5.h"
/** @addtogroup sc95f_StdPeriph_Driver
 * @{
 */
 
/** @defgroup USCI5
 * @brief USCI5 driver modules
 * @{
 */

/** @defgroup USCI5_Functions
 * @{
 */
 
  /** @defgroup USCI5_Group1 Initialization and Configuration functions
 *  @brief Initialization and Configuration functions
 *
@verbatim
 ====================================================================================================
                     ##### USCI5 SPI Initialization and Configuration functions #####
 ====================================================================================================
@endverbatim
  * @{
  */
#if defined (SC95F8x6x) || defined (SC95F7x6x)  || defined (SC95F8x1xB) || defined (SC95F7x1xB) || defined (SC95F7619B)\
 || defined (SC95R602)  || defined (SC95R605)
 
#define Select_USCI5()          \
  do {                       \
    USXINX &= 0xF8;          \
    USXINX |= 0X05;          \
  } while(0)

#define USCI5_SetNull() TMCON = (TMCON & 0X3F)
#define USCI5_SetSPI()	TMCON = (TMCON & 0X3F) | 0X40
#define USCI5_SetTWI()	TMCON = (TMCON & 0X3F) | 0X80
#define USCI5_SetUART()	TMCON = (TMCON & 0X3F) | 0XC0

#define US5CON0 USXCON0
#define US5CON1 USXCON1
#define US5CON2 USXCON2
#define US5CON3 USXCON3

/**
 * @brief  DeInitializes the USCI5 peripheral 
 * @param  None
 * @retval None
 */
void USCI5_DeInit(void)
{
  Select_USCI5();
  USCI5_SetNull();
  US5CON0 = 0X00;
  US5CON1 = 0X00;
  US5CON2 = 0X00;
  US5CON3 = 0X00;
  IE2 &= (~0X10);
  IP2 &= (~0X10);
}

/******************************* SPI function *************************************/
/**
 * @brief  Initialize the SPI peripheral registers. 
 * @param  FirstBit[in]:Priority bit transmission selection£¨MSB/LSB£©
 *          - USCI5_SPI_FIRSTBIT_MSB:MSB is transmitted first
 *          - USCI5_SPI_FIRSTBIT_LSB:LSB is transmitted first
 * @param  BaudRatePrescaler[in]:SPI Clock Frequency Selection.
 *          - USCI5_SPI_BAUDRATEPRESCALER_1:SPI clock rate is set to the system clock divided by 1
 *          - USCI5_SPI_BAUDRATEPRESCALER_2:SPI clock rate is set to the system clock divided by 2
 *          - USCI5_SPI_BAUDRATEPRESCALER_4:SPI clock rate is set to the system clock divided by 4
 *          - USCI5_SPI_BAUDRATEPRESCALER_8:SPI clock rate is set to the system clock divided by 8
 *          - USCI5_SPI_BAUDRATEPRESCALER_16:SPI clock rate is set to the system clock divided by 16
 *          - USCI5_SPI_BAUDRATEPRESCALER_32:SPI clock rate is set to the system clock divided by 32
 *          - USCI5_SPI_BAUDRATEPRESCALER_64:SPI clock rate is set to the system clock divided by 64
 *          - USCI5_SPI_BAUDRATEPRESCALER_128:SPI clock rate is set to the system clock divided by 128
 * @param  Mode[in]:SPI Work Mode Selection
 *          - USCI5_SPI_MODE_MASTER:SPI Master Mode Selected
 *          - USCI5_SPI_MODE_SLAVE:SPI slave  Mode Selected
 * @param  ClockPolarity[in]:SPI Clock Polarity Selection
 *          - USCI5_SPI_CLOCKPOLARITY_LOW:SPI Clock Polarity is set to low level during idle state
 *          - USCI5_SPI_CLOCKPOLARITY_HIGH:SPI Clock Polarity is set to high level during idle state
 * @param  ClockPhase[in]:SPI Clock Phase Selection
 *          - USCI5_SPI_CLOCKPHASE_1EDGE:Data is captured on the first SCK edge
 *          - USCI5_SPI_CLOCKPHASE_2EDGE:Data is captured on the second SCK edge
 * @param  SPI_TXE_INT[in]:SPI Transmit Buffer Interrupt Enable Selection
 *          - USCI5_SPI_TXE_DISINT:Transmit interrupt is not allowed
 *          - USCI5_SPI_TXE_ENINT:Transmit interrupt is allowed
 * @param  TransmissionMode[in]:TransmissionMode
 *          - USCI5_SPI_DATA8:SPI 8-bit transmission mode
 *          - USCI5_SPI_DATA16:SPI 16-bit transmission mode
 * @retval None
 */
void USCI5_SPI_Init(USCI5_SPI_FirstBit_TypeDef FirstBit,
                    USCI5_SPI_BaudRatePrescaler_TypeDef BaudRatePrescaler, USCI5_SPI_Mode_TypeDef Mode,
                    USCI5_SPI_ClockPolarity_TypeDef ClockPolarity, USCI5_SPI_ClockPhase_TypeDef ClockPhase,
                    USCI5_SPI_TXE_INT_TypeDef SPI_TXE_INT, USCI5_TransmissionMode_TypeDef TransmissionMode)
{
  /* Select to control USCI5 */
  Select_USCI5();
  /* USCI5 is configured as SPI mode */
  USCI5_SetSPI();
  /* The SPI_TXE_INT feature is invalid on the SC95FXX1X chip	*/
  SPI_TXE_INT = USCI5_SPI_TXE_DISINT; 
  US5CON1 = US5CON1 & (~0X06) | FirstBit | TransmissionMode;
  US5CON0 = US5CON0 & 0X80 | BaudRatePrescaler | Mode | ClockPolarity | ClockPhase;
}


/**
 * @}
 */
/* End of USCI5_Group1.	*/

/** @defgroup USCI5_Group1 Base functions
 *  @brief   USCI5 functions
 *
@verbatim
 ===============================================================================
                     ##### USCI5_SPI Base functions #####
 ===============================================================================
@endverbatim
  * @{
  */

/**
 * @brief  SPI Transmission Mode Configuration Function
 * @param  TransmissionMode[in]:Transmission Mode
 *          - USCI5_SPI_DATA8:SPI 8-bit transmission mode
 *          - USCI5_SPI_DATA16:SPI 16-bit transmission mode
 * @retval None
 */
void USCI5_TransmissionMode(USCI5_TransmissionMode_TypeDef TransmissionMode)
{
  /* Select to control USCI5 */
  Select_USCI5();
  /* USCI5 is configured as SPI mode */
  USCI5_SetSPI();
  if(TransmissionMode == USCI5_SPI_DATA8)
  {
    US5CON1 &= 0xFD;
  }
  else
  {
    US5CON1 |= 0x02;
  }
}

/**
 * @brief  SPI Function Switching Function
 * @param  NewState[in]:new state of the SPI peripheral.
 *                  - DISABLE:Function disable
 *                  - ENABLE:Function enable
 * @retval None
 */
void USCI5_SPI_Cmd(FunctionalState NewState)
{
  /* Select to control USCI5 */
  Select_USCI5();
  /* USCI5 is configured as SPI mode */
  USCI5_SetSPI();

  if(NewState != DISABLE)
  {
    US5CON0 |= 0X80;
  }
  else
  {
    US5CON0 &= (~0X80);
  }
}

/**
 * @brief  USCI5 SPI Send Data Function
 * @param  Data[in]:Data to be sent
 * @retval None
 */
void USCI5_SPI_SendData_8(uint8_t Data)
{
  /* Select to control USCI5 */
  Select_USCI5();
  US5CON2 = Data;
}

/**
 * @brief  Get the value from US5CON2
 * @param  None
 * @retval The 8-bit data received by SPI
 */
uint8_t USCI5_SPI_ReceiveData_8(void)
{
  /* Select to control USCI5 */
  Select_USCI5();
  return US5CON2;
}

/**
 * @brief  SPI Send Data via US5CON2
 * @param  Data[in]: Data to be sent
 * @retval None
 */
void USCI5_SPI_SendData_16(uint16_t Data)
{
  /* Select to control USCI5 */
  Select_USCI5();
  US5CON3 = (uint8_t)(Data >> 8);
  US5CON2 = (uint8_t)Data;
}

/**
 * @brief  Get the value from the US5CON2 register.
 * @param  None
 * @retval The 16-bit data received by SPI.
 */
uint16_t USCI5_SPI_ReceiveData_16(void)
{
  uint16_t SPI_data;
  /* Select to control USCI5 */
  Select_USCI5();
	SPI_data = ((uint16_t)US5CON3 << 8) | US5CON2;
  return SPI_data;
}

/**
 * @brief  SPI0 Interrupt Handling
 * @param  USCI5_HANDLE[in]:Pointer to structure UART5_HandleInfoDef
 * @retval Function Execution Status
 *          - Status_ERROR:ERROR
 *          - Status_OK:OK
 *          - Status_BUSY:BUSY
 *          - Status_TIMEOUT:TIMEOUT
 */
StatusTypeDef USCI5_SPI_IRQHandler(USCI5_HandleInfoDef* USCI5_HANDLE)
{
  StatusTypeDef TempStatus = Status_ERROR;
  /* Select to control USCI5 */
  Select_USCI5();

  if(USCI5_HANDLE->RxState == USCI5_STATE_BUSY)
  {
    /* When the data has not been completely received */
    if(USCI5_HANDLE->RxXferCount < USCI5_HANDLE->RxXferSize)
    {
      /* SPI is in 16-bit communication mode */
      if((US5CON1 & USCI5_SPI_DATA16) != 0)
      {
				/* Read 16-bit data */
				*(USCI5_HANDLE->pRxBuffPtr.Size_u16 + USCI5_HANDLE->RxXferCount) = USCI5_SPI_ReceiveData_16();
      }
      /* SPI is in 8-bit communication mode */
      else
      {
				/* Read 8-bit data */
				*(USCI5_HANDLE->pRxBuffPtr.Size_u8 + USCI5_HANDLE->RxXferCount) = USCI5_SPI_ReceiveData_8();
      }

      TempStatus = Status_BUSY;
			/* Upon receiving data, increment the counter by 1 */
      USCI5_HANDLE->RxXferCount++;			

      /* After data transmission is complete, modify the status bit */
      if(USCI5_HANDLE->RxXferCount == USCI5_HANDLE->RxXferSize)
      {
        USCI5_HANDLE->RxState = USCI5_STATE_READY;
        TempStatus =  Status_OK;
      }
    }

    if(USCI5_HANDLE->TxState == USCI5_STATE_BUSY)
    {
			/* Upon receiving data, increment the counter by 1 */
      USCI5_HANDLE->TxXferCount++;			
      /* When the data has not been completely sent */
      if(USCI5_HANDLE->TxXferCount < USCI5_HANDLE->TxXferSize)
      {
        /* SPI is in 16-bit communication mode */
        if((US5CON1 & USCI5_SPI_DATA16) != 0)
        {
					/* Send 16-bit data */
					USCI5_SPI_SendData_16(*(USCI5_HANDLE->pTxBuffPtr.Size_u16 + USCI5_HANDLE->TxXferCount));
        }
        /* SPI is in 8-bit communication mode */
        else
        {
					/* Send 8-bit data */
					USCI5_SPI_SendData_8(*(USCI5_HANDLE->pTxBuffPtr.Size_u8 + USCI5_HANDLE->TxXferCount));
        }
        TempStatus = Status_BUSY;
      }
      /* After data transmission is complete, modify the status bit */
      else if(USCI5_HANDLE->TxXferCount == USCI5_HANDLE->TxXferSize)
      {
        USCI5_HANDLE->TxState = USCI5_STATE_READY;
        TempStatus = Status_OK;
      }
    }
    /* When SPI is in master mode, SPI needs to send data to receive data synchronously */
    else if(USCI5_HANDLE->RxXferSize)
    {
      USCI5_SPI_SendData_8(0x00);
    }
  }
  return TempStatus;
}

/**
 * @brief  SPI Polling Mode for Receiving Large Amounts of Data
 * @param  USCI5_HANDLE[in]:Pointer to structure UART5_HandleInfoDef
 * @param  pData[out]:Storage Area for Received Data
 * @param  Size[in]:Amount of Data to be Received
 * @param  timeout[in]:Timeout Time Setting
 * @retval Function Execution Status
 *          - USCI5_STATE_ERROR:USCI5_ERROR
 *          - Status_ERROR:ERROR
 *          - Status_OK:OK
 *          - Status_BUSY:BUSY
 *          - USCI5_STATE_TIMEOUT:USCI5_TIMEOUT
 *          - Status_TIMEOUT:TIMEOUT
 */
StatusTypeDef USCI5_SPI_Receive(USCI5_HandleInfoDef* USCI5_HANDLE, uint8_t* pData, uint8_t Size, uint32_t Timeout)
{
  uint32_t TimeoutCnt = 0;
  /* Select to control USCI5 */
  Select_USCI5();

  if(USCI5_HANDLE->RxState == USCI5_STATE_READY)
  {
    /* The length of the data to be sent must be greater than 0, otherwise return an error status */
    if((IE2 & 0x10 != 0) || (Size == 0U))
    {
      return USCI5_STATE_ERROR;
    }

    /* When SPI acts as a master, receiving data must be preceded by sending data */
    if((USXCON0 & USCI5_SPI_MODE_MASTER) != 0)
    {
	  /* Jump to the blocking mode data transmission and reception function */
      return USCI5_SPI_TransmitReceive(USCI5_HANDLE, pData, pData, Size, Timeout);			
    }
		/* Transmission process is busy */
		USCI5_HANDLE->RxState = USCI5_STATE_BUSY;			
		/* Clear the receive interrupt flag before receiving */
		USCI5_ClearFlag(USCI5_SPI_FLAG_SPIF);			 
		/* Point to the address of the data to be sent */
		USCI5_HANDLE->pRxBuffPtr.Size_u8 = pData;			
		/* Update the amount of data to be sent */
		USCI5_HANDLE->RxXferSize = Size;			
		/* Reset the send counter to zero */
		USCI5_HANDLE->RxXferCount = 0;			

    while(USCI5_HANDLE->RxXferCount < USCI5_HANDLE->RxXferSize)
    {
      /* Wait for the SPI interrupt flag to be set */
      if(USCI5_GetFlagStatus(USCI5_SPI_FLAG_SPIF))
      {
        /* SPI is in 16-bit communication mode */
        if((US5CON1 & USCI5_SPI_DATA16) != 0)
        {
					/* Read 16-bit data and address auto-increment */
					*(USCI5_HANDLE->pRxBuffPtr.Size_u16 + USCI5_HANDLE->RxXferCount) = USCI5_SPI_ReceiveData_16();
        }
        /* SPI is in 8-bit communication mode */
        else
        {
					/* Read 8-bit data and address auto-increment */
					*(USCI5_HANDLE->pRxBuffPtr.Size_u8 + USCI5_HANDLE->RxXferCount) = USCI5_SPI_ReceiveData_8();
        }
					/* Clear the flag bit */
					USCI5_ClearFlag(USCI5_SPI_FLAG_SPIF);				
					/* Upon receiving data, increment the counter by 1 */
					USCI5_HANDLE->RxXferCount++;	
					/* Reset the timeout counter to zero */
					TimeoutCnt = 0;			
      }
      else
      {
        /* The timeout counter continuously accumulates until it exceeds the set timeout period */
        if((TimeoutCnt++) > Timeout)
        {
          if(Timeout == 0)
						/* Return a timeout error */
            return USCI5_STATE_TIMEOUT;				
        }
				/* Feed the watchdog function to prevent watchdog reset */
        WDTCON |= 0x10;          
      }
    }
    if(USCI5_HANDLE->RxXferCount == USCI5_HANDLE->RxXferSize)
    {
			/* Reception complete */
      USCI5_HANDLE->RxState = USCI5_STATE_READY;	
      return Status_OK;
    }
    else
    {
      /* Receive error */
      USCI5_HANDLE->RxState = USCI5_STATE_ERROR;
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
 * @param  USCI5_HANDLE[in]:Pointer to structure UART5_HandleInfoDef
 * @param  pData[out]:Storage Area for Received Data
 * @param  Size[in]:Amount of Data to be Received
 * @retval Function Execution Status
 *          - USCI5_STATE_ERROR:USCI5_ERROR
 *          - Status_ERROR:ERROR
 *          - Status_OK:OK
 *          - Status_BUSY:BUSY
 */
StatusTypeDef USCI5_SPI_Receive_IT(USCI5_HandleInfoDef* USCI5_HANDLE, uint8_t* pData, uint8_t Size)
{
/* Select control USCI5 */
Select_USCI5();

  /* Check if a reception process is ongoing */
  if(USCI5_HANDLE->RxState == USCI5_STATE_READY)
  {
    if((IE2 & 0x10 == 0) || (Size == 0U))
    {
      return USCI5_STATE_ERROR;
    }

    /* When SPI acts as a master, receiving data must follow sending data */
    if((US5CON0 & USCI5_SPI_MODE_MASTER) != 0)
    {
			/* Jump to interrupt mode data transmission and reception function */
			return USCI5_SPI_TransmitReceive_IT(USCI5_HANDLE, pData, pData, Size);
    }

		/* Update status to busy in reception */
		USCI5_HANDLE->RxState = USCI5_STATE_BUSY;
		/* Clear interrupt flag */
		USCI5_ClearFlag(USCI5_SPI_FLAG_SPIF);
		/* Pointer to the address of the data to be sent */
		USCI5_HANDLE->pRxBuffPtr.Size_u8 = pData;
		/* Update the amount of data to be sent */
		USCI5_HANDLE->RxXferSize = Size;
		/* Reset send counter */
		USCI5_HANDLE->RxXferCount = 0;

    return Status_OK;
  }
  else
  {
		/* Return status flag */
		return Status_BUSY;
  }
}

/**
 * @brief  SPI Polling Mode for Sending a Large Amount of Data
 * @param  USCI5_HANDLE[in]:Pointer to structure UART5_HandleInfoDef
 * @param  pData[out]:Storage Area for sent Data
 * @param  Size[in]:Amount of Data to be sent
 * @param  timeout[in]:Timeout Time Setting
 * @retval Function Execution Status
 *          - Status_ERROR:ERROR
 *          - Status_OK:OK
 *          - Status_BUSY:BUSY
 *          - Status_TIMEOUT:TIMEOUT
 */
StatusTypeDef USCI5_SPI_Transmit(USCI5_HandleInfoDef* USCI5_HANDLE, uint8_t* pData, uint8_t Size, uint32_t Timeout)
{
  uint32_t TimeoutCnt = 0;

	/* Select control USCI5 */
	Select_USCI5();

  /* Check if a sending process is ongoing */
  if(USCI5_HANDLE->TxState == USCI5_STATE_READY)
  {
    if((IE2 & 0x10 != 0) || (Size == 0U))
    {
      return Status_ERROR;
    }
		/* The sending process is busy */
		USCI5_HANDLE->TxState = USCI5_STATE_BUSY;
		/* Clear the flag before sending */			
		USCI5_ClearFlag(USCI5_SPI_FLAG_SPIF);			  
		/* Pointer to the address of the data to be sent */
		USCI5_HANDLE->pTxBuffPtr.Size_u8 = pData;
		/* Update the amount of data to be sent */
		USCI5_HANDLE->TxXferSize = Size;
		/* Reset send counter */
		USCI5_HANDLE->TxXferCount = 0;

    while(USCI5_HANDLE->TxXferCount < USCI5_HANDLE->TxXferSize) /* Check if all data has been sent */
    {
      if((US5CON1 & USCI5_SPI_DATA16) != 0) /* SPI is in 16-bit communication mode */
      {
				/* Send 16-bit data and increment address */
				USCI5_SPI_SendData_16(*USCI5_HANDLE->pTxBuffPtr.Size_u16 + USCI5_HANDLE->TxXferCount);
      }
      else/* SPI is in 8-bit communication mode */
      {
				/* Send 8-bit data and increment address */
				USCI5_SPI_SendData_8(*USCI5_HANDLE->pTxBuffPtr.Size_u8 + USCI5_HANDLE->TxXferCount);
					}
      while(!USCI5_GetFlagStatus(USCI5_SPI_FLAG_SPIF))			/* Wait for transmission to complete */
      {
        /* The timeout counter continuously accumulates until it exceeds the set timeout period */
        if(TimeoutCnt++ > Timeout)
        {
					/* Transmission timeout */
					USCI5_HANDLE->TxState = USCI5_STATE_TIMEOUT;
          return Status_TIMEOUT;
        }
			/* Feed the watchdog to prevent reset from long wait time */
			WDTCON |= 0x10;
      }
			/* Clear the flag before sending */
			USCI5_ClearFlag(USCI5_SPI_FLAG_SPIF);
			/* Reset the timeout counter */
			TimeoutCnt = 0;
			/* Count the amount of data sent */
			USCI5_HANDLE->TxXferCount++;
    }
    if(USCI5_HANDLE->TxXferCount == USCI5_HANDLE->TxXferSize)
    {
			/* Sending completed */
			USCI5_HANDLE->TxState = USCI5_STATE_READY;
      return Status_OK;
    }
    else
    {
			/* Sending error occurred */
			USCI5_HANDLE->TxState = USCI5_STATE_ERROR;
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
 * @param  USCI5_HANDLE[in]:Pointer to structure UART5_HandleInfoDef
 * @param  pData[out]:Storage Area for sent Data
 * @param  Size[in]:Amount of Data to be sent
 * @retval Function Execution Status
 *          - Status_ERROR:ERROR
 *          - Status_OK:OK
 *          - Status_BUSY:BUSY
 */
StatusTypeDef USCI5_SPI_Transmit_IT(USCI5_HandleInfoDef* USCI5_HANDLE, uint8_t* pData, uint8_t Size)
{

	/* Select control USCI5 */
	Select_USCI5();

  /* Check if a sending process is ongoing */
  if(USCI5_HANDLE->TxState == USCI5_STATE_READY)
  {
    /* If USCI5 interrupt is not enabled or the amount of data to send is zero, return error */
    if((IE2 & 0x10 == 0) || (Size == 0U))
    {
      return Status_ERROR;
    }
		/* The sending process is busy */
		USCI5_HANDLE->TxState = USCI5_STATE_BUSY;			
		/* Clear the interrupt flag */
		USCI5_ClearFlag(USCI5_SPI_FLAG_SPIF);
		/* Pointer to the address of the data to be sent */
		USCI5_HANDLE->pTxBuffPtr.Size_u8 = pData;
		/* Update the amount of data to be sent */
		USCI5_HANDLE->TxXferSize = Size;
		/* Reset the send counter to zero */
		USCI5_HANDLE->TxXferCount = 0;

    /* Send the first byte of data */
    /* SPI is in 16-bit communication mode */
    if((US5CON1 & USCI5_SPI_DATA16) != 0)
    {
      USCI5_SPI_SendData_16(*(USCI5_HANDLE->pTxBuffPtr.Size_u16));
    }
    /* SPI is in 8-bit communication mode */
    else
    {
      USCI5_SPI_SendData_8(*(USCI5_HANDLE->pTxBuffPtr.Size_u8));
    }

    return Status_OK;
  }
  else
  {
	/* Update status to busy state */
	return  Status_BUSY;
  }
}

/**
 * @brief  Transmit and receive a certain amount of data in blocking mode
 * @param  USCI5_HANDLE[in]:Pointer to structure UART5_HandleInfoDef
 * @param  pTxData[in]:Pointer to the send data buffer
 * @param  pRxData[in]:Pointer to the receive data buffer
 * @param  Size[in]:Amount of Data to be Received
 * @param  timeout[in]:Timeout Time Setting
 * @retval Function Execution Status
 *          - Status_ERROR:ERROR
 *          - Status_OK:OK
 *          - Status_TIMEOUT:TIMEOUT
 */
StatusTypeDef USCI5_SPI_TransmitReceive(USCI5_HandleInfoDef* USCI5_HANDLE, uint8_t* pTxData, uint8_t* pRxData, uint8_t Size, uint32_t Timeout)
{
  uint32_t TimeoutCnt = 0;

	/* Select control USCI5 */
	Select_USCI5();

  /* Check if a sending process is ongoing */
  if((USCI5_HANDLE->TxState == USCI5_STATE_READY) && (USCI5_HANDLE->RxState == USCI5_STATE_READY))
  {

    if((IE2 & 0x10 != 0) || (Size == 0U))
    {
      return  Status_ERROR;
    }
		/* The sending process is busy */
		USCI5_HANDLE->TxState = USCI5_HANDLE->RxState = USCI5_STATE_BUSY;			
		/* Clear the interrupt flag */
		USCI5_ClearFlag(USCI5_SPI_FLAG_SPIF);
		/* Pointer to the address of the data to be sent */
		USCI5_HANDLE->pTxBuffPtr.Size_u8 = pTxData;
		/* Pointer to the address of the data to be received */
		USCI5_HANDLE->pRxBuffPtr.Size_u8 = pRxData;
		/* Update the amount of data to be sent */
		USCI5_HANDLE->TxXferSize = USCI5_HANDLE->RxXferSize = Size;
		/* Reset send counter to zero */
		USCI5_HANDLE->TxXferCount = USCI5_HANDLE->RxXferCount = 0;

    while(USCI5_HANDLE->TxXferCount < USCI5_HANDLE->TxXferSize)
    {

      if((US0CON1 & USCI5_SPI_DATA16) != 0)
      {
				/* Send 16-bit data and increment address */
				USCI5_SPI_SendData_16(*(USCI5_HANDLE->pTxBuffPtr.Size_u16 + USCI5_HANDLE->TxXferCount));
        while(!USCI5_GetFlagStatus(USCI5_SPI_FLAG_SPIF))			/* Wait for transmission to complete */
        {
          /* Check if timeout has occurred */
          if(TimeoutCnt++ > Timeout)
          {
						/* Receive error */
						USCI5_HANDLE->RxState = USCI5_STATE_TIMEOUT;
						/* Return a timeout error */
						return Status_TIMEOUT;				
          }
		/* Feed the watchdog to prevent reset from long wait time */
		WDTCON |= 0x10;
        }
				/* Clear the flag before sending */
				USCI5_ClearFlag(USCI5_SPI_FLAG_SPIF);
				/* Receive 16-bit data */
				*(USCI5_HANDLE->pRxBuffPtr.Size_u16 + USCI5_HANDLE->RxXferCount) = USCI5_SPI_ReceiveData_16();
      }
      else
      {
				/* Send 8-bit data and increment address */
				USCI5_SPI_SendData_8(*(USCI5_HANDLE->pTxBuffPtr.Size_u8 + USCI5_HANDLE->TxXferCount));
        while(!USCI5_GetFlagStatus(USCI5_SPI_FLAG_SPIF))			/* Wait for transmission to complete */
        {
          /* Check if timeout has occurred */
          if(TimeoutCnt++ > Timeout)
          {
						/* Receive error */
						USCI5_HANDLE->RxState = USCI5_STATE_TIMEOUT;
						/* Return a timeout error */
						return Status_TIMEOUT;				
          }
	/* Feed the watchdog to prevent reset from long wait time */
	WDTCON |= 0x10;
        }
	/* Clear the flag before sending */
	USCI5_ClearFlag(USCI5_SPI_FLAG_SPIF);
	/* Receive 8-bit data */
	*(USCI5_HANDLE->pRxBuffPtr.Size_u8 + USCI5_HANDLE->RxXferCount) = USCI5_SPI_ReceiveData_8();
      }
		/* Reset the timeout counter */
		TimeoutCnt = 0;
		/* Increment the sent data count */
		USCI5_HANDLE->TxXferCount++;
		/* Increment the received data count */
		USCI5_HANDLE->RxXferCount++;
    }
    if(USCI5_HANDLE->TxXferCount == USCI5_HANDLE->TxXferSize)
    {
			/* Sending completed */
			USCI5_HANDLE->TxState = USCI5_HANDLE->RxState = USCI5_STATE_READY;
      return Status_OK;
    }
    else
    {
			/* Sending error occurred */
			USCI5_HANDLE->TxState = USCI5_STATE_ERROR;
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
 * @param  USCI5_HANDLE[in]:Pointer to structure UART5_HandleInfoDef
 * @param  pTxData[in]:Pointer to the send data buffer
 * @param  pRxData[in]:Pointer to the receive data buffer
 * @param  Size[in]:Amount of Data to be Received
 * @retval Function Execution Status
 *          - Status_ERROR:ERROR
 *          - Status_OK:OK
 */
StatusTypeDef USCI5_SPI_TransmitReceive_IT(USCI5_HandleInfoDef* USCI5_HANDLE, uint8_t* pTxData, uint8_t* pRxData, uint8_t Size)
{
  if((USCI5_HANDLE->TxState == USCI5_STATE_READY) && (USCI5_HANDLE->RxState == USCI5_STATE_READY))
  {
		/* Select control USCI5 */
		Select_USCI5();

    if((IE2 & 0x10 == 0) || (Size == 0U))
    {
      return  Status_ERROR;
    }

		USCI5_SPI_Cmd(DISABLE);
		/* The sending process is busy */
		USCI5_HANDLE->TxState = USCI5_HANDLE->RxState = USCI5_STATE_BUSY;			
		/* Clear the interrupt flag */
		USCI5_ClearFlag(USCI5_SPI_FLAG_SPIF);
		/* Pointer to the address of the data to be sent */
		USCI5_HANDLE->pTxBuffPtr.Size_u8 = pTxData;
		/* Pointer to the address of the data to be received */
		USCI5_HANDLE->pRxBuffPtr.Size_u8 = pRxData;
		/* Update the amount of data to be sent */
		USCI5_HANDLE->TxXferSize = USCI5_HANDLE->RxXferSize = Size;
		/* Reset send counter to zero */
		USCI5_HANDLE->TxXferCount = USCI5_HANDLE->RxXferCount = 0;
		USCI5_SPI_Cmd(ENABLE);

    /* Send the first byte of data */
    /* SPI is in 16-bit communication mode */
    if((US5CON1 & USCI5_SPI_DATA16) != 0)
    {
			/* Send 16-bit data */
			USCI5_SPI_SendData_16(*(USCI5_HANDLE->pTxBuffPtr.Size_u16));
    }
    /* SPI is in 8-bit communication mode */
    else
    {
			/* Send 8-bit data */
			USCI5_SPI_SendData_8(*(USCI5_HANDLE->pTxBuffPtr.Size_u8));
    }
    /* Status remains busy */

    return  Status_OK;
  }
  else
  {
    return Status_ERROR;
  }
}

/******************************* TWI Function *************************************/
/**
 * @brief  USCI5 TWI Slave Initialization Configuration Function
 * @param  TWI_Address[in]: 7-bit slave address configuration when TWI operates as a slave
 * @retval None
 */
void USCI5_TWI_Slave_Init(uint8_t TWI_Address)
{
	/* Select control USCI5 */
	Select_USCI5();
	/* USCI5 configured as TWI mode */
	USCI5_SetTWI();
  US5CON2 = TWI_Address << 1;
}

/**
 * @brief  Set the communication rate in USCI5 TWI Master mode
 * @param  TWI_MasterCommunicationRate[in]: Communication rate in TWI Master mode
 *              - USCI5_TWI_1024: TWI communication rate Fhrc/1024
 *              - USCI5_TWI_512: TWI communication rate Fhrc/512
 *              - USCI5_TWI_256: TWI communication rate Fhrc/256
 *              - USCI5_TWI_128: TWI communication rate Fhrc/128
 *              - USCI5_TWI_64: TWI communication rate Fhrc/64
 *              - USCI5_TWI_32: TWI communication rate Fhrc/32
 *              - USCI5_TWI_16: TWI communication rate Fhrc/16
 * @retval None
 */
void USCI5_TWI_MasterCommunicationRate(USCI5_TWI_MasterCommunicationRate_TypeDef
                                       TWI_MasterCommunicationRate)
{
	/* Select control USCI5 */
	Select_USCI5();
	/* USCI5 configured as TWI mode */
	USCI5_SetTWI();

  US5CON1 = TWI_MasterCommunicationRate;
}

/**
 * @brief  USCI5 TWI Generate Start Condition
 * @param  None
 * @retval None
 */
void USCI5_TWI_Start(void)
{
	/* Select control USCI5 */
	Select_USCI5();
  US5CON1 |= 0x20;
}

/**
 * @brief  USCI5 TWI Master mode stop condition generation
 * @param  None
 * @retval None
 */
void USCI5_TWI_MasterModeStop(void)
{
	/* Select control USCI5 */
	Select_USCI5();
  US5CON1 |= 0x10;
}

/**
 * @brief  USCI5 TWI Slave Clock Stretching Feature
 * @param  NewState[in]:new state of the SPI interrupts.
 *                  - DISABLE:Function disable
 *                  - ENABLE:Function enable
 * @retval None
 */
void USCI5_TWI_SlaveClockExtension(FunctionalState NewState)
{
	/* Select control USCI5 */
	Select_USCI5();
	/* USCI5 configured as TWI mode */
	USCI5_SetTWI();

  if(NewState != DISABLE)
  {
    US5CON1 |= 0x40;
  }
  else
  {
    US5CON1 &= 0XBF;
  }
}

/**
 * @brief  USCI5 TWI Receive Acknowledge Enable Function
 * @param  NewState[in]:new state of the SPI interrupts.
 *                  - DISABLE:Function disable
 *                  - ENABLE:Function enable
 * @retval None
 */
void USCI5_TWI_AcknowledgeConfig(FunctionalState NewState)
{
/* Select control USCI5 */
Select_USCI5();
/* USCI5 configured as TWI mode */
USCI5_SetTWI();

  if(NewState != DISABLE)
  {
    US5CON0 |= 0X08;
  }
  else
  {
    US5CON0 &= 0XF7;
  }
}

/**
 * @brief  TWI General Address Response Enable Function
 * @param  NewState[in]:new state of the TWI interrupts.
 *                  - DISABLE:Function disable
 *                  - ENABLE:Function enable
 * @retval None
 */
void USCI5_TWI_GeneralCallCmd(FunctionalState NewState)
{
	/* Select control USCI5 */
	Select_USCI5();
	/* USCI5 configured as TWI mode */
	USCI5_SetTWI();

  if(NewState != DISABLE)
  {
    US5CON2 |= 0X01;
  }
  else
  {
    US5CON2 &= 0XFE;
  }
}

/**
 * @brief  Read TWI Status
 * @param  USCI5_TWIState[in]: TWI state machine status
 *              - USCI5_TWI_SlaveIdle: Slave is in idle state
 *              - USCI5_TWI_SlaveReceivedaAddress: Slave received address
 *              - USCI5_TWI_SlaveReceivedaData: Slave received data
 *              - USCI5_TWI_SlaveSendData: Slave sends data
 *              - USCI5_TWI_SlaveReceivedaUACK: Slave received UACK
 *              - USCI5_TWI_SlaveDisableACK: Slave disables ACK
 *              - USCI5_TWI_SlaveAddressError: Slave received address error
 *              - USCI5_TWI_MasterIdle: Master is in idle state
 *              - USCI5_TWI_MasterSendAddress: Master sends address
 *              - USCI5_TWI_MasterReceivedaData: Master received data
 *              - USCI5_TWI_MasterSendData: Master sends data
 *              - USCI5_TWI_MasterReceivedaUACK: Master received UACK
 * @retval USCI5_TWI Flag Status
 *              - RESET: Operation not successful
 *              - SET: Operation successful
 */
FlagStatus USCI5_GetTWIStatus(USCI5_TWIState_TypeDef USCI5_TWIState)
{
  if((US5CON0 & 0x07) == USCI5_TWIState)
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
void USCI5_TWI_Cmd(FunctionalState NewState)
{
	/* Select control USCI5 */
	Select_USCI5();
	/* USCI5 configured as TWI mode */
	USCI5_SetTWI();

  if(NewState != DISABLE)
  {
    US5CON0 |= 0X80;
  }
  else
  {
    US5CON0 &= (~0X80);
  }
}

/**
 * @brief  TWI Send Address and Read/Write Type
 * @param  Addr[in]: Address to be sent 0~127
 * @param  RW[in]: Read/Write Type
 *              - USCI5_TWI_Write: Write operation
 *              - USCI5_TWI_Read: Read operation
 * @retval None
 */
void USCI5_TWI_SendAddr(uint8_t Addr, USCI5_TWI_RWType RW)
{
  US5CON3 = (Addr << 1) | RW;
}


/**
 * @brief  TWI Send Data
 * @param  Data[in]: Data to be sent
 * @retval None
 */
void USCI5_TWI_SendData(uint8_t Data)
{
  US5CON3 = Data;
}


/**
 * @brief  Get the value from US5CON3 register
 * @param  None
 * @retval 8-bit data received by TWI
 */
uint8_t USCI5_TWI_ReceiveData(void)
{
  return US5CON3;
}

/**
 * @brief  Wait for the TWIF flag to be set
 * @param  USCI5_HANDLE[in]:Pointer to structure UART5_HandleInfoDef
 * @param  timeout[in]:Timeout Time Setting
 * @retval Function Execution Status
 *          - Status_OK:OK
 *          - Status_TIMEOUT:TIMEOUT
 */
StatusTypeDef USCI5_TWI_Wait_TWIF(USCI5_HandleInfoDef* USCI5_HANDLE, uint32_t Timeout)
{
  uint32_t TimeoutCnt = 0;
	/*Select control of USCI3 */
  Select_USCI5();
  while(!(USCI5_GetFlagStatus(USCI5_TWI_FLAG_TWIF)))			/* Wait for the TWIF flag to be set */
  {
    TimeoutCnt++;
    if(TimeoutCnt > Timeout)
    {
      /* Update state on timeout */
      if(USCI5_HANDLE->TxState == USCI5_STATE_BUSY)
        USCI5_HANDLE->TxState = USCI5_STATE_TIMEOUT;
      if(USCI5_HANDLE->RxState == USCI5_STATE_BUSY)
        USCI5_HANDLE->RxState = USCI5_STATE_TIMEOUT;
      return Status_TIMEOUT;
    }
  }
/* Clear the flag */
USCI5_ClearFlag(USCI5_TWI_FLAG_TWIF);
  return Status_OK;
}

/**
 * @brief  Send 8-bit data in master polling mode when sending a large amount of data
 * @param  USCI5_HANDLE[in]:Pointer to structure USCI5_HandleInfoDef
 * @param  slaveAddr[in]:Slave address
 * @param  pData[out]:Storage Area for sent Data
 * @param  Size[in]:Amount of Data to be sent
 * @param  timeout[in]:Timeout Time Setting
 * @retval Function Execution Status
 *          - Status_ERROR:ERROR
 *          - Status_OK:OK
 *          - Status_BUSY:BUSY
 *          - Status_TIMEOUT:TIMEOUT
 */
StatusTypeDef USCI5_TWI_Master_Transmit(USCI5_HandleInfoDef* USCI5_HANDLE, uint8_t slaveAddr, uint8_t* pData, uint8_t Size, uint32_t Timeout)
{
  Select_USCI5();
  /* Check if a sending process is ongoing */
  if(USCI5_HANDLE->TxState == USCI5_STATE_READY)
  {
    if((IE2 & 0x10 != 0) || (Size == 0U))
    {
      return Status_ERROR;
    }
		/* The sending process is busy */
		USCI5_HANDLE->TxState = USCI5_STATE_BUSY;
		/* Clear the flag before sending */			
		USCI5_ClearFlag(USCI5_TWI_FLAG_TWIF);			  
		/* Pointer to the address of the data to be sent */
		USCI5_HANDLE->pTxBuffPtr.Size_u8 = pData;
		/* Update the amount of data to be sent */
		USCI5_HANDLE->TxXferSize = Size;
		/* Reset the send counter to zero */
		USCI5_HANDLE->TxXferCount = 0;

		/* Send the start signal */
		USCI5_TWI_Start();
    if(USCI5_TWI_Wait_TWIF(USCI5_HANDLE, Timeout) == Status_TIMEOUT)           /* Wait for the start signal to be sent */
    {
      /* Regardless of whether the transmission is complete, a stop signal must be sent to prevent the master from occupying the bus */
      USCI5_TWI_MasterModeStop();
      return Status_TIMEOUT;
    }

    if(USCI5_GetTWIStatus(USCI5_TWI_MasterSendAddress) == RESET)          /* Check the state machine status */
    {
      USCI5_HANDLE->TxState = USCI5_STATE_ERROR;
      /* Regardless of whether the transmission is complete, a stop signal must be sent to prevent the master from occupying the bus */
      USCI5_TWI_MasterModeStop();
      return Status_ERROR;
    }

	/* Send the address and read/write bit */
	US5CON3 = (slaveAddr << 1) & 0xFE;
    if(USCI5_TWI_Wait_TWIF(USCI5_HANDLE, Timeout) == Status_TIMEOUT)           /* Wait for the signal to be sent */
    {
      /* Regardless of whether the transmission is complete, a stop signal must be sent to prevent the master from occupying the bus */
      USCI5_TWI_MasterModeStop();
      return Status_TIMEOUT;
    }

    do
    {
      if(USCI5_GetTWIStatus(USCI5_TWI_MasterSendData) == RESET)          /* Check the state machine status */
      {
        USCI5_HANDLE->TxState = USCI5_STATE_ERROR;
        /* Regardless of whether the transmission is complete, a stop signal must be sent to prevent the master from occupying the bus */
        USCI5_TWI_MasterModeStop();
        return Status_ERROR;
      }
			/* TWI send data */
			US5CON3 = *(USCI5_HANDLE->pTxBuffPtr.Size_u8  + USCI5_HANDLE->TxXferCount);
      if(USCI5_TWI_Wait_TWIF(USCI5_HANDLE, Timeout) == Status_TIMEOUT)           /* Wait for the signal to be sent */
      {
        /* Regardless of whether the transmission is complete, a stop signal must be sent to prevent the master from occupying the bus */
        USCI5_TWI_MasterModeStop();
        return Status_TIMEOUT;
      }
      USCI5_HANDLE->TxXferCount++;
    }
    while(USCI5_HANDLE->TxXferCount < USCI5_HANDLE->TxXferSize);

    /* Regardless of whether the transmission is complete, a stop signal must be sent to prevent the master from occupying the bus */
    USCI5_TWI_MasterModeStop();

    if(USCI5_HANDLE->TxXferCount == USCI5_HANDLE->TxXferSize)
    {
			/* Transmission completed */
			USCI5_HANDLE->TxState = USCI5_STATE_READY;
      return Status_OK;
    }
    else
    {
			/* Sending error occurred */
			USCI5_HANDLE->TxState = USCI5_STATE_ERROR;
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
 * @param  USCI5_HANDLE[in]:Pointer to structure UART5_HandleInfoDef
 * @param  timeout[in]:Timeout Time Setting
 * @retval Function Execution Status
 *          - Status_ERROR:ERROR
 *          - Status_OK:OK
 *          - Status_BUSY:BUSY
 *          - Status_TIMEOUT:TIMEOUT
 */
StatusTypeDef USCI5_TWI_Slave_Transmit(USCI5_HandleInfoDef* USCI5_HANDLE, uint8_t* pData, uint8_t Size, uint32_t Timeout)
{
  /* Check if a sending process is ongoing */
  if(USCI5_HANDLE->TxState == USCI5_STATE_READY)
  {
    if((IE2 & 0x10 != 0) || (Size == 0U))
    {
      return Status_ERROR;
    }
		Select_USCI5();
		/* The sending process is busy */
		USCI5_HANDLE->TxState = USCI5_STATE_BUSY;
		/* Clear the flag before sending */			
		USCI5_ClearFlag(USCI5_TWI_FLAG_TWIF);			  
		/* Pointer to the address of the data to be sent */
		USCI5_HANDLE->pTxBuffPtr.Size_u8 = pData;
		/* Update the amount of data to be sent */
		USCI5_HANDLE->TxXferSize = Size;
		/* Reset the send counter to zero */
		USCI5_HANDLE->TxXferCount = 0;

		/* Enable clock stretching */
		USCI5_TWI_SlaveClockExtension(ENABLE);
		/* Enable ACK bit */
		USCI5_TWI_AcknowledgeConfig(ENABLE);
    if(USCI5_TWI_Wait_TWIF(USCI5_HANDLE, Timeout) == Status_TIMEOUT)            /* Wait for address matching */
    {
			/* Disable ACK */
			USCI5_TWI_AcknowledgeConfig(DISABLE);
      return Status_TIMEOUT;
    }

    do
    {
      if(USCI5_GetTWIStatus(USCI5_TWI_SlaveSendData) == SET)           /* Check the state machine status */
      {

				/* TWI send data */
				US5CON3 = *(USCI5_HANDLE->pTxBuffPtr.Size_u8 + USCI5_HANDLE->TxXferCount);

        if(USCI5_TWI_Wait_TWIF(USCI5_HANDLE, Timeout) == Status_TIMEOUT)             /* Wait for the signal to be sent */
        {
					/* Disable ACK */
					USCI5_TWI_AcknowledgeConfig(DISABLE);
          return Status_TIMEOUT;
        }
        USCI5_HANDLE->TxXferCount++;

        if(USCI5_HANDLE->TxXferCount == USCI5_HANDLE->TxXferSize - 1)

					/* Disable ACK */
					USCI5_TWI_AcknowledgeConfig(DISABLE);

      }
      else if(USCI5_GetTWIStatus(USCI5_TWI_SlaveDisableACK) == SET)
      {

        USCI5_HANDLE->TxXferCount++;
      }
      else
      {
        USCI5_HANDLE->TxState = USCI5_STATE_ERROR;
        return Status_ERROR;
      }
    }
    while(USCI5_HANDLE->TxXferCount < USCI5_HANDLE->TxXferSize);

    if(USCI5_GetTWIStatus(USCI5_TWI_SlaveDisableACK) == RESET)           /* Check the state machine status */
    {
      USCI5_HANDLE->TxState = USCI5_STATE_ERROR;
      return Status_ERROR;
    }

    if(USCI5_HANDLE->TxXferCount == USCI5_HANDLE->TxXferSize)
    {
			/* Transmission completed */
			USCI5_HANDLE->TxState = USCI5_STATE_READY;
      return Status_OK;
    }
    else
    {
			/* Sending error occurred */
			USCI5_HANDLE->TxState = USCI5_STATE_ERROR;
      return Status_ERROR;
    }
  }
  else
  {
    return Status_BUSY;
  }
}

/**
 * @brief  when the master sends a large amount of data using interrupt mode, call this function in the main function
 * @param  USCI5_HANDLE[in]:Pointer to structure UART5_HandleInfoDef
 * @param  slaveAddr[in]:Slave address
 * @param  pData[out]:Storage Area for sent Data
 * @param  Size[in]:Amount of Data to be sent
 * @retval Function Execution Status
 *          - Status_ERROR:ERROR
 *          - Status_OK:OK
 *          - Status_BUSY:BUSY
 *          - Status_TIMEOUT:TIMEOUT
 */
StatusTypeDef USCI5_TWI_Master_Transmit_IT(USCI5_HandleInfoDef* USCI5_HANDLE, uint8_t slaveAddr, uint8_t* pData, uint8_t Size)
{
  if(USCI5_HANDLE->TxState == USCI5_STATE_READY)
  {
    if(((IE2 & 0x10) == 0) || (Size == 0U))
    {
      return Status_ERROR;
    }
    else
    {
		Select_USCI5();
		/* Disable interrupt */
		IE2 &= ~0x10;
		/* The sending process is busy */
		USCI5_HANDLE->TxState = USCI5_STATE_WAIT;
		/* Clear the flag before sending */			
		USCI5_ClearFlag(USCI5_TWI_FLAG_TWIF);			  
		/* Pointer to the address of the data to be sent */
		USCI5_HANDLE->pTxBuffPtr.Size_u8 = pData;
		/* Update the amount of data to be sent */
		USCI5_HANDLE->TxXferSize = Size;
		/* Reset the send counter to zero */
		USCI5_HANDLE->TxXferCount = 0;

		/* Send the start signal */
		USCI5_TWI_Start();

      if(USCI5_TWI_Wait_TWIF(USCI5_HANDLE, 0xFFFFFFFF) == Status_TIMEOUT)            /* Wait for the start signal to be sent */
      {
        /* Regardless of whether the transmission is complete, a stop signal must be sent to prevent the master from occupying the bus */
        USCI5_TWI_MasterModeStop();
		/* Enable interrupt */
		IE2 |= 0x10;
        return Status_TIMEOUT;
      }

      if(USCI5_GetTWIStatus(USCI5_TWI_MasterSendAddress) == RESET)           /* Check the state machine status */
      {
        USCI5_HANDLE->TxState = USCI5_STATE_ERROR;
        /* Regardless of whether the transmission is complete, a stop signal must be sent to prevent the master from occupying the bus */
        USCI5_TWI_MasterModeStop();
		/* Enable interrupt */
		IE2 |= 0x10;
        return Status_ERROR;
      }

		/* Enable interrupt */
		IE2 |= 0x10;
		/* Send address and read/write bit */
		US5CON3 = (slaveAddr << 1) & 0xFE;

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
 * @param  USCI5_HANDLE[in]:Pointer to structure UART5_HandleInfoDef
 * @retval Function Execution Status
 *          - Status_ERROR:ERROR
 *          - Status_OK:OK
 *          - Status_BUSY:BUSY
 */
StatusTypeDef USCI5_TWI_Master_Transmit_IRQHandler(USCI5_HandleInfoDef* USCI5_HANDLE)
{
  if(USCI5_HANDLE->TxState == USCI5_STATE_BUSY)
  {
    if(USCI5_GetTWIStatus(USCI5_TWI_MasterSendData) == SET)
    {
      if(USCI5_HANDLE->TxXferCount < USCI5_HANDLE->TxXferSize)
      {
				/* Address frame also counts as data */
				USCI5_HANDLE->TxXferCount++;
				/* TWI send data */
				US5CON3 = *(USCI5_HANDLE->pTxBuffPtr.Size_u8 + USCI5_HANDLE->TxXferCount);
        return Status_BUSY;
      }
      else if(USCI5_HANDLE->RxXferCount == USCI5_HANDLE->RxXferSize)
      {
        /* Regardless of whether the transmission is complete, a stop signal must be sent to prevent the master from occupying the bus */
        USCI5_TWI_MasterModeStop();
        USCI5_HANDLE->TxState = USCI5_STATE_READY;
        return Status_OK;
      }
      else
      {
        /* Regardless of whether the transmission is complete, a stop signal must be sent to prevent the master from occupying the bus */
        USCI5_TWI_MasterModeStop();
        USCI5_HANDLE->TxState = USCI5_STATE_ERROR;
        return Status_OK;
      }
    }
    else if(USCI5_GetTWIStatus(USCI5_TWI_MasterReceivedaUACK) == SET)
    {
      /* Regardless of whether the transmission is complete, a stop signal must be sent to prevent the master from occupying the bus */
      USCI5_HANDLE->TxXferCount++;
      USCI5_TWI_MasterModeStop();
      if(USCI5_HANDLE->TxXferCount == USCI5_HANDLE->TxXferSize)
      {
        USCI5_HANDLE->TxState = USCI5_STATE_READY;
        return Status_OK;
      }
      else
      {
        USCI5_HANDLE->TxState = USCI5_STATE_ERROR;
        return Status_ERROR;
      }
    }
    else
    {
      USCI5_TWI_MasterModeStop();
      USCI5_HANDLE->TxState = USCI5_STATE_ERROR;
      return Status_ERROR;
    }
  }
  else if(USCI5_HANDLE->TxState == USCI5_STATE_WAIT)
  {
    /* Address successfully acknowledged */
    USCI5_HANDLE->TxState = USCI5_STATE_BUSY;
    US5CON3 = *(USCI5_HANDLE->pTxBuffPtr.Size_u8 + USCI5_HANDLE->TxXferCount);
    return Status_BUSY;
  }
  else
  {
		/* Return status flag */
		return Status_ERROR;
  }
}

/**
 * @brief  Call this function in the main function when the slave sends a large amount of data using interrupt mode
 * @param  USCI5_HANDLE[in]:Pointer to structure UART5_HandleInfoDef
 * @param  pData[out]:Storage Area for sent Data
 * @param  Size[in]:Amount of Data to be sent
 * @retval Function Execution Status
 *          - Status_ERROR:ERROR
 *          - Status_OK:OK
 */
StatusTypeDef USCI5_TWI_Slave_Transmit_IT(USCI5_HandleInfoDef* USCI5_HANDLE, uint8_t* pData, uint8_t Size)
{
  /* Check if a sending process is ongoing */
  if(USCI5_HANDLE->TxState == USCI5_STATE_READY)
  {
    if(((IE2 & 0x10) == 0) || (Size == 0U))
    {
      return Status_ERROR;
    }
    else
    {
		Select_USCI5();

		/* Disable AA */
		USCI5_TWI_AcknowledgeConfig(DISABLE);
		/* Clear the flag before sending */
		USCI5_ClearFlag(USCI5_TWI_FLAG_TWIF);			  
		/* Enable clock stretching */
		USCI5_TWI_SlaveClockExtension(ENABLE);
		/* The sending process is busy */
		USCI5_HANDLE->TxState = USCI5_STATE_WAIT;			
		/* Point to the address of data to be sent */
		USCI5_HANDLE->pTxBuffPtr.Size_u8 = pData;
		/* Update the amount of data to be sent */
		USCI5_HANDLE->TxXferSize = Size;
		/* Reset the send counter */
		USCI5_HANDLE->TxXferCount = 0;

		/* Enable AA */
		USCI5_TWI_AcknowledgeConfig(ENABLE);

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
 * @param  USCI5_HANDLE[in]:Pointer to structure UART5_HandleInfoDef
 * @retval Function Execution Status
 *          - Status_ERROR:ERROR
 *          - Status_OK:OK
 *          - Status_BUSY:BUSY
 */
StatusTypeDef USCI5_TWI_Slave_Transmit_IRQHandler(USCI5_HandleInfoDef* USCI5_HANDLE)
{
  if(USCI5_HANDLE->TxState == USCI5_STATE_BUSY)
  {

    if(USCI5_GetTWIStatus(USCI5_TWI_SlaveSendData) == SET)
    {
      if(USCI5_HANDLE->TxXferCount < USCI5_HANDLE->TxXferSize)
      {
				/* The first interrupt is when the address is received */
				USCI5_HANDLE->TxXferCount++;
        US5CON3 = *(USCI5_HANDLE->pTxBuffPtr.Size_u8 + USCI5_HANDLE->TxXferCount);
        if(USCI5_HANDLE->TxXferCount == USCI5_HANDLE->TxXferSize - 1)
        {
					/* Disable AA enable bit */
					USCI5_TWI_AcknowledgeConfig(DISABLE);
        }
        return Status_BUSY;
      }
      else
      {
				/* Disable AA enable bit */
				USCI5_TWI_AcknowledgeConfig(DISABLE);
        USCI5_HANDLE->TxState = USCI5_STATE_ERROR;
        return Status_ERROR;
      }
    }
    /*
    1. But during data transmission, other programs modify the AA control bit
    2. Received UACK from the host */
    else if((USCI5_GetTWIStatus(USCI5_TWI_SlaveDisableACK) == SET) || (USCI5_GetTWIStatus(USCI5_TWI_SlaveReceivedaUACK) == SET))
    {
		/* Disable AA enable bit */
		USCI5_TWI_AcknowledgeConfig(DISABLE);
		USCI5_HANDLE->TxXferCount++;
      if(USCI5_HANDLE->TxXferCount == USCI5_HANDLE->TxXferSize)			/* All data has been sent */
      {
        USCI5_HANDLE->TxState = USCI5_STATE_READY;
        return Status_OK;
      }
      else
      {
        USCI5_HANDLE->TxState = USCI5_STATE_ERROR;
        return Status_ERROR;
      }
    }
    else
    {
			/* Disable AA enable bit */
			USCI5_TWI_AcknowledgeConfig(DISABLE);
			/* The following cases indicate an error in the sending process
			1. After sending data, received UACK
			2. TWI is not in slave sending state */
			USCI5_HANDLE->TxState = USCI5_STATE_ERROR;
			return Status_ERROR;
    }
  }
  else if(USCI5_HANDLE->TxState == USCI5_STATE_WAIT)
  {
    if(USCI5_GetTWIStatus(USCI5_TWI_SlaveSendData) == SET)
    {
      US5CON3 = *(USCI5_HANDLE->pTxBuffPtr.Size_u8 + USCI5_HANDLE->TxXferCount);
      USCI5_HANDLE->TxState = USCI5_STATE_BUSY;
    }
    return Status_BUSY;
  }
  else
  {
		/* Return status */
		return Status_ERROR;
  }
}

/**
 * @brief  Receive 8-bit data in master polling mode when receiving a large amount of data
 * @param  USCI5_HANDLE[in]:Pointer to structure UART5_HandleInfoDef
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
StatusTypeDef USCI5_TWI_Master_Receive(USCI5_HandleInfoDef* USCI5_HANDLE, uint8_t slaveAddr, uint8_t* pData, uint8_t Size, uint32_t Timeout)
{
  /* Check if a reception process is ongoing */
  if(USCI5_HANDLE->RxState == USCI5_STATE_READY)
  {
    if((IE2 & 0x10 != 0) || (Size == 0U))
    {
      return Status_ERROR;
    }
		Select_USCI5();
		/* The receiving process is busy */
		USCI5_HANDLE->RxState = USCI5_STATE_BUSY;
		/* Clear the flag before receiving */			
		USCI5_ClearFlag(USCI5_TWI_FLAG_TWIF);			  
		/* Enable AA enable bit */
		USCI5_TWI_AcknowledgeConfig(ENABLE);
		/* Point to the address of data to be received */
		USCI5_HANDLE->pRxBuffPtr.Size_u8 = pData;
		/* Update the amount of data to be received */
		USCI5_HANDLE->RxXferSize = Size;
		/* Reset the receive counter */
		USCI5_HANDLE->RxXferCount = 0;

		/* Send start signal */
		USCI5_TWI_Start();
    if(USCI5_TWI_Wait_TWIF(USCI5_HANDLE, Timeout) == Status_TIMEOUT)            /* Wait for start signal to be sent */
    {
      USCI5_TWI_AcknowledgeConfig(DISABLE);
      return Status_TIMEOUT;
    }

    if(USCI5_GetTWIStatus(USCI5_TWI_MasterSendAddress) == RESET)           /* Check state machine status */
    {
      USCI5_HANDLE->RxState = USCI5_STATE_ERROR;
      USCI5_TWI_AcknowledgeConfig(DISABLE);
      return Status_ERROR;
    }

		/* Send address frame process */
		/* Send address and read/write bit */
		US5CON3 = (slaveAddr << 1) | 0x01;
    if(USCI5_TWI_Wait_TWIF(USCI5_HANDLE, Timeout) == Status_TIMEOUT)            /* Wait for signal to be sent */
    {
			/* Regardless of whether the sending is complete, send a stop signal to prevent the master from occupying the bus */
			/* Disable AA enable bit */
			USCI5_TWI_AcknowledgeConfig(DISABLE);
      USCI5_TWI_MasterModeStop();
      return Status_TIMEOUT;
    }

    if(USCI5_GetTWIStatus(USCI5_TWI_MasterReceivedaData) == RESET)           /* Check state machine status */
    {
      USCI5_HANDLE->RxState = USCI5_STATE_ERROR;
			/* Regardless of whether the sending is complete, send a stop signal to prevent the master from occupying the bus */
			/* Disable AA enable bit */
			USCI5_TWI_AcknowledgeConfig(DISABLE);
      USCI5_TWI_MasterModeStop();
      return Status_ERROR;
    }

    /* Data reception process */
    do
    {
      if(USCI5_TWI_Wait_TWIF(USCI5_HANDLE, Timeout) == Status_TIMEOUT)            /* Wait for signal to be sent */
      {
				/* Regardless of whether the sending is complete, send a stop signal to prevent the master from occupying the bus */
				/* Disable AA enable bit */
				USCI5_TWI_AcknowledgeConfig(DISABLE);
        USCI5_TWI_MasterModeStop();
        return Status_TIMEOUT;
      }

      if(USCI5_GetTWIStatus(USCI5_TWI_MasterReceivedaData) == RESET)           /* Check state machine status */
      {
        USCI5_HANDLE->RxState = USCI5_STATE_ERROR;
        /* Regardless of whether the sending is complete, send a stop signal to prevent the master from occupying the bus */
				/* Disable AA enable bit */
				USCI5_TWI_AcknowledgeConfig(DISABLE);
        USCI5_TWI_MasterModeStop();
        return Status_ERROR;
      }

			/* TWI receive data */
			*(USCI5_HANDLE->pRxBuffPtr.Size_u8 + USCI5_HANDLE->RxXferCount) = US5CON3;
      USCI5_HANDLE->RxXferCount++;
      if(USCI5_HANDLE->RxXferCount == USCI5_HANDLE->RxXferSize - 1)
      {
				/* Disable AA */
				USCI5_TWI_AcknowledgeConfig(DISABLE);
        if(USCI5_TWI_Wait_TWIF(USCI5_HANDLE, Timeout) == Status_TIMEOUT)            /* Wait for signal to be sent */
        {
					/* Regardless of whether the sending is complete, send a stop signal to prevent the master from occupying the bus */
					USCI5_TWI_MasterModeStop();
					/* Disable AA enable bit */
					USCI5_TWI_AcknowledgeConfig(DISABLE);
					return Status_TIMEOUT;
        }
        if(USCI5_GetTWIStatus(USCI5_TWI_MasterReceivedaUACK) == RESET)           /* Check state machine status */
        {
					USCI5_HANDLE->RxState = USCI5_STATE_ERROR;
					/* Regardless of whether the sending is complete, send a stop signal to prevent the master from occupying the bus */
					/* Disable AA enable bit */
					USCI5_TWI_AcknowledgeConfig(DISABLE);
					USCI5_TWI_MasterModeStop();
					return Status_ERROR;
        }

			/* TWI receive data */
			*(USCI5_HANDLE->pRxBuffPtr.Size_u8 + USCI5_HANDLE->RxXferCount) = US5CON3;
        USCI5_HANDLE->RxXferCount++;
      }
    }
    while(USCI5_HANDLE->RxXferCount < USCI5_HANDLE->RxXferSize);
		/* Regardless of whether the sending is complete, send a stop signal to prevent the master from occupying the bus */
		/* Disable AA enable bit */
		USCI5_TWI_AcknowledgeConfig(DISABLE);
		USCI5_TWI_MasterModeStop();

    if(USCI5_HANDLE->RxXferCount == USCI5_HANDLE->RxXferSize)
    {
			/* Receiving complete */
			USCI5_HANDLE->RxState = USCI5_STATE_READY;
      return Status_OK;
    }
    else
    {
			/* Receiving error occurred */
			USCI5_HANDLE->RxState = USCI5_STATE_ERROR;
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
 * @param  USCI5_HANDLE[in]:Pointer to structure UART5_HandleInfoDef
 * @param  pData[out]:Storage Area for Received Data
 * @param  Size[in]:Amount of Data to be Received
 * @param  timeout[in]:Timeout Time Setting
 * @retval Function Execution Status
 *          - Status_ERROR:ERROR
 *          - Status_OK:OK
 *          - Status_BUSY:BUSY
 *          - Status_TIMEOUT:TIMEOUT
 */
StatusTypeDef USCI5_TWI_Slave_Receive(USCI5_HandleInfoDef* USCI5_HANDLE, uint8_t* pData, uint8_t Size, uint32_t Timeout)
{
  if(USCI5_HANDLE->RxState == USCI5_STATE_READY)
  {
    if((IE2 & 0x10 != 0) || (Size == 0U))
    {
      return Status_ERROR;
    }
    Select_USCI5();
		/* The receiving process is busy */
		USCI5_HANDLE->RxState = USCI5_STATE_BUSY;
		/* Clear the flag before receiving */			
		USCI5_ClearFlag(USCI5_TWI_FLAG_TWIF);			  
		/* Enable AA enable bit */
		USCI5_TWI_AcknowledgeConfig(ENABLE);
		/* Point to the address of data to be received */
		USCI5_HANDLE->pRxBuffPtr.Size_u8 = pData;
		/* Update the amount of data to be received */
		USCI5_HANDLE->RxXferSize = Size;
		/* Reset the receive counter */
		USCI5_HANDLE->RxXferCount = 0;

    /* Address reception process */
    if(USCI5_TWI_Wait_TWIF(USCI5_HANDLE, Timeout) == Status_TIMEOUT)            /* Wait for signal to be sent */
    {
			/* Regardless of whether the sending is complete, send a stop signal to prevent the master from occupying the bus */
			/* Disable AA enable bit */
			USCI5_TWI_AcknowledgeConfig(DISABLE);
			return Status_TIMEOUT;
    }

    if(USCI5_GetTWIStatus(USCI5_TWI_SlaveReceivedaData) == RESET)           /* Check state machine status */
    {
			USCI5_HANDLE->RxState = USCI5_STATE_ERROR;
			/* Regardless of whether the sending is complete, send a stop signal to prevent the master from occupying the bus */
			/* Disable AA enable bit */
			USCI5_TWI_AcknowledgeConfig(DISABLE);
			return Status_ERROR;
    }

    /* Data reception process */
    do
    {
      if(USCI5_TWI_Wait_TWIF(USCI5_HANDLE, Timeout) == Status_TIMEOUT)            /* Wait for start signal to be sent */
      {
        return Status_TIMEOUT;
      }

      if(USCI5_GetTWIStatus(USCI5_TWI_SlaveReceivedaData) == SET)           /* Check state machine status */
      {
				/* TWI receive data */
				*(USCI5_HANDLE->pRxBuffPtr.Size_u8 + USCI5_HANDLE->RxXferCount) = US5CON3;
        USCI5_HANDLE->RxXferCount++;
        if(USCI5_HANDLE->RxXferCount == USCI5_HANDLE->RxXferSize - 1)
				/* Disable AA, send UAC back to master */
				USCI5_TWI_AcknowledgeConfig(DISABLE);
      }
      else if(USCI5_GetTWIStatus(USCI5_TWI_SlaveIdle) == SET)
      {
        if(USCI5_HANDLE->RxXferCount == USCI5_HANDLE->RxXferSize - 1)
        {
          *(USCI5_HANDLE->pRxBuffPtr.Size_u8 + USCI5_HANDLE->RxXferCount) = US5CON3;
          USCI5_HANDLE->RxXferCount++;
        }
        else
        {
					USCI5_HANDLE->RxState = USCI5_STATE_ERROR;
					/* Disable AA enable bit */
					USCI5_TWI_AcknowledgeConfig(DISABLE);
					return Status_ERROR;
        }
      }
      else
      {
				USCI5_HANDLE->RxState = USCI5_STATE_ERROR;
				/* Disable AA enable bit */
				USCI5_TWI_AcknowledgeConfig(DISABLE);
				return Status_ERROR;
      }

    }
    while(USCI5_HANDLE->RxXferCount < USCI5_HANDLE->RxXferSize);

    if(USCI5_HANDLE->RxXferCount == USCI5_HANDLE->RxXferSize)
    {
			/* Reception complete */
			USCI5_HANDLE->RxState = USCI5_STATE_READY;
			return Status_OK;
    }
    else
    {
			/* Reading error occurred */
			USCI5_HANDLE->RxState = USCI5_STATE_ERROR;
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
 * @param  USCI5_HANDLE[in]:Pointer to structure UART5_HandleInfoDef
 * @param  slaveAddr[in]:Slave Address
 * @param  pData[out]:Storage Area for Received Data
 * @param  Size[in]:Amount of Data to be Received
 * @retval Function Execution Status
 *          - Status_ERROR:ERROR
 *          - Status_OK:OK
 *          - Status_BUSY:BUSY
 *          - Status_TIMEOUT:TIMEOUT
 */
StatusTypeDef USCI5_TWI_Master_Receive_IT(USCI5_HandleInfoDef* USCI5_HANDLE, uint8_t slaveAddr, uint8_t* pData, uint8_t Size)
{
  /* Check if a reception process is ongoing */
  if(USCI5_HANDLE->RxState == USCI5_STATE_READY)
  {
    if(((IE2 & 0x10) == 0) || (Size == 0U))
    {
      return Status_ERROR;
    }
	Select_USCI5();
	/* Disable interrupt */
	IE2 &= ~0x10;
	/* The receiving process is busy */
	USCI5_HANDLE->RxState = USCI5_STATE_WAIT;
	/* Clear the flag before receiving */			
	USCI5_ClearFlag(USCI5_TWI_FLAG_TWIF);			  
	/* Point to the address of data to be received */
	USCI5_HANDLE->pRxBuffPtr.Size_u8 = pData;
	/* Update the amount of data to be received */
	USCI5_HANDLE->RxXferSize = Size;
	/* Reset the receive counter */
	USCI5_HANDLE->RxXferCount = 0;
	/* Enable AA */
	USCI5_TWI_AcknowledgeConfig(ENABLE);
	/* Send start signal */
	USCI5_TWI_Start();

    if(USCI5_TWI_Wait_TWIF(USCI5_HANDLE, 0xFFFF) == Status_TIMEOUT)            /* Wait for start signal to be sent */
    {
			/* Regardless of whether the sending is complete, send a stop signal to prevent the master from occupying the bus */
			/* Disable AA enable bit */
			USCI5_TWI_AcknowledgeConfig(DISABLE);
			USCI5_TWI_MasterModeStop();
			/* Enable interrupt */
			IE2 |= 0x10;
      return Status_TIMEOUT;
    }

    if(USCI5_GetTWIStatus(USCI5_TWI_MasterSendAddress) == RESET)           /* Check state machine status */
    {
			USCI5_HANDLE->TxState = USCI5_STATE_ERROR;
			/* Regardless of whether the sending is complete, send a stop signal to prevent the master from occupying the bus */
			/* Disable AA enable bit */
			USCI5_TWI_AcknowledgeConfig(DISABLE);
			USCI5_TWI_MasterModeStop();
			/* Enable interrupt */
			IE2 |= 0x10;
			return Status_ERROR;
    }

	/* Send address frame process */
	/* Enable interrupt */
	IE2 |= 0x10;
	/* Send address and read/write bit */
	US5CON3 = (slaveAddr << 1) | 0x01;

    return Status_OK;
  }
  else
  {
    return Status_BUSY;
  }
}
/**
 * @brief  Receive 8-bit data in master interrupt mode when receiving a large amount of data
 * @param  USCI5_HANDLE[in]:Pointer to structure UART5_HandleInfoDef
 * @param  slaveAddr[in]:Slave Address
 * @retval Function Execution Status
 *          - Status_ERROR:ERROR
 *          - Status_OK:OK
 *          - Status_BUSY:BUSY
 */
StatusTypeDef USCI5_TWI_Master_Receive_IRQHandler(USCI5_HandleInfoDef* USCI5_HANDLE)
{
  if(USCI5_HANDLE->RxState == USCI5_STATE_BUSY)
  {
    if(USCI5_GetTWIStatus(USCI5_TWI_MasterReceivedaData) == SET)           /* Check state machine status */
    {
      if(USCI5_HANDLE->RxXferCount < USCI5_HANDLE->RxXferSize)
      {
				/* TWI receive data */
				*(USCI5_HANDLE->pRxBuffPtr.Size_u8 + USCI5_HANDLE->RxXferCount) = US5CON3;
				USCI5_HANDLE->RxXferCount++;
        if(USCI5_HANDLE->RxXferCount == USCI5_HANDLE->RxXferSize)
        {
					/* Regardless of whether the sending is complete, a stop signal must be sent to prevent the master from occupying the bus */
					/* Disable AA enable bit */
					USCI5_TWI_AcknowledgeConfig(DISABLE);
					USCI5_TWI_MasterModeStop();
					/* Reception complete */
					USCI5_HANDLE->RxState = USCI5_STATE_READY;
					return Status_OK;
        }
        return Status_BUSY;
      }
      else
      {
				/* Disable AA enable bit */
				USCI5_TWI_AcknowledgeConfig(DISABLE);
				USCI5_TWI_MasterModeStop();
				/* Sending error occurred */
				USCI5_HANDLE->RxState = USCI5_STATE_ERROR;
				return Status_ERROR;
      }
    }
  }
  else if(USCI5_HANDLE->RxState == USCI5_STATE_WAIT)
  {
    if(USCI5_GetTWIStatus(USCI5_TWI_MasterReceivedaData) == SET)
    {
      USCI5_HANDLE->RxState = USCI5_STATE_BUSY;
    }
    return Status_BUSY;
  }
  return Status_ERROR;
}

/**
 * @brief  Call this function in the main function when the slave is about to receive a large amount of data using interrupt mode
 * @param  USCI5_HANDLE[in]:Pointer to structure UART5_HandleInfoDef
 * @param  pData[out]:Storage Area for Received Data
 * @param  Size[in]:Amount of Data to be Received
 * @retval Function Execution Status
 *          - Status_ERROR:ERROR
 *          - Status_OK:OK
 *          - Status_BUSY:BUSY
 */
StatusTypeDef USCI5_TWI_Slave_Receive_IT(USCI5_HandleInfoDef* USCI5_HANDLE, uint8_t* pData, uint8_t Size)
{
  if(USCI5_HANDLE->RxState == USCI5_STATE_READY)
  {
    if(((IE2 & 0x10) == 0) || (Size == 0U))
    {
      return Status_ERROR;
    }
		Select_USCI5();
		/* Disable AA enable bit */
		USCI5_TWI_AcknowledgeConfig(DISABLE);
		/* Clear the flag before receiving */
		USCI5_ClearFlag(USCI5_TWI_FLAG_TWIF);			  
		/* The receiving process is busy */
		USCI5_HANDLE->RxState = USCI5_STATE_WAIT;			
		/* Point to the address of data to be received */
		USCI5_HANDLE->pRxBuffPtr.Size_u8 = pData;
		/* Update the amount of data to be received */
		USCI5_HANDLE->RxXferSize = Size;
		/* Reset the received counter */
		USCI5_HANDLE->RxXferCount = 0;
		/* Enable AA enable bit */
		USCI5_TWI_AcknowledgeConfig(ENABLE);

    return Status_OK;
  }
  else
  {
    return Status_BUSY;
  }
}

/**
 * @brief  Receive 8-bit data in slave interrupt mode when receiving a large amount of data
 * @param  USCI5_HANDLE[in]:Pointer to structure UART5_HandleInfoDef
 * @retval Function Execution Status
 *          - Status_ERROR:ERROR
 *          - Status_OK:OK
 *          - Status_BUSY:BUSY
 */
StatusTypeDef USCI5_TWI_Slave_Receive_IRQHandler(USCI5_HandleInfoDef* USCI5_HANDLE)
{
  if(USCI5_HANDLE->RxState == USCI5_STATE_BUSY)
  {
    if(USCI5_GetTWIStatus(USCI5_TWI_SlaveReceivedaData) == SET)           /* Check state machine status */
    {
      if(USCI5_HANDLE->RxXferCount < USCI5_HANDLE->RxXferSize)
      {
				/* TWI send data */
				*(USCI5_HANDLE->pRxBuffPtr.Size_u8 + USCI5_HANDLE->RxXferCount) = US5CON3;
        USCI5_HANDLE->RxXferCount++;
        if(USCI5_HANDLE->RxXferCount == USCI5_HANDLE->RxXferSize - 1)
        {
					/* Disable AA enable bit, send UACK back to master */
					USCI5_TWI_AcknowledgeConfig(DISABLE);
        }
      }
      else
      {
        USCI5_TWI_AcknowledgeConfig(DISABLE);
        return Status_ERROR;
      }
      return Status_BUSY;
    }
    else if(USCI5_GetTWIStatus(USCI5_TWI_SlaveIdle) == SET)
    {
      if(USCI5_HANDLE->RxXferCount == USCI5_HANDLE->RxXferSize - 1)
      {
        *(USCI5_HANDLE->pRxBuffPtr.Size_u8 + USCI5_HANDLE->RxXferCount) = US5CON3;
        USCI5_HANDLE->RxXferCount++;
				/* Disable AA enable bit, send UACK back to master */
				USCI5_TWI_AcknowledgeConfig(DISABLE);
        USCI5_HANDLE->RxState = USCI5_STATE_READY;
        return Status_OK;
      }
      else
      {
				/* Disable AA enable bit */
				USCI5_TWI_AcknowledgeConfig(DISABLE);
        USCI5_HANDLE->RxState = USCI5_STATE_ERROR;
        return Status_ERROR;
      }
    }
    else
    {
			USCI5_HANDLE->RxState = USCI5_STATE_ERROR;
			/* Disable AA enable bit */
			USCI5_TWI_AcknowledgeConfig(DISABLE);
			return Status_ERROR;
    }
  }
  else if(USCI5_HANDLE->RxState == USCI5_STATE_WAIT)
  {
    USCI5_HANDLE->RxState = USCI5_STATE_BUSY;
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
 * @param  Mode[in]: UART5 working mode
 *          - USCI5_UART_Mode_8B: UART is set to 8-bit mode
 *          - USCI5_UART_Mode_10B: UART is set to 10-bit mode
 *          - USCI5_UART_Mode_11B: UART is set to 11-bit mode
 * @param  RxMode[in]: Receive enable selection
 *          - USCI5_UART_RX_ENABLE: UART allows reception
 *          - USCI5_UART_RX_DISABLE: UART prohibits reception
 * @retval None
 */
void USCI5_UART_Init(uint32_t UARTFsys, uint32_t BaudRate, USCI5_UART_Mode_TypeDef Mode,
                     USCI5_UART_RX_TypeDef RxMode)
{
	/* Select control USCI5 */
	Select_USCI5();
	/* USCI5 configured as UART mode */
	USCI5_SetUART();
	US5CON0 = US5CON0 & 0X0F | Mode | RxMode;

  if(Mode == USCI5_UART_Mode_8B)
  {
    if(BaudRate == USCI5_UART_BaudRate_FsysDIV12)
    {
      US5CON0 &= 0XDF;
    }
    else if(BaudRate == USCI5_UART_BaudRate_FsysDIV4)
    {
      US5CON0 |= 0X20;
    }
  }
  else
  {
    US5CON2 = UARTFsys / BaudRate / 256;
    US5CON1 = UARTFsys / BaudRate % 256;
  }
}

/**
 * @brief  USCI5 UART1 Send 8-bit Data
 * @param  Data[in]:Data to be sent
 * @retval None
 */
void USCI5_UART_SendData8(uint8_t Data)
{
  US5CON3 = Data;
}

/**
 * @brief  Get the value from US5CON3
 * @param  None
 * @retval 8-bit data received by UART
 */
uint8_t USCI5_UART_ReceiveData8(void)
{
  return US5CON3;
}

/**
 * @brief  UART Send 9-bit Data
 * @param  Data[in]: Data to be sent
 * @retval None
 */
void USCI5_UART_SendData9(uint16_t Data)
{
  uint8_t Data_9Bit;
  Data_9Bit = (Data >> 8);

  if(Data_9Bit)
  {
    US5CON0 |= 0x08;
  }
  else
  {
    US5CON0 &= 0xf7;
  }

  US5CON3 = (uint8_t)Data;
}

/**
 * @brief  Get the value from US5CON3 and the ninth bit
 * @param  None
 * @retval Received data
 */
uint16_t USCI5_UART_ReceiveData9(void)
{
  uint16_t Data9;
  Data9 = US5CON3 + (((uint16_t)(US5CON0 & 0X04) & 0x00FF) << 6);
  return Data9;
}

/**
 * @brief  Send a large amount of data in UART polling mode
 * @param  USCI5_HANDLE[in]:Pointer to structure UART5_HandleInfoDef
 * @param  pData[out]:Storage Area for Received Data
 * @param  Size[in]:Amount of Data to be Received
 * @param  timeout[in]:Timeout Time Setting
 * @retval Function Execution Status
 *          - Status_ERROR:ERROR
 *          - Status_OK:OK
 *          - Status_BUSY:BUSY
 *          - Status_TIMEOUT:TIMEOUT
 */
StatusTypeDef USCI5_UART_Transmit(USCI5_HandleInfoDef* USCI5_HANDLE, uint8_t* pData, uint8_t Size, uint32_t Timeout)
{

	uint32_t delaytime = 0;
	/* Select control USCI5 */
	Select_USCI5();

  /* Check if a sending process is ongoing */
  if(USCI5_HANDLE->TxState == USCI5_STATE_READY)
  {
    /* Check if the amount of data to be sent is 0 */
    if((IE2 & 0x10 != 0) || (Size == 0U))
    {
      return  Status_ERROR;
    }
		/* The sending process is busy */
		USCI5_HANDLE->TxState = USCI5_STATE_BUSY;			
		/* Clear the transmission interrupt flag before sending, writing 1/0 clears it */
		USCI5_ClearFlag(USCI5_UART_FLAG_TI);
		/* Point to the address of data to be sent */
		USCI5_HANDLE->pTxBuffPtr.Size_u8 = pData;
		/* Update the amount of data to be sent */
		USCI5_HANDLE->TxXferSize = Size;
		/* Reset the send counter */
		USCI5_HANDLE->TxXferCount = 0;

    while(USCI5_HANDLE->TxXferCount < USCI5_HANDLE->TxXferSize) /* Check if all data has been sent */
    {
      if((US5CON0 & 0xC0) == USCI5_UART_Mode_11B)
      {
        /* Send 9-bit data */
        USCI5_UART_SendData9(*(USCI5_HANDLE->pTxBuffPtr.Size_u16 + USCI5_HANDLE->TxXferCount));
      }
      else
      {
        /* Send 8-bit data */
        USCI5_UART_SendData8(*(USCI5_HANDLE->pTxBuffPtr.Size_u8 + USCI5_HANDLE->TxXferCount));
      }

      /* Wait for transmission to complete */
      delaytime = 0;
      while(!(US5CON0 & 0x02))
      {
        if(delaytime++ > Timeout)
        {
			/* Transmission timeout */
			USCI5_HANDLE->TxState = USCI5_STATE_TIMEOUT;
			return Status_TIMEOUT;
        }
      }

			/* Clear transmission interrupt flag, writing 1/0 clears it */
			USCI5_ClearFlag(USCI5_UART_FLAG_TI);
			/* Count the amount of data sent */
			USCI5_HANDLE->TxXferCount++;
    }

    if(USCI5_HANDLE->TxXferCount == USCI5_HANDLE->TxXferSize)
    {
			/* Transmission complete */
			USCI5_HANDLE->TxState = USCI5_STATE_READY;
			return Status_OK;
    }
    else
    {
			/* Sending error occurred */
			USCI5_HANDLE->TxState = USCI5_STATE_ERROR;
			return Status_ERROR;
    }
  }
  else
  {
		/* Return status flag */
		return Status_BUSY;
  }
}

/**
 * @brief  Call this function in the main function when sending a large amount of data in UART interrupt mode
 * @param  USCI5_HANDLE[in]:Pointer to structure UART5_HandleInfoDef
 * @param  pData[out]:Storage Area for Received Data
 * @param  Size[in]:Amount of Data to be Received
 * @retval Function Execution Status
 *          - Status_ERROR:ERROR
 *          - Status_OK:OK
 *          - Status_BUSY:BUSY
 */
StatusTypeDef USCI5_UART_Transmit_IT(USCI5_HandleInfoDef* USCI5_HANDLE, uint8_t* pData, uint8_t Size)
{
	/* Select control USCI5 */
	Select_USCI5();

  /* Check if a sending process is ongoing */
  if(USCI5_HANDLE->TxState == USCI5_STATE_READY)
  {
    /* If the USCI5 interrupt is not enabled or the amount of data to be sent is zero, return an error */
    if(((IE2 & 0x10) == 0) || (Size == 0U))
    {
      return Status_ERROR;
    }

		USCI5_HANDLE->TxState = USCI5_STATE_BUSY;
		/* Point to the address of data to be sent */
		USCI5_HANDLE->pTxBuffPtr.Size_u8 = pData;			
		/* Update the amount of data to be sent */
		USCI5_HANDLE->TxXferSize = Size;			
		/* Reset the send counter */
		USCI5_HANDLE->TxXferCount = 0;			

    /* Send the first frame of data */
    if((US5CON0 & 0xC0) == USCI5_UART_Mode_11B)
    {
      /* Send 9-bit data */
      USCI5_UART_SendData9(*(USCI5_HANDLE->pTxBuffPtr.Size_u16 + USCI5_HANDLE->TxXferCount));
    }
    else
    {
      /* Send 8-bit data */
      USCI5_UART_SendData8(*(USCI5_HANDLE->pTxBuffPtr.Size_u8 + USCI5_HANDLE->TxXferCount));
    }
    return Status_OK;
  }
  else
  {
		/* Return status flag */
		return Status_BUSY;
  }
}

/**
 * @brief  Call this function in the interrupt service function when sending a large amount of data in UART interrupt mode
 * @note   The function call needs to check whether the interrupt flag is set
 * @param  USCI5_HANDLE[in]:Pointer to structure UART5_HandleInfoDef
 * @retval Function Execution Status
 *          - Status_ERROR:ERROR
 *          - Status_OK:OK
 *          - Status_BUSY:BUSY
 */
StatusTypeDef USCI5_UART_Transmit_IRQHandler(USCI5_HandleInfoDef* USCI5_HANDLE)
{
	/* Select control USCI5 */
	Select_USCI5();

  /* In the sending thread */
  if(USCI5_HANDLE->TxState == USCI5_STATE_BUSY)
  {
    USCI5_HANDLE->TxXferCount++;
    /* Check if the previous send was the last one */
    if(USCI5_HANDLE->TxXferCount < USCI5_HANDLE->TxXferSize)
    {
      /* If there is still data to be sent, continue sending */
      if((US5CON0 & 0xC0) == USCI5_UART_Mode_11B)
      {
        /* Send 9-bit data */
        USCI5_UART_SendData9(*(USCI5_HANDLE->pTxBuffPtr.Size_u16 + USCI5_HANDLE->TxXferCount));
      }
      else
      {
        /* Send 8-bit data */
        USCI5_UART_SendData8(*(USCI5_HANDLE->pTxBuffPtr.Size_u8 + USCI5_HANDLE->TxXferCount));
      }
      return Status_OK;
    }
    else if(USCI5_HANDLE->TxXferCount)
    {
      /* Sending complete */
      USCI5_HANDLE->TxState = USCI5_STATE_READY;
      return Status_OK;
    }
    else
    {
      /* Return an error if sending data when the amount of data is zero */
      USCI5_HANDLE->TxState = USCI5_STATE_ERROR;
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
 * @param  USCI5_HANDLE[in]:Pointer to structure UART5_HandleInfoDef
 * @param  pData[out]:Storage Area for Received Data
 * @param  Size[in]:Amount of Data to be Received
 * @param  timeout[in]:Timeout Time Setting
 * @retval Function Execution Status
 *          - Status_ERROR:ERROR
 *          - Status_OK:OK
 *          - Status_BUSY:BUSY
 *          - Status_TIMEOUT:TIMEOUT
 */
StatusTypeDef USCI5_UART_Receive(USCI5_HandleInfoDef* USCI5_HANDLE, uint8_t* pData, uint8_t Size, uint32_t Timeout)
{
  uint32_t delaytime = 0;
	/* Select control USCI5 */
	Select_USCI5();

  /* Check if a reception process is ongoing */
  if(USCI5_HANDLE->RxState == USCI5_STATE_READY)
  {
    /* Check the amount of data to be received and if receive enable is turned on */
    if((IE2 & 0x10 != 0) || (Size == 0U) || ((US5CON0 & 0x10) != USCI5_UART_RX_ENABLE))
    {
      return  Status_ERROR;
    }
		/* The sending process is busy */
		USCI5_HANDLE->RxState = USCI5_STATE_BUSY;		
		/* Clear the receive interrupt flag before receiving */
		USCI5_ClearFlag(USCI5_UART_FLAG_RI);
		/* Point to the address of data to be received */
		USCI5_HANDLE->pRxBuffPtr.Size_u8 = pData;
		/* Update the amount of data to be received */
		USCI5_HANDLE->RxXferSize = Size;
		/* Reset the receive counter */
		USCI5_HANDLE->RxXferCount = 0;

    while(USCI5_HANDLE->RxXferCount < USCI5_HANDLE->RxXferSize)  /* Check if all data has been received */
    {
      if(USCI5_GetFlagStatus(USCI5_UART_FLAG_RI))  /* Check the receive flag */
      {
				/* Clear the receive flag */
				USCI5_ClearFlag(USCI5_UART_FLAG_RI);

        /* If there is still data to be received, continue receiving */
        if((US5CON0 & 0xC0) == USCI5_UART_Mode_11B)
        {
          /* Receive 9-bit data */
          *(USCI5_HANDLE->pRxBuffPtr.Size_u16 + USCI5_HANDLE->RxXferCount) = USCI5_UART_ReceiveData9();
        }
        else
        {
          /* Receive 8-bit data */
          *(USCI5_HANDLE->pRxBuffPtr.Size_u8 + USCI5_HANDLE->RxXferCount) = USCI5_UART_ReceiveData8();
        }

			/* Count the amount of data received */
			USCI5_HANDLE->RxXferCount++;
			/* Data received, reset timeout count */
			delaytime = 0;
      }
      if(delaytime++ > Timeout) /* Timeout */
      {
				/* Transmission timeout */
				USCI5_HANDLE->RxState = USCI5_STATE_TIMEOUT;
        return Status_TIMEOUT;
      }
    }

    if(USCI5_HANDLE->RxXferCount == USCI5_HANDLE->RxXferSize)
    {
			/* Reception complete */
			USCI5_HANDLE->RxState = USCI5_STATE_READY;
      return Status_OK;
    }
    else
    {
			/* Sending error occurred */
			USCI5_HANDLE->RxState = USCI5_STATE_ERROR;
      return Status_ERROR;
    }
  }
  else
  {
	/* Return status flag */
	return Status_BUSY;
  }
}

/**
 * @brief  Call this function in the main function when receiving a large amount of data in UART interrupt mode
 * @param  USCI5_HANDLE[in]:Pointer to structure UART5_HandleInfoDef
 * @param  pData[out]:Storage Area for Received Data
 * @param  Size[in]:Amount of Data to be Received
 * @retval Function Execution Status
 *          - Status_ERROR:ERROR
 *          - Status_OK:OK
 *          - Status_BUSY:BUSY
 */
StatusTypeDef USCI5_UART_Receive_IT(USCI5_HandleInfoDef* USCI5_HANDLE, uint8_t* pData, uint8_t Size)
{
/* Select control USCI5 */
Select_USCI5();

  /* Check if a reception process is ongoing */
  if(USCI5_HANDLE->RxState == USCI5_STATE_READY)
  {
    /* Check if USCI5_UART interrupt is enabled, if the amount of data to be received is zero, or if receive enable is turned on, return an error */
    if(((IE2 & 0x10) == 0) || (Size == 0U) || ((US5CON0 & 0x10) != USCI5_UART_RX_ENABLE))
    {
      return Status_ERROR;
    }

    USCI5_HANDLE->RxState = USCI5_STATE_BUSY;
		/* Point to the address for storing received data */
		USCI5_HANDLE->pRxBuffPtr.Size_u8 = pData;
		/* Update the amount of data to be received */
		USCI5_HANDLE->RxXferSize = Size;
		/* Reset the receive counter */
		USCI5_HANDLE->RxXferCount = 0;

    return Status_OK;
  }
  else
  {
	/* Return status flag */
	return Status_BUSY;
  }
}

/**
 * @brief  Call this function in the interrupt service function when receiving a large amount of data in UART interrupt mode
 * @note   The function call needs to check whether the interrupt flag is set
 * @param  USCI5_HANDLE[in]:Pointer to structure UART5_HandleInfoDef
 * @retval Function Execution Status
 *          - Status_ERROR:ERROR
 *          - Status_OK:OK
 *          - Status_BUSY:BUSY
 */
StatusTypeDef USCI5_UART_Receive_IRQHandler(USCI5_HandleInfoDef* USCI5_HANDLE)
{
/* Select control USCI5 */
Select_USCI5();

  /* Check if a reception process is ongoing */
  if(USCI5_HANDLE->RxState == USCI5_STATE_BUSY)
  {
    /* In the receiving thread, check if the amount of data to be received is zero */
    if(USCI5_HANDLE->RxXferCount < USCI5_HANDLE->RxXferSize)
    {
      /* If there is still data to be received, continue receiving */
      if((US5CON0 & 0xC0) == USCI5_UART_Mode_11B)
      {
        /* Receive 9-bit data */
        *(USCI5_HANDLE->pRxBuffPtr.Size_u16 + USCI5_HANDLE->RxXferCount) = USCI5_UART_ReceiveData9();
      }
      else
      {
        /* Receive 8-bit data */
        *(USCI5_HANDLE->pRxBuffPtr.Size_u8 + USCI5_HANDLE->RxXferCount) = USCI5_UART_ReceiveData8();
      }
      USCI5_HANDLE->RxXferCount++;
      /* Check if the last reception was the last one */
      if(USCI5_HANDLE->RxXferCount == USCI5_HANDLE->RxXferSize)
      {
        /* Reception complete */
        USCI5_HANDLE->RxState = USCI5_STATE_READY;
        return Status_OK;
      }
      return Status_BUSY;
    }
    else
    {
      /* Return an error if receiving data when the amount of data is zero */
      USCI5_HANDLE->RxState = USCI5_STATE_ERROR;
      return Status_ERROR;
    }
  }
  else
  {
    return Status_BUSY;
  }
}


/**
 * @brief  Get USCI5 Flag Status
 * @param  USCI5_FLAG[in]: The flag bit to be obtained
 *              - USCI5_SPI_FLAG_SPIF: SPI data transfer flag SPIF
 *              - USCI5_SPI_FLAG_WCOL: SPI write collision flag WCOL
 *              - USCI5_SPI_FLAG_TXE: SPI transmit buffer empty flag TXE
 *              - USCI5_TWI_FLAG_TWIF: TWI interrupt flag TWIF
 *              - USCI5_TWI_FLAG_GCA: TWI general call address flag GCA
 *              - USCI5_TWI_FLAG_MSTR: TWI master/slave flag MSTR
 *              - USCI5_TWI_FLAG_TXRXnE: TWI transmit/receive flag
 *              - USCI5_UART_FLAG_RI: UART receive interrupt flag RI
 *              - USCI5_UART_FLAG_TI: UART transmit interrupt flag TI
 * @retval USCI5 Interrupt Flag Status.
 *          - RESET
 *          - SET
 */
FlagStatus USCI5_GetFlagStatus(USCI5_Flag_TypeDef USCI5_FLAG)
{
  FlagStatus bitstatus = RESET;
  Select_USCI5();
	if((TMCON & 0xC0)==0x40)  /* SPI mode */
	{
	  if((USCI5_FLAG == USCI5_SPI_FLAG_SPIF) || (USCI5_FLAG == USCI5_SPI_FLAG_WCOL) || (USCI5_FLAG == USCI5_SPI_FLAG_TXE))
		{
			if((USCI5_FLAG & US5CON1) != (uint8_t)RESET)
      {
        bitstatus = SET;
      }
      else
      {
        bitstatus = RESET;
      }	
	  }
	}else if((TMCON & 0xC0)==0x80)  /* TWI mode */
  {
		if(USCI5_FLAG == USCI5_TWI_FLAG_TXRXnE)
		{
			if((USCI5_FLAG & US5CON1) != (uint8_t)RESET)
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
			if((USCI5_FLAG & US5CON0) != (uint8_t)RESET)
      {
        bitstatus = SET;
      }
      else
      {
        bitstatus = RESET;
      }
    } 
  }else if((TMCON & 0xC0)==0xC0)  /* UART mode */
  {
    if((USCI5_FLAG & US5CON0) != (uint8_t)RESET)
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
 * @brief  Clear USCI5 Flag Status
 * @param  USCI5_FLAG[in]: The flag bit to be cleared
 *              - USCI5_SPI_FLAG_SPIF: SPI data transfer flag SPIF
 *              - USCI5_SPI_FLAG_WCOL: SPI write collision flag WCOL
 *              - USCI5_SPI_FLAG_TXE: SPI transmit buffer empty flag TXE
 *              - USCI5_TWI_FLAG_TWIF: TWI interrupt flag TWIF
 *              - USCI5_TWI_FLAG_GCA: TWI general call address flag GCA
 *              - USCI5_TWI_FLAG_MSTR: TWI master/slave flag MSTR
 *              - USCI5_TWI_FLAG_TXRXnE: TWI transmit/receive flag
 *              - USCI5_UART_FLAG_RI: UART receive interrupt flag RI
 *              - USCI5_UART_FLAG_TI: UART transmit interrupt flag TI
 * @retval None
 */
void USCI5_ClearFlag(USCI5_Flag_TypeDef USCI5_FLAG)
{
  Select_USCI5();
	if((TMCON & 0xC0)==0x40)  /* SPI mode */
	{
	  if((USCI5_FLAG == USCI5_SPI_FLAG_SPIF) || (USCI5_FLAG == USCI5_SPI_FLAG_WCOL) || (USCI5_FLAG == USCI5_SPI_FLAG_TXE))
		{
			/* Operate on register US5CON1 */
			US5CON1 &= (~USCI5_FLAG);
		}
	}else if((TMCON & 0xC0)==0x80)  /* TWI mode */
	{
	  if(USCI5_FLAG == USCI5_TWI_FLAG_TXRXnE)
    {
			/* Operate on register US5CON1 */
			US5CON1 &= (~USCI5_FLAG);
    }
		else
    {
			/* Operate on register US5CON0 */
			US5CON0 &= (~USCI5_FLAG);
    }	
	}else if((TMCON & 0xC0)==0xC0)  /* UART mode */
	{
	  if((USCI5_FLAG == USCI5_UART_FLAG_TI) || (USCI5_FLAG == USCI5_UART_FLAG_RI))
    {
#if defined(SC95F8x3x) || defined(SC95F7x3x) || defined (SC95F8x6x) || defined (SC95F7x6x)  || defined (SC95F8x1xB) || defined (SC95F7x1xB)\
		|| defined (SC95R602)  || defined (SC95R605)
			if(((USCI5_FLAG & USCI5_UART_FLAG_TI)&US5CON0))
			{
				US5CON0 &=0xFE;
			}
			if(((USCI5_FLAG & USCI5_UART_FLAG_RI)&US5CON0))
			{
				US5CON0 &=0xFD;
			}
#else
/* Write 0 to clear */
US5CON0 &= (~USCI5_FLAG);
#endif
    }	
	}
}

/********************************* Interrupt-related function for UART operations **************************************************/
/**
 * @brief  USCI5 Interrupt Initialization
 * @param  NewState[in]:new state of the USCI5 interrupts.
 *                  - DISABLE:Function disable
 *                  - ENABLE:Function enable
 * @param  Priority[in]: Interrupt Priority Selection.
 *          - LOW:LOW
 *          - HIGH:HIGH
 * @retval None
 */
void USCI5_ITConfig(FunctionalState NewState, PriorityStatus Priority)
{
  if(NewState != DISABLE)
  {
    IE2 |= 0x10;
  }
  else
  {
    IE2 &= 0xEF;
  }

  /************************************************************/
  if(Priority != LOW)
  {
    IP2 |= 0x10;
  }
  else
  {
    IP2 &= 0xEF;
  }
}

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
