/**
 ******************************************************************************
 * @file    sc95F_usci2.c
 * @author  SOC AE Team
 * @version V1.1.0
 * @date    2026-2-28
 * @brief   USCI2 function module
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
#include "sc95f_usci2.h"
/** @addtogroup sc95f_StdPeriph_Driver
 * @{
 */
 
/** @defgroup USCI2
 * @brief USCI2 driver modules
 * @{
 */

/** @defgroup USCI2_Functions
 * @{
 */
 
  /** @defgroup USCI2_Group1 Initialization and Configuration functions
 *  @brief Initialization and Configuration functions
 *
@verbatim
 ====================================================================================================
                     ##### USCI2 SPI Initialization and Configuration functions #####
 ====================================================================================================
@endverbatim
  * @{
  */
#if defined(SC95F8x3x) || defined(SC95F7x3x) || defined (SC95F8x6x) || defined (SC95F7x6x)  || defined (SC95F8x1xB) || defined (SC95F7x1xB)\
 || defined (SC95R751) || defined (SC95F7610B) || defined (SC95F7619B) || defined (SC95R602)  || defined (SC95R605)
#define Select_USCI2()          \
  do {                       \
    USXINX &= 0xF8;          \
    USXINX |= 0X02;          \
  } while(0)

#define USCI2_SetNull() TMCON = (TMCON & 0X3F)
#define USCI2_SetSPI()	TMCON = (TMCON & 0X3F) | 0X40
#define USCI2_SetTWI()	TMCON = (TMCON & 0X3F) | 0X80
#define USCI2_SetUART()	TMCON = (TMCON & 0X3F) | 0XC0

#define US2CON0 USXCON0
#define US2CON1 USXCON1
#define US2CON2 USXCON2
#define US2CON3 USXCON3

#else

#define Select_USCI2()

#define USCI2_SetNull() TMCON = (TMCON & 0X3F)
#define USCI2_SetSPI() TMCON = (TMCON & 0X3F) | 0X40
#define USCI2_SetTWI() TMCON = (TMCON & 0X3F) | 0X80
#define USCI2_SetUART() TMCON = (TMCON & 0X3F) | 0XC0

#endif

/**
 * @brief  DeInitializes the USCI2 peripheral 
 * @param  None
 * @retval None
 */ 
void USCI2_DeInit(void)
{
  Select_USCI2();
  USCI2_SetNull();
  US2CON0 = 0X00;
  US2CON1 = 0X00;
  US2CON2 = 0X00;
  US2CON3 = 0X00;
  IE2 &= (~0X02);
  IP2 &= (~0X02);
}

/******************************* SPI function *************************************/
/**
 * @brief  Initialize the SPI peripheral registers. 
 * @param  FirstBit[in]:Priority bit transmission selection£¨MSB/LSB£©
 *          - USCI2_SPI_FIRSTBIT_MSB:MSB is transmitted first
 *          - USCI2_SPI_FIRSTBIT_LSB:LSB is transmitted first
 * @param  BaudRatePrescaler[in]:SPI Clock Frequency Selection.
 *          - USCI2_SPI_BAUDRATEPRESCALER_1:SPI clock rate is set to the system clock divided by 1
 *          - USCI2_SPI_BAUDRATEPRESCALER_2:SPI clock rate is set to the system clock divided by 2
 *          - USCI2_SPI_BAUDRATEPRESCALER_4:SPI clock rate is set to the system clock divided by 4
 *          - USCI2_SPI_BAUDRATEPRESCALER_8:SPI clock rate is set to the system clock divided by 8
 *          - USCI2_SPI_BAUDRATEPRESCALER_16:SPI clock rate is set to the system clock divided by 16
 *          - USCI2_SPI_BAUDRATEPRESCALER_32:SPI clock rate is set to the system clock divided by 32
 *          - USCI2_SPI_BAUDRATEPRESCALER_64:SPI clock rate is set to the system clock divided by 64
 *          - USCI2_SPI_BAUDRATEPRESCALER_128:SPI clock rate is set to the system clock divided by 128
 * @param  Mode[in]:SPI Work Mode Selection
 *          - USCI2_SPI_MODE_MASTER:SPI Master Mode Selected
 *          - USCI2_SPI_MODE_SLAVE:SPI slave  Mode Selected
 * @param  ClockPolarity[in]:SPI Clock Polarity Selection
 *          - USCI2_SPI_CLOCKPOLARITY_LOW:SPI Clock Polarity is set to low level during idle state
 *          - USCI2_SPI_CLOCKPOLARITY_HIGH:SPI Clock Polarity is set to high level during idle state
 * @param  ClockPhase[in]:SPI Clock Phase Selection
 *          - USCI2_SPI_CLOCKPHASE_1EDGE:Data is captured on the first SCK edge
 *          - USCI2_SPI_CLOCKPHASE_2EDGE:Data is captured on the second SCK edge
 * @param  SPI_TXE_INT[in]:SPI Transmit Buffer Interrupt Enable Selection
 *          - USCI2_SPI_TXE_DISINT:Transmit interrupt is not allowed
 *          - USCI2_SPI_TXE_ENINT:Transmit interrupt is allowed
 * @param  TransmissionMode[in]:TransmissionMode
 *          - USCI2_SPI_DATA8:SPI 8-bit transmission mode
 *          - USCI2_SPI_DATA16:SPI 16-bit transmission mode
 * @retval None
 */
void USCI2_SPI_Init(USCI2_SPI_FirstBit_TypeDef FirstBit,
                    USCI2_SPI_BaudRatePrescaler_TypeDef BaudRatePrescaler, USCI2_SPI_Mode_TypeDef Mode,
                    USCI2_SPI_ClockPolarity_TypeDef ClockPolarity, USCI2_SPI_ClockPhase_TypeDef ClockPhase,
                    USCI2_SPI_TXE_INT_TypeDef SPI_TXE_INT, USCI2_TransmissionMode_TypeDef TransmissionMode)
{
  /* Select to control USCI2 */
  Select_USCI2();
  /* USCI2 is configured as SPI mode */
  USCI2_SetSPI();
  /* The SPI_TXE_INT feature is invalid on the SC95FXX1X chip	*/
  SPI_TXE_INT = USCI2_SPI_TXE_DISINT; 
  US2CON1 = US2CON1 & (~0X06) | FirstBit | TransmissionMode;
  US2CON0 = US2CON0 & 0X80 | BaudRatePrescaler | Mode | ClockPolarity | ClockPhase;
}

/**
 * @}
 */
/* End of USCI2_Group1.	*/

/** @defgroup USCI2_Group2 Base functions
 *  @brief   USCI2 functions
 *
@verbatim
 ===============================================================================
                     ##### USCI2_SPI Base functions #####
 ===============================================================================
@endverbatim
  * @{
  */

/**
 * @brief  SPI Transmission Mode Configuration Function
 * @param  TransmissionMode[in]:Transmission Mode
 *          - USCI2_SPI_DATA8:SPI 8-bit transmission mode
 *          - USCI2_SPI_DATA16:SPI 16-bit transmission mode
 * @retval None
 */
void USCI2_TransmissionMode(USCI2_TransmissionMode_TypeDef TransmissionMode)
{
  /* Select to control USCI2 */
  Select_USCI2();
  /* USCI2 is configured as SPI mode */
  USCI2_SetSPI();
  if(TransmissionMode == USCI2_SPI_DATA8)
  {
    US2CON1 &= 0xFD;
  }
  else
  {
    US2CON1 |= 0x02;
  }
}

/**
 * @brief  SPI Function Switching Function
 * @param  NewState[in]:new state of the SPI peripheral.
 *                  - DISABLE:Function disable
 *                  - ENABLE:Function enable
 * @retval None
 */
void USCI2_SPI_Cmd(FunctionalState NewState)
{
  /* Select to control USCI2 */
  Select_USCI2();
  /* USCI2 is configured as SPI mode */
  USCI2_SetSPI();

  if(NewState != DISABLE)
  {
    US2CON0 |= 0X80;
  }
  else
  {
    US2CON0 &= (~0X80);
  }
}

/**
 * @brief  USCI2 SPI Send Data Function
 * @param  Data[in]:Data to be sent
 * @retval None
 */
void USCI2_SPI_SendData_8(uint8_t Data)
{
  /* Select to control USCI2 */
  Select_USCI2();
  US2CON2 = Data;
}

/**
 * @brief  Get the value from US2CON2
 * @param  None
 * @retval The 8-bit data received by SPI
 */
uint8_t USCI2_SPI_ReceiveData_8(void)
{
  /* Select to control USCI2 */
  Select_USCI2();
  return US2CON2;
}

/**
 * @brief  SPI Send Data via US2CON2
 * @param  Data[in]: Data to be sent
 * @retval None
 */
void USCI2_SPI_SendData_16(uint16_t Data)
{
  /* Select to control USCI2 */
  Select_USCI2();
  US2CON3 = (uint8_t)(Data >> 8);
  US2CON2 = (uint8_t)Data;
}

/**
 * @brief  Get the value from the US2CON2 register.
 * @param  None
 * @retval The 16-bit data received by SPI.
 */
uint16_t USCI2_SPI_ReceiveData_16(void)
{
  uint16_t SPI_data;
  /* Select to control USCI2 */
  Select_USCI2();
	SPI_data = ((uint16_t)US2CON3 << 8) | US2CON2;
  return SPI_data;
}
/**
 * @brief  SPI0 Interrupt Handling
 * @param  USCI2_HANDLE[in]:Pointer to structure UART2_HandleInfoDef
 * @retval Function Execution Status
 *          - Status_ERROR:ERROR
 *          - Status_OK:OK
 *          - Status_BUSY:BUSY
 *          - Status_TIMEOUT:TIMEOUT
 */
StatusTypeDef USCI2_SPI_IRQHandler(USCI2_HandleInfoDef* USCI2_HANDLE)
{
  StatusTypeDef TempStatus = Status_ERROR;
  /* Select to control USCI2 */
  Select_USCI2();

  if(USCI2_HANDLE->RxState == USCI2_STATE_BUSY)
  {
    /* When the data has not been completely received */
    if(USCI2_HANDLE->RxXferCount < USCI2_HANDLE->RxXferSize)
    {
      /* SPI is in 16-bit communication mode */
      if((US2CON1 & USCI2_SPI_DATA16) != 0)
      {
				/* Read 16-bit data */
				*(USCI2_HANDLE->pRxBuffPtr.Size_u16 + USCI2_HANDLE->RxXferCount) = USCI2_SPI_ReceiveData_16();
      }
      /* SPI is in 8-bit communication mode */
      else
      {
				/* Read 16-bit data */
				*(USCI2_HANDLE->pRxBuffPtr.Size_u8 + USCI2_HANDLE->RxXferCount) = USCI2_SPI_ReceiveData_8();
      }

      TempStatus = Status_BUSY;
			/* Upon receiving data, increment the counter by 1 */
      USCI2_HANDLE->RxXferCount++;			

      /* After data transmission is complete, modify the status bit */
      if(USCI2_HANDLE->RxXferCount == USCI2_HANDLE->RxXferSize)
      {
        USCI2_HANDLE->RxState = USCI2_STATE_READY;
        TempStatus =  Status_OK;
      }
    }

    if(USCI2_HANDLE->TxState == USCI2_STATE_BUSY)
    {
      /* Upon receiving data, increment the counter by 1 */
      USCI2_HANDLE->TxXferCount++;			
      /* When the data has not been completely sent */
      if(USCI2_HANDLE->TxXferCount < USCI2_HANDLE->TxXferSize)
      {
        /* SPI is in 16-bit communication mode */
        if((US2CON1 & USCI2_SPI_DATA16) != 0)
        {
					/* Send 16-bit data */
					USCI2_SPI_SendData_16(*(USCI2_HANDLE->pTxBuffPtr.Size_u16 + USCI2_HANDLE->TxXferCount));
        }
        /* SPI is in 8-bit communication mode */
        else
        {
					/* Send 16-bit data */
					USCI2_SPI_SendData_8(*(USCI2_HANDLE->pTxBuffPtr.Size_u8 + USCI2_HANDLE->TxXferCount));
        }
        TempStatus = Status_BUSY;
      }
      /* After data transmission is complete, modify the status bit */
      else if(USCI2_HANDLE->TxXferCount == USCI2_HANDLE->TxXferSize)
      {
        USCI2_HANDLE->TxState = USCI2_STATE_READY;
        TempStatus = Status_OK;
      }
    }
    /* When SPI is in master mode, SPI needs to send data to receive data synchronously */
    else if(USCI2_HANDLE->RxXferSize)
    {
      USCI2_SPI_SendData_8(0x00);
    }
  }
  return TempStatus;
}


/**
 * @brief  SPI Polling Mode for Receiving Large Amounts of Data
 * @param  USCI2_HANDLE[in]:Pointer to structure UART2_HandleInfoDef
 * @param  pData[out]:Storage Area for Received Data
 * @param  Size[in]:Amount of Data to be Received
 * @param  timeout[in]:Timeout Time Setting
 * @retval Function Execution Status
 *          - USCI2_STATE_TIMEOUT:USCI2_TIMEOUT
 *          - Status_ERROR:ERROR
 *          - Status_OK:OK
 *          - Status_BUSY:BUSY
 *          - Status_TIMEOUT:TIMEOUT
 */
StatusTypeDef USCI2_SPI_Receive(USCI2_HandleInfoDef* USCI2_HANDLE, uint8_t* pData, uint8_t Size, uint32_t Timeout)
{
  uint32_t TimeoutCnt = 0;
  /* Select to control USCI2 */
  Select_USCI2();

  if(USCI2_HANDLE->RxState == USCI2_STATE_READY)
  {
    /* The length of the data to be sent must be greater than 0, otherwise return an error status */
    if((IE2 & 0x02 != 0) || (Size == 0U))
    {
      return USCI2_STATE_ERROR;
    }

    /* When SPI acts as a master, receiving data must be preceded by sending data */
    if((US2CON0 & USCI2_SPI_MODE_MASTER) != 0)
    {
			/* Jump to the blocking mode data transmission and reception function */
      return USCI2_SPI_TransmitReceive(USCI2_HANDLE, pData, pData, Size, Timeout);		
    }
		/* Transmission process is busy */
		USCI2_HANDLE->RxState = USCI2_STATE_BUSY;			
		/* Clear the receive interrupt flag before receiving */
		USCI2_ClearFlag(USCI2_SPI_FLAG_SPIF);			 
		/* Point to the address of the data to be sent */
		USCI2_HANDLE->pRxBuffPtr.Size_u8 = pData;			
		/* Update the amount of data to be sent */
		USCI2_HANDLE->RxXferSize = Size;			
		/* Reset the send counter to zero */
		USCI2_HANDLE->RxXferCount = 0;			

    while(USCI2_HANDLE->RxXferCount < USCI2_HANDLE->RxXferSize)
    {
      /* Wait for the SPI interrupt flag to be set */
      if(USCI2_GetFlagStatus(USCI2_SPI_FLAG_SPIF))
      {
        /* SPI is in 16-bit communication mode */
        if((US2CON1 & USCI2_SPI_DATA16) != 0)
        {
					/* Read 16-bit data and increment address */
					*(USCI2_HANDLE->pRxBuffPtr.Size_u16 + USCI2_HANDLE->RxXferCount) = USCI2_SPI_ReceiveData_16();
        }
        /* SPI is in 8-bit communication mode */
        else
        {
					/* Read 16-bit data and increment address */
					*(USCI2_HANDLE->pRxBuffPtr.Size_u8 + USCI2_HANDLE->RxXferCount) = USCI2_SPI_ReceiveData_8();
        }
				/* Clear the flag bit */
				USCI2_ClearFlag(USCI2_SPI_FLAG_SPIF);				
				/* Upon receiving data, increment the counter by 1 */
				USCI2_HANDLE->RxXferCount++;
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
						USCI2_HANDLE->RxState = USCI2_STATE_TIMEOUT;
					  /* Return a timeout error */
					  return USCI2_STATE_TIMEOUT;	
					}						
        }
				/* Feed the watchdog function to prevent watchdog reset */
        WDTCON |= 0x10;         
      }
    }
    if(USCI2_HANDLE->RxXferCount == USCI2_HANDLE->RxXferSize)
    {
			/* Reception complete */
      USCI2_HANDLE->RxState = USCI2_STATE_READY;	
      return Status_OK;
    }
    else
    {
			/* Receive error */
      USCI2_HANDLE->RxState = USCI2_STATE_ERROR;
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
 * @param  USCI2_HANDLE[in]:Pointer to structure UART2_HandleInfoDef
 * @param  pData[out]:Storage Area for Received Data
 * @param  Size[in]:Amount of Data to be Received
 * @retval Function Execution Status
 *          - USCI2_STATE_ERROR:USCI2_ERROR
 *          - Status_ERROR:ERROR
 *          - Status_OK:OK
 *          - Status_BUSY:BUSY
 */
StatusTypeDef USCI2_SPI_Receive_IT(USCI2_HandleInfoDef* USCI2_HANDLE, uint8_t* pData, uint8_t Size)
{
/* Select to control USCI2 */
Select_USCI2();

  /* Check if a reception process is ongoing */
  if(USCI2_HANDLE->RxState == USCI2_STATE_READY)
  {
    if((IE2 & 0x02 == 0) || (Size == 0U))
    {
      return USCI2_STATE_ERROR;
    }

    /* When SPI acts as a master, receiving data must follow sending data */
    if((US2CON0 & USCI2_SPI_MODE_MASTER) != 0)
    {
		/* Jump to interrupt mode data transmission and reception function */
		return USCI2_SPI_TransmitReceive_IT(USCI2_HANDLE, pData, pData, Size);
    }

		/* Update status to receiving in progress */
		USCI2_HANDLE->RxState = USCI2_STATE_BUSY;
		/* Clear the interrupt flag */
		USCI2_ClearFlag(USCI2_SPI_FLAG_SPIF);
		/* Point to the address of the data to be received */
		USCI2_HANDLE->pRxBuffPtr.Size_u8 = pData;
		/* Update the amount of data to be received */
		USCI2_HANDLE->RxXferSize = Size;
		/* Reset the receive counter to zero */
		USCI2_HANDLE->RxXferCount = 0;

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
 * @param  USCI2_HANDLE[in]:Pointer to structure UART2_HandleInfoDef
 * @param  pData[out]:Storage Area for Received Data
 * @param  Size[in]:Amount of Data to be Received
 * @param  timeout[in]:Timeout Time Setting
 * @retval Function Execution Status
 *          - Status_ERROR:ERROR
 *          - Status_OK:OK
 *          - Status_BUSY:BUSY
 *          - Status_TIMEOUT:TIMEOUT
 */
StatusTypeDef USCI2_SPI_Transmit(USCI2_HandleInfoDef* USCI2_HANDLE, uint8_t* pData, uint8_t Size, uint32_t Timeout)
{
	uint32_t TimeoutCnt = 0;

	/* Select to control USCI2 */
	Select_USCI2();

  /* Check if a transmission process is ongoing */
  if(USCI2_HANDLE->TxState == USCI2_STATE_READY)
  {
    if((IE2 & 0x02 != 0) || (Size == 0U))
    {
      return Status_ERROR;
    }
		/* The sending process is busy */
		USCI2_HANDLE->TxState = USCI2_STATE_BUSY;	
		/* Clear the flag before sending */
		USCI2_ClearFlag(USCI2_SPI_FLAG_SPIF);			 
		/* Point to the address of the data to be sent */
		USCI2_HANDLE->pTxBuffPtr.Size_u8 = pData;
		/* Update the amount of data to be sent */
		USCI2_HANDLE->TxXferSize = Size;
		/* Reset the send counter to zero */
		USCI2_HANDLE->TxXferCount = 0;

    while(USCI2_HANDLE->TxXferCount < USCI2_HANDLE->TxXferSize) /* Check if all data has been received */
    {
      if((US2CON1 & USCI2_SPI_DATA16) != 0) /* SPI is in 16-bit communication mode */
      {
				/* Send 16-bit data and increment data address */
				USCI2_SPI_SendData_16(*USCI2_HANDLE->pTxBuffPtr.Size_u16 + USCI2_HANDLE->TxXferCount);
      }
      else /* SPI is in 8-bit communication mode */
      {
				/* Send 8-bit data and increment data address */
				USCI2_SPI_SendData_8(*USCI2_HANDLE->pTxBuffPtr.Size_u8 + USCI2_HANDLE->TxXferCount);
      }
      while(!USCI2_GetFlagStatus(USCI2_SPI_FLAG_SPIF)) /* Wait for transmission to complete */
      {
        /* The timeout counter continuously accumulates until it exceeds the set timeout period */
        if(TimeoutCnt++ > Timeout)
        {
					/* Transmission timeout */
					USCI2_HANDLE->TxState = USCI2_STATE_TIMEOUT;
          return Status_TIMEOUT;
        }
				/* Feed the watchdog to prevent WDT reset due to long wait time */
				WDTCON |= 0x10;
      }
			/* Clear the flag before transmission */
			USCI2_ClearFlag(USCI2_SPI_FLAG_SPIF);
			/* Reset timeout counter */
			TimeoutCnt = 0;
			/* Increment the data counter */
			USCI2_HANDLE->TxXferCount++;
    }
    if(USCI2_HANDLE->TxXferCount == USCI2_HANDLE->TxXferSize)
    {
			/* Transmission complete */
			USCI2_HANDLE->TxState = USCI2_STATE_READY;
			return Status_OK;
    }
    else
    {
			/* Transmission error occurred */
			USCI2_HANDLE->TxState = USCI2_STATE_ERROR;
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
 * @param  USCI2_HANDLE[in]:Pointer to structure UART2_HandleInfoDef
 * @param  pData[out]:Storage Area for Received Data
 * @param  Size[in]:Amount of Data to be Received
 * @retval Function Execution Status
 *          - Status_ERROR:ERROR
 *          - Status_OK:OK
 *          - Status_BUSY:BUSY
 */
StatusTypeDef USCI2_SPI_Transmit_IT(USCI2_HandleInfoDef* USCI2_HANDLE, uint8_t* pData, uint8_t Size)
{

/* Select to control USCI2 */
Select_USCI2();

  /* Check if a transmission process is ongoing */
  if(USCI2_HANDLE->TxState == USCI2_STATE_READY)
  {
    /* If the USCI2 interrupt is not enabled or the data size is 0, return an error */
    if((IE2 & 0x02 == 0) || (Size == 0U))
    {
      return Status_ERROR;
    }
		/* The sending process is busy */
		USCI2_HANDLE->TxState = USCI2_STATE_BUSY;			 
		/* Clear the interrupt flag */
		USCI2_ClearFlag(USCI2_SPI_FLAG_SPIF);
		/* Point to the address of the data to be sent */
		USCI2_HANDLE->pTxBuffPtr.Size_u8 = pData;
		/* Update the amount of data to be sent */
		USCI2_HANDLE->TxXferSize = Size;
		/* Set the send counter to 0 */
		USCI2_HANDLE->TxXferCount = 0;

    /* Send the first byte of data */
    /* SPI is in 16-bit communication mode */
    if((US2CON1 & USCI2_SPI_DATA16) != 0)
    {
      USCI2_SPI_SendData_16(*(USCI2_HANDLE->pTxBuffPtr.Size_u16));
    }
    /* SPI is in 8-bit communication mode */
    else
    {
      USCI2_SPI_SendData_8(*(USCI2_HANDLE->pTxBuffPtr.Size_u8));
    }

    return Status_OK;
  }
  else
  {
		/* Update status to busy */
		return  Status_BUSY;
  }
}

/**
 * @brief  Transmit and receive a certain amount of data in blocking mode
 * @param  USCI2_HANDLE[in]:Pointer to structure UART2_HandleInfoDef
 * @param  pTxData[in]:Pointer to the send data buffer
 * @param  pRxData[in]:Pointer to the receive data buffer
 * @param  Size[in]:Amount of Data to be Received
 * @param  timeout[in]:Timeout Time Setting
 * @retval Function Execution Status
 *          - Status_ERROR:ERROR
 *          - Status_OK:OK
 *          - Status_TIMEOUT:TIMEOUT
 */
StatusTypeDef USCI2_SPI_TransmitReceive(USCI2_HandleInfoDef* USCI2_HANDLE, uint8_t* pTxData, uint8_t* pRxData, uint8_t Size, uint32_t Timeout)
{
  uint32_t TimeoutCnt = 0;

	/* Select to control USCI2 */
	Select_USCI2();

  /* Check if a transmission process is ongoing */
  if((USCI2_HANDLE->TxState == USCI2_STATE_READY) && (USCI2_HANDLE->RxState == USCI2_STATE_READY))
  {

    if((IE2 & 0x02 != 0) || (Size == 0U))
    {
      return  Status_ERROR;
    }
		/* The sending process is busy */
		USCI2_HANDLE->TxState = USCI2_HANDLE->RxState = USCI2_STATE_BUSY;			
		/* Clear the interrupt flag */
		USCI2_ClearFlag(USCI2_SPI_FLAG_SPIF);
		/* Point to the address of the data to be sent */
		USCI2_HANDLE->pTxBuffPtr.Size_u8 = pTxData;
		USCI2_HANDLE->pRxBuffPtr.Size_u8 = pRxData;
		/* Update the amount of data to be transmitted and received */
		USCI2_HANDLE->TxXferSize = USCI2_HANDLE->RxXferSize = Size;
		/* Reset the send counter to zero */
		USCI2_HANDLE->TxXferCount = USCI2_HANDLE->RxXferCount = 0;

    while(USCI2_HANDLE->TxXferCount < USCI2_HANDLE->TxXferSize)
    {
      if((US2CON1 & USCI2_SPI_DATA16) != 0)
      {
				/* Send 16-bit data and increment the address */
				USCI2_SPI_SendData_16(*(USCI2_HANDLE->pTxBuffPtr.Size_u16 + USCI2_HANDLE->TxXferCount));
        while(!USCI2_GetFlagStatus(USCI2_SPI_FLAG_SPIF)) /* Wait for transmission to complete */
        {
          /* Check if the waiting time has timed out */
          if(TimeoutCnt++ > Timeout)
          {
						/* Receive error */
						USCI2_HANDLE->RxState = USCI2_STATE_TIMEOUT;
						/* Return a timeout error */
						return Status_TIMEOUT;				
          }
					/* Feed the watchdog to prevent WDT reset due to long wait time */
					WDTCON |= 0x10;
        }
				/* Clear the flag before transmission */
				USCI2_ClearFlag(USCI2_SPI_FLAG_SPIF);
				*(USCI2_HANDLE->pRxBuffPtr.Size_u16 + USCI2_HANDLE->RxXferCount) = USCI2_SPI_ReceiveData_16();
      }
      else
      {
				/* Send 16-bit data and increment the address */
				USCI2_SPI_SendData_8(*(USCI2_HANDLE->pTxBuffPtr.Size_u8 + USCI2_HANDLE->TxXferCount));
        while(!USCI2_GetFlagStatus(USCI2_SPI_FLAG_SPIF)) /* Wait for transmission to complete */
        {
          /* Check if the waiting time has timed out */
          if(TimeoutCnt++ > Timeout)
          {
						/* Receive error */
            USCI2_HANDLE->RxState = USCI2_STATE_TIMEOUT;
						/* Return a timeout error */
            return Status_TIMEOUT;				
          }
					/* Feed the watchdog to prevent WDT reset due to long wait time */
					WDTCON |= 0x10;
        }
				/* Clear the flag before transmission */
				USCI2_ClearFlag(USCI2_SPI_FLAG_SPIF);
				*(USCI2_HANDLE->pRxBuffPtr.Size_u8 + USCI2_HANDLE->RxXferCount) = USCI2_SPI_ReceiveData_8();
      }
		/* Reset the timeout counter */
		TimeoutCnt = 0;
		/* Increment the data counter */
		USCI2_HANDLE->TxXferCount++;
		/* Increment the data counter */
		USCI2_HANDLE->RxXferCount++;
    }
    if(USCI2_HANDLE->TxXferCount == USCI2_HANDLE->TxXferSize)
    {
			/* Transmission complete */
			USCI2_HANDLE->TxState = USCI2_HANDLE->RxState = USCI2_STATE_READY;
			return Status_OK;
    }
    else
    {
			/* Transmission error occurred */
			USCI2_HANDLE->TxState = USCI2_STATE_ERROR;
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
 * @param  USCI2_HANDLE[in]:Pointer to structure UART2_HandleInfoDef
 * @param  pTxData[in]]:Pointer to the send data buffer
 * @param  pRxData[in]]:Pointer to the receive data buffer
 * @param  Size[in]:Amount of Data to be Received
 * @retval Function Execution Status
 *          - Status_ERROR:ERROR
 *          - Status_OK:OK
 */
StatusTypeDef USCI2_SPI_TransmitReceive_IT(USCI2_HandleInfoDef* USCI2_HANDLE, uint8_t* pTxData, uint8_t* pRxData, uint8_t Size)
{
  if((USCI2_HANDLE->TxState == USCI2_STATE_READY) && (USCI2_HANDLE->RxState == USCI2_STATE_READY))
  {
		/* Select to control USCI2 */
		Select_USCI2();

    /* The length of data to be sent and received must be greater than 0, otherwise return an error status */
    if((IE2 & 0x02 == 0) || (Size == 0U))
    {
      return  Status_ERROR;
    }

		USCI2_SPI_Cmd(DISABLE);
		/* The sending process is busy */
		USCI2_HANDLE->TxState = USCI2_HANDLE->RxState = USCI2_STATE_BUSY;			
		/* Clear interrupt flag */
		USCI2_ClearFlag(USCI2_SPI_FLAG_SPIF);
		USCI2_HANDLE->pTxBuffPtr.Size_u8 = pTxData;
		/* Point to the address of the data to be sent */
		USCI2_HANDLE->pRxBuffPtr.Size_u8 = pRxData;
		/* Update the amount of data to be sent */
		USCI2_HANDLE->TxXferSize = USCI2_HANDLE->RxXferSize = Size;
		/* Reset the send counter to zero */
		USCI2_HANDLE->TxXferCount = USCI2_HANDLE->RxXferCount = 0;
		USCI2_SPI_Cmd(ENABLE);

    /* Send the first byte of data */
    /* SPI is in 16-bit communication mode */
    if((US2CON1 & USCI2_SPI_DATA16) != 0)
    {
			/* Send 16-bit data */
			USCI2_SPI_SendData_16(*(USCI2_HANDLE->pTxBuffPtr.Size_u16));
    }
    /* SPI is in 8-bit communication mode */
    else
    {
			/* Send 8-bit data */
			USCI2_SPI_SendData_8(*(USCI2_HANDLE->pTxBuffPtr.Size_u8));
    }
    /* State is in busy mode */

    return  Status_OK;
  }
  else
  {
    return Status_ERROR;
  }
}

/******************************* TWI Function *************************************/
/**
 * @brief  USCI2 TWI Slave Initialization Configuration Function
 * @param  TWI_Address[in]: 7-bit slave address configuration when TWI operates as a slave
 * @retval None
 */
void USCI2_TWI_Slave_Init(uint8_t TWI_Address)
{
	/* Select to control USCI2 */
	Select_USCI2();
	/* USCI2 is configured as TWI mode */
	USCI2_SetTWI();
	US2CON2 = TWI_Address << 1;
}

/**
 * @brief  Set the communication rate in USCI2 TWI Master mode
 * @param  TWI_MasterCommunicationRate[in]: Communication rate in TWI Master mode
 *              - USCI2_TWI_1024: TWI communication rate Fsys/1024
 *              - USCI2_TWI_512: TWI communication rate Fsys/512
 *              - USCI2_TWI_256: TWI communication rate Fsys/256
 *              - USCI2_TWI_128: TWI communication rate Fsys/128
 *              - USCI2_TWI_64: TWI communication rate Fsys/64
 *              - USCI2_TWI_32: TWI communication rate Fsys/32
 *              - USCI2_TWI_16: TWI communication rate Fsys/16
 * @retval None
 */
void USCI2_TWI_MasterCommunicationRate(USCI2_TWI_MasterCommunicationRate_TypeDef
                                       TWI_MasterCommunicationRate)
{
	/* Select to control USCI2 */
	Select_USCI2();
	/* USCI2 is configured as TWI mode */
	USCI2_SetTWI();

	US2CON1 = TWI_MasterCommunicationRate;
}

/**
 * @brief  USCI2 TWI Generate Start Condition
 * @param  None
 * @retval None
 */
void USCI2_TWI_Start(void)
{
	/* Select to control USCI2 */
	Select_USCI2();
	US2CON1 |= 0x20;
}

/**
 * @brief  USCI2 TWI Master mode stop condition generation
 * @param  None
 * @retval None
 */
void USCI2_TWI_MasterModeStop(void)
{
	/* Select to control USCI2 */
	Select_USCI2();
  US2CON1 |= 0x10;
}

/**
 * @brief  USCI2 TWI Slave Clock Stretching Feature
 * @param  NewState[in]:new state of the SPI interrupts.
 *                  - DISABLE:Function disable
 *                  - ENABLE:Function enable
 * @retval None
 */
void USCI2_TWI_SlaveClockExtension(FunctionalState NewState)
{
	/* Select to control USCI2 */
	Select_USCI2();
	/* USCI2 is configured as TWI mode */
	USCI2_SetTWI();

  if(NewState != DISABLE)
  {
    US2CON1 |= 0x40;
  }
  else
  {
    US2CON1 &= 0XBF;
  }
}

/**
 * @brief  USCI2 TWI Receive Acknowledge Enable Function
 * @param  NewState[in]:new state of the SPI interrupts.
 *                  - DISABLE:Function disable
 *                  - ENABLE:Function enable
 * @retval None
 */
void USCI2_TWI_AcknowledgeConfig(FunctionalState NewState)
{
	/* Select to control USCI2 */
	Select_USCI2();
	/* USCI2 is configured as TWI mode */
	USCI2_SetTWI();

  if(NewState != DISABLE)
  {
    US2CON0 |= 0X08;
  }
  else
  {
    US2CON0 &= 0XF7;
  }
}
/**
 * @brief  TWI General Address Response Enable Function
 * @param  NewState[in]:new state of the TWI interrupts.
 *                  - DISABLE:Function disable
 *                  - ENABLE:Function enable
 * @retval None
 */
void USCI2_TWI_GeneralCallCmd(FunctionalState NewState)
{
	/* Select to control USCI2 */
	Select_USCI2();
	/* USCI2 is configured as TWI mode */
	USCI2_SetTWI();

  if(NewState != DISABLE)
  {
    US2CON2 |= 0X01;
  }
  else
  {
    US2CON2 &= 0XFE;
  }
}

/**
 * @brief  Read TWI Status
 * @param  USCI2_TWIState[in]: TWI state machine status
 *              - USCI2_TWI_SlaveIdle: Slave is in idle state
 *              - USCI2_TWI_SlaveReceivedaAddress: Slave received address
 *              - USCI2_TWI_SlaveReceivedaData: Slave received data
 *              - USCI2_TWI_SlaveSendData: Slave sends data
 *              - USCI2_TWI_SlaveReceivedaUACK: Slave received UACK
 *              - USCI2_TWI_SlaveDisableACK: Slave disables ACK
 *              - USCI2_TWI_SlaveAddressError: Slave received address error
 *              - USCI2_TWI_MasterIdle: Master is in idle state
 *              - USCI2_TWI_MasterSendAddress: Master sends address
 *              - USCI2_TWI_MasterReceivedaData: Master received data
 *              - USCI2_TWI_MasterSendData: Master sends data
 *              - USCI2_TWI_MasterReceivedaUACK: Master received UACK
 * @retval USCI2_TWI Flag Status
 *              - RESET: Operation not successful
 *              - SET: Operation successful
 */
FlagStatus USCI2_GetTWIStatus(USCI2_TWIState_TypeDef USCI2_TWIState)
{
  if((US2CON0 & 0x07) == USCI2_TWIState)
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
void USCI2_TWI_Cmd(FunctionalState NewState)
{
	/* Select to control USCI2 */
	Select_USCI2();
	/* USCI2 is configured as TWI mode */
	USCI2_SetTWI();

  if(NewState != DISABLE)
  {
    US2CON0 |= 0X80;
  }
  else
  {
    US2CON0 &= (~0X80);
  }
}

/**
 * @brief  TWI Send Address and Read/Write Type
 * @param  Addr[in]: Address to be sent 0~127
 * @param  RW[in]: Read/Write Type
 *              - USCI2_TWI_Write: Write operation
 *              - USCI2_TWI_Read: Read operation
 * @retval None
 */
void USCI2_TWI_SendAddr(uint8_t Addr, USCI2_TWI_RWType RW)
{
  US2CON3 = (Addr << 1) | RW;
}

/**
 * @brief  TWI Send Data
 * @param  Data[in]: Data to be sent
 * @retval None
 */
void USCI2_TWI_SendData(uint8_t Data)
{
  US2CON3 = Data;
}

/**
 * @brief  Get the value from US2CON3 register
 * @param  None
 * @retval 8-bit data received by TWI
 */
uint8_t USCI2_TWI_ReceiveData(void)
{
  return US2CON3;
}

/**
 * @brief  Wait for the TWIF flag to be set
 * @param  USCI2_HANDLE[in]:Pointer to structure UART2_HandleInfoDef
 * @param  timeout[in]:Timeout Time Setting
 * @retval Function Execution Status
 *          - Status_OK:OK
 *          - Status_TIMEOUT:TIMEOUT
 */
StatusTypeDef USCI2_TWI_Wait_TWIF(USCI2_HandleInfoDef* USCI2_HANDLE, uint32_t Timeout)
{
  uint32_t TimeoutCnt = 0;
  while(!(USCI2_GetFlagStatus(USCI2_TWI_FLAG_TWIF))) /* Wait for the start signal to finish */
  {
    TimeoutCnt++;
    if(TimeoutCnt > Timeout)
    {
      /* Update state on timeout */
      if(USCI2_HANDLE->TxState == USCI2_STATE_BUSY)
        USCI2_HANDLE->TxState = USCI2_STATE_TIMEOUT;
      if(USCI2_HANDLE->RxState == USCI2_STATE_BUSY)
        USCI2_HANDLE->RxState = USCI2_STATE_TIMEOUT;
      return Status_TIMEOUT;
    }
  }
	/* Clear the flag */
	USCI2_ClearFlag(USCI2_TWI_FLAG_TWIF);
  return Status_OK;
}

/**
 * @brief  Send 8-bit data in master polling mode when sending a large amount of data
 * @param  USCI2_HANDLE[in]:Pointer to structure USCI2_HandleInfoDef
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
StatusTypeDef USCI2_TWI_Master_Transmit(USCI2_HandleInfoDef* USCI2_HANDLE, uint8_t slaveAddr, uint8_t* pData, uint8_t Size, uint32_t Timeout)
{
  /* Check if a transmission process is ongoing */
  if(USCI2_HANDLE->TxState == USCI2_STATE_READY)
  {
    if((IE2 & 0x01 != 0) || (Size == 0U))
    {
      return Status_ERROR;
    }
	/* The sending process is busy */
	USCI2_HANDLE->TxState = USCI2_STATE_BUSY;	
	/* Clear the flag before sending */
	USCI2_ClearFlag(USCI2_TWI_FLAG_TWIF);			 
	/* Point to the address of the data to be sent */
	USCI2_HANDLE->pTxBuffPtr.Size_u8 = pData;
	/* Update the amount of data to be sent */
	USCI2_HANDLE->TxXferSize = Size;
	/* Reset the send counter to zero */
	USCI2_HANDLE->TxXferCount = 0;

	/* Send start signal */
	USCI2_TWI_Start();
    if(USCI2_TWI_Wait_TWIF(USCI2_HANDLE, Timeout) == Status_TIMEOUT) /* Wait for the start signal to finish */
    {
      /* Regardless of completion, send stop signal to prevent bus occupation by master */
      USCI2_TWI_MasterModeStop();
      return Status_TIMEOUT;
    }

    if(USCI2_GetTWIStatus(USCI2_TWI_MasterSendAddress) == RESET) /* Check state machine status */
    {
      USCI2_HANDLE->TxState = USCI2_STATE_ERROR;
      /* Regardless of completion, send stop signal to prevent bus occupation by master */
      USCI2_TWI_MasterModeStop();
      return Status_ERROR;
    }

		/* Send address and read/write bit */
		US2CON3 = (slaveAddr << 1) & 0xFE;
    if(USCI2_TWI_Wait_TWIF(USCI2_HANDLE, Timeout) == Status_TIMEOUT) /* Wait for signal to finish */
    {
      /* Regardless of completion, send stop signal to prevent bus occupation by master */
      USCI2_TWI_MasterModeStop();
      return Status_TIMEOUT;
    }

    do
    {
      if(USCI2_GetTWIStatus(USCI2_TWI_MasterSendData) == RESET) /* Check state machine status */
      {
        USCI2_HANDLE->TxState = USCI2_STATE_ERROR;
        /* Regardless of completion, send stop signal to prevent bus occupation by master */
        USCI2_TWI_MasterModeStop();
        return Status_ERROR;
      }
			/* TWI sends data */
			US1CON3 = *(USCI2_HANDLE->pTxBuffPtr.Size_u8  + USCI2_HANDLE->TxXferCount);
      if(USCI2_TWI_Wait_TWIF(USCI2_HANDLE, Timeout) == Status_TIMEOUT) /* Wait for signal to finish */
      {
        /* Regardless of completion, send stop signal to prevent bus occupation by master */
        USCI2_TWI_MasterModeStop();
        return Status_TIMEOUT;
      }
      USCI2_HANDLE->TxXferCount++;
    }
    while(USCI2_HANDLE->TxXferCount < USCI2_HANDLE->TxXferSize);

    /* Regardless of completion, send stop signal to prevent bus occupation by master */
    USCI2_TWI_MasterModeStop();

    if(USCI2_HANDLE->TxXferCount == USCI2_HANDLE->TxXferSize)
    {
			/* Transmission complete */
			USCI2_HANDLE->TxState = USCI2_STATE_READY;
      return Status_OK;
    }
    else
    {
			/* Transmission error occurred */
			USCI2_HANDLE->TxState = USCI2_STATE_ERROR;
      return Status_ERROR;
    }
  }
  else
  {
    return Status_BUSY;
  }
}
/**
 * @brief  when the master sends a large amount of data using interrupt mode£¬Call this function in the main function
 * @param  USCI2_HANDLE[in]:Pointer to structure UART2_HandleInfoDef
 * @param  slaveAddr[in]:Slave address
 * @param  pData[out]:Storage Area for Received Data
 * @param  Size[in]:Amount of Data to be Received
 * @retval Function Execution Status
 *          - Status_ERROR:ERROR
 *          - Status_OK:OK
 *          - Status_BUSY:BUSY
 *          - Status_TIMEOUT:TIMEOUT
 */
StatusTypeDef USCI2_TWI_Master_Transmit_IT(USCI2_HandleInfoDef* USCI2_HANDLE, uint8_t slaveAddr, uint8_t* pData, uint8_t Size)
{
  if(USCI2_HANDLE->TxState == USCI2_STATE_READY)
  {
    if(((IE2 & 0x02) == 0) || (Size == 0U))
    {
      return Status_ERROR;
    }
    else
    {
			Select_USCI2();
			/* Disable interrupt */
			IE2 &= ~0x02;
			/* The sending process is busy */
			USCI2_HANDLE->TxState = USCI2_STATE_WAIT;	
			/* Clear the flag before sending */
			USCI2_ClearFlag(USCI2_TWI_FLAG_TWIF);			 
			/* Point to the address of the data to be sent */
			USCI2_HANDLE->pTxBuffPtr.Size_u8 = pData;
			/* Update the amount of data to be sent */
			USCI2_HANDLE->TxXferSize = Size;
			/* Reset the send counter to zero */
			USCI2_HANDLE->TxXferCount = 0;

			/* Send start signal */
			USCI2_TWI_Start();

      if(USCI2_TWI_Wait_TWIF(USCI2_HANDLE, 0xFFFFFFFF) == Status_TIMEOUT)            /* Wait for start signal to finish */
      {
				/* Regardless of completion, send stop signal to prevent bus occupation by master */
				USCI2_TWI_MasterModeStop();
				/* Enable interrupt */
				IE2 |= 0x02;
				return Status_TIMEOUT;
      }

      if(USCI2_GetTWIStatus(USCI2_TWI_MasterSendAddress) == RESET)           /* Check state machine status */
      {
				USCI2_HANDLE->TxState = USCI2_STATE_ERROR;
				/* Regardless of completion, send stop signal to prevent bus occupation by master */
				USCI2_TWI_MasterModeStop();
				/* Enable interrupt */
				IE2 |= 0x02;
				return Status_ERROR;
      }

		/* Enable interrupt */
		IE2 |= 0x02;
		/* Send address and read/write bit */
		US2CON3 = (slaveAddr << 1) & 0xFE;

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
 * @param  USCI2_HANDLE[in]:Pointer to structure UART2_HandleInfoDef
 * @retval Function Execution Status
 *          - Status_ERROR:ERROR
 *          - Status_OK:OK
 *          - Status_BUSY:BUSY
 */
StatusTypeDef USCI2_TWI_Master_Transmit_IRQHandler(USCI2_HandleInfoDef* USCI2_HANDLE)
{
  if(USCI2_HANDLE->TxState == USCI2_STATE_BUSY)
  {
    if(USCI2_GetTWIStatus(USCI2_TWI_MasterSendData) == SET)
    {
      if(USCI2_HANDLE->TxXferCount < USCI2_HANDLE->TxXferSize)
      {
				/* Address frame is also counted as data */
				USCI2_HANDLE->TxXferCount++;
				/* TWI sends data */
				US2CON3 = *(USCI2_HANDLE->pTxBuffPtr.Size_u8 + USCI2_HANDLE->TxXferCount);
        return Status_BUSY;
      }
      else if(USCI2_HANDLE->RxXferCount == USCI2_HANDLE->RxXferSize)
      {
        /* Regardless of completion, send stop signal to prevent bus occupation by master */
        USCI2_TWI_MasterModeStop();
        USCI2_HANDLE->TxState = USCI2_STATE_READY;
        return Status_OK;
      }
      else
      {
        /* Regardless of completion, send stop signal to prevent bus occupation by master */
        USCI2_TWI_MasterModeStop();
        USCI2_HANDLE->TxState = USCI2_STATE_ERROR;
        return Status_OK;
      }
    }
    else if(USCI2_GetTWIStatus(USCI2_TWI_MasterReceivedaUACK) == SET)
    {
      /* Regardless of completion, send stop signal to prevent bus occupation by master */
      USCI2_HANDLE->TxXferCount++;
      USCI2_TWI_MasterModeStop();
      if(USCI2_HANDLE->TxXferCount == USCI2_HANDLE->TxXferSize)
      {
        USCI2_HANDLE->TxState = USCI2_STATE_READY;
        return Status_OK;
      }
      else
      {
        USCI2_HANDLE->TxState = USCI2_STATE_ERROR;
        return Status_ERROR;
      }
    }
    else
    {
      USCI2_TWI_MasterModeStop();
      USCI2_HANDLE->TxState = USCI2_STATE_ERROR;
      return Status_ERROR;
    }
  }
  else if(USCI2_HANDLE->TxState == USCI2_STATE_WAIT)
  {
    /* Address successfully responded */
    USCI2_HANDLE->TxState = USCI2_STATE_BUSY;
    US2CON3 = *(USCI2_HANDLE->pTxBuffPtr.Size_u8 + USCI2_HANDLE->TxXferCount);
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
 * @param  USCI2_HANDLE[in]:Pointer to structure USCI2_HandleInfoDef
 * @param  pData[out]:Storage Area for sent Data
 * @param  Size[in]:Amount of Data to be sent
 * @retval Function Execution Status
 *          - Status_ERROR:ERROR
 *          - Status_OK:OK
 */
StatusTypeDef USCI2_TWI_Slave_Transmit_IT(USCI2_HandleInfoDef* USCI2_HANDLE, uint8_t* pData, uint8_t Size)
{
  /* Check if a transmission process is ongoing */
  if(USCI2_HANDLE->TxState == USCI2_STATE_READY)
  {
    if(((IE2 & 0x02) == 0) || (Size == 0U))
    {
      return Status_ERROR;
    }
    else
    {
      Select_USCI2();

	/* Enable AA */
	USCI2_TWI_AcknowledgeConfig(DISABLE);
	/* Clear the flag before sending */
	USCI2_ClearFlag(USCI2_TWI_FLAG_TWIF);			 
	/* Enable clock stretching */
	USCI2_TWI_SlaveClockExtension(ENABLE);
	/* The sending process is busy */
	USCI2_HANDLE->TxState = USCI2_STATE_WAIT;			
	/* Point to the address of the data to be sent */
	USCI2_HANDLE->pTxBuffPtr.Size_u8 = pData;
	/* Update the amount of data to be sent */
	USCI2_HANDLE->TxXferSize = Size;
	/* Reset the send counter to zero */
	USCI2_HANDLE->TxXferCount = 0;

	/* Enable AA */
	USCI2_TWI_AcknowledgeConfig(ENABLE);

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
 * @param  USCI2_HANDLE[in]:Pointer to structure UART2_HandleInfoDef
 * @retval Function Execution Status
 *          - Status_ERROR:ERROR
 *          - Status_OK:OK
 *          - Status_BUSY:BUSY
 */
StatusTypeDef USCI2_TWI_Slave_Transmit_IRQHandler(USCI2_HandleInfoDef* USCI2_HANDLE)
{
  if(USCI2_HANDLE->TxState == USCI2_STATE_BUSY)
  {

    if(USCI2_GetTWIStatus(USCI2_TWI_SlaveSendData) == SET)
    {
      if(USCI2_HANDLE->TxXferCount < USCI2_HANDLE->TxXferSize)
      {
				/* The first interrupt indicates address reception */
				USCI2_HANDLE->TxXferCount++;
        US2CON3 = *(USCI2_HANDLE->pTxBuffPtr.Size_u8 + USCI2_HANDLE->TxXferCount);
        if(USCI2_HANDLE->TxXferCount == USCI2_HANDLE->TxXferSize - 1)
        {
					/* Disable AA */
					USCI2_TWI_AcknowledgeConfig(DISABLE);
        }
        return Status_BUSY;
      }
      else
      {
				/* Disable AA */
				USCI2_TWI_AcknowledgeConfig(DISABLE);
        USCI2_HANDLE->TxState = USCI2_STATE_ERROR;
        return Status_ERROR;
      }
    }
    /*
    1. If AA control bit is modified during data transmission
    2. Receive UACK from master */
    else if((USCI2_GetTWIStatus(USCI2_TWI_SlaveDisableACK) == SET) || (USCI2_GetTWIStatus(USCI2_TWI_SlaveReceivedaUACK) == SET))
    {
		/* Disable AA */
		USCI2_TWI_AcknowledgeConfig(DISABLE);
		USCI2_HANDLE->TxXferCount++;
      if(USCI2_HANDLE->TxXferCount == USCI2_HANDLE->TxXferSize)			/* All data sent */
      {
        USCI2_HANDLE->TxState = USCI2_STATE_READY;
        return Status_OK;
      }
      else
      {
        USCI2_HANDLE->TxState = USCI2_STATE_ERROR;
        return Status_ERROR;
      }
    }
    else
    {
			/* Disable AA */
			USCI2_TWI_AcknowledgeConfig(DISABLE);
      /* The following error occurred during transmission:
      1. Data sent, but UACK received
      2. TWI not in slave transmit state */
      USCI2_HANDLE->TxState = USCI2_STATE_ERROR;
      return Status_ERROR;
    }
  }
  else if(USCI2_HANDLE->TxState == USCI2_STATE_WAIT)
  {
    if(USCI2_GetTWIStatus(USCI2_TWI_SlaveSendData) == SET)
    {
      US2CON3 = *(USCI2_HANDLE->pTxBuffPtr.Size_u8 + USCI2_HANDLE->TxXferCount);
      USCI2_HANDLE->TxState = USCI2_STATE_BUSY;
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
 * @param  USCI2_HANDLE[in]:Pointer to structure UART2_HandleInfoDef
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
StatusTypeDef USCI2_TWI_Master_Receive(USCI2_HandleInfoDef* USCI2_HANDLE, uint8_t slaveAddr, uint8_t* pData, uint8_t Size, uint32_t Timeout)
{
  if(USCI2_HANDLE->RxState == USCI2_STATE_READY)
  {
    if((IE2 & 0x02 != 0) || (Size == 0U))
    {
      return Status_ERROR;
    }
	Select_USCI2();
	/* The reception process is busy */
	USCI2_HANDLE->RxState = USCI2_STATE_BUSY;			
	/* Clear the flag before sending */
	USCI2_ClearFlag(USCI2_TWI_FLAG_TWIF);			 
	/* Enable AA */
	USCI2_TWI_AcknowledgeConfig(ENABLE);
	/* Point to the address of the data to be received */
	USCI2_HANDLE->pRxBuffPtr.Size_u8 = pData;
	/* Update the amount of data to be received */
	USCI2_HANDLE->RxXferSize = Size;
	/* Reset the counter to zero */
	USCI2_HANDLE->RxXferCount = 0;

	/* Send start signal */
	USCI2_TWI_Start();
    if(USCI2_TWI_Wait_TWIF(USCI2_HANDLE, Timeout) == Status_TIMEOUT)            /* Wait for the start signal to finish */
    {
      USCI2_TWI_AcknowledgeConfig(DISABLE);
      return Status_TIMEOUT;
    }

    if(USCI2_GetTWIStatus(USCI2_TWI_MasterSendAddress) == RESET)           /* Check the state machine status */
    {
      USCI2_HANDLE->RxState = USCI2_STATE_ERROR;
      USCI2_TWI_AcknowledgeConfig(DISABLE);
      return Status_ERROR;
    }

		/* Sending address frame process */
		/* Send address and read/write bit */
		US2CON3 = (slaveAddr << 1) | 0x01;
    if(USCI2_TWI_Wait_TWIF(USCI2_HANDLE, Timeout) == Status_TIMEOUT)            /* Wait for the signal to finish */
    {
			/* Regardless of completion, send stop signal to prevent the bus from being occupied by the master */
			/* Disable AA */
			USCI2_TWI_AcknowledgeConfig(DISABLE);
      USCI2_TWI_MasterModeStop();
      return Status_TIMEOUT;
    }

    if(USCI2_GetTWIStatus(USCI2_TWI_MasterReceivedaData) == RESET)           /* Check the state machine status */
    {
			USCI2_HANDLE->RxState = USCI2_STATE_ERROR;
			/* Regardless of completion, send stop signal to prevent the bus from being occupied by the master */
			/* Disable AA */
			USCI2_TWI_AcknowledgeConfig(DISABLE);
			USCI2_TWI_MasterModeStop();
			return Status_ERROR;
    }

    /* Data reception process */
    do
    {
      if(USCI2_TWI_Wait_TWIF(USCI2_HANDLE, Timeout) == Status_TIMEOUT)            /* Wait for the signal to finish */
      {
				/* Regardless of completion, send stop signal to prevent the bus from being occupied by the master */
				/* Disable AA */
				USCI2_TWI_AcknowledgeConfig(DISABLE);
				USCI2_TWI_MasterModeStop();
				return Status_TIMEOUT;
      }

      if(USCI2_GetTWIStatus(USCI2_TWI_MasterReceivedaData) == RESET)           /* Check the state machine status */
      {
				USCI2_HANDLE->RxState = USCI2_STATE_ERROR;
				/* Regardless of completion, send stop signal to prevent the bus from being occupied by the master */
				/* Disable AA */
				USCI2_TWI_AcknowledgeConfig(DISABLE);
				USCI2_TWI_MasterModeStop();
				return Status_ERROR;
      }

			/* TWI receives data */
			*(USCI2_HANDLE->pRxBuffPtr.Size_u8 + USCI2_HANDLE->RxXferCount) = US2CON3;
      USCI2_HANDLE->RxXferCount++;
      if(USCI2_HANDLE->RxXferCount == USCI2_HANDLE->RxXferSize - 1)
      {
				/* Disable AA */
				USCI2_TWI_AcknowledgeConfig(DISABLE);
        if(USCI2_TWI_Wait_TWIF(USCI2_HANDLE, Timeout) == Status_TIMEOUT)            /* Wait for the signal to finish */
        {
					/* Regardless of completion, send stop signal to prevent the bus from being occupied by the master */
					/* Disable AA */
					USCI2_TWI_AcknowledgeConfig(DISABLE);
					USCI2_TWI_MasterModeStop();
					return Status_TIMEOUT;
        }
        if(USCI2_GetTWIStatus(USCI2_TWI_MasterReceivedaUACK) == RESET)           /* Check the state machine status */
        {
					USCI2_HANDLE->RxState = USCI2_STATE_ERROR;
					/* Regardless of completion, send stop signal to prevent the bus from being occupied by the master */
					/* Disable AA */
					USCI2_TWI_AcknowledgeConfig(DISABLE);
					USCI2_TWI_MasterModeStop();
					return Status_ERROR;
        }

				/* TWI receives data */
				*(USCI2_HANDLE->pRxBuffPtr.Size_u8 + USCI2_HANDLE->RxXferCount) = US2CON3;
        USCI2_HANDLE->RxXferCount++;
      }
    }
    while(USCI2_HANDLE->RxXferCount < USCI2_HANDLE->RxXferSize);
		/* Regardless of completion, send stop signal to prevent the bus from being occupied by the master */
		/* Disable AA */
		USCI2_TWI_AcknowledgeConfig(DISABLE);
		USCI2_TWI_MasterModeStop();

    if(USCI2_HANDLE->RxXferCount == USCI2_HANDLE->RxXferSize)
    {
			/* Reception complete */
			USCI2_HANDLE->RxState = USCI2_STATE_READY;
			return Status_OK;
    }
    else
    {
			/* An error occurred during reception */
			USCI2_HANDLE->RxState = USCI2_STATE_ERROR;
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
 * @param  USCI2_HANDLE[in]:Pointer to structure UART2_HandleInfoDef
 * @param  pData[out]:Storage Area for Received Data
 * @param  Size[in]:Amount of Data to be Received
 * @param  timeout[in]:Timeout Time Setting
 * @retval Function Execution Status
 *          - Status_ERROR:ERROR
 *          - Status_OK:OK
 *          - Status_BUSY:BUSY
 *          - Status_TIMEOUT:TIMEOUT
 */
StatusTypeDef USCI2_TWI_Slave_Receive(USCI2_HandleInfoDef* USCI2_HANDLE, uint8_t* pData, uint8_t Size, uint32_t Timeout)
{
  /* Check if a reception process is ongoing */
  if(USCI2_HANDLE->RxState == USCI2_STATE_READY)
  {
    if((IE2 & 0x02 != 0) || (Size == 0U))
    {
      return Status_ERROR;
    }
    Select_USCI2();
		/* The reception process is busy */
		USCI2_HANDLE->RxState = USCI2_STATE_BUSY;	
		/* Clear the flag before receiving */
		USCI2_ClearFlag(USCI2_TWI_FLAG_TWIF);			
		/* Enable AA */
		USCI2_TWI_AcknowledgeConfig(ENABLE);
		/* Point to the address of the data to be received */
		USCI2_HANDLE->pRxBuffPtr.Size_u8 = pData;
		/* Update the amount of data to be received */
		USCI2_HANDLE->RxXferSize = Size;
		/* Reset the counter to zero */
		USCI2_HANDLE->RxXferCount = 0;

    /* Receive address process */
    if(USCI2_TWI_Wait_TWIF(USCI2_HANDLE, Timeout) == Status_TIMEOUT)            /* Wait for the signal to finish */
    {
			/* Regardless of completion, send stop signal to prevent the bus from being occupied by the master */
			/* Disable AA */
			USCI2_TWI_AcknowledgeConfig(DISABLE);
			return Status_TIMEOUT;
    }

    if(USCI2_GetTWIStatus(USCI2_TWI_SlaveReceivedaData) == RESET)           /* Check the state machine status */
    {
			USCI2_HANDLE->RxState = USCI2_STATE_ERROR;
			/* Regardless of completion, send stop signal to prevent the bus from being occupied by the master */
			/* Disable AA */
			USCI2_TWI_AcknowledgeConfig(DISABLE);
			return Status_ERROR;
    }

    /* Data reception process */
    do
    {
      if(USCI2_TWI_Wait_TWIF(USCI2_HANDLE, Timeout) == Status_TIMEOUT)            /* Wait for the start signal to finish */
      {
        return Status_TIMEOUT;
      }

      if(USCI2_GetTWIStatus(USCI2_TWI_SlaveReceivedaData) == SET)           /* Check the state machine status */
      {
				/* TWI receives data */
				*(USCI2_HANDLE->pRxBuffPtr.Size_u8 + USCI2_HANDLE->RxXferCount) = US2CON3;
				USCI2_HANDLE->RxXferCount++;
        if(USCI2_HANDLE->RxXferCount == USCI2_HANDLE->RxXferSize - 1)
					/* Disable AA, return UACK to master */
					USCI2_TWI_AcknowledgeConfig(DISABLE);
      }
      else if(USCI2_GetTWIStatus(USCI2_TWI_SlaveIdle) == SET)
      {
        if(USCI2_HANDLE->RxXferCount == USCI2_HANDLE->RxXferSize - 1)
        {
          *(USCI2_HANDLE->pRxBuffPtr.Size_u8 + USCI2_HANDLE->RxXferCount) = US2CON3;
          USCI2_HANDLE->RxXferCount++;
        }
        else
        {
					USCI2_HANDLE->RxState = USCI2_STATE_ERROR;
					/* Disable AA */
					USCI2_TWI_AcknowledgeConfig(DISABLE);
					return Status_ERROR;
        }
      }
      else
      {
				USCI2_HANDLE->RxState = USCI2_STATE_ERROR;
				/* Disable AA */
				USCI2_TWI_AcknowledgeConfig(DISABLE);
				return Status_ERROR;
      }

    }
    while(USCI2_HANDLE->RxXferCount < USCI2_HANDLE->RxXferSize);

    if(USCI2_HANDLE->RxXferCount == USCI2_HANDLE->RxXferSize)
    {
			/* Reception complete */
			USCI2_HANDLE->RxState = USCI2_STATE_READY;
			return Status_OK;
    }
    else
    {
			/* An error occurred during reception */
			USCI2_HANDLE->RxState = USCI2_STATE_ERROR;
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
 * @param  USCI2_HANDLE[in]:Pointer to structure UART2_HandleInfoDef
 * @param  slaveAddr[in]:Slave Address
 * @param  pData[out]:Storage Area for Received Data
 * @param  Size[in]:Amount of Data to be Received
 * @retval Function Execution Status
 *          - Status_ERROR:ERROR
 *          - Status_OK:OK
 *          - Status_BUSY:BUSY
 *          - Status_TIMEOUT:TIMEOUT
 */
StatusTypeDef USCI2_TWI_Master_Receive_IT(USCI2_HandleInfoDef* USCI2_HANDLE, uint8_t slaveAddr, uint8_t* pData, uint8_t Size)
{
  /* Check if a reception process is ongoing */
  if(USCI2_HANDLE->RxState == USCI2_STATE_READY)
  {
    if(((IE2 & 0x02) == 0) || (Size == 0U))
    {
      return Status_ERROR;
    }
    Select_USCI2();
		/* Disable interrupt */
		IE2 &= ~0x02;
		/* The reception process is busy */
		USCI2_HANDLE->RxState = USCI2_STATE_WAIT;	
		/* Clear the flag before receiving */
		USCI2_ClearFlag(USCI2_TWI_FLAG_TWIF);			 
		/* Point to the address of the data to be received */
		USCI2_HANDLE->pRxBuffPtr.Size_u8 = pData;
		/* Update the amount of data to be received */
		USCI2_HANDLE->RxXferSize = Size;
		/* Reset the counter to zero */
		USCI2_HANDLE->RxXferCount = 0;
		/* Enable AA */
		USCI2_TWI_AcknowledgeConfig(ENABLE);
		/* Send start signal */
		USCI2_TWI_Start();

    if(USCI2_TWI_Wait_TWIF(USCI2_HANDLE, 0xFFFF) == Status_TIMEOUT)            /* Wait for the start signal to finish */
    {
			/* Regardless of completion, send stop signal to prevent the bus from being occupied by the master */
			/* Disable AA */
			USCI2_TWI_AcknowledgeConfig(DISABLE);
			USCI2_TWI_MasterModeStop();
			/* Enable interrupt */
			IE2 |= 0x02;
      return Status_TIMEOUT;
    }

    if(USCI2_GetTWIStatus(USCI2_TWI_MasterSendAddress) == RESET)           /* Check the state machine status */
    {
			USCI2_HANDLE->TxState = USCI2_STATE_ERROR;
			/* Regardless of completion, send stop signal to prevent the bus from being occupied by the master */
			/* Disable AA */
			USCI2_TWI_AcknowledgeConfig(DISABLE);
			USCI2_TWI_MasterModeStop();
			/* Enable interrupt */
			IE2 |= 0x02;
			return Status_ERROR;
    }

	/* Send address frame process */
	/* Enable interrupt */
	IE2 |= 0x02;
	/* Send address and read/write bit */
	US2CON3 = (slaveAddr << 1) | 0x01;

    return Status_OK;
  }
  else
  {
    return Status_BUSY;
  }
}

/**
 * @brief  Receive 8-bit data in master interrupt mode when receiving a large amount of data
 * @param  USCI2_HANDLE[in]:Pointer to structure UART2_HandleInfoDef
 * @retval Function Execution Status
 *          - Status_ERROR:ERROR
 *          - Status_OK:OK
 *          - Status_BUSY:BUSY
 */
StatusTypeDef USCI2_TWI_Master_Receive_IRQHandler(USCI2_HandleInfoDef* USCI2_HANDLE)
{
  if(USCI2_HANDLE->RxState == USCI2_STATE_BUSY)
  {
    if(USCI2_GetTWIStatus(USCI2_TWI_MasterReceivedaData) == SET)           /* Check the state machine status */
    {
      if(USCI2_HANDLE->RxXferCount < USCI2_HANDLE->RxXferSize)
      {
				/* TWI receives data */
				*(USCI2_HANDLE->pRxBuffPtr.Size_u8 + USCI2_HANDLE->RxXferCount) = US2CON3;
        USCI2_HANDLE->RxXferCount++;
        if(USCI2_HANDLE->RxXferCount == USCI2_HANDLE->RxXferSize)
        {
					/* Regardless of completion, send stop signal to prevent the bus from being occupied by the master */
					/* Disable AA */
					USCI2_TWI_AcknowledgeConfig(DISABLE);
					USCI2_TWI_MasterModeStop();
					/* Reception complete */
					USCI2_HANDLE->RxState = USCI2_STATE_READY;
					return Status_OK;
        }
        return Status_BUSY;
      }
      else
      {
				/* Disable AA */
				USCI2_TWI_AcknowledgeConfig(DISABLE);
				USCI2_TWI_MasterModeStop();
				/* An error occurred during reception */
				USCI2_HANDLE->RxState = USCI2_STATE_ERROR;
				return Status_ERROR;
      }
    }
  }
  else if(USCI2_HANDLE->RxState == USCI2_STATE_WAIT)
  {
    if(USCI2_GetTWIStatus(USCI2_TWI_MasterReceivedaData) == SET)
    {
      USCI2_HANDLE->RxState = USCI2_STATE_BUSY;
    }
    return Status_BUSY;
  }
  return Status_ERROR;
}

/**
 * @brief  Call this function in the main function when the slave is about to receive a large amount of data using interrupt mode
 * @param  USCI2_HANDLE[in]:Pointer to structure UART2_HandleInfoDef
 * @param  pData[out]:Storage Area for Received Data
 * @param  Size[in]:Amount of Data to be Received
 * @retval Function Execution Status
 *          - Status_ERROR:ERROR
 *          - Status_OK:OK
 *          - Status_BUSY:BUSY
 */
StatusTypeDef USCI2_TWI_Slave_Receive_IT(USCI2_HandleInfoDef* USCI2_HANDLE, uint8_t* pData, uint8_t Size)
{
  /* Check if a reception process is ongoing */
  if(USCI2_HANDLE->RxState == USCI2_STATE_READY)
  {
    if(((IE2 & 0x02) == 0) || (Size == 0U))
    {
      return Status_ERROR;
    }
		Select_USCI2();
		/* Disable AA */
		USCI2_TWI_AcknowledgeConfig(DISABLE);
		/* Clear the flag before receiving */
		USCI2_ClearFlag(USCI2_TWI_FLAG_TWIF);			 
		/* The reception process is busy */
		USCI2_HANDLE->RxState = USCI2_STATE_WAIT;			
		/* Point to the address of the data to be received */
		USCI2_HANDLE->pRxBuffPtr.Size_u8 = pData;
		/* Update the amount of data to be received */
		USCI2_HANDLE->RxXferSize = Size;
		/* Reset the counter to zero */
		USCI2_HANDLE->RxXferCount = 0;
		/* Enable AA */
		USCI2_TWI_AcknowledgeConfig(ENABLE);

	return Status_OK;
  }
  else
  {
    return Status_BUSY;
  }
}

/**
 * @brief  Receive 8-bit data in slave interrupt mode when receiving a large amount of data
 * @param  USCI2_HANDLE[in]:Pointer to structure UART2_HandleInfoDef
 * @retval Function Execution Status
 *          - Status_ERROR:ERROR
 *          - Status_OK:OK
 *          - Status_BUSY:BUSY
 */
StatusTypeDef USCI2_TWI_Slave_Receive_IRQHandler(USCI2_HandleInfoDef* USCI2_HANDLE)
{
  if(USCI2_HANDLE->RxState == USCI2_STATE_BUSY)
  {
    if(USCI2_GetTWIStatus(USCI2_TWI_SlaveReceivedaData) == SET)           /* Check the state machine status */
    {
      if(USCI2_HANDLE->RxXferCount < USCI2_HANDLE->RxXferSize)
      {
				/* TWI receives data */
				*(USCI2_HANDLE->pRxBuffPtr.Size_u8 + USCI2_HANDLE->RxXferCount) = US2CON3;
        USCI2_HANDLE->RxXferCount++;
        if(USCI2_HANDLE->RxXferCount == USCI2_HANDLE->RxXferSize - 1)
        {
					/* Disable AA, send UACK to master */
					USCI2_TWI_AcknowledgeConfig(DISABLE);
        }
      }
      else
      {
        USCI2_TWI_AcknowledgeConfig(DISABLE);
        return Status_ERROR;
      }
      return Status_BUSY;
    }
    else if(USCI2_GetTWIStatus(USCI2_TWI_SlaveIdle) == SET)
    {
      if(USCI2_HANDLE->RxXferCount == USCI2_HANDLE->RxXferSize - 1)
      {
				*(USCI2_HANDLE->pRxBuffPtr.Size_u8 + USCI2_HANDLE->RxXferCount) = US2CON3;
				USCI2_HANDLE->RxXferCount++;
				/* Disable AA, send UACK to master */
				USCI2_TWI_AcknowledgeConfig(DISABLE);
				USCI2_HANDLE->RxState = USCI2_STATE_READY;
				return Status_OK;
      }
      else
      {
				/* Disable AA */
				USCI2_TWI_AcknowledgeConfig(DISABLE);
				USCI2_HANDLE->RxState = USCI2_STATE_ERROR;
				return Status_ERROR;
      }
    }
    else
    {
			USCI2_HANDLE->RxState = USCI2_STATE_ERROR;
			/* Disable AA */
			USCI2_TWI_AcknowledgeConfig(DISABLE);
			return Status_ERROR;
    }
  }
  else if(USCI2_HANDLE->RxState == USCI2_STATE_WAIT)
  {
    USCI2_HANDLE->RxState = USCI2_STATE_BUSY;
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
 * @param  Mode[in]: UART2 working mode
 *          - USCI2_UART_Mode_8B: UART is set to 8-bit mode
 *          - USCI2_UART_Mode_10B: UART is set to 10-bit mode
 *          - USCI2_UART_Mode_11B: UART is set to 11-bit mode
 * @param  RxMode[in]: Receive enable selection
 *          - USCI2_UART_RX_ENABLE: UART allows reception
 *          - USCI2_UART_RX_DISABLE: UART prohibits reception
 * @retval None
 */
void USCI2_UART_Init(uint32_t UARTFsys, uint32_t BaudRate, USCI2_UART_Mode_TypeDef Mode,
                     USCI2_UART_RX_TypeDef RxMode)
{
	/* Select USCI2 for control */
	Select_USCI2();
	/* Set USCI2 to UART mode */
	USCI2_SetUART();
  US2CON0 = US2CON0 & 0X0F | Mode | RxMode;

  if(Mode == USCI2_UART_Mode_8B)
  {
    if(BaudRate == USCI2_UART_BaudRate_FsysDIV12)
    {
      US2CON0 &= 0XDF;
    }
    else if(BaudRate == USCI2_UART_BaudRate_FsysDIV4)
    {
      US2CON0 |= 0X20;
    }
  }
  else
  {
    US2CON2 = UARTFsys / BaudRate / 256;
    US2CON1 = UARTFsys / BaudRate % 256;
  }
}


/**
 * @brief  USCI2 UART1 Send 8-bit Data
 * @param  Data[in]:Data to be sent
 * @retval None
 */
void USCI2_UART_SendData8(uint8_t Data)
{
  US2CON3 = Data;
}

/**
 * @brief  Get the value from US2CON3
 * @param  None
 * @retval 8-bit data received by UART
 */
uint8_t USCI2_UART_ReceiveData8(void)
{
  return US2CON3;
}

/**
 * @brief  UART Send 9-bit Data
 * @param  Data[in]: Data to be sent
 * @retval None
 */
void USCI2_UART_SendData9(uint16_t Data)
{
  uint8_t Data_9Bit;
  Data_9Bit = (Data >> 8);

  if(Data_9Bit)
  {
    US2CON0 |= 0x08;
  }
  else
  {
    US2CON0 &= 0xf7;
  }

  US2CON3 = (uint8_t)Data;
}

/**
 * @brief  Get the value from US2CON3 and the ninth bit
 * @param  None
 * @retval Received data
 */
uint16_t USCI2_UART_ReceiveData9(void)
{
  uint16_t Data9;
  Data9 = US2CON3 + (((uint16_t)(US2CON0 & 0X04) & 0x00FF) << 6);
  return Data9;
}

/**
 * @brief  Send a large amount of data in UART polling mode
 * @param  USCI2_HANDLE[in]:Pointer to structure UART2_HandleInfoDef
 * @param  pData[out]:Storage Area for Received Data
 * @param  Size[in]:Amount of Data to be Received
 * @param  timeout[in]:Timeout Time Setting
 * @retval Function Execution Status
 *          - Status_ERROR:ERROR
 *          - Status_OK:OK
 *          - Status_BUSY:BUSY
 *          - Status_TIMEOUT:TIMEOUT
 */
StatusTypeDef USCI2_UART_Transmit(USCI2_HandleInfoDef* USCI2_HANDLE, uint8_t* pData, uint8_t Size, uint32_t Timeout)
{

  uint32_t delaytime = 0;
/* Select USCI2 for control */
Select_USCI2();

  /* Check if a transmission process is ongoing */
  if(USCI2_HANDLE->TxState == USCI2_STATE_READY)
  {
    /* Check if the amount of data to be transmitted is zero */
    if((IE2 & 0x02 != 0) || (Size == 0U))
    {
      return  Status_ERROR;
    }
		/* The sending process is busy */
		USCI2_HANDLE->TxState = USCI2_STATE_BUSY;			
		/* Clear the transmit interrupt flag before sending, write 1/write 0 to reset */
		USCI2_ClearFlag(USCI2_UART_FLAG_TI);
		/* Point to the address of the data to be sent */
		USCI2_HANDLE->pTxBuffPtr.Size_u8 = pData;
		/* Update the amount of data to be sent */
		USCI2_HANDLE->TxXferSize = Size;
		/* Reset the send counter */
		USCI2_HANDLE->TxXferCount = 0;

    while(USCI2_HANDLE->TxXferCount < USCI2_HANDLE->TxXferSize) /* Check if all data has been transmitted */
    {
      if((US2CON0 & 0xC0) == USCI2_UART_Mode_11B)
      {
        /* Send 9-bit data */
        USCI2_UART_SendData9(*(USCI2_HANDLE->pTxBuffPtr.Size_u16 + USCI2_HANDLE->TxXferCount));
      }
      else
      {
        /* Send 8-bit data */
        USCI2_UART_SendData8(*(USCI2_HANDLE->pTxBuffPtr.Size_u8 + USCI2_HANDLE->TxXferCount));
      }

      /* Wait for the transmission to complete */
      delaytime = 0;
      while(!(US2CON0 & 0x02))
      {
        if(delaytime++ > Timeout)
        {
					/* Transmission timeout */
					USCI2_HANDLE->TxState = USCI2_STATE_TIMEOUT;
					return Status_TIMEOUT;
        }
      }

		/* Clear the transmit interrupt flag, write 1/write 0 to reset */
		USCI2_ClearFlag(USCI2_UART_FLAG_TI);
		/* Transmission data counter */
		USCI2_HANDLE->TxXferCount++;
    }

    if(USCI2_HANDLE->TxXferCount == USCI2_HANDLE->TxXferSize)
    {
			/* Transmission complete */
			USCI2_HANDLE->TxState = USCI2_STATE_READY;
			return Status_OK;
    }
    else
    {
			/* Transmission error occurred */
			USCI2_HANDLE->TxState = USCI2_STATE_ERROR;
			return Status_ERROR;
    }
  }
  else
  {
		/* Return busy status */
		return Status_BUSY;
  }
}

/**
 * @brief  Call this function in the main function when sending a large amount of data in UART interrupt mode
 * @param  USCI2_HANDLE[in]:Pointer to structure UART2_HandleInfoDef
 * @param  pData[out]:Storage Area for Received Data
 * @param  Size[in]:Amount of Data to be Received
 * @retval Function Execution Status
 *          - Status_ERROR:ERROR
 *          - Status_OK:OK
 *          - Status_BUSY:BUSY
 */
StatusTypeDef USCI2_UART_Transmit_IT(USCI2_HandleInfoDef* USCI2_HANDLE, uint8_t* pData, uint8_t Size)
{
/* Select USCI2 for control */
Select_USCI2();

  /* Check if a transmission process is ongoing */
  if(USCI2_HANDLE->TxState == USCI2_STATE_READY)
  {
    /* If USCI2 interrupt is not enabled or the amount of data to be sent is zero, return an error */
    if(((IE2 & 0x02) == 0) || (Size == 0U))
    {
      return Status_ERROR;
    }

    USCI2_HANDLE->TxState = USCI2_STATE_BUSY;
		/* Point to the address of the data to be sent */
		USCI2_HANDLE->pTxBuffPtr.Size_u8 = pData;
		/* Update the amount of data to be sent */
		USCI2_HANDLE->TxXferSize = Size;
		/* Reset the send counter */
		USCI2_HANDLE->TxXferCount = 0;

    /* Send the first frame of data */
    if((US2CON0 & 0xC0) == USCI2_UART_Mode_11B)
    {
      /* Send 9-bit data */
      USCI2_UART_SendData9(*(USCI2_HANDLE->pTxBuffPtr.Size_u16 + USCI2_HANDLE->TxXferCount));
    }
    else
    {
      /* Send 8-bit data */
      USCI2_UART_SendData8(*(USCI2_HANDLE->pTxBuffPtr.Size_u8 + USCI2_HANDLE->TxXferCount));
    }
    return Status_OK;
  }
  else
  {
		/* Return busy status */
		return Status_BUSY;
  }
}


/**
 * @brief  Call this function in the interrupt service function when sending a large amount of data in UART interrupt mode
 * @note   The function call needs to check whether the interrupt flag is set
 * @param  USCI2_HANDLE[in]:Pointer to structure UART2_HandleInfoDef
 * @retval Function Execution Status
 *          - Status_ERROR:ERROR
 *          - Status_OK:OK
 *          - Status_BUSY:BUSY
 */
StatusTypeDef USCI2_UART_Transmit_IRQHandler(USCI2_HandleInfoDef* USCI2_HANDLE)
{
/* Select USCI2 for control */
Select_USCI2();

  /* In the transmission thread */
  if(USCI2_HANDLE->TxState == USCI2_STATE_BUSY)
  {
    USCI2_HANDLE->TxXferCount++;
    /* Check if the last transmission was the final one */
    if(USCI2_HANDLE->TxXferCount < USCI2_HANDLE->TxXferSize)
    {
      /* Data to be transmitted is not zero, continue transmission */
      if((US2CON0 & 0xC0) == USCI2_UART_Mode_11B)
      {
        /* Send 9-bit data */
        USCI2_UART_SendData9(*(USCI2_HANDLE->pTxBuffPtr.Size_u16 + USCI2_HANDLE->TxXferCount));
      }
      else
      {
        /* Send 8-bit data */
        USCI2_UART_SendData8(*(USCI2_HANDLE->pTxBuffPtr.Size_u8 + USCI2_HANDLE->TxXferCount));
      }
      return Status_BUSY;
    }
    else if(USCI2_HANDLE->TxXferCount == USCI2_HANDLE->TxXferSize)
    {
      /* Transmission complete */
      USCI2_HANDLE->TxState = USCI2_STATE_READY;
      return Status_OK;
    }
    else
    {
      /* Data to be transmitted is zero, return error */
      USCI2_HANDLE->TxState = USCI2_STATE_ERROR;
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
 * @param  USCI2_HANDLE[in]:Pointer to structure UART2_HandleInfoDef
 * @param  pData[out]:Storage Area for Received Data
 * @param  Size[in]:Amount of Data to be Received
 * @param  timeout[in]:Timeout Time Setting
 * @retval Function Execution Status
 *          - Status_ERROR:ERROR
 *          - Status_OK:OK
 *          - Status_BUSY:BUSY
 *          - Status_TIMEOUT:TIMEOUT
 */
StatusTypeDef USCI2_UART_Receive(USCI2_HandleInfoDef* USCI2_HANDLE, uint8_t* pData, uint8_t Size, uint32_t Timeout)
{
  uint32_t delaytime = 0;
/* Select USCI2 for control */
Select_USCI2();

  /* Check if a reception process is ongoing */
  if(USCI2_HANDLE->RxState == USCI2_STATE_READY)
  {
    /* Check data size and if the receive enable is activated */
    if((IE2 & 0x02 != 0) || (Size == 0U) || ((US2CON0 & 0x10) != USCI2_UART_RX_ENABLE))
    {
      return  Status_ERROR;
    }
		/* The reception process is busy */
		USCI2_HANDLE->RxState = USCI2_STATE_BUSY;			
		/* Clear the receive interrupt flag before receiving */
		USCI2_ClearFlag(USCI2_UART_FLAG_RI);
		/* Point to the address where the data will be stored */
		USCI2_HANDLE->pRxBuffPtr.Size_u8 = pData;
		/* Update the amount of data to be received */
		USCI2_HANDLE->RxXferSize = Size;
		/* Reset the reception counter */
		USCI2_HANDLE->RxXferCount = 0;

    while(USCI2_HANDLE->RxXferCount < USCI2_HANDLE->RxXferSize)  /* Check if all data has been received */
    {
      if(USCI2_GetFlagStatus(USCI2_UART_FLAG_RI))  /* Check the receive flag status */
      {
				/* Clear the receive flag */
				USCI2_ClearFlag(USCI2_UART_FLAG_RI);

        /* Data to be received is not zero, continue receiving */
        if((US2CON0 & 0xC0) == USCI2_UART_Mode_11B)
        {
          /* Receive 9-bit data */
          *(USCI2_HANDLE->pRxBuffPtr.Size_u16 + USCI2_HANDLE->RxXferCount) = USCI2_UART_ReceiveData9();
        }
        else
        {
          /* Receive 8-bit data */
          *(USCI2_HANDLE->pRxBuffPtr.Size_u8 + USCI2_HANDLE->RxXferCount) = USCI2_UART_ReceiveData8();
        }

				/* Count the received data */
				USCI2_HANDLE->RxXferCount++;
				/* Reset timeout counter after receiving data */
				delaytime = 0;
      }
      if(delaytime++ > Timeout) /* Timeout occurs */
      {
				/* Reception timeout */
				USCI2_HANDLE->RxState = USCI2_STATE_TIMEOUT;
				return Status_TIMEOUT;
      }
    }

    if(USCI2_HANDLE->RxXferCount == USCI2_HANDLE->RxXferSize)
    {
			/* Reception complete */
			USCI2_HANDLE->RxState = USCI2_STATE_READY;
			return Status_OK;
    }
    else
    {
			/* Reception error occurred */
			USCI2_HANDLE->RxState = USCI2_STATE_ERROR;
			return Status_ERROR;
    }
  }
  else
  {
		/* Return busy status */
		return Status_BUSY;
  }
}

/**
 * @brief  Call this function in the main function when receiving a large amount of data in UART interrupt mode
 * @param  USCI2_HANDLE[in]:Pointer to structure UART2_HandleInfoDef
 * @param  pData[out]:Storage Area for Received Data
 * @param  Size[in]:Amount of Data to be Received
 * @retval Function Execution Status
 *          - Status_ERROR:ERROR
 *          - Status_OK:OK
 *          - Status_BUSY:BUSY
 */
StatusTypeDef USCI2_UART_Receive_IT(USCI2_HandleInfoDef* USCI2_HANDLE, uint8_t* pData, uint8_t Size)
{
/* Select USCI2 for control */
Select_USCI2();

  /* Check if a reception process is ongoing */
  if(USCI2_HANDLE->RxState == USCI2_STATE_READY)
  {
    /* Check if USCI2_UART interrupt is enabled, the data size is zero, or the receive enable is activated, return error */
    if(((IE2 & 0x02) == 0) || (Size == 0U) || ((US2CON0 & 0x10) != USCI2_UART_RX_ENABLE))
    {
      return Status_ERROR;
    }

		USCI2_HANDLE->RxState = USCI2_STATE_BUSY;
		/* Point to the address where the data will be stored */
		USCI2_HANDLE->pRxBuffPtr.Size_u8 = pData;
		/* Update the amount of data to be received */
		USCI2_HANDLE->RxXferSize = Size;
		/* Reset the reception counter */
		USCI2_HANDLE->RxXferCount = 0;

    return Status_OK;
  }
  else
  {
		/* Return busy status */
		return Status_BUSY;
  }
}

/**
 * @brief  Call this function in the interrupt service function when receiving a large amount of data in UART interrupt mode
 * @note   The function call needs to check whether the interrupt flag is set
 * @param  USCI2_HANDLE[in]:Pointer to structure UART2_HandleInfoDef
 * @retval Function Execution Status
 *          - Status_ERROR:ERROR
 *          - Status_OK:OK
 *          - Status_BUSY:BUSY
 */
StatusTypeDef USCI2_UART_Receive_IRQHandler(USCI2_HandleInfoDef* USCI2_HANDLE)
{
/* Select USCI2 for control */
Select_USCI2();

  /* Check if a reception process is ongoing */
  if(USCI2_HANDLE->RxState == USCI2_STATE_BUSY)
  {
    /* In the reception thread, check if the data to be received is zero */
    if(USCI2_HANDLE->RxXferCount < USCI2_HANDLE->RxXferSize)
    {
      /* Data to be received is not zero, continue receiving */
      if((US2CON0 & 0xC0) == USCI2_UART_Mode_11B)
      {
        /* Receive 9-bit data */
        *(USCI2_HANDLE->pRxBuffPtr.Size_u16 + USCI2_HANDLE->RxXferCount) = USCI2_UART_ReceiveData9();
      }
      else
      {
        /* Receive 8-bit data */
        *(USCI2_HANDLE->pRxBuffPtr.Size_u8 + USCI2_HANDLE->RxXferCount) = USCI2_UART_ReceiveData8();
      }
      USCI2_HANDLE->RxXferCount++;
      /* Check if the last transmission was the final one */
      if(USCI2_HANDLE->RxXferCount == USCI2_HANDLE->RxXferSize)
      {
        /* Reception complete */
        USCI2_HANDLE->RxState = USCI2_STATE_READY;
        return Status_OK;
			}

       return Status_BUSY;
    }
    else
    {
      /* Data to be received is zero, return error */
      USCI2_HANDLE->RxState = USCI2_STATE_ERROR;
      return Status_ERROR;
    }
  }
  else
  {
    return Status_BUSY;
  }
}
/**
 * @brief  Get USCI2 Flag Status
 * @param  USCI2_FLAG[in]: The flag bit to be obtained
 *              - USCI2_SPI_FLAG_SPIF: SPI data transfer flag SPIF
 *              - USCI2_SPI_FLAG_WCOL: SPI write collision flag WCOL
 *              - USCI2_SPI_FLAG_TXE: SPI transmit buffer empty flag TXE
 *              - USCI2_TWI_FLAG_TWIF: TWI interrupt flag TWIF
 *              - USCI2_TWI_FLAG_GCA: TWI general call address flag GCA
 *              - USCI2_TWI_FLAG_MSTR: TWI master/slave flag MSTR
 *              - USCI2_TWI_FLAG_TXRXnE: TWI transmit/receive flag
 *              - USCI2_UART_FLAG_RI: UART receive interrupt flag RI
 *              - USCI2_UART_FLAG_TI: UART transmit interrupt flag TI
 * @retval USCI2 Interrupt Flag Status.
 *          - RESET
 *          - SET
 */
FlagStatus USCI2_GetFlagStatus(USCI2_Flag_TypeDef USCI2_FLAG)
{
	FlagStatus bitstatus = RESET;
	/* Select USCI2 for control */
	Select_USCI2();
  if((TMCON & 0xC0)==0x40)  /* SPI mode */
  {
#if defined(SC95F8x1x) || defined(SC95F7x1x) || defined(SC95FWxx)	
    if((USCI2_FLAG == USCI2_SPI_FLAG_SPIF) || (USCI2_FLAG == USCI2_SPI_FLAG_WCOL))
#else	
    if((USCI2_FLAG == USCI2_SPI_FLAG_SPIF) || (USCI2_FLAG == USCI2_SPI_FLAG_WCOL) || (USCI2_FLAG == USCI2_SPI_FLAG_TXE))
#endif
    {
      if((USCI2_FLAG & US2CON1) != (uint8_t)RESET)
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
    if(USCI2_FLAG == USCI2_TWI_FLAG_TXRXnE)
    {
      if((USCI2_FLAG & US2CON1) != (uint8_t)RESET)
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
      if((USCI2_FLAG & US2CON0) != (uint8_t)RESET)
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
    if((USCI2_FLAG & US2CON0) != (uint8_t)RESET)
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
 * @brief  Clear USCI2 Flag Status
 * @param  USCI2_FLAG[in]: The flag bit to be cleared
 *              - USCI2_SPI_FLAG_SPIF: SPI data transfer flag SPIF
 *              - USCI2_SPI_FLAG_WCOL: SPI write collision flag WCOL
 *              - USCI2_SPI_FLAG_TXE: SPI transmit buffer empty flag TXE
 *              - USCI2_TWI_FLAG_TWIF: TWI interrupt flag TWIF
 *              - USCI2_TWI_FLAG_GCA: TWI general call address flag GCA
 *              - USCI2_TWI_FLAG_MSTR: TWI master/slave flag MSTR
 *              - USCI2_TWI_FLAG_TXRXnE: TWI transmit/receive flag
 *              - USCI2_UART_FLAG_RI: UART receive interrupt flag RI
 *              - USCI2_UART_FLAG_TI: UART transmit interrupt flag TI
 * @retval None
 */
void USCI2_ClearFlag(USCI2_Flag_TypeDef USCI2_FLAG)
{
/* Select USCI2 for control */
Select_USCI2();
  if((TMCON & 0xC0)==0x40)  /* SPI mode */
  {
#if defined(SC95F8x1x) || defined(SC95F7x1x) || defined(SC95FWxx)	
    if((USCI2_FLAG == USCI2_SPI_FLAG_SPIF) || (USCI2_FLAG == USCI2_SPI_FLAG_WCOL))
#else	
    if((USCI2_FLAG == USCI2_SPI_FLAG_SPIF) || (USCI2_FLAG == USCI2_SPI_FLAG_WCOL) || (USCI2_FLAG == USCI2_SPI_FLAG_TXE))
#endif
    {
			/* Operate on register US2CON1 */
			US2CON1 &= (~USCI2_FLAG);
    }
  
  }else if((TMCON & 0xC0)==0x80)  /* TWI mode */
  {
    if(USCI2_FLAG == USCI2_TWI_FLAG_TXRXnE)
    {
			/* Operate on register US2CON1 */
			US2CON1 &= (~USCI2_FLAG);
    }
    else
    {
			/* Operate on register US2CON0 */
			US2CON0 &= (~USCI2_FLAG);
    }	
  
  }else if((TMCON & 0xC0)==0xC0)  /* UART mode */
  {
    if((USCI2_FLAG == USCI2_UART_FLAG_TI) || (USCI2_FLAG == USCI2_UART_FLAG_RI))
    {
#if defined(SC95F8x3x) || defined(SC95F7x3x) || defined (SC95F8x6x) || defined (SC95F7x6x)  || defined (SC95F8x1xB) || defined (SC95F7x1xB)\
    || defined (SC95R602)  || defined (SC95R605) || defined (SC95F8x7x) || defined (SC95F7x7x)|| defined(SC95R503)  || defined	(SC95R506) 
      if(((USCI2_FLAG & USCI2_UART_FLAG_TI)&US2CON0))
      {
        US2CON0 &=0xFE;
      }
      if(((USCI2_FLAG & USCI2_UART_FLAG_RI)&US2CON0))
      {
        US2CON0 &=0xFD;
      }
#else
/* Write 0 to clear */
US2CON0 &= (~USCI2_FLAG);
#endif
    }	
  }
}

/********************************* Interrupt-related function for UART operations **************************************************/
/**
 * @brief  USCI2 Interrupt Initialization
 * @param  NewState[in]:new state of the USCI2 interrupts.
 *                  - DISABLE:Function disable
 *                  - ENABLE:Function enable
 * @param  Priority[in]: Interrupt Priority Selection.
 *          - LOW:LOW
 *          - HIGH:HIGH
 * @retval None
 */ 
void USCI2_ITConfig(FunctionalState NewState, PriorityStatus Priority)
{
  if(NewState != DISABLE)
  {
    IE2 |= 0x02;
  }
  else
  {
    IE2 &= 0xFD;
  }

  /************************************************************/
  if(Priority != LOW)
  {
    IP2 |= 0x02;
  }
  else
  {
    IP2 &= 0xFD;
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
