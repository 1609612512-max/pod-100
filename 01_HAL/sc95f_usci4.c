/**
 ******************************************************************************
 * @file    sc95f_USCI4.c
 * @author  SOC AE Team
 * @version V1.1.0
 * @date    2026-2-28
 * @brief   USCI4 function module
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
#include "sc95f_usci4.h"
/** @addtogroup sc95f_StdPeriph_Driver
 * @{
 */
 
/** @defgroup USCI4
 * @brief USCI4 driver modules
 * @{
 */

/** @defgroup USCI4_Functions
 * @{
 */
 
  /** @defgroup USCI4_Group1 Initialization and Configuration functions
 *  @brief Initialization and Configuration functions
 *
@verbatim
 ====================================================================================================
                     ##### USCI4 SPI Initialization and Configuration functions #####
 ====================================================================================================
@endverbatim
  * @{
  */
#if defined(SC95F8x3x) || defined(SC95F7x3x) || defined (SC95F8x6x) || defined (SC95F7x6x) || defined (SC95F8x1xB) || defined (SC95F7x1xB)\
|| defined (SC95R602)  || defined (SC95R605)
#if defined(SC95F8x3x) || defined(SC95F7x3x)


#define Select_USCI4()          \
  do {                       \
    USXINX &= 0xF8;          \
    USXINX |= 0X04;          \
  } while(0)

#define USCI4_SetNull()	TMCON = (TMCON & 0XF3)
#define USCI4_SetSPI()	TMCON = (TMCON & 0XF3) | 0X04
#define USCI4_SetTWI()	TMCON = (TMCON & 0XF3) | 0X08
#define USCI4_SetUART()	TMCON = (TMCON & 0XF3) | 0X0C

#define US4CON0 USXCON0
#define US4CON1 USXCON1
#define US4CON2 USXCON2
#define US4CON3 USXCON3

#else

#define Select_USCI4()          \
  do {                       \
    USXINX &= 0xF8;          \
    USXINX |= 0X04;          \
  } while(0)

#define USCI4_SetNull()	TMCON = (TMCON & 0X3F)
#define USCI4_SetSPI()	TMCON = (TMCON & 0X3F) | 0X40
#define USCI4_SetTWI()	TMCON = (TMCON & 0X3F) | 0X80
#define USCI4_SetUART()	TMCON = (TMCON & 0X3F) | 0XC0

#define US4CON0 USXCON0
#define US4CON1 USXCON1
#define US4CON2 USXCON2
#define US4CON3 USXCON3

#endif
  
/**
 * @brief  DeInitializes the USCI4 peripheral 
 * @param  None
 * @retval None
 */
void USCI4_DeInit(void)
{
  Select_USCI4();
  USCI4_SetNull();
  US4CON0 = 0X00;
  US4CON1 = 0X00;
  US4CON2 = 0X00;
  US4CON3 = 0X00;
  IE2 &= (~0X08);
  IP2 &= (~0X08);
}

/******************************* SPI function *************************************/
/**
 * @brief  Initialize the SPI peripheral registers. 
 * @param  FirstBit[in]:Priority bit transmission selection£¨MSB/LSB£©
 *          - USCI4_SPI_FIRSTBIT_MSB:MSB is transmitted first
 *          - USCI4_SPI_FIRSTBIT_LSB:LSB is transmitted first
 * @param  BaudRatePrescaler[in]:SPI Clock Frequency Selection.
 *          - USCI4_SPI_BAUDRATEPRESCALER_1:SPI clock rate is set to the system clock divided by 1
 *          - USCI4_SPI_BAUDRATEPRESCALER_2:SPI clock rate is set to the system clock divided by 2
 *          - USCI4_SPI_BAUDRATEPRESCALER_4:SPI clock rate is set to the system clock divided by 4
 *          - USCI4_SPI_BAUDRATEPRESCALER_8:SPI clock rate is set to the system clock divided by 8
 *          - USCI4_SPI_BAUDRATEPRESCALER_16:SPI clock rate is set to the system clock divided by 16
 *          - USCI4_SPI_BAUDRATEPRESCALER_32:SPI clock rate is set to the system clock divided by 32
 *          - USCI4_SPI_BAUDRATEPRESCALER_64:SPI clock rate is set to the system clock divided by 64
 *          - USCI4_SPI_BAUDRATEPRESCALER_128:SPI clock rate is set to the system clock divided by 128
 * @param  Mode[in]:SPI Work Mode Selection
 *          - USCI4_SPI_MODE_MASTER:SPI Master Mode Selected
 *          - USCI4_SPI_MODE_SLAVE:SPI slave  Mode Selected
 * @param  ClockPolarity[in]:SPI Clock Polarity Selection
 *          - USCI4_SPI_CLOCKPOLARITY_LOW:SPI Clock Polarity is set to low level during idle state
 *          - USCI4_SPI_CLOCKPOLARITY_HIGH:SPI Clock Polarity is set to high level during idle state
 * @param  ClockPhase[in]:SPI Clock Phase Selection
 *          - USCI4_SPI_CLOCKPHASE_1EDGE:Data is captured on the first SCK edge
 *          - USCI4_SPI_CLOCKPHASE_2EDGE:Data is captured on the second SCK edge
 * @param  SPI_TXE_INT[in]:SPI Transmit Buffer Interrupt Enable Selection
 *          - USCI4_SPI_TXE_DISINT:Transmit interrupt is not allowed
 *          - USCI4_SPI_TXE_ENINT:Transmit interrupt is allowed
 * @param  TransmissionMode[in]:TransmissionMode
 *          - USCI4_SPI_DATA8:SPI 8-bit transmission mode
 *          - USCI4_SPI_DATA16:SPI 16-bit transmission mode
 * @retval None
 */
void USCI4_SPI_Init(USCI4_SPI_FirstBit_TypeDef FirstBit,
                    USCI4_SPI_BaudRatePrescaler_TypeDef BaudRatePrescaler, USCI4_SPI_Mode_TypeDef Mode,
                    USCI4_SPI_ClockPolarity_TypeDef ClockPolarity, USCI4_SPI_ClockPhase_TypeDef ClockPhase,
                    USCI4_SPI_TXE_INT_TypeDef SPI_TXE_INT, USCI4_TransmissionMode_TypeDef TransmissionMode)
{
  /* Select to control USCI4 */
  Select_USCI4();
  /* USCI4 is configured as SPI mode */
  USCI4_SetSPI();
  /* The SPI_TXE_INT feature is invalid on the SC95FXX1X chip	*/
  SPI_TXE_INT = USCI4_SPI_TXE_DISINT; 
  US4CON1 = US4CON1 & (~0X06) | FirstBit | TransmissionMode;
  US4CON0 = US4CON0 & 0X80 | BaudRatePrescaler | Mode | ClockPolarity | ClockPhase;
}

/**
 * @}
 */
/* End of USCI4_Group1.	*/

/** @defgroup USCI4_Group1 Base functions
 *  @brief   USCI4 functions
 *
@verbatim
 ===============================================================================
                     ##### USCI4_SPI Base functions #####
 ===============================================================================
 @endverbatim
  * @{
  */

/**
 * @brief  SPI Transmission Mode Configuration Function
 * @param  TransmissionMode[in]:Transmission Mode
 *          - USCI4_SPI_DATA8:SPI 8-bit transmission mode
 *          - USCI4_SPI_DATA16:SPI 16-bit transmission mode
 * @retval None
 */
void USCI4_TransmissionMode(USCI4_TransmissionMode_TypeDef TransmissionMode)
{
  /* Select to control USCI4 */
  Select_USCI4();/* Select to control USCI4
  /* USCI4 is configured as SPI mode */
  USCI4_SetSPI();
  if(TransmissionMode == USCI4_SPI_DATA8)
  {
    US4CON1 &= 0xFD;
  }
  else
  {
    US4CON1 |= 0x02;
  }
}

/**
 * @brief  SPI Function Switching Function
 * @param  NewState[in]:new state of the SPI peripheral.
 *                  - DISABLE:Function disable
 *                  - ENABLE:Function enable
 * @retval None
 */
void USCI4_SPI_Cmd(FunctionalState NewState)
{
  /* Select to control USCI4 */
  Select_USCI4();
  /* USCI4 is configured as SPI mode */
  USCI4_SetSPI();

  if(NewState != DISABLE)
  {
    US4CON0 |= 0X80;
  }
  else
  {
    US4CON0 &= (~0X80);
  }
}

/**
 * @brief  USCI4 SPI Send Data Function
 * @param  Data[in]:Data to be sent
 * @retval None
 */
void USCI4_SPI_SendData_8(uint8_t Data)
{
  /* Select to control USCI4 */
  Select_USCI4();
  US4CON2 = Data;
}

/**
 * @brief  Get the value from US4CON2
 * @param  None
 * @retval The 8-bit data received by SPI
 */
uint8_t USCI4_SPI_ReceiveData_8(void)
{
/* Select to control USCI4 */
Select_USCI4();
  return US4CON2;
}

/**
 * @brief  SPI Send Data via US4CON2
 * @param  Data[in]: Data to be sent
 * @retval None
 */
void USCI4_SPI_SendData_16(uint16_t Data)
{
/* Select to control USCI4 */
  Select_USCI4();
  US4CON3 = (uint8_t)(Data >> 8);
  US4CON2 = (uint8_t)Data;
}

/**
 * @brief  Get the value from the US4CON2 register.
 * @param  None
 * @retval The 16-bit data received by SPI.
 */
uint16_t USCI4_SPI_ReceiveData_16(void)
{
  uint16_t SPI_data;
  /* Select to control USCI4 */
  Select_USCI4();
	SPI_data = ((uint16_t)US4CON3 << 8) | US4CON2;
  return SPI_data;
}


/**
 * @brief  SPI0 Interrupt Handling
 * @param  USCI4_HANDLE[in]:Pointer to structure UART4_HandleInfoDef
 * @retval Function Execution Status
 *          - Status_ERROR:ERROR
 *          - Status_OK:OK
 *          - Status_BUSY:BUSY
 *          - Status_TIMEOUT:TIMEOUT
 */
StatusTypeDef USCI4_SPI_IRQHandler(USCI4_HandleInfoDef* USCI4_HANDLE)
{
  StatusTypeDef TempStatus = Status_ERROR;
  /* Select to control USCI4 */
  Select_USCI4();

  if(USCI4_HANDLE->RxState == USCI4_STATE_BUSY)
  {
    /* When the data has not been completely received */
    if(USCI4_HANDLE->RxXferCount < USCI4_HANDLE->RxXferSize)
    {
      /* SPI is in 16-bit communication mode */
      if((US4CON1 & USCI4_SPI_DATA16) != 0)
      {
				/* Read 16-bit data */
				*(USCI4_HANDLE->pRxBuffPtr.Size_u16 + USCI4_HANDLE->RxXferCount) = USCI4_SPI_ReceiveData_16();
      }
      /* SPI is in 8-bit communication mode */
      else
      {
				/* Read 8-bit data */
				*(USCI4_HANDLE->pRxBuffPtr.Size_u8 + USCI4_HANDLE->RxXferCount) = USCI4_SPI_ReceiveData_8();
      }

			TempStatus = Status_BUSY;
			/* Upon receiving data, increment the counter by 1 */
			USCI4_HANDLE->RxXferCount++;			

      /* After data transmission is complete, modify the status bit */
      if(USCI4_HANDLE->RxXferCount == USCI4_HANDLE->RxXferSize)
      {
        USCI4_HANDLE->RxState = USCI4_STATE_READY;
        TempStatus =  Status_OK;
      }
    }

    if(USCI4_HANDLE->TxState == USCI4_STATE_BUSY)
    {
			/* Upon receiving data, increment the counter by 1 */
			USCI4_HANDLE->TxXferCount++;			
			/* When the data has not been completely sent */
      if(USCI4_HANDLE->TxXferCount < USCI4_HANDLE->TxXferSize)
      {
        /* SPI is in 16-bit communication mode */
        if((US4CON1 & USCI4_SPI_DATA16) != 0)
        {
					/* Send 16-bit data */
					USCI4_SPI_SendData_16(*(USCI4_HANDLE->pTxBuffPtr.Size_u16 + USCI4_HANDLE->TxXferCount));
        }
        /* SPI is in 8-bit communication mode */
        else
        {
					/* Send 8-bit data */
					USCI4_SPI_SendData_8(*(USCI4_HANDLE->pTxBuffPtr.Size_u8 + USCI4_HANDLE->TxXferCount));
        }
        TempStatus = Status_BUSY;
      }
      /*  After data transmission is complete, modify the status bit */
      else if(USCI4_HANDLE->TxXferCount == USCI4_HANDLE->TxXferSize)
      {
        USCI4_HANDLE->TxState = USCI4_STATE_READY;
        TempStatus = Status_OK;
      }
    }
    /* When SPI is in master mode, SPI needs to send data to receive data synchronously */
    else if(USCI4_HANDLE->RxXferSize)
    {
      USCI4_SPI_SendData_8(0x00);
    }
  }
  return TempStatus;
}

/**
 * @brief  SPI Polling Mode for Receiving Large Amounts of Data
 * @param  USCI4_HANDLE[in]:Pointer to structure UART4_HandleInfoDef
 * @param  pData[out]:Storage Area for Received Data
 * @param  Size[in]:Amount of Data to be Received
 * @param  timeout[in]:Timeout Time Setting
 * @retval Function Execution Status
 *          - USCI4_STATE_ERROR:USCI4_ERROR
 *          - Status_ERROR:ERROR
 *          - Status_OK:OK
 *          - Status_BUSY:BUSY
 *          - USCI4_STATE_TIMEOUT:USCI4_TIMEOUT
 *          - Status_TIMEOUT:TIMEOUT
 */
StatusTypeDef USCI4_SPI_Receive(USCI4_HandleInfoDef* USCI4_HANDLE, uint8_t* pData, uint8_t Size, uint32_t Timeout)
{
  uint32_t TimeoutCnt = 0;
  /* Select to control USCI4 */
  Select_USCI4();

  if(USCI4_HANDLE->RxState == USCI4_STATE_READY)
  {
    /* The length of the data to be sent must be greater than 0, otherwise return an error status */
    if((IE2 & 0x08 != 0) || (Size == 0U))
    {
      return USCI4_STATE_ERROR;
    }

    /* When SPI acts as a master, receiving data must be preceded by sending data */
    if((USXCON0 & USCI4_SPI_MODE_MASTER) != 0)
    {
			/* Jump to the blocking mode data transmission and reception function */
      return USCI4_SPI_TransmitReceive(USCI4_HANDLE, pData, pData, Size, Timeout);			
    }
		/* Transmission process is busy */
		USCI4_HANDLE->RxState = USCI4_STATE_BUSY;			
		/* Clear the receive interrupt flag before receiving */
		USCI4_ClearFlag(USCI4_SPI_FLAG_SPIF);			 
		/* Point to the address of the data to be sent */
		USCI4_HANDLE->pRxBuffPtr.Size_u8 = pData;			
		/* Update the amount of data to be sent */
		USCI4_HANDLE->RxXferSize = Size;			
		/* Reset the send counter to zero */
		USCI4_HANDLE->RxXferCount = 0;			

    while(USCI4_HANDLE->RxXferCount < USCI4_HANDLE->RxXferSize)
    {
      /* Wait for the SPI interrupt flag to be set */
      if(USCI4_GetFlagStatus(USCI4_SPI_FLAG_SPIF))
      {
        /* SPI is in 16-bit communication mode */
        if((US4CON1 & USCI4_SPI_DATA16) != 0)
        {
					/* Read 16-bit data and address auto-increment */
					*(USCI4_HANDLE->pRxBuffPtr.Size_u16 + USCI4_HANDLE->RxXferCount) = USCI4_SPI_ReceiveData_16();
        }
        /* SPI is in 8-bit communication mode */
        else
        {
					/* Read 8-bit data and address auto-increment */
					*(USCI4_HANDLE->pRxBuffPtr.Size_u8 + USCI4_HANDLE->RxXferCount) = USCI4_SPI_ReceiveData_8();
        }
					/* Clear the flag bit */
					USCI4_ClearFlag(USCI4_SPI_FLAG_SPIF);				
					/* Upon receiving data, increment the counter by 1 */
					USCI4_HANDLE->RxXferCount++;	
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
					return USCI4_STATE_TIMEOUT;				
        }
				/* Feed the watchdog function to prevent watchdog resetr */
        WDTCON |= 0x10;          
      }
    }
    if(USCI4_HANDLE->RxXferCount == USCI4_HANDLE->RxXferSize)
    {
			/* Reception complete */
      USCI4_HANDLE->RxState = USCI4_STATE_READY;	
      return Status_OK;
    }
    else
    {
			/* Receive error */
      USCI4_HANDLE->RxState = USCI4_STATE_ERROR;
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
 * @param  USCI4_HANDLE[in]:Pointer to structure UART4_HandleInfoDef
 * @param  pData[out]:Storage Area for Received Data
 * @param  Size[in]:Amount of Data to be Received
 * @retval Function Execution Status
 *          - USCI4_STATE_ERROR:USCI4_ERROR
 *          - Status_ERROR:ERROR
 *          - Status_OK:OK
 *          - Status_BUSY:BUSY
 */
StatusTypeDef USCI4_SPI_Receive_IT(USCI4_HandleInfoDef* USCI4_HANDLE, uint8_t* pData, uint8_t Size)
{
/* Select to control USCI4 */
Select_USCI4();

  /* Check if a reception process is ongoing */
  if(USCI4_HANDLE->RxState == USCI4_STATE_READY)
  {
    if((IE2 & 0x08 == 0) || (Size == 0U))
    {
      return USCI4_STATE_ERROR;
    }

    /* When SPI acts as a master, receiving data must follow sending data */
    if((US4CON0 & USCI4_SPI_MODE_MASTER) != 0)
    {
			/* Jump to the interrupt mode data transmission and reception function */
			return USCI4_SPI_TransmitReceive_IT(USCI4_HANDLE, pData, pData, Size);
    }

		/* Update status to busy */
		USCI4_HANDLE->RxState = USCI4_STATE_BUSY;
		/* Clear interrupt flag */
		USCI4_ClearFlag(USCI4_SPI_FLAG_SPIF);
		/* Point to the address where the received data will be stored */
		USCI4_HANDLE->pRxBuffPtr.Size_u8 = pData;
		/* Update the amount of data to be received */
		USCI4_HANDLE->RxXferSize = Size;
		/* Reset the receive counter */
		USCI4_HANDLE->RxXferCount = 0;

    return Status_OK;
  }
  else
  {
		/* Return busy status */
		return Status_BUSY;
  }
}


/**
 * @brief  SPI Polling Mode for Sending a Large Amount of Data
 * @param  USCI4_HANDLE[in]:Pointer to structure UART4_HandleInfoDef
 * @param  pData[out]:Storage Area for Data to be Sent
 * @param  Size[in]:Amount of Data to be Sent
 * @param  timeout[in]:Timeout Time Setting
 * @retval Function Execution Status
 *          - Status_ERROR:ERROR
 *          - Status_OK:OK
 *          - Status_BUSY:BUSY
 *          - Status_TIMEOUT:TIMEOUT
 */
StatusTypeDef USCI4_SPI_Transmit(USCI4_HandleInfoDef* USCI4_HANDLE, uint8_t* pData, uint8_t Size, uint32_t Timeout)
{
  uint32_t TimeoutCnt = 0;

/* Select to control USCI4 */
Select_USCI4();

  /* Check if a transmission process is ongoing */
  if(USCI4_HANDLE->TxState == USCI4_STATE_READY)
  {
    if((IE2 & 0x08 != 0) || (Size == 0U))
    {
      return Status_ERROR;
    }
    /* The transmission process is busy */
    USCI4_HANDLE->TxState = USCI4_STATE_BUSY;
    /* Clear the flag before sending */
    USCI4_ClearFlag(USCI4_SPI_FLAG_SPIF);			  
		/* Point to the address of the data to be sent */
		USCI4_HANDLE->pTxBuffPtr.Size_u8 = pData;
		/* Update the amount of data to be sent */
		USCI4_HANDLE->TxXferSize = Size;
		/* Reset the send counter */
		USCI4_HANDLE->TxXferCount = 0;

    while(USCI4_HANDLE->TxXferCount < USCI4_HANDLE->TxXferSize) /* Check if all data has been sent */
    {
      if((US4CON1 & USCI4_SPI_DATA16) != 0) /* SPI is in 16-bit communication mode */
      {
				/* Send 16-bit data and increment the address */
				USCI4_SPI_SendData_16(*USCI4_HANDLE->pTxBuffPtr.Size_u16 + USCI4_HANDLE->TxXferCount);
      }
      else /* SPI is in 8-bit communication mode */
      {
				/* Send 8-bit data and increment the address */
				USCI4_SPI_SendData_8(*USCI4_HANDLE->pTxBuffPtr.Size_u8 + USCI4_HANDLE->TxXferCount);
      }
      while(!USCI4_GetFlagStatus(USCI4_SPI_FLAG_SPIF))			/* Wait for the transmission to complete */
      {
        /* The timeout counter continuously accumulates until it exceeds the set timeout period */
        if(TimeoutCnt++ > Timeout)
        {
					/* Transmission timeout */
					USCI4_HANDLE->TxState = USCI4_STATE_TIMEOUT;
          return Status_TIMEOUT;
        }
				/* Feed the watchdog to prevent WDT reset due to excessive waiting */
				WDTCON |= 0x10;
      }
		/* Clear the flag before sending */
		USCI4_ClearFlag(USCI4_SPI_FLAG_SPIF);
		/* Reset the timeout counter */
		TimeoutCnt = 0;
		/* Increment the count of the amount of data sent */
		USCI4_HANDLE->TxXferCount++;
    }
    if(USCI4_HANDLE->TxXferCount == USCI4_HANDLE->TxXferSize)
    {
			/* Transmission complete */
			USCI4_HANDLE->TxState = USCI4_STATE_READY;
      return Status_OK;
    }
    else
    {
			/* Transmission error occurred */
			USCI4_HANDLE->TxState = USCI4_STATE_ERROR;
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
 * @param  USCI4_HANDLE[in]:Pointer to structure UART4_HandleInfoDef
 * @param  pData[out]:Storage Area for Data to be Sent
 * @param  Size[in]:Amount of Data to be Sent
 * @retval Function Execution Status
 *          - Status_ERROR:ERROR
 *          - Status_OK:OK
 *          - Status_BUSY:BUSY
 */
StatusTypeDef USCI4_SPI_Transmit_IT(USCI4_HandleInfoDef* USCI4_HANDLE, uint8_t* pData, uint8_t Size)
{

/* Select to control USCI4 */
Select_USCI4();

  /* Check if a transmission process is ongoing */
  if(USCI4_HANDLE->TxState == USCI4_STATE_READY)
  {
    /* If USCI4 interrupt is not enabled or the size of the data to be sent is 0, return error */
    if((IE2 & 0x08 == 0) || (Size == 0U))
    {
      return Status_ERROR;
    }
    /* The transmission process is busy */
    USCI4_HANDLE->TxState = USCI4_STATE_BUSY;			
		/* Clear the interrupt flag */
		USCI4_ClearFlag(USCI4_SPI_FLAG_SPIF);
		/* Point to the address of the data to be sent */
		USCI4_HANDLE->pTxBuffPtr.Size_u8 = pData;
		/* Update the amount of data to be sent */
		USCI4_HANDLE->TxXferSize = Size;
		/* Reset the send counter */
		USCI4_HANDLE->TxXferCount = 0;

    /* Send the first byte of data */
    /* SPI is in 16-bit communication mode */
    if((US4CON1 & USCI4_SPI_DATA16) != 0)
    {
      USCI4_SPI_SendData_16(*(USCI4_HANDLE->pTxBuffPtr.Size_u16));
    }
    /* SPI is in 8-bit communication mode */
    else
    {
      USCI4_SPI_SendData_8(*(USCI4_HANDLE->pTxBuffPtr.Size_u8));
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
 * @param  USCI4_HANDLE[in]:Pointer to structure UART4_HandleInfoDef
 * @param  pTxData[in]:Pointer to the transmit data buffer
 * @param  pRxData[out]:Pointer to the receive data buffer
 * @param  Size[in]:Amount of Data to be Transferred
 * @param  timeout[in]:Timeout Time Setting
 * @retval Function Execution Status
 *          - Status_ERROR:ERROR
 *          - Status_OK:OK
 *          - Status_TIMEOUT:TIMEOUT
 */
StatusTypeDef USCI4_SPI_TransmitReceive(USCI4_HandleInfoDef* USCI4_HANDLE, uint8_t* pTxData, uint8_t* pRxData, uint8_t Size, uint32_t Timeout)
{
  uint32_t TimeoutCnt = 0;

	/* Select to control USCI4 */
	Select_USCI4();

  /* Check if a transmission process is ongoing */
  if((USCI4_HANDLE->TxState == USCI4_STATE_READY) && (USCI4_HANDLE->RxState == USCI4_STATE_READY))
  {

    if((IE2 & 0x08 != 0) || (Size == 0U))
    {
      return  Status_ERROR;
    }
		/* The transmission process is busy */
		USCI4_HANDLE->TxState = USCI4_HANDLE->RxState = USCI4_STATE_BUSY;			
		/* Clear the interrupt flag */
		USCI4_ClearFlag(USCI4_SPI_FLAG_SPIF);
		/* Point to the address of the data to be sent */
		USCI4_HANDLE->pTxBuffPtr.Size_u8 = pTxData;
		USCI4_HANDLE->pRxBuffPtr.Size_u8 = pRxData;
		/* Update the amount of data to be sent and received */
		USCI4_HANDLE->TxXferSize = USCI4_HANDLE->RxXferSize = Size;
		/* Reset the send and receive counters */
		USCI4_HANDLE->TxXferCount = USCI4_HANDLE->RxXferCount = 0;

    while(USCI4_HANDLE->TxXferCount < USCI4_HANDLE->TxXferSize)
    {
      if((US0CON1 & USCI4_SPI_DATA16) != 0)
      {
				/* Send 16-bit data and increment the address */
				USCI4_SPI_SendData_16(*(USCI4_HANDLE->pTxBuffPtr.Size_u16 + USCI4_HANDLE->TxXferCount));
        while(!USCI4_GetFlagStatus(USCI4_SPI_FLAG_SPIF))			/* Wait for the transmission to complete */
        {
          /* Check if a timeout has occurred during thewaiting period */
          if(TimeoutCnt++ > Timeout)
          {
            /* Receive error */
            USCI4_HANDLE->RxState = USCI4_STATE_TIMEOUT;
            /* Return a timeout error */
            return Status_TIMEOUT;				
          }
					/* Feed the watchdog to prevent WDT reset due to excessive waiting */
					WDTCON |= 0x10;
        }
				/* Clear the flag before sending */
				USCI4_ClearFlag(USCI4_SPI_FLAG_SPIF);
        *(USCI4_HANDLE->pRxBuffPtr.Size_u16 + USCI4_HANDLE->RxXferCount) = USCI4_SPI_ReceiveData_16();
      }
      else
      {
				/* Send 8-bit data and increment the address */
				USCI4_SPI_SendData_8(*(USCI4_HANDLE->pTxBuffPtr.Size_u8 + USCI4_HANDLE->TxXferCount));
        while(!USCI4_GetFlagStatus(USCI4_SPI_FLAG_SPIF))			/* Wait for the transmission to complete */
        {
          /* Check if a timeout has occurred during the waiting period */
          if(TimeoutCnt++ > Timeout)
          {
            /* Receive error */
            USCI4_HANDLE->RxState = USCI4_STATE_TIMEOUT;
            /* Return a timeout error */
            return Status_TIMEOUT;				
          }
					/* Feed the watchdog to prevent WDT reset due to excessive waiting */
					WDTCON |= 0x10;
        }
				/* Clear the flag before sending */
				USCI4_ClearFlag(USCI4_SPI_FLAG_SPIF);
        *(USCI4_HANDLE->pRxBuffPtr.Size_u8 + USCI4_HANDLE->RxXferCount) = USCI4_SPI_ReceiveData_8();
      }
			/* Reset the timeout counter */
			TimeoutCnt = 0;
			/* Increment the count of the amount of data sent */
			USCI4_HANDLE->TxXferCount++;
			/* Increment the count of the amount of data received */
			USCI4_HANDLE->RxXferCount++;
    }
    if(USCI4_HANDLE->TxXferCount == USCI4_HANDLE->TxXferSize)
    {
			/* Transmission and reception complete */
			USCI4_HANDLE->TxState = USCI4_HANDLE->RxState = USCI4_STATE_READY;
      return Status_OK;
    }
    else
    {
			/* Transmission error occurred */
			USCI4_HANDLE->TxState = USCI4_STATE_ERROR;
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
 * @param  USCI4_HANDLE[in]:Pointer to structure UART4_HandleInfoDef
 * @param  pTxData[in]:Pointer to the transmit data buffer
 * @param  pRxData[out]:Pointer to the receive data buffer
 * @param  Size[in]:Amount of Data to be Transferred
 * @retval Function Execution Status
 *          - Status_ERROR:ERROR
 *          - Status_OK:OK
 */
StatusTypeDef USCI4_SPI_TransmitReceive_IT(USCI4_HandleInfoDef* USCI4_HANDLE, uint8_t* pTxData, uint8_t* pRxData, uint8_t Size)
{
  if((USCI4_HANDLE->TxState == USCI4_STATE_READY) && (USCI4_HANDLE->RxState == USCI4_STATE_READY))
  {
		/* Select to control USCI4 */
		Select_USCI4();

    if((IE2 & 0x08 == 0) || (Size == 0U))
    {
      return  Status_ERROR;
    }

    USCI4_SPI_Cmd(DISABLE);
    /* The transmission process is busy */
    USCI4_HANDLE->TxState = USCI4_HANDLE->RxState = USCI4_STATE_BUSY;			
		/* Clear the interrupt flag */
		USCI4_ClearFlag(USCI4_SPI_FLAG_SPIF);
				USCI4_HANDLE->pTxBuffPtr.Size_u8 = pTxData;
		/* Point to the address of the data to be sent */
		USCI4_HANDLE->pRxBuffPtr.Size_u8 = pRxData;
		/* Update the amount of data to be sent */
		USCI4_HANDLE->TxXferSize = USCI4_HANDLE->RxXferSize = Size;
		/* Reset the send counter */
		USCI4_HANDLE->TxXferCount = USCI4_HANDLE->RxXferCount = 0;
    USCI4_SPI_Cmd(ENABLE);

    /* Send the first byte of data */
    /* SPI is in 16-bit communication mode */
    if((US4CON1 & USCI4_SPI_DATA16) != 0)
    {
			/* Send 16-bit data */
			USCI4_SPI_SendData_16(*(USCI4_HANDLE->pTxBuffPtr.Size_u16));
    }
    /* SPI is in 8-bit communication mode */
    else
    {
			/* Send 8-bit data */
			USCI4_SPI_SendData_8(*(USCI4_HANDLE->pTxBuffPtr.Size_u8));
    }
    /* The status is in a busy state */

    return  Status_OK;
  }
  else
  {
    return Status_ERROR;
  }
}

/******************************* TWI Function *************************************/
/**
 * @brief  USCI4 TWI Slave Initialization Configuration Function
 * @param  TWI_Address[in]: 7-bit slave address configuration when TWI operates as a slave
 * @retval None
 */
void USCI4_TWI_Slave_Init(uint8_t TWI_Address)
{
	/* Select to control USCI4 */
	Select_USCI4();
	/* Configure USCI4 as TWI mode */
	USCI4_SetTWI();
  US4CON2 = TWI_Address << 1;
}

/**
 * @brief  Set the communication rate in USCI4 TWI Master mode
 * @param  TWI_MasterCommunicationRate[in]: Communication rate in TWI Master mode
 *              - USCI4_TWI_1024: TWI communication rate Fhrc/1024
 *              - USCI4_TWI_512: TWI communication rate Fhrc/512
 *              - USCI4_TWI_256: TWI communication rate Fhrc/256
 *              - USCI4_TWI_128: TWI communication rate Fhrc/128
 *              - USCI4_TWI_64: TWI communication rate Fhrc/64
 *              - USCI4_TWI_32: TWI communication rate Fhrc/32
 *              - USCI4_TWI_16: TWI communication rate Fhrc/16
 * @retval None
 */
void USCI4_TWI_MasterCommunicationRate(USCI4_TWI_MasterCommunicationRate_TypeDef 
TWI_MasterCommunicationRate)
{
	/* Select to control USCI4 */
	Select_USCI4();
	/* Configure USCI4 as TWI mode */
	USCI4_SetTWI();

  US4CON1 = TWI_MasterCommunicationRate;
}

/**
 * @brief  USCI4 TWI Generate Start Condition
 * @param  None
 * @retval None
 */
void USCI4_TWI_Start(void)
{
	/* Select to control USCI4 */
	Select_USCI4();
  US4CON1 |= 0x20;
}

/**
 * @brief  USCI4 TWI Master mode stop condition generation
 * @param  None
 * @retval None
 */
void USCI4_TWI_MasterModeStop(void)
{
	/* Select to control USCI4 */
	Select_USCI4();
  US4CON1 |= 0x10;
}

/**
 * @brief  USCI4 TWI Slave Clock Stretching Feature
 * @param  NewState[in]:new state of the TWI Slave Clock Extension.
 *                  - DISABLE:Function disable
 *                  - ENABLE:Function enable
 * @retval None
 */
void USCI4_TWI_SlaveClockExtension(FunctionalState NewState)
{
	/* Select to control USCI4 */
	Select_USCI4();
	/* Configure USCI4 as TWI mode */
	USCI4_SetTWI();

  if(NewState != DISABLE)
  {
    US4CON1 |= 0x40;
  }
  else
  {
    US4CON1 &= 0XBF;
  }
}

/**
 * @brief  USCI4 TWI Receive Acknowledge Enable Function
 * @param  NewState[in]:new state of the TWI Acknowledge.
 *                  - DISABLE:Function disable
 *                  - ENABLE:Function enable
 * @retval None
 */
void USCI4_TWI_AcknowledgeConfig(FunctionalState NewState)
{
	/* Select to control USCI4 */
	Select_USCI4();
	/* Configure USCI4 as TWI mode */
	USCI4_SetTWI();

  if(NewState != DISABLE)
  {
    US4CON0 |= 0X08;
  }
  else
  {
    US4CON0 &= 0XF7;
  }
}

/**
 * @brief  TWI General Address Response Enable Function
 * @param  NewState[in]:new state of the TWI General Call.
 *                  - DISABLE:Function disable
 *                  - ENABLE:Function enable
 * @retval None
 */
void USCI4_TWI_GeneralCallCmd(FunctionalState NewState)
{
	/* Select to control USCI4 */
	Select_USCI4();
	/* Configure USCI4 as TWI mode */
	USCI4_SetTWI();

  if(NewState != DISABLE)
  {
    US4CON2 |= 0X01;
  }
  else
  {
    US4CON2 &= 0XFE;
  }
}

/**
 * @brief  Read TWI Status
 * @param  USCI4_TWIState[in]: TWI state machine status
 *              - USCI4_TWI_SlaveIdle: Slave is in idle state
 *              - USCI4_TWI_SlaveReceivedAddress: Slave received address
 *              - USCI4_TWI_SlaveReceivedData: Slave received data
 *              - USCI4_TWI_SlaveSendData: Slave sends data
 *              - USCI4_TWI_SlaveReceivedUACK: Slave received UACK
 *              - USCI4_TWI_SlaveDisableACK: Slave disables ACK
 *              - USCI4_TWI_SlaveAddressError: Slave received address error
 *              - USCI4_TWI_MasterIdle: Master is in idle state
 *              - USCI4_TWI_MasterSendAddress: Master sends address
 *              - USCI4_TWI_MasterReceivedData: Master received data
 *              - USCI4_TWI_MasterSendData: Master sends data
 *              - USCI4_TWI_MasterReceivedaUACK: Master received UACK
 * @retval USCI4_TWI Flag Status
 *              - RESET: Operation not successful
 *              - SET: Operation successful
 */
FlagStatus USCI4_GetTWIStatus(USCI4_TWIState_TypeDef USCI4_TWIState)
{
  if((US4CON0 & 0x07) == USCI4_TWIState)
    return SET;
  else
    return RESET;
}

/**
 * @brief  TWI Function Control Switch Function
 * @param  NewState[in]:new state of the TWI.
 *                  - DISABLE:Function disable
 *                  - ENABLE:Function enable
 * @retval None
 */
void USCI4_TWI_Cmd(FunctionalState NewState)
{
  /* Select to control USCI4 */
  Select_USCI4();
  /* Configure USCI4 as TWI mode */
  USCI4_SetTWI();

  if(NewState != DISABLE)
  {
    US4CON0 |= 0X80;
  }
  else
  {
    US4CON0 &= (~0X80);
  }
}

/**
 * @brief  TWI Send Address and Read/Write Type
 * @param  Addr[in]: Address to be sent 0~127
 * @param  RW[in]: Read/Write Type
 *              - USCI4_TWI_Write: Write operation
 *              - USCI4_TWI_Read: Read operation
 * @retval None
 */
void USCI4_TWI_SendAddr(uint8_t Addr, USCI4_TWI_RWType RW)
{
  US4CON3 = (Addr << 1) | RW;
}


/**
 * @brief  TWI Send Data
 * @param  Data[in]: Data to be sent
 * @retval None
 */
void USCI4_TWI_SendData(uint8_t Data)
{
  US4CON3 = Data;
}


/**
 * @brief  Get the value from US4CON3 register
 * @param  None
 * @retval 8-bit data received by TWI
 */
uint8_t USCI4_TWI_ReceiveData(void)
{
  return US4CON3;
}

/**
 * @brief  Wait for the TWIF flag to be set
 * @param  USCI4_HANDLE[in]:Pointer to structure UART4_HandleInfoDef
 * @param  timeout[in]:Timeout Time Setting
 * @retval Function Execution Status
 *          - Status_OK:OK
 *          - Status_TIMEOUT:TIMEOUT
 */
StatusTypeDef USCI4_TWI_Wait_TWIF(USCI4_HandleInfoDef* USCI4_HANDLE, uint32_t Timeout)
{
  uint32_t TimeoutCnt = 0;
	/* Select control of USCI4 */
	Select_USCI4();
  while(!(USCI4_GetFlagStatus(USCI4_TWI_FLAG_TWIF)))			/* Wait for the start signal to be sent */
  {
    TimeoutCnt++;
    if(TimeoutCnt > Timeout)
    {
      /* Update status on timeout */
      if(USCI4_HANDLE->TxState == USCI4_STATE_BUSY)
        USCI4_HANDLE->TxState = USCI4_STATE_TIMEOUT;
      if(USCI4_HANDLE->RxState == USCI4_STATE_BUSY)
        USCI4_HANDLE->RxState = USCI4_STATE_TIMEOUT;
      return Status_TIMEOUT;
    }
  }
	/* Clear the flag */
	USCI4_ClearFlag(USCI4_TWI_FLAG_TWIF);
  return Status_OK;
}

/**
 * @brief  Send 8-bit data in master polling mode when sending a large amount of data
 * @param  USCI4_HANDLE[in]:Pointer to structure UART4_HandleInfoDef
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
StatusTypeDef USCI4_TWI_Master_Transmit(USCI4_HandleInfoDef* USCI4_HANDLE, uint8_t slaveAddr, uint8_t* pData, uint8_t Size, uint32_t Timeout)
{

  /* Check if a transmission process is ongoing */
  if(USCI4_HANDLE->TxState == USCI4_STATE_READY)
  {
    if((IE2 & 0x08 != 0) || (Size == 0U))
    {
      return Status_ERROR;
    }
    Select_USCI4();
    /* The transmission process is busy */
    USCI4_HANDLE->TxState = USCI4_STATE_BUSY;
    /* Clear the flag before sending */
    USCI4_ClearFlag(USCI4_TWI_FLAG_TWIF);			 
		/* Point to the address of the data to be sent */
		USCI4_HANDLE->pTxBuffPtr.Size_u8 = pData;
		/* Update the amount of data to be sent */
		USCI4_HANDLE->TxXferSize = Size;
		/* Reset the send counter */
		USCI4_HANDLE->TxXferCount = 0;

		/* Send start signal */
		USCI4_TWI_Start();
    if(USCI4_TWI_Wait_TWIF(USCI4_HANDLE, Timeout) == Status_TIMEOUT)          /* Wait for the start signal to be sent */
    {
      /* Whether or not it is sent, it is necessary to send the end signal to prevent the master from occupying the bus */
      USCI4_TWI_MasterModeStop();
      return Status_TIMEOUT;
    }

    if(USCI4_GetTWIStatus(USCI4_TWI_MasterSendAddress) == RESET)          /* Check the status of the state machine */
    {
      USCI4_HANDLE->TxState = USCI4_STATE_ERROR;
      /* Whether or not it is sent, it is necessary to send the end signal to prevent the master from occupying the bus */
      USCI4_TWI_MasterModeStop();
      return Status_ERROR;
    }

		/* Send address and write bit */
		US4CON3 = (slaveAddr << 1) & 0xFE;
    if(USCI4_TWI_Wait_TWIF(USCI4_HANDLE, Timeout) == Status_TIMEOUT)          /* Wait for the signal to be sent */
    {
      /* Whether or not it is sent, it is necessary to send the end signal to prevent the master from occupying the bus */
      USCI4_TWI_MasterModeStop();
      return Status_TIMEOUT;
    }

    do
    {
      if(USCI4_GetTWIStatus(USCI4_TWI_MasterSendData) == RESET)          /* Check the status of the state machine */
      {
        USCI4_HANDLE->TxState = USCI4_STATE_ERROR;
        /* Whether or not it is sent, it is necessary to send the end signal to prevent the master from occupying the bus */
        USCI4_TWI_MasterModeStop();
        return Status_ERROR;
      }
			/* TWI send data */
			US4CON3 = *(USCI4_HANDLE->pTxBuffPtr.Size_u8  + USCI4_HANDLE->TxXferCount);
      if(USCI4_TWI_Wait_TWIF(USCI4_HANDLE, Timeout) == Status_TIMEOUT)          /* Wait for the signal to be sent */
      {
        /* Whether or not it is sent, it is necessary to send the end signal to prevent the master from occupying the bus */
        USCI4_TWI_MasterModeStop();
        return Status_TIMEOUT;
      }
      USCI4_HANDLE->TxXferCount++;
    }
    while(USCI4_HANDLE->TxXferCount < USCI4_HANDLE->TxXferSize);

    /* Whether or not it is sent, it is necessary to send the end signal to prevent the master from occupying the bus */
    USCI4_TWI_MasterModeStop();

    if(USCI4_HANDLE->TxXferCount == USCI4_HANDLE->TxXferSize)
    {
			/* Transmission complete */
			USCI4_HANDLE->TxState = USCI4_STATE_READY;
      return Status_OK;
    }
    else
    {
			/* Transmission error occurred */
			USCI4_HANDLE->TxState = USCI4_STATE_ERROR;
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
 * @param  USCI4_HANDLE[in]:Pointer to structure UART4_HandleInfoDef
 * @param  timeout[in]:Timeout Time Setting
 * @retval Function Execution Status
 *          - Status_ERROR:ERROR
 *          - Status_OK:OK
 *          - Status_BUSY:BUSY
 *          - Status_TIMEOUT:TIMEOUT
 */
StatusTypeDef USCI4_TWI_Slave_Transmit(USCI4_HandleInfoDef* USCI4_HANDLE, uint8_t* pData, uint8_t Size, uint32_t Timeout)
{
  /* Check if a transmission process is ongoing */
  if(USCI4_HANDLE->TxState == USCI4_STATE_READY)
  {
    if((IE2 & 0x08 != 0) || (Size == 0U))
    {
      return Status_ERROR;
    }
    Select_USCI4();
    /* The transmission process is busy */
    USCI4_HANDLE->TxState = USCI4_STATE_BUSY;	
    /* Clear the flag before sending */
    USCI4_ClearFlag(USCI4_TWI_FLAG_TWIF);			 
		/* Point to the address of the data to be sent */
		USCI4_HANDLE->pTxBuffPtr.Size_u8 = pData;
		/* Update the amount of data to be sent */
		USCI4_HANDLE->TxXferSize = Size;
		/* Reset the send counter */
		USCI4_HANDLE->TxXferCount = 0;

		/* Enable clock stretching */
		USCI4_TWI_SlaveClockExtension(ENABLE);
		/* Enable AA */
		USCI4_TWI_AcknowledgeConfig(ENABLE);
    if(USCI4_TWI_Wait_TWIF(USCI4_HANDLE, Timeout) == Status_TIMEOUT)            /* Wait for address matching */
    {
			/* Disable AA */
			USCI4_TWI_AcknowledgeConfig(DISABLE);
      return Status_TIMEOUT;
    }

    do
    {
      if(USCI4_GetTWIStatus(USCI4_TWI_SlaveSendData) == SET)           /* Check the status of the state machine */
      {

				/* TWI send data */
				US4CON3 = *(USCI4_HANDLE->pTxBuffPtr.Size_u8 + USCI4_HANDLE->TxXferCount);

        if(USCI4_TWI_Wait_TWIF(USCI4_HANDLE, Timeout) == Status_TIMEOUT)             /* Wait for the start signal to be sent */
        {
					/* Disable AA */
					USCI4_TWI_AcknowledgeConfig(DISABLE);
          return Status_TIMEOUT;
        }
        USCI4_HANDLE->TxXferCount++;

        if(USCI4_HANDLE->TxXferCount == USCI4_HANDLE->TxXferSize - 1)

				/* Disable AA */
				USCI4_TWI_AcknowledgeConfig(DISABLE);

      }
      else if(USCI4_GetTWIStatus(USCI4_TWI_SlaveDisableACK) == SET)
      {

        USCI4_HANDLE->TxXferCount++;
      }
      else
      {
        USCI4_HANDLE->TxState = USCI4_STATE_ERROR;
        return Status_ERROR;
      }
    }
    while(USCI4_HANDLE->TxXferCount < USCI4_HANDLE->TxXferSize);

    if(USCI4_GetTWIStatus(USCI4_TWI_SlaveDisableACK) == RESET)           /* Check the status of the state machine */
    {
      USCI4_HANDLE->TxState = USCI4_STATE_ERROR;
      return Status_ERROR;
    }

    if(USCI4_HANDLE->TxXferCount == USCI4_HANDLE->TxXferSize)
    {
			/* Transmission complete */
			USCI4_HANDLE->TxState = USCI4_STATE_READY;
      return Status_OK;
    }
    else
    {
			/* Transmission error occurred */
			USCI4_HANDLE->TxState = USCI4_STATE_ERROR;
      return Status_ERROR;
    }
  }
  else
  {
    return Status_BUSY;
  }
}

/**
 * @brief  When the master sends a large amount of data using interrupt mode, call this function in the main function
 * @param  USCI4_HANDLE[in]:Pointer to structure UART4_HandleInfoDef
 * @param  slaveAddr[in]:Slave address
 * @param  pData[out]:Storage Area for Sent Data
 * @param  Size[in]:Amount of Data to be Sent
 * @retval Function Execution Status
 *          - Status_ERROR:ERROR
 *          - Status_OK:OK
 *          - Status_BUSY:BUSY
 *          - Status_TIMEOUT:TIMEOUT
 */
StatusTypeDef USCI4_TWI_Master_Transmit_IT(USCI4_HandleInfoDef* USCI4_HANDLE, uint8_t slaveAddr, uint8_t* pData, uint8_t Size)
{
  if(USCI4_HANDLE->TxState == USCI4_STATE_READY)
  {
    if(((IE2 & 0x08) == 0) || (Size == 0U))
    {
      return Status_ERROR;
    }
    else
    {
			Select_USCI4();
			/* Disable interrupt */
			IE2 &= ~(0x08);
			/* The sending process is busy */
			USCI4_HANDLE->TxState = USCI4_STATE_WAIT;	
			/* Clear the flag before sending */
			USCI4_ClearFlag(USCI4_TWI_FLAG_TWIF);			 
			/* Point to the address of the data to be sent */
			USCI4_HANDLE->pTxBuffPtr.Size_u8 = pData;
			/* Update the amount of data to be sent */
			USCI4_HANDLE->TxXferSize = Size;
			/* Reset the send counter */
			USCI4_HANDLE->TxXferCount = 0;

			/* Send start signal */
			USCI4_TWI_Start();

      if(USCI4_TWI_Wait_TWIF(USCI4_HANDLE, 0xFFFFFFFF) == Status_TIMEOUT)            /* Wait for the start signal to be sent */
      {
        /* Whether or not it is sent, it is necessary to send the end signal to prevent the master from occupying the bus */
        USCI4_TWI_MasterModeStop();
				/* Enable interrupt */
				IE2 |= 0x08;
        return Status_TIMEOUT;
      }

      if(USCI4_GetTWIStatus(USCI4_TWI_MasterSendAddress) == RESET)           /* Check the status of the state machine */
      {
        USCI4_HANDLE->TxState = USCI4_STATE_ERROR;
        /* Whether or not it is sent, it is necessary to send the end signal to prevent the master from occupying the bus */
        USCI4_TWI_MasterModeStop();
				/* Enable interrupt */
				IE2 |= 0x08;
        return Status_ERROR;
		}
		
			/* Enable interrupt */
			IE2 |= 0x08;
			/* Send address and write bit */
			US4CON3 = (slaveAddr << 1) & 0xFE;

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
 * @param  USCI4_HANDLE[in]:Pointer to structure UART4_HandleInfoDef
 * @retval Function Execution Status
 *          - Status_ERROR:ERROR
 *          - Status_OK:OK
 *          - Status_BUSY:BUSY
 */
StatusTypeDef USCI4_TWI_Master_Transmit_IRQHandler(USCI4_HandleInfoDef* USCI4_HANDLE)
{
  if(USCI4_HANDLE->TxState == USCI4_STATE_BUSY)
  {
    if(USCI4_GetTWIStatus(USCI4_TWI_MasterSendData) == SET)
    {
      if(USCI4_HANDLE->TxXferCount < USCI4_HANDLE->TxXferSize)
      {
				/* Address frame is also counted as data */
				USCI4_HANDLE->TxXferCount++;
				/* TWI send data */
				US4CON3 = *(USCI4_HANDLE->pTxBuffPtr.Size_u8 + USCI4_HANDLE->TxXferCount);
        return Status_BUSY;
      }
      else if(USCI4_HANDLE->RxXferCount == USCI4_HANDLE->RxXferSize)
      {
        /* Whether or not it is sent, it is necessary to send the end signal to prevent the master from occupying the bus */
        USCI4_TWI_MasterModeStop();
        USCI4_HANDLE->TxState = USCI4_STATE_READY;
        return Status_OK;
      }
      else
      {
        /* Whether or not it is sent, it is necessary to send the end signal to prevent the master from occupying the bus */
        USCI4_TWI_MasterModeStop();
        USCI4_HANDLE->TxState = USCI4_STATE_ERROR;
        return Status_OK;
      }
    }
    else if(USCI4_GetTWIStatus(USCI4_TWI_MasterReceivedaUACK) == SET)
    {
      /* Whether or not it is sent, it is necessary to send the end signal to prevent the master from occupying the bus */
      USCI4_HANDLE->TxXferCount++;
      USCI4_TWI_MasterModeStop();
      if(USCI4_HANDLE->TxXferCount == USCI4_HANDLE->TxXferSize)
      {
        USCI4_HANDLE->TxState = USCI4_STATE_READY;
        return Status_OK;
      }
      else
      {
        USCI4_HANDLE->TxState = USCI4_STATE_ERROR;
        return Status_ERROR;
      }
    }
    else
    {
      USCI4_TWI_MasterModeStop();
      USCI4_HANDLE->TxState = USCI4_STATE_ERROR;
      return Status_ERROR;
    }
  }
  else if(USCI4_HANDLE->TxState == USCI4_STATE_WAIT)
  {
    /* Address successfully responded */
    USCI4_HANDLE->TxState = USCI4_STATE_BUSY;
    US4CON3 = *(USCI4_HANDLE->pTxBuffPtr.Size_u8 + USCI4_HANDLE->TxXferCount);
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
 * @param  USCI4_HANDLE[in]:Pointer to structure USCI4_HandleInfoDef
 * @param  pData[out]:Storage Area for sent Data
 * @param  Size[in]:Amount of Data to be sent
 * @retval Function Execution Status
 *          - Status_ERROR:ERROR
 *          - Status_OK:OK
 */
StatusTypeDef USCI4_TWI_Slave_Transmit_IT(USCI4_HandleInfoDef* USCI4_HANDLE, uint8_t* pData, uint8_t Size)
{
  /* Check if a transmission process is ongoing */
  if(USCI4_HANDLE->TxState == USCI4_STATE_READY)
  {
    if(((IE2 & 0x08) == 0) || (Size == 0U))
    {
      return Status_ERROR;
    }
    else
    {
      Select_USCI4();

		/* Disable AA */
		USCI4_TWI_AcknowledgeConfig(DISABLE);
		/* Clear the flag before sending */
		USCI4_ClearFlag(USCI4_TWI_FLAG_TWIF);			 
		/* Enable clock stretching */
		USCI4_TWI_SlaveClockExtension(ENABLE);
		/* The sending process is waiting */
		USCI4_HANDLE->TxState = USCI4_STATE_WAIT;			
		/* Point to the address of the data to be sent */
		USCI4_HANDLE->pTxBuffPtr.Size_u8 = pData;
		/* Update the amount of data to be sent */
		USCI4_HANDLE->TxXferSize = Size;
		/* Reset the send counter */
		USCI4_HANDLE->TxXferCount = 0;

		/* Enable AA */
		USCI4_TWI_AcknowledgeConfig(ENABLE);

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
 * @param  USCI4_HANDLE[in]:Pointer to structure UART4_HandleInfoDef
 * @retval Function Execution Status
 *          - Status_ERROR:ERROR
 *          - Status_OK:OK
 *          - Status_BUSY:BUSY
 */
StatusTypeDef USCI4_TWI_Slave_Transmit_IRQHandler(USCI4_HandleInfoDef* USCI4_HANDLE)
{
  if(USCI4_HANDLE->TxState == USCI4_STATE_BUSY)
  {
    if(USCI4_GetTWIStatus(USCI4_TWI_SlaveSendData) == SET)
    {
      if(USCI4_HANDLE->TxXferCount < USCI4_HANDLE->TxXferSize)
      {
        USCI4_HANDLE->TxXferCount++;
        US4CON3 = *(USCI4_HANDLE->pTxBuffPtr.Size_u8 + USCI4_HANDLE->TxXferCount);
        if(USCI4_HANDLE->TxXferCount == USCI4_HANDLE->TxXferSize - 1)
        {
					/* Disable AA enable bit */
					USCI4_TWI_AcknowledgeConfig(DISABLE);
        }
        return Status_BUSY;
      }
      else
      {
				/* Disable AA enable bit */
				USCI4_TWI_AcknowledgeConfig(DISABLE);
        USCI4_HANDLE->TxState = USCI4_STATE_ERROR;
        return Status_ERROR;
      }
    }
    /*
    1. If other programs modify the AA control bit during the data transmission process
    2. If the master's UACK is received */
    else if((USCI4_GetTWIStatus(USCI4_TWI_SlaveDisableACK) == SET) || (USCI4_GetTWIStatus(USCI4_TWI_SlaveReceivedaUACK) == SET))
    {
			/* Disable AA enable bit */
			USCI4_TWI_AcknowledgeConfig(DISABLE);
      USCI4_HANDLE->TxXferCount++;
      if(USCI4_HANDLE->TxXferCount == USCI4_HANDLE->TxXferSize)            /* All data has been sent */
      {
        USCI4_HANDLE->TxState = USCI4_STATE_READY;
        return Status_OK;
      }
      else
      {
        USCI4_HANDLE->TxState = USCI4_STATE_ERROR;
        return Status_ERROR;
      }
    }
    else
    {
			/* Disable AA enable bit */
			USCI4_TWI_AcknowledgeConfig(DISABLE);
      /* The following situations indicate an error in the sending process
      1. Receiving UACK after data transmission
      2. TWI is not operating in slave send state */
      USCI4_HANDLE->TxState = USCI4_STATE_ERROR;
      return Status_ERROR;
    }
  }
  else if(USCI4_HANDLE->TxState == USCI4_STATE_WAIT)
  {
    if(USCI4_GetTWIStatus(USCI4_TWI_SlaveSendData) == SET)
    {
      US4CON3 = *(USCI4_HANDLE->pTxBuffPtr.Size_u8 + USCI4_HANDLE->TxXferCount);
      USCI4_HANDLE->TxState = USCI4_STATE_BUSY;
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
 * @param  USCI4_HANDLE[in]:Pointer to structure UART4_HandleInfoDef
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
StatusTypeDef USCI4_TWI_Master_Receive(USCI4_HandleInfoDef* USCI4_HANDLE, uint8_t slaveAddr, uint8_t* pData, uint8_t Size, uint32_t Timeout)
{
  /* Check if a reception process is ongoing */
  if(USCI4_HANDLE->RxState == USCI4_STATE_READY)
  {
    if((IE2 & 0x08 != 0) || (Size == 0U))
    {
      return Status_ERROR;
    }
		Select_USCI4();
		/* The receiving process is busy */
		USCI4_HANDLE->RxState = USCI4_STATE_BUSY;	
		/* Clear the flag before sending */
		USCI4_ClearFlag(USCI4_TWI_FLAG_TWIF);	
		/* Enable AA enable bit */
		USCI4_TWI_AcknowledgeConfig(ENABLE);
		/* Point to the address of the data to be received */
		USCI4_HANDLE->pRxBuffPtr.Size_u8 = pData;
		/* Update the amount of data to be received */
		USCI4_HANDLE->RxXferSize = Size;
		/* Reset the receive counter */
		USCI4_HANDLE->RxXferCount = 0;

		/* Send start signal */
		USCI4_TWI_Start();
    if(USCI4_TWI_Wait_TWIF(USCI4_HANDLE, Timeout) == Status_TIMEOUT)            /* Wait for the start signal to be sent */
    {
      USCI4_TWI_AcknowledgeConfig(DISABLE);
      return Status_TIMEOUT;
    }

    if(USCI4_GetTWIStatus(USCI4_TWI_MasterSendAddress) == RESET)           /* Check the status of the state machine */
    {
      USCI4_HANDLE->RxState = USCI4_STATE_ERROR;
      USCI4_TWI_AcknowledgeConfig(DISABLE);
      return Status_ERROR;
    }

    /* Send address frame process */
		/* Send address and read/write bit */
		US4CON3 = (slaveAddr << 1) | 0x01;
    if(USCI4_TWI_Wait_TWIF(USCI4_HANDLE, Timeout) == Status_TIMEOUT)            /* Wait for the signal to be sent */
    {
      /* Whether or not it is sent, it is necessary to send the end signal to prevent the master from occupying the bus */
			/* Disable AA enable bit */
			USCI4_TWI_AcknowledgeConfig(DISABLE);
      USCI4_TWI_MasterModeStop();
      return Status_TIMEOUT;
    }

    if(USCI4_GetTWIStatus(USCI4_TWI_MasterReceivedaData) == RESET)           /* Check the status of the state machine */
    {
      USCI4_HANDLE->RxState = USCI4_STATE_ERROR;
      /* Whether or not it is sent, it is necessary to send the end signal to prevent the master from occupying the bus */
			/* Disable AA enable bit */
			USCI4_TWI_AcknowledgeConfig(DISABLE);
      USCI4_TWI_MasterModeStop();
      return Status_ERROR;
    }

    /* Data reception process */
    do
    {
      if(USCI4_TWI_Wait_TWIF(USCI4_HANDLE, Timeout) == Status_TIMEOUT)            /* Wait for the signal to be sent */
      {
        /* Whether or not it is sent, it is necessary to send the end signal to prevent the master from occupying the bus */
			/* Disable AA enable bit */
			USCI4_TWI_AcknowledgeConfig(DISABLE);
        USCI4_TWI_MasterModeStop();
        return Status_TIMEOUT;
      }

      if(USCI4_GetTWIStatus(USCI4_TWI_MasterReceivedaData) == RESET)           /* Check the status of the state machine */
      {
        USCI4_HANDLE->RxState = USCI4_STATE_ERROR;
        /* Whether or not it is sent, it is necessary to send the end signal to prevent the master from occupying the bus */
				/* Disable AA enable bit */
				USCI4_TWI_AcknowledgeConfig(DISABLE);
        USCI4_TWI_MasterModeStop();
        return Status_ERROR;
      }

		/* TWI receive data */
		*(USCI4_HANDLE->pRxBuffPtr.Size_u8 + USCI4_HANDLE->RxXferCount) = US4CON3;
      USCI4_HANDLE->RxXferCount++;
      if(USCI4_HANDLE->RxXferCount == USCI4_HANDLE->RxXferSize - 1)
      {
				/* Disable AA */
				USCI4_TWI_AcknowledgeConfig(DISABLE);
        if(USCI4_TWI_Wait_TWIF(USCI4_HANDLE, Timeout) == Status_TIMEOUT)            /* Wait for the signal to be sent */
        {
          /* Whether or not it is sent, it is necessary to send the end signal to prevent the master from occupying the bus */
					/* Disable AA enable bit */
					USCI4_TWI_AcknowledgeConfig(DISABLE);
          USCI4_TWI_MasterModeStop();
          return Status_TIMEOUT;
        }
        if(USCI4_GetTWIStatus(USCI4_TWI_MasterReceivedaUACK) == RESET)           /* Check the status of the state machine */
        {
          USCI4_HANDLE->RxState = USCI4_STATE_ERROR;
          /* Whether or not it is sent, it is necessary to send the end signal to prevent the master from occupying the bus */
					/* Disable AA enable bit */
					USCI4_TWI_AcknowledgeConfig(DISABLE);
          USCI4_TWI_MasterModeStop();
          return Status_ERROR;
        }

			/* TWI receive data */
			*(USCI4_HANDLE->pRxBuffPtr.Size_u8 + USCI4_HANDLE->RxXferCount) = US4CON3;
        USCI4_HANDLE->RxXferCount++;
      }
    }
    while(USCI4_HANDLE->RxXferCount < USCI4_HANDLE->RxXferSize);
		/* Whether or not it is sent, it is necessary to send the end signal to prevent the master from occupying the bus */
		/* Disable AA enable bit */
		USCI4_TWI_AcknowledgeConfig(DISABLE);
		USCI4_TWI_MasterModeStop();

    if(USCI4_HANDLE->RxXferCount == USCI4_HANDLE->RxXferSize)
    {
			/* Reception complete */
			USCI4_HANDLE->RxState = USCI4_STATE_READY;
      return Status_OK;
    }
    else
    {
			/* Reception error occurred */
			USCI4_HANDLE->RxState = USCI4_STATE_ERROR;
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
 * @param  USCI4_HANDLE[in]:Pointer to structure UART4_HandleInfoDef
 * @param  pData[out]:Storage Area for Received Data
 * @param  Size[in]:Amount of Data to be Received
 * @param  timeout[in]:Timeout Time Setting
 * @retval Function Execution Status
 *          - Status_ERROR:ERROR
 *          - Status_OK:OK
 *          - Status_BUSY:BUSY
 *          - Status_TIMEOUT:TIMEOUT
 */
StatusTypeDef USCI4_TWI_Slave_Receive(USCI4_HandleInfoDef* USCI4_HANDLE, uint8_t* pData, uint8_t Size, uint32_t Timeout)
{
  if(USCI4_HANDLE->RxState == USCI4_STATE_READY)
  {
    if((IE2 & 0x08 != 0) || (Size == 0U))
    {
      return Status_ERROR;
    }
		Select_USCI4();
		/* The receiving process is busy */
		USCI4_HANDLE->RxState = USCI4_STATE_BUSY;
		/* Clear the flag before receiving */
		USCI4_ClearFlag(USCI4_TWI_FLAG_TWIF);			 
		/* Enable AA enable bit */
		USCI4_TWI_AcknowledgeConfig(ENABLE);
		/* Point to the address of the data to be received */
		USCI4_HANDLE->pRxBuffPtr.Size_u8 = pData;
		/* Update the amount of data to be received */
		USCI4_HANDLE->RxXferSize = Size;
		/* Reset the receive counter */
		USCI4_HANDLE->RxXferCount = 0;

    /* Receive address process */
    if(USCI4_TWI_Wait_TWIF(USCI4_HANDLE, Timeout) == Status_TIMEOUT)            /* Wait for the address to be received */
    {
			/* Whether or not it is received, it is necessary to send the end signal to prevent the master from occupying the bus */
			/* Disable AA enable bit */
			USCI4_TWI_AcknowledgeConfig(DISABLE);
			return Status_TIMEOUT;
    }

    if(USCI4_GetTWIStatus(USCI4_TWI_SlaveReceivedaData) == RESET)           /* Check the status of the state machine */
    {
			USCI4_HANDLE->RxState = USCI4_STATE_ERROR;
			/* Whether or not it is received, it is necessary to send the end signal to prevent the master from occupying the bus */
			/* Disable AA enable bit */
			USCI4_TWI_AcknowledgeConfig(DISABLE);
			return Status_ERROR;
    }

    /* Data reception process */
    do
    {
      if(USCI4_TWI_Wait_TWIF(USCI4_HANDLE, Timeout) == Status_TIMEOUT)            /* Wait for the data to be received */
      {
        return Status_TIMEOUT;
      }

      if(USCI4_GetTWIStatus(USCI4_TWI_SlaveReceivedaData) == SET)           /* Check the status of the state machine */
      {
				/* TWI receive data */
				*(USCI4_HANDLE->pRxBuffPtr.Size_u8 + USCI4_HANDLE->RxXferCount) = US4CON3;
				USCI4_HANDLE->RxXferCount++;
        if(USCI4_HANDLE->RxXferCount == USCI4_HANDLE->RxXferSize - 1)
				/* Disable AA enable bit, send NACK to master */
				USCI4_TWI_AcknowledgeConfig(DISABLE);
      }
      else if(USCI4_GetTWIStatus(USCI4_TWI_SlaveIdle) == SET)
      {
        if(USCI4_HANDLE->RxXferCount == USCI4_HANDLE->RxXferSize - 1)
        {
          *(USCI4_HANDLE->pRxBuffPtr.Size_u8 + USCI4_HANDLE->RxXferCount) = US4CON3;
          USCI4_HANDLE->RxXferCount++;
        }
        else
        {
					USCI4_HANDLE->RxState = USCI4_STATE_ERROR;
					/* Disable AA enable bit */
					USCI4_TWI_AcknowledgeConfig(DISABLE);
					return Status_ERROR;
        }
      }
      else
      {
				USCI4_HANDLE->RxState = USCI4_STATE_ERROR;
				/* Disable AA enable bit */
				USCI4_TWI_AcknowledgeConfig(DISABLE);
				return Status_ERROR;
      }

    }
    while(USCI4_HANDLE->RxXferCount < USCI4_HANDLE->RxXferSize);

    if(USCI4_HANDLE->RxXferCount == USCI4_HANDLE->RxXferSize)
    {
			/* Reception complete */
			USCI4_HANDLE->RxState = USCI4_STATE_READY;
			return Status_OK;
    }
    else
    {
			/* Reception error occurred */
			USCI4_HANDLE->RxState = USCI4_STATE_ERROR;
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
 * @param  USCI4_HANDLE[in]:Pointer to structure UART4_HandleInfoDef
 * @param  slaveAddr[in]:Slave Address
 * @param  pData[out]:Storage Area for Received Data
 * @param  Size[in]:Amount of Data to be Received
 * @retval Function Execution Status
 *          - Status_ERROR:ERROR
 *          - Status_OK:OK
 *          - Status_BUSY:BUSY
 *          - Status_TIMEOUT:TIMEOUT
 */
StatusTypeDef USCI4_TWI_Master_Receive_IT(USCI4_HandleInfoDef* USCI4_HANDLE, uint8_t slaveAddr, uint8_t* pData, uint8_t Size)
{
  /* Check if a reception process is ongoing */
  if(USCI4_HANDLE->RxState == USCI4_STATE_READY)
  {
    if(((IE2 & 0x08) == 0) || (Size == 0U))
    {
      return Status_ERROR;
    }
		Select_USCI4();
		/* Disable interrupt */
		IE2 &= ~(0x08);
		/* The Receiving process is busy */
		USCI4_HANDLE->RxState = USCI4_STATE_WAIT;
		/* Clear the flag before Receiving */
		USCI4_ClearFlag(USCI4_TWI_FLAG_TWIF);			  
		/* Pointer to the address of the data to be received */
		USCI4_HANDLE->pRxBuffPtr.Size_u8 = pData;
		/* Update the amount of data to be received */
		USCI4_HANDLE->RxXferSize = Size;
		/* Reset received counter */
		USCI4_HANDLE->RxXferCount = 0;
		/* Enable AA */
		USCI4_TWI_AcknowledgeConfig(ENABLE);
		/* Send start signal */
		USCI4_TWI_Start();

    if(USCI4_TWI_Wait_TWIF(USCI4_HANDLE, 0xFFFF) == Status_TIMEOUT)            /* Wait for start signal to be sent */
    {
			/* Regardless of whether the send is complete or not, an end signal must be sent to prevent the master from occupying the bus */
			/* Disable AA enable bit */
			USCI4_TWI_AcknowledgeConfig(DISABLE);
			USCI4_TWI_MasterModeStop();
			/* Enable interrupt */
			IE2 |= 0x08;
			return Status_TIMEOUT;
    }

    if(USCI4_GetTWIStatus(USCI4_TWI_MasterSendAddress) == RESET)           /* Check state machine status */
    {
			USCI4_HANDLE->TxState = USCI4_STATE_ERROR;
			/* Regardless of whether the send is complete or not, an end signal must be sent to prevent the master from occupying the bus */
			/* Disable AA enable bit */
			USCI4_TWI_AcknowledgeConfig(DISABLE);
			USCI4_TWI_MasterModeStop();
			/* Enable interrupt */
			IE2 |= 0x08;
			return Status_ERROR;
    }

		/* Sending address frame process */
		/* Enable interrupt */
		IE2 |= 0x08;
		/* Send address and read/write bit */
		US4CON3 = (slaveAddr << 1) | 0x01;

    return Status_OK;
  }
  else
  {
    return Status_BUSY;
  }
}

/**
 * @brief  Receive 8-bit data in master interrupt mode when receiving a large amount of data
 * @param  USCI4_HANDLE[in]:Pointer to structure UART4_HandleInfoDef
 * @param  slaveAddr[in]:Slave Address
 * @retval Function Execution Status
 *          - Status_ERROR:ERROR
 *          - Status_OK:OK
 *          - Status_BUSY:BUSY
 */
StatusTypeDef USCI4_TWI_Master_Receive_IRQHandler(USCI4_HandleInfoDef* USCI4_HANDLE)
{
  if(USCI4_HANDLE->RxState == USCI4_STATE_BUSY)
  {
    if(USCI4_GetTWIStatus(USCI4_TWI_MasterReceivedaData) == SET)           /* Check state machine status */
    {
      if(USCI4_HANDLE->RxXferCount < USCI4_HANDLE->RxXferSize)
      {
				/* TWI receive data */
				*(USCI4_HANDLE->pRxBuffPtr.Size_u8 + USCI4_HANDLE->RxXferCount) = US4CON3;
        USCI4_HANDLE->RxXferCount++;
        if(USCI4_HANDLE->RxXferCount == USCI4_HANDLE->RxXferSize)
        {
					/* Regardless of whether the send is complete or not, an end signal must be sent to prevent the master from occupying the bus */
					/* Disable AA enable bit */
					USCI4_TWI_AcknowledgeConfig(DISABLE);
					USCI4_TWI_MasterModeStop();
					/* Receiving completed */
					USCI4_HANDLE->RxState = USCI4_STATE_READY;
          return Status_OK;
        }
        return Status_BUSY;
      }
      else
      {
				/* Disable AA enable bit */
				USCI4_TWI_AcknowledgeConfig(DISABLE);
				USCI4_TWI_MasterModeStop();
				/* Sending error occurred */
				USCI4_HANDLE->RxState = USCI4_STATE_ERROR;
				return Status_ERROR;
      }
    }
  }
  else if(USCI4_HANDLE->RxState == USCI4_STATE_WAIT)
  {
    if(USCI4_GetTWIStatus(USCI4_TWI_MasterReceivedaData) == SET)
    {
      USCI4_HANDLE->RxState = USCI4_STATE_BUSY;
    }
    return Status_BUSY;
  }
  return Status_ERROR;
}

/**
 * @brief  Call this function in the main function when the slave is about to receive a large amount of data using interrupt mode
 * @param  USCI4_HANDLE[in]:Pointer to structure UART4_HandleInfoDef
 * @param  pData[out]:Storage Area for Received Data
 * @param  Size[in]:Amount of Data to be Received
 * @retval Function Execution Status
 *          - Status_ERROR:ERROR
 *          - Status_OK:OK
 *          - Status_BUSY:BUSY
 */
StatusTypeDef USCI4_TWI_Slave_Receive_IT(USCI4_HandleInfoDef* USCI4_HANDLE, uint8_t* pData, uint8_t Size)
{
  if(USCI4_HANDLE->RxState == USCI4_STATE_READY)
  {
    if(((IE2 & 0x08) == 0) || (Size == 0U))
    {
      return Status_ERROR;
    }
    Select_USCI4();
		/* Disable AA enable bit */
		USCI4_TWI_AcknowledgeConfig(DISABLE);
		/* Clear the flag before receiving */
		USCI4_ClearFlag(USCI4_TWI_FLAG_TWIF);			  
		/* The receiving process is busy */
		USCI4_HANDLE->RxState = USCI4_STATE_WAIT;			
		/* Pointer to the address of the data to be received */
		USCI4_HANDLE->pRxBuffPtr.Size_u8 = pData;
		/* Update the amount of data to be received */
		USCI4_HANDLE->RxXferSize = Size;
		/* Reset received counter */
		USCI4_HANDLE->RxXferCount = 0;
		/* Enable AA */
		USCI4_TWI_AcknowledgeConfig(ENABLE);

    return Status_OK;
  }
  else
  {
    return Status_BUSY;
  }
}

/**
 * @brief  Receive 8-bit data in slave interrupt mode when receiving a large amount of data
 * @param  USCI4_HANDLE[in]:Pointer to structure UART4_HandleInfoDef
 * @retval Function Execution Status
 *          - Status_ERROR:ERROR
 *          - Status_OK:OK
 *          - Status_BUSY:BUSY
 */
StatusTypeDef USCI4_TWI_Slave_Receive_IRQHandler(USCI4_HandleInfoDef* USCI4_HANDLE)
{
  if(USCI4_HANDLE->RxState == USCI4_STATE_BUSY)
  {
    if(USCI4_GetTWIStatus(USCI4_TWI_SlaveReceivedaData) == SET)           /* Check state machine status */
    {
      if(USCI4_HANDLE->RxXferCount < USCI4_HANDLE->RxXferSize)
      {
				/* TWI send data */
				*(USCI4_HANDLE->pRxBuffPtr.Size_u8 + USCI4_HANDLE->RxXferCount) = US4CON3;
        USCI4_HANDLE->RxXferCount++;
        if(USCI4_HANDLE->RxXferCount == USCI4_HANDLE->RxXferSize - 1)
        {
					/* Disable AA enable bit, send NACK to master */
					USCI4_TWI_AcknowledgeConfig(DISABLE);
        }
      }
      else
      {
        USCI4_TWI_AcknowledgeConfig(DISABLE);
        return Status_ERROR;
      }
      return Status_BUSY;
    }
    else if(USCI4_GetTWIStatus(USCI4_TWI_SlaveIdle) == SET)
    {
      if(USCI4_HANDLE->RxXferCount == USCI4_HANDLE->RxXferSize - 1)
      {
        *(USCI4_HANDLE->pRxBuffPtr.Size_u8 + USCI4_HANDLE->RxXferCount) = US4CON3;
        USCI4_HANDLE->RxXferCount++;
				/* Disable AA enable bit, send NACK to master */
				USCI4_TWI_AcknowledgeConfig(DISABLE);
        USCI4_HANDLE->RxState = USCI4_STATE_READY;
        return Status_OK;
      }
      else
      {
				/* Disable AA enable bit */
				USCI4_TWI_AcknowledgeConfig(DISABLE);
        USCI4_HANDLE->RxState = USCI4_STATE_ERROR;
        return Status_ERROR;
      }
    }
    else
    {
      USCI4_HANDLE->RxState = USCI4_STATE_ERROR;
			/* Disable AA enable bit */
			USCI4_TWI_AcknowledgeConfig(DISABLE);
      return Status_ERROR;
    }
  }
  else if(USCI4_HANDLE->RxState == USCI4_STATE_WAIT)
  {
    USCI4_HANDLE->RxState = USCI4_STATE_BUSY;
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
 * @param  Mode[in]: UART4 working mode
 *          - USCI4_UART_Mode_8B: UART is set to 8-bit mode
 *          - USCI4_UART_Mode_10B: UART is set to 10-bit mode
 *          - USCI4_UART_Mode_11B: UART is set to 11-bit mode
 * @param  RxMode[in]: Receive enable selection
 *          - USCI4_UART_RX_ENABLE: UART allows reception
 *          - USCI4_UART_RX_DISABLE: UART prohibits reception
 * @retval None
 */
void USCI4_UART_Init(uint32_t UARTFsys, uint32_t BaudRate, USCI4_UART_Mode_TypeDef Mode,
                     USCI4_UART_RX_TypeDef RxMode)
{
	/* Select control USCI4 */
	Select_USCI4();
	/* Configure USCI4 to UART mode */
	USCI4_SetUART();
  US4CON0 = US4CON0 & 0X0F | Mode | RxMode;

  if(Mode == USCI4_UART_Mode_8B)
  {
    if(BaudRate == USCI4_UART_BaudRate_FsysDIV12)
    {
      US4CON0 &= 0XDF;
    }
    else if(BaudRate == USCI4_UART_BaudRate_FsysDIV4)
    {
      US4CON0 |= 0X20;
    }
  }
  else
  {
    US4CON2 = UARTFsys / BaudRate / 256;
    US4CON1 = UARTFsys / BaudRate % 256;
  }
}
/**
 * @brief  USCI4 UART1 Send 8-bit Data
 * @param  Data[in]:Data to be sent
 * @retval None
 */
void USCI4_UART_SendData8(uint8_t Data)
{
  US4CON3 = Data;
}

/**
 * @brief  Get the value from US4CON3
 * @param  None
 * @retval 8-bit data received by UART
 */
uint8_t USCI4_UART_ReceiveData8(void)
{
  return US4CON3;
}

/**
 * @brief  UART Send 9-bit Data
 * @param  Data[in]: Data to be sent
 * @retval None
 */
void USCI4_UART_SendData9(uint16_t Data)
{
  uint8_t Data_9Bit;
  Data_9Bit = (Data >> 8);

  if(Data_9Bit)
  {
    US4CON0 |= 0x08;
  }
  else
  {
    US4CON0 &= 0xf7;
  }

  US4CON3 = (uint8_t)Data;
}

/**
 * @brief  Get the value from US4CON3 and the ninth bit
 * @param  None
 * @retval Received data
 */
uint16_t USCI4_UART_ReceiveData9(void)
{
  uint16_t Data9;
  Data9 = US4CON3 + (((uint16_t)(US4CON0 & 0X04) & 0x00FF) << 6);
  return Data9;
}

/**
 * @brief  Send a large amount of data in UART polling mode
 * @param  USCI4_HANDLE[in]:Pointer to structure UART4_HandleInfoDef
 * @param  pData[out]:Storage Area for Received Data
 * @param  Size[in]:Amount of Data to be Received
 * @param  timeout[in]:Timeout Time Setting
 * @retval Function Execution Status
 *          - Status_ERROR:ERROR
 *          - Status_OK:OK
 *          - Status_BUSY:BUSY
 *          - Status_TIMEOUT:TIMEOUT
 */
StatusTypeDef USCI4_UART_Transmit(USCI4_HandleInfoDef* USCI4_HANDLE, uint8_t* pData, uint8_t Size, uint32_t Timeout)
{

  uint32_t delaytime = 0;
	/* Select control USCI4 */
	Select_USCI4();

  /* Check if a sending process is ongoing */
  if(USCI4_HANDLE->TxState == USCI4_STATE_READY)
  {
    /* Check if the amount of data to be sent is zero */
    if((IE2 & 0x08 != 0) || (Size == 0U))
    {
      return  Status_ERROR;
    }
	/* The sending process is busy */
	USCI4_HANDLE->TxState = USCI4_STATE_BUSY;			
	/* Clear the transmission interrupt flag before sending, writing 1/0 clears it */
	USCI4_ClearFlag(USCI4_UART_FLAG_TI);
	/* Pointer to the address of the data to be sent */
	USCI4_HANDLE->pTxBuffPtr.Size_u8 = pData;
	/* Update the amount of data to be sent */
	USCI4_HANDLE->TxXferSize = Size;
	/* Reset send counter */
	USCI4_HANDLE->TxXferCount = 0;

    while(USCI4_HANDLE->TxXferCount < USCI4_HANDLE->TxXferSize) /* Check if all data has been sent */
    {
      if((US4CON0 & 0xC0) == USCI4_UART_Mode_11B)
      {
        /* Send 9-bit data */
        USCI4_UART_SendData9(*(USCI4_HANDLE->pTxBuffPtr.Size_u16 + USCI4_HANDLE->TxXferCount));
      }
      else
      {
        /* Send 8-bit data */
        USCI4_UART_SendData8(*(USCI4_HANDLE->pTxBuffPtr.Size_u8 + USCI4_HANDLE->TxXferCount));
      }

      /* Wait for sending to complete */
      delaytime = 0;
      while(!(US4CON0 & 0x02))
      {
        if(delaytime++ > Timeout)
        {
					/* Transmission timeout */
					USCI4_HANDLE->TxState = USCI4_STATE_TIMEOUT;
          return Status_TIMEOUT;
        }
      }

		/* Clear the transmission interrupt flag, writing 1/0 clears it */
		USCI4_ClearFlag(USCI4_UART_FLAG_TI);
		/* Count the amount of data sent */
		USCI4_HANDLE->TxXferCount++;
    }

    if(USCI4_HANDLE->TxXferCount == USCI4_HANDLE->TxXferSize)
    {
			/* Sending completed */
			USCI4_HANDLE->TxState = USCI4_STATE_READY;
      return Status_OK;
    }
    else
    {
			/* Sending error occurred */
			USCI4_HANDLE->TxState = USCI4_STATE_ERROR;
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
 * @param  USCI4_HANDLE[in]:Pointer to structure UART4_HandleInfoDef
 * @param  pData[out]:Storage Area for Received Data
 * @param  Size[in]:Amount of Data to be Received
 * @retval Function Execution Status
 *          - Status_ERROR:ERROR
 *          - Status_OK:OK
 *          - Status_BUSY:BUSY
 */
StatusTypeDef USCI4_UART_Transmit_IT(USCI4_HandleInfoDef* USCI4_HANDLE, uint8_t* pData, uint8_t Size)
{
	/* Select control USCI4 */
	Select_USCI4();

  /* Check if a sending process is ongoing */
  if(USCI4_HANDLE->TxState == USCI4_STATE_READY)
  {
    /* If USCI4 interrupt is not enabled or the amount of data to send is zero, return error */
    if(((IE2 & 0x08) == 0) || (Size == 0U))
    {
      return Status_ERROR;
    }

    USCI4_HANDLE->TxState = USCI4_STATE_BUSY;
		/* Pointer to the address of the data to be sent */
		USCI4_HANDLE->pTxBuffPtr.Size_u8 = pData;
		/* Update the amount of data to be sent */
		USCI4_HANDLE->TxXferSize = Size;
		/* Reset send counter */
		USCI4_HANDLE->TxXferCount = 0;

    /* Send the first frame of data */
    if((US4CON0 & 0xC0) == USCI4_UART_Mode_11B)
    {
      /* Send 9-bit data */
      USCI4_UART_SendData9(*(USCI4_HANDLE->pTxBuffPtr.Size_u16 + USCI4_HANDLE->TxXferCount));
    }
    else
    {
      /* Send 8-bit data */
      USCI4_UART_SendData8(*(USCI4_HANDLE->pTxBuffPtr.Size_u8 + USCI4_HANDLE->TxXferCount));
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
 * @param  USCI4_HANDLE[in]:Pointer to structure UART4_HandleInfoDef
 * @retval Function Execution Status
 *          - Status_ERROR:ERROR
 *          - Status_OK:OK
 *          - Status_BUSY:BUSY
 */
StatusTypeDef USCI4_UART_Transmit_IRQHandler(USCI4_HandleInfoDef* USCI4_HANDLE)
{
	/* Select control USCI4 */
	Select_USCI4();

  /* In the sending thread */
  if(USCI4_HANDLE->TxState == USCI4_STATE_BUSY)
  {
    USCI4_HANDLE->TxXferCount++;
    /* Check if the last send was the last one */
    if(USCI4_HANDLE->TxXferCount < USCI4_HANDLE->TxXferSize)
    {
      /* The amount of data to send is not zero, continue sending */
      if((US4CON0 & 0xC0) == USCI4_UART_Mode_11B)
      {
        /* Send 9-bit data */
        USCI4_UART_SendData9(*(USCI4_HANDLE->pTxBuffPtr.Size_u16 + USCI4_HANDLE->TxXferCount));
      }
      else
      {
        /* Send 8-bit data */
        USCI4_UART_SendData8(*(USCI4_HANDLE->pTxBuffPtr.Size_u8 + USCI4_HANDLE->TxXferCount));
      }
      return Status_OK;
    }
    else if(USCI4_HANDLE->TxXferCount)
    {
      /* Sending completed */
      USCI4_HANDLE->TxState = USCI4_STATE_READY;
      return Status_OK;
    }
    else
    {
      /* Data amount is zero but still sending data, return error */
      USCI4_HANDLE->TxState = USCI4_STATE_ERROR;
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
 * @param  USCI4_HANDLE[in]:Pointer to structure UART4_HandleInfoDef
 * @param  pData[out]:Storage Area for Received Data
 * @param  Size[in]:Amount of Data to be Received
 * @param  timeout[in]:Timeout Time Setting
 * @retval Function Execution Status
 *          - Status_ERROR:ERROR
 *          - Status_OK:OK
 *          - Status_BUSY:BUSY
 *          - Status_TIMEOUT:TIMEOUT
 */
StatusTypeDef USCI4_UART_Receive(USCI4_HandleInfoDef* USCI4_HANDLE, uint8_t* pData, uint8_t Size, uint32_t Timeout)
{
  uint32_t delaytime = 0;
	/* Select control USCI4 */
	Select_USCI4();

  /* Check if the reception process is running */
  if(USCI4_HANDLE->RxState == USCI4_STATE_READY)
  {
    /* Check the amount of data to receive and if receive enable is on */
    if((IE2 & 0x08 != 0) || (Size == 0U) || ((US4CON0 & 0x10) != USCI4_UART_RX_ENABLE))
    {
      return  Status_ERROR;
    }
	/* The sending process is busy */
	USCI4_HANDLE->RxState = USCI4_STATE_BUSY;			
	/* Clear the receive interrupt flag before receiving */
	USCI4_ClearFlag(USCI4_UART_FLAG_RI);
	/* Pointer to the address of the data to be received */
	USCI4_HANDLE->pRxBuffPtr.Size_u8 = pData;
	/* Update the amount of data to be received */
	USCI4_HANDLE->RxXferSize = Size;
	/* Reset receive counter */
	USCI4_HANDLE->RxXferCount = 0;

    while(USCI4_HANDLE->RxXferCount < USCI4_HANDLE->RxXferSize)  /* Check if all data has been received */
    {
      if(USCI4_GetFlagStatus(USCI4_UART_FLAG_RI))  /* Check receive flag */
      {
				/* Clear receive flag */
				USCI4_ClearFlag(USCI4_UART_FLAG_RI);

        /* The amount of data to receive is not zero, continue receiving */
        if((US4CON0 & 0xC0) == USCI4_UART_Mode_11B)
        {
          /* Receive 9-bit data */
          *(USCI4_HANDLE->pRxBuffPtr.Size_u16 + USCI4_HANDLE->RxXferCount) = USCI4_UART_ReceiveData9();
        }
        else
        {
          /* Receive 8-bit data */
          *(USCI4_HANDLE->pRxBuffPtr.Size_u8 + USCI4_HANDLE->RxXferCount) = USCI4_UART_ReceiveData8();
        }

			/* Count the amount of data received */
			USCI4_HANDLE->RxXferCount++;
			/* Reset timeout count upon receiving data */
			delaytime = 0;
      }
      if(delaytime++ > Timeout) /* Timer overflow */
      {
				/* Sending timeout */
				USCI4_HANDLE->RxState = USCI4_STATE_TIMEOUT;
        return Status_TIMEOUT;
      }
    }

    if(USCI4_HANDLE->RxXferCount == USCI4_HANDLE->RxXferSize)
    {
			/* Receiving completed */
			USCI4_HANDLE->RxState = USCI4_STATE_READY;
      return Status_OK;
    }
    else
    {
			/* Sending error occurred */
			USCI4_HANDLE->RxState = USCI4_STATE_ERROR;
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
 * @param  USCI4_HANDLE[in]:Pointer to structure UART4_HandleInfoDef
 * @param  pData[out]:Storage Area for Received Data
 * @param  Size[in]:Amount of Data to be Received
 * @retval Function Execution Status
 *          - Status_ERROR:ERROR
 *          - Status_OK:OK
 *          - Status_BUSY:BUSY
 */
StatusTypeDef USCI4_UART_Receive_IT(USCI4_HandleInfoDef* USCI4_HANDLE, uint8_t* pData, uint8_t Size)
{
	/* Select control USCI4 */
	Select_USCI4();

  /* Check if a reception process is ongoing */
  if(USCI4_HANDLE->RxState == USCI4_STATE_READY)
  {
    /* Check if USCI4_UART interrupt is enabled, if the amount of data to receive is zero, or if receive enable is on, return error */
    if(((IE2 & 0x08) == 0) || (Size == 0U) || ((US4CON0 & 0x10) != USCI4_UART_RX_ENABLE))
    {
      return Status_ERROR;
    }

    USCI4_HANDLE->RxState = USCI4_STATE_BUSY;
		/* Pointer to the storage area for received data */
		USCI4_HANDLE->pRxBuffPtr.Size_u8 = pData;
		/* Update the amount of data to be received */
		USCI4_HANDLE->RxXferSize = Size;
		/* Reset receive counter */
		USCI4_HANDLE->RxXferCount = 0;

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
 * @param  USCI4_HANDLE[in]:Pointer to structure UART4_HandleInfoDef
 * @retval Function Execution Status
 *          - Status_ERROR:ERROR
 *          - Status_OK:OK
 *          - Status_BUSY:BUSY
 */
StatusTypeDef USCI4_UART_Receive_IRQHandler(USCI4_HandleInfoDef* USCI4_HANDLE) 
{
/* Select control USCI4 */
Select_USCI4();

  /* Check if a reception process is ongoing */
  if(USCI4_HANDLE->RxState == USCI4_STATE_BUSY)
  {
    /* In the receiving thread, check if the amount of data to receive is zero */
    if(USCI4_HANDLE->RxXferCount < USCI4_HANDLE->RxXferSize)
    {
      /* The amount of data to receive is not zero, continue receiving */
      if((US4CON0 & 0xC0) == USCI4_UART_Mode_11B)
      {
        /* Receive 9-bit data */
        *(USCI4_HANDLE->pRxBuffPtr.Size_u16 + USCI4_HANDLE->RxXferCount) = USCI4_UART_ReceiveData9();
      }
      else
      {
        /* Receive 8-bit data */
        *(USCI4_HANDLE->pRxBuffPtr.Size_u8 + USCI4_HANDLE->RxXferCount) = USCI4_UART_ReceiveData8();
      }
      USCI4_HANDLE->RxXferCount++;
      /* Check if the last reception was the last one */
      if(USCI4_HANDLE->RxXferCount == USCI4_HANDLE->RxXferSize)
      {
        /* Reception complete */
        USCI4_HANDLE->RxState = USCI4_STATE_READY;
        return Status_OK;
      }
      return Status_BUSY;
    }
    else
    {
      /* Receiving data amount is zero, return error */
      USCI4_HANDLE->RxState = USCI4_STATE_ERROR;
      return Status_ERROR;
    }
  }
  else
  {
    return Status_BUSY;
  }
}


/**
 * @brief  Get USCI4 Flag Status
 * @param  USCI4_FLAG[in]: The flag bit to be obtained
 *              - USCI4_SPI_FLAG_SPIF: SPI data transfer flag SPIF
 *              - USCI4_SPI_FLAG_WCOL: SPI write collision flag WCOL
 *              - USCI4_SPI_FLAG_TXE: SPI transmit buffer empty flag TXE
 *              - USCI4_TWI_FLAG_TWIF: TWI interrupt flag TWIF
 *              - USCI4_TWI_FLAG_GCA: TWI general call address flag GCA
 *              - USCI4_TWI_FLAG_MSTR: TWI master/slave flag MSTR
 *              - USCI4_TWI_FLAG_TXRXnE: TWI transmit/receive flag
 *              - USCI4_UART_FLAG_RI: UART receive interrupt flag RI
 *              - USCI4_UART_FLAG_TI: UART transmit interrupt flag TI
 * @retval USCI4 Interrupt Flag Status.
 *          - RESET
 *          - SET
 */
FlagStatus USCI4_GetFlagStatus(USCI4_Flag_TypeDef USCI4_FLAG)
{
  FlagStatus bitstatus = RESET;
  Select_USCI4();
	if((TMCON & 0xC0)==0x40)  /* SPI mode */
	{
	  if((USCI4_FLAG == USCI4_SPI_FLAG_SPIF) || (USCI4_FLAG == USCI4_SPI_FLAG_WCOL) || (USCI4_FLAG == USCI4_SPI_FLAG_TXE))
		{
			if((USCI4_FLAG & US4CON1) != (uint8_t)RESET)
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
		if(USCI4_FLAG == USCI4_TWI_FLAG_TXRXnE)
		{
			if((USCI4_FLAG & US4CON1) != (uint8_t)RESET)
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
			if((USCI4_FLAG & US4CON0) != (uint8_t)RESET)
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
    if((USCI4_FLAG & US4CON0) != (uint8_t)RESET)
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
 * @brief  Clear USCI4 Flag Status
 * @param  USCI4_FLAG[in]: The flag bit to be cleared
 *              - USCI4_SPI_FLAG_SPIF: SPI data transfer flag SPIF
 *              - USCI4_SPI_FLAG_WCOL: SPI write collision flag WCOL
 *              - USCI4_SPI_FLAG_TXE: SPI transmit buffer empty flag TXE
 *              - USCI4_TWI_FLAG_TWIF: TWI interrupt flag TWIF
 *              - USCI4_TWI_FLAG_GCA: TWI general call address flag GCA
 *              - USCI4_TWI_FLAG_MSTR: TWI master/slave flag MSTR
 *              - USCI4_TWI_FLAG_TXRXnE: TWI transmit/receive flag
 *              - USCI4_UART_FLAG_RI: UART receive interrupt flag RI
 *              - USCI4_UART_FLAG_TI: UART transmit interrupt flag TI
 * @retval None
 */
void USCI4_ClearFlag(USCI4_Flag_TypeDef USCI4_FLAG)
{
  Select_USCI4();
	if((TMCON & 0xC0)==0x40)  /* SPI mode */
	{
	  if((USCI4_FLAG == USCI4_SPI_FLAG_SPIF) || (USCI4_FLAG == USCI4_SPI_FLAG_WCOL) || (USCI4_FLAG == USCI4_SPI_FLAG_TXE))
		{
			/* Operate register US4CON1 */
			US4CON1 &= (~USCI4_FLAG);
		}
	}else if((TMCON & 0xC0)==0x80)  /* TWI mode */
	{
	  if(USCI4_FLAG == USCI4_TWI_FLAG_TXRXnE)
    {
			/* Operate register US4CON1 */
			US4CON1 &= (~USCI4_FLAG);
    }
		else
    {
			/* Operate register US4CON0 */
			US4CON0 &= (~USCI4_FLAG);
    }	
	}else if((TMCON & 0xC0)==0xC0)  /* UART mode */
	{
	  if((USCI4_FLAG == USCI4_UART_FLAG_TI) || (USCI4_FLAG == USCI4_UART_FLAG_RI))
    {
#if defined(SC95F8x3x) || defined(SC95F7x3x) || defined (SC95F8x6x) || defined (SC95F7x6x)  || defined (SC95F8x1xB) || defined (SC95F7x1xB)\
		|| defined (SC95R602)  || defined (SC95R605)
			if(((USCI4_FLAG & USCI4_UART_FLAG_TI)&US4CON0))
			{
				US4CON0 &=0xFE;
			}
			if(((USCI4_FLAG & USCI4_UART_FLAG_RI)&US4CON0))
			{
				US4CON0 &=0xFD;
			}
#else
/* Write 0 to clear */
US4CON0 &= (~USCI4_FLAG);
#endif
    }	
	}
}

/********************************* Interrupt-related function for UART operations **************************************************/
/**
 * @brief  USCI4 Interrupt Initialization
 * @param  NewState[in]:new state of the USCI4 interrupts.
 *                  - DISABLE:Function disable
 *                  - ENABLE:Function enable
 * @param  Priority[in]: Interrupt Priority Selection.
 *          - LOW:LOW
 *          - HIGH:HIGH
 * @retval None
 */
void USCI4_ITConfig(FunctionalState NewState, PriorityStatus Priority)
{

  if(NewState != DISABLE)
  {
    IE2 |= 0x08;
  }
  else
  {
    IE2 &= 0xF7;
  }

  /************************************************************/
  if(Priority != LOW)
  {
    IP2 |= 0x08;
  }
  else
  {
    IP2 &= 0xF7;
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
