/**
 ******************************************************************************
 * @file    sc95f_USCI3.c
 * @author  SOC AE Team
 * @version V1.1.0
 * @date    2026-2-28
 * @brief   USCI3 function module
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
#include "sc95f_usci3.h"
/** @addtogroup sc95f_StdPeriph_Driver
 * @{
 */
 
/** @defgroup USCI3
 * @brief USCI3 driver modules
 * @{
 */

/** @defgroup USCI3_Functions
 * @{
 */
 
  /** @defgroup USCI3_Group1 Initialization and Configuration functions
 *  @brief Initialization and Configuration functions
 *
@verbatim
 ====================================================================================================
                     ##### USCI3 SPI Initialization and Configuration functions #####
 ====================================================================================================
@endverbatim
  * @{
  */
#if defined(SC95F8x3x) || defined(SC95F7x3x) || defined (SC95F8x6x) || defined (SC95F7x6x)  || defined (SC95F8x1xB) || defined (SC95F7x1xB)\
		 || defined (SC95R751) || defined (SC95F7619B) || defined (SC95R602)  || defined (SC95R605)
#if defined(SC95F8x3x) || defined(SC95F7x3x)

#define Select_USCI3()          \
  do {                       \
    USXINX &= 0xF8;          \
    USXINX |= 0X03;          \
  } while(0)

#define USCI3_SetNull()	TMCON = (TMCON & 0XCF)
#define USCI3_SetSPI()	TMCON = (TMCON & 0XCF) | 0X10
#define USCI3_SetTWI()	TMCON = (TMCON & 0XCF) | 0X20
#define USCI3_SetUART()	TMCON = (TMCON & 0XCF) | 0X30

#define US3CON0 USXCON0
#define US3CON1 USXCON1
#define US3CON2 USXCON2
#define US3CON3 USXCON3

#else

#define Select_USCI3()          \
  do {                       \
    USXINX &= 0xF8;          \
    USXINX |= 0X03;          \
  } while(0)

#define USCI3_SetNull()	TMCON = (TMCON & 0X3F)
#define USCI3_SetSPI()	TMCON = (TMCON & 0X3F) | 0X40
#define USCI3_SetTWI()	TMCON = (TMCON & 0X3F) | 0X80
#define USCI3_SetUART()	TMCON = (TMCON & 0X3F) | 0XC0

#define US3CON0 USXCON0
#define US3CON1 USXCON1
#define US3CON2 USXCON2
#define US3CON3 USXCON3

#endif

/**
 * @brief  DeInitializes the USCI3 peripheral 
 * @param  None
 * @retval None
 */  
void USCI3_DeInit(void)
{
  Select_USCI3();
  USCI3_SetNull();
  US3CON0 = 0X00;
  US3CON1 = 0X00;
  US3CON2 = 0X00;
  US3CON3 = 0X00;
  IE2 &= (~0X04);
  IP2 &= (~0X04);
}

/******************************* SPI function *************************************/
/**
 * @brief  Initialize the SPI peripheral registers. 
 * @param  FirstBit[in]:Priority bit transmission selection£¨MSB/LSB£©
 *          - USCI3_SPI_FIRSTBIT_MSB:MSB is transmitted first
 *          - USCI3_SPI_FIRSTBIT_LSB:LSB is transmitted first
 * @param  BaudRatePrescaler[in]:SPI Clock Frequency Selection.
 *          - USCI3_SPI_BAUDRATEPRESCALER_1:SPI clock rate is set to the system clock divided by 1
 *          - USCI3_SPI_BAUDRATEPRESCALER_2:SPI clock rate is set to the system clock divided by 2
 *          - USCI3_SPI_BAUDRATEPRESCALER_4:SPI clock rate is set to the system clock divided by 4
 *          - USCI3_SPI_BAUDRATEPRESCALER_8:SPI clock rate is set to the system clock divided by 8
 *          - USCI3_SPI_BAUDRATEPRESCALER_16:SPI clock rate is set to the system clock divided by 16
 *          - USCI3_SPI_BAUDRATEPRESCALER_32:SPI clock rate is set to the system clock divided by 32
 *          - USCI3_SPI_BAUDRATEPRESCALER_64:SPI clock rate is set to the system clock divided by 64
 *          - USCI3_SPI_BAUDRATEPRESCALER_128:SPI clock rate is set to the system clock divided by 128
 * @param  Mode[in]:SPI Work Mode Selection
 *          - USCI3_SPI_MODE_MASTER:SPI Master Mode Selected
 *          - USCI3_SPI_MODE_SLAVE:SPI slave  Mode Selected
 * @param  ClockPolarity[in]:SPI Clock Polarity Selection
 *          - USCI3_SPI_CLOCKPOLARITY_LOW:SPI Clock Polarity is set to low level during idle state
 *          - USCI3_SPI_CLOCKPOLARITY_HIGH:SPI Clock Polarity is set to high level during idle state
 * @param  ClockPhase[in]:SPI Clock Phase Selection
 *          - USCI3_SPI_CLOCKPHASE_1EDGE:Data is captured on the first SCK edge
 *          - USCI3_SPI_CLOCKPHASE_2EDGE:Data is captured on the second SCK edge
 * @param  SPI_TXE_INT[in]:SPI Transmit Buffer Interrupt Enable Selection
 *          - USCI3_SPI_TXE_DISINT:Transmit interrupt is not allowed
 *          - USCI3_SPI_TXE_ENINT:Transmit interrupt is allowed
 * @param  TransmissionMode[in]:TransmissionMode
 *          - USCI3_SPI_DATA8:SPI 8-bit transmission mode
 *          - USCI3_SPI_DATA16:SPI 16-bit transmission mode
 * @retval None
 */
void USCI3_SPI_Init(USCI3_SPI_FirstBit_TypeDef FirstBit,
                    USCI3_SPI_BaudRatePrescaler_TypeDef BaudRatePrescaler, USCI3_SPI_Mode_TypeDef Mode,
                    USCI3_SPI_ClockPolarity_TypeDef ClockPolarity, USCI3_SPI_ClockPhase_TypeDef ClockPhase,
                    USCI3_SPI_TXE_INT_TypeDef SPI_TXE_INT, USCI3_TransmissionMode_TypeDef TransmissionMode)
{
  /* Select to control USCI3 */
  Select_USCI3(); 
  /* USCI3 is configured as SPI mode */
  USCI3_SetSPI();
  /* The SPI_TXE_INT feature is invalid on the SC95FXX1X chip	*/
  SPI_TXE_INT = USCI3_SPI_TXE_DISINT; 
  US3CON1 = US3CON1 & (~0X06) | FirstBit | TransmissionMode;
  US3CON0 = US3CON0 & 0X80 | BaudRatePrescaler | Mode | ClockPolarity | ClockPhase;
}

/**
 * @}
 */
/* End of USCI3_Group1.	*/

/** @defgroup USCI3_Group3 Base functions
 *  @brief   USCI3 functions
 *
@verbatim
 ===============================================================================
                     ##### USCI3_SPI Base functions #####
 ===============================================================================
@endverbatim
  * @{
  */

/**
 * @brief  SPI Transmission Mode Configuration Function
 * @param  TransmissionMode[in]:Transmission Mode
 *          - USCI3_SPI_DATA8:SPI 8-bit transmission mode
 *          - USCI3_SPI_DATA16:SPI 16-bit transmission mode
 * @retval None
 */
void USCI3_TransmissionMode(USCI3_TransmissionMode_TypeDef TransmissionMode)
{
  /* Select to control USCI3 */
  Select_USCI3();
  /* USCI3 is configured as SPI mode */
  USCI3_SetSPI();
  if(TransmissionMode == USCI3_SPI_DATA8)
  {
    US3CON1 &= 0xFD;
  }
  else
  {
    US3CON1 |= 0x02;
  }
}

/**
 * @brief  SPI Function Switching Function
 * @param  NewState[in]:new state of the SPI peripheral.
 *                  - DISABLE:Function disable
 *                  - ENABLE:Function enable
 * @retval None
 */
void USCI3_SPI_Cmd(FunctionalState NewState)
{
  /* Select to control USCI3 */
  Select_USCI3();
  /* USCI3 is configured as SPI mode */
  USCI3_SetSPI();

  if(NewState != DISABLE)
  {
    US3CON0 |= 0X80;
  }
  else
  {
    US3CON0 &= (~0X80);
  }
}

/**
 * @brief  USCI3 SPI Send Data Function
 * @param  Data[in]:Data to be sent
 * @retval None
 */
void USCI3_SPI_SendData_8(uint8_t Data)
{
  /* Select to control USCI3 */
  Select_USCI3();
  US3CON2 = Data;
}

/**
 * @brief  Get the value from US3CON2
 * @param  None
 * @retval The 8-bit data received by SPI
 */
uint8_t USCI3_SPI_ReceiveData_8(void)
{
  /* Select to control USCI3 */
  Select_USCI3();
  return US3CON2;
}

/**
 * @brief  SPI Send Data via US3CON2
 * @param  Data[in]: Data to be sent
 * @retval None
 */
void USCI3_SPI_SendData_16(uint16_t Data)
{
  /* Select to control USCI3 */
  Select_USCI3();
  US3CON3 = (uint8_t)(Data >> 8);
  US3CON2 = (uint8_t)Data;
}

/**
 * @brief  Get the value from the US3CON2 register.
 * @param  None
 * @retval The 16-bit data received by SPI.
 */
uint16_t USCI3_SPI_ReceiveData_16(void)
{
  uint16_t SPI_data;
  /* Select to control USCI3 */
  Select_USCI3();
	SPI_data = ((uint16_t)US3CON3 << 8) | US3CON2;
  return SPI_data;
}
/**
 * @brief  SPI0 Interrupt Handling
 * @param  USCI3_HANDLE[in]:Pointer to structure UART3_HandleInfoDef
 * @retval Function Execution Status
 *          - Status_ERROR:ERROR
 *          - Status_OK:OK
 *          - Status_BUSY:BUSY
 *          - Status_TIMEOUT:TIMEOUT
 */
StatusTypeDef USCI3_SPI_IRQHandler(USCI3_HandleInfoDef* USCI3_HANDLE)
{
  StatusTypeDef TempStatus = Status_ERROR;
  /* Select to control USCI3 */
  Select_USCI3();

  if(USCI3_HANDLE->RxState == USCI3_STATE_BUSY)
  {
    /* When the data has not been completely received */
    if(USCI3_HANDLE->RxXferCount < USCI3_HANDLE->RxXferSize)
    {
      /* SPI is in 16-bit communication mode */
      if((US3CON1 & USCI3_SPI_DATA16) != 0)
      {
				/* Receive 16-bit data */
				*(USCI3_HANDLE->pRxBuffPtr.Size_u16 + USCI3_HANDLE->RxXferCount) = USCI3_SPI_ReceiveData_16();
      }
      /* SPI is in 8-bit communication mode */
      else
      {
				/* Receive 8-bit data */
				*(USCI3_HANDLE->pRxBuffPtr.Size_u8 + USCI3_HANDLE->RxXferCount) = USCI3_SPI_ReceiveData_8();
      }

      TempStatus = Status_BUSY;
			/* Increment the counter after receiving data */
      USCI3_HANDLE->RxXferCount++;			

      /* After data reception is complete, modify the status bit */
      if(USCI3_HANDLE->RxXferCount == USCI3_HANDLE->RxXferSize)
      {
        USCI3_HANDLE->RxState = USCI3_STATE_READY;
        TempStatus =  Status_OK;
      }
    }

    if(USCI3_HANDLE->TxState == USCI3_STATE_BUSY)
    {
      /* Increment the counter after receiving data */
      USCI3_HANDLE->TxXferCount++;			
      /* When the data has not been completely sent */
      if(USCI3_HANDLE->TxXferCount < USCI3_HANDLE->TxXferSize)
      {
        /* SPI is in 16-bit communication mode */
        if((US3CON1 & USCI3_SPI_DATA16) != 0)
        {
					/* Send 16-bit data */
					USCI3_SPI_SendData_16(*(USCI3_HANDLE->pTxBuffPtr.Size_u16 + USCI3_HANDLE->TxXferCount));
        }
        /* SPI is in 8-bit communication mode */
        else
        {
					/* Send 8-bit data */
					USCI3_SPI_SendData_8(*(USCI3_HANDLE->pTxBuffPtr.Size_u8 + USCI3_HANDLE->TxXferCount));
        }
        TempStatus = Status_BUSY;
      }
      /* After data transmission is complete, modify the status bit */
      else if(USCI3_HANDLE->TxXferCount == USCI3_HANDLE->TxXferSize)
      {
        USCI3_HANDLE->TxState = USCI3_STATE_READY;
        TempStatus = Status_OK;
      }
    }
    /* When SPI is in master mode, SPI needs to send data to receive data synchronously */
    else if(USCI3_HANDLE->RxXferSize)
    {
      USCI3_SPI_SendData_8(0x00);
    }
  }
  return TempStatus;
}
/**
 * @brief  SPI Polling Mode for Receiving Large Amounts of Data
 * @param  USCI3_HANDLE[in]:Pointer to structure UART3_HandleInfoDef
 * @param  pData[out]:Storage Area for Received Data
 * @param  Size[in]:Amount of Data to be Received
 * @param  timeout[in]:Timeout Time Setting
 * @retval Function Execution Status
 *          - USCI3_STATE_ERROR:USCI3_ERROR
 *          - Status_ERROR:ERROR
 *          - Status_OK:OK
 *          - Status_BUSY:BUSY
 *          - USCI3_STATE_TIMEOUT:USCI3_TIMEOUT
 *          - Status_TIMEOUT:TIMEOUT
 */
StatusTypeDef USCI3_SPI_Receive(USCI3_HandleInfoDef* USCI3_HANDLE, uint8_t* pData, uint8_t Size, uint32_t Timeout)
{
  uint32_t TimeoutCnt = 0;
  /* Select to control USCI3 */
  Select_USCI3();

  if(USCI3_HANDLE->RxState == USCI3_STATE_READY)
  {
    /* The length of the data to be sent must be greater than 0, otherwise return an error status */
    if((IE2 & 0x04 != 0) || (Size == 0U))
    {
      return USCI3_STATE_ERROR;
    }

    /* When SPI acts as a master, receiving data must be preceded by sending data */
    if((USXCON0 & USCI3_SPI_MODE_MASTER) != 0)
    {
      /* Jump to the blocking mode data transmission and reception function */
      return USCI3_SPI_TransmitReceive(USCI3_HANDLE, pData, pData, Size, Timeout);
    }
    /* Transmission process is busy */
    USCI3_HANDLE->RxState = USCI3_STATE_BUSY;
    /* Clear the receive interrupt flag before receiving */
    USCI3_ClearFlag(USCI3_SPI_FLAG_SPIF);
    /* Point to the address of the data to be sent */
    USCI3_HANDLE->pRxBuffPtr.Size_u8 = pData;
    /* Update the amount of data to be sent */
    USCI3_HANDLE->RxXferSize = Size;
    /* Reset the send counter to zero */
    USCI3_HANDLE->RxXferCount = 0;

    while(USCI3_HANDLE->RxXferCount < USCI3_HANDLE->RxXferSize)
    {
      /* Wait for the SPI interrupt flag to be set */
      if(USCI3_GetFlagStatus(USCI3_SPI_FLAG_SPIF))
      {
        /* SPI is in 16-bit communication mode */
        if((US3CON1 & USCI3_SPI_DATA16) != 0)
        {
					/* Read 16-bit data and increment the address */
					*(USCI3_HANDLE->pRxBuffPtr.Size_u16 + USCI3_HANDLE->RxXferCount) = USCI3_SPI_ReceiveData_16();
        }
        /* SPI is in 8-bit communication mode */
        else
        {
					/* Read 8-bit data and increment the address */
					*(USCI3_HANDLE->pRxBuffPtr.Size_u8 + USCI3_HANDLE->RxXferCount) = USCI3_SPI_ReceiveData_8();
        }
        /* Clear the flag bit */
        USCI3_ClearFlag(USCI3_SPI_FLAG_SPIF);
        /* Increment the counter after receiving data */
        USCI3_HANDLE->RxXferCount++;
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
            return USCI3_STATE_TIMEOUT;
        }
        /* Feed the watchdog function to prevent watchdog reset */
        WDTCON |= 0x10;
      }
    }
    if(USCI3_HANDLE->RxXferCount == USCI3_HANDLE->RxXferSize)
    {
      /* Reception complete */
      USCI3_HANDLE->RxState = USCI3_STATE_READY;
      return Status_OK;
    }
    else
    {
      /* Receive error */
      USCI3_HANDLE->RxState = USCI3_STATE_ERROR;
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
 * @param  USCI3_HANDLE[in]:Pointer to structure UART3_HandleInfoDef
 * @param  pData[out]:Storage Area for Received Data
 * @param  Size[in]:Amount of Data to be Received
 * @retval Function Execution Status
 *          - USCI3_STATE_ERROR:USCI3_ERROR
 *          - Status_ERROR:ERROR
 *          - Status_OK:OK
 *          - Status_BUSY:BUSY
 */
StatusTypeDef USCI3_SPI_Receive_IT(USCI3_HandleInfoDef* USCI3_HANDLE, uint8_t* pData, uint8_t Size)
{
  /* Select to control USCI3 */
  Select_USCI3();

  /* Check if a reception process is ongoing */
  if(USCI3_HANDLE->RxState == USCI3_STATE_READY)
  {
    if((IE2 & 0x04 == 0) || (Size == 0U))
    {
      return USCI3_STATE_ERROR;
    }

    /* When SPI acts as a master, receiving data must follow sending data */
    if((US3CON0 & USCI3_SPI_MODE_MASTER) != 0)
    {
			/* Jump to the interrupt mode data transmission and reception function */
			return USCI3_SPI_TransmitReceive_IT(USCI3_HANDLE, pData, pData, Size);
    }

		/* Update state to busy receiving */
		USCI3_HANDLE->RxState = USCI3_STATE_BUSY;
		/* Clear the interrupt flag */
		USCI3_ClearFlag(USCI3_SPI_FLAG_SPIF);
		/* Point to the address of the data to be sent */
		USCI3_HANDLE->pRxBuffPtr.Size_u8 = pData;
		/* Update the amount of data to be sent */
		USCI3_HANDLE->RxXferSize = Size;
		/* Reset the send counter to zero */
		USCI3_HANDLE->RxXferCount = 0;

    return Status_OK;
  }
  else
  {
/* Return the status bit */
return Status_BUSY;
  }
}
/**
 * @brief  SPI Polling Mode for Sending a Large Amount of Data
 * @param  USCI3_HANDLE[in]:Pointer to structure UART3_HandleInfoDef
 * @param  pData[out]:Storage Area for sent Data
 * @param  Size[in]:Amount of Data to be sent
 * @param  timeout[in]:Timeout Time Setting
 * @retval Function Execution Status
 *          - Status_ERROR:ERROR
 *          - Status_OK:OK
 *          - Status_BUSY:BUSY
 *          - Status_TIMEOUT:TIMEOUT
 */
StatusTypeDef USCI3_SPI_Transmit(USCI3_HandleInfoDef* USCI3_HANDLE, uint8_t* pData, uint8_t Size, uint32_t Timeout)
{
  uint32_t TimeoutCnt = 0;

  /* Select to control USCI3 */
  Select_USCI3();

  /* Check if a transmission process is ongoing */
  if(USCI3_HANDLE->TxState == USCI3_STATE_READY)
  {
    if((IE2 & 0x04 != 0) || (Size == 0U))
    {
      return Status_ERROR;
    }

    /* The sending process is busy */
    USCI3_HANDLE->TxState = USCI3_STATE_BUSY;
    /* Clear the flag before sending */
    USCI3_ClearFlag(USCI3_SPI_FLAG_SPIF);
    /* Point to the address of the data to be sent */
    USCI3_HANDLE->pTxBuffPtr.Size_u8 = pData;
    /* Update the amount of data to be sent */
    USCI3_HANDLE->TxXferSize = Size;
    /* Reset the send counter to zero */
    USCI3_HANDLE->TxXferCount = 0;

    while(USCI3_HANDLE->TxXferCount < USCI3_HANDLE->TxXferSize) /* Check if all data has been received */
    {
      if((US3CON1 & USCI3_SPI_DATA16) != 0) /* SPI is in 16-bit communication mode */
      {
				/* Send 16-bit data and increment the data address */
				USCI3_SPI_SendData_16(*USCI3_HANDLE->pTxBuffPtr.Size_u16 + USCI3_HANDLE->TxXferCount);
      }
      else /* SPI is in 8-bit communication mode */
      {
				/* Send 8-bit data and increment the data address */
				USCI3_SPI_SendData_8(*USCI3_HANDLE->pTxBuffPtr.Size_u8 + USCI3_HANDLE->TxXferCount);
      }

      while(!USCI3_GetFlagStatus(USCI3_SPI_FLAG_SPIF)) /* Wait for sending to complete */
      {
        /* The timeout counter continuously accumulates until it exceeds the set timeout period */
        if(TimeoutCnt++ > Timeout)
        {
					/* Transmission timeout */
					USCI3_HANDLE->TxState = USCI3_STATE_TIMEOUT;
          return Status_TIMEOUT;
        }
				/* Feed the watchdog to prevent a WDT reset */
				WDTCON |= 0x10;
      }

		/* Clear the flag before sending */
		USCI3_ClearFlag(USCI3_SPI_FLAG_SPIF);
		/* Reset the timeout counter */
		TimeoutCnt = 0;
		/* Count the amount of data sent */
		USCI3_HANDLE->TxXferCount++;
    }

    if(USCI3_HANDLE->TxXferCount == USCI3_HANDLE->TxXferSize)
    {
			/* Transmission complete */
			USCI3_HANDLE->TxState = USCI3_STATE_READY;
      return Status_OK;
    }
    else
    {
			/* Transmission error occurred */
			USCI3_HANDLE->TxState = USCI3_STATE_ERROR;
      return Status_ERROR;
    }
  }
  else
  {
    /* Return a busy state */
    return Status_BUSY;
  }
}
/**
 * @brief  Send a certain amount of data in interrupt mode
 * @param  USCI3_HANDLE[in]:Pointer to structure UART3_HandleInfoDef
 * @param  pData[out]:Storage Area for sent Data
 * @param  Size[in]:Amount of Data to be sent
 * @retval Function Execution Status
 *          - Status_ERROR:ERROR
 *          - Status_OK:OK
 *          - Status_BUSY:BUSY
 */
StatusTypeDef USCI3_SPI_Transmit_IT(USCI3_HandleInfoDef* USCI3_HANDLE, uint8_t* pData, uint8_t Size)
{

/* Select control of USCI3 */
Select_USCI3();

  /* Check if a transmission process is ongoing */
  if(USCI3_HANDLE->TxState == USCI3_STATE_READY)
  {
    /* If USCI3 interrupt is not enabled or the data size is 0, return an error */
    if((IE2 & 0x04 == 0) || (Size == 0U))
    {
      return Status_ERROR;
    }
		/* The sending process is busy */
		USCI3_HANDLE->TxState = USCI3_STATE_BUSY;			
		/* Clear the interrupt flag */
		USCI3_ClearFlag(USCI3_SPI_FLAG_SPIF);
		/* Point to the data address to be sent */
		USCI3_HANDLE->pTxBuffPtr.Size_u8 = pData;
		/* Update the amount of data to be sent */
		USCI3_HANDLE->TxXferSize = Size;
		/* Reset the send counter to 0 */
		USCI3_HANDLE->TxXferCount = 0;

    /* Send the first byte of data */
    /* If SPI is in 16-bit communication mode */
    if((US3CON1 & USCI3_SPI_DATA16) != 0)
    {
      USCI3_SPI_SendData_16(*(USCI3_HANDLE->pTxBuffPtr.Size_u16));
    }
    /* If SPI is in 8-bit communication mode */
    else
    {
      USCI3_SPI_SendData_8(*(USCI3_HANDLE->pTxBuffPtr.Size_u8));
    }

    return Status_OK;
  }
  else
  {
		/* Change status to busy */
		return  Status_BUSY;
  }
}

/**
 * @brief  Transmit and receive a certain amount of data in blocking mode
 * @param  USCI3_HANDLE[in]:Pointer to structure UART3_HandleInfoDef
 * @param  pTxData[in]]:Pointer to the send data buffer
 * @param  pRxData[in]]:Pointer to the receive data buffer
 * @param  Size[in]:Amount of Data to be Received
 * @param  timeout[in]:Timeout Time Setting
 * @retval Function Execution Status
 *          - Status_ERROR:ERROR
 *          - Status_OK:OK
 *          - Status_TIMEOUT:TIMEOUT
 */
StatusTypeDef USCI3_SPI_TransmitReceive(USCI3_HandleInfoDef* USCI3_HANDLE, uint8_t* pTxData, uint8_t* pRxData, uint8_t Size, uint32_t Timeout)
{
  uint32_t TimeoutCnt = 0;

	/* Select control of USCI3 */
	Select_USCI3();

  /* Check if a transmission process is ongoing */
  if((USCI3_HANDLE->TxState == USCI3_STATE_READY) && (USCI3_HANDLE->RxState == USCI3_STATE_READY))
  {

    /* The amount of data to be transmitted and received must be greater than 0, otherwise return an error */
    if((IE2 & 0x04 != 0) || (Size == 0U))
    {
      return  Status_ERROR;
    }
		/* The sending process is busy */
		USCI3_HANDLE->TxState = USCI3_HANDLE->RxState = USCI3_STATE_BUSY;			
		/* Clear the interrupt flag */
		USCI3_ClearFlag(USCI3_SPI_FLAG_SPIF);
		/* Point to the data address to be sent */
		USCI3_HANDLE->pTxBuffPtr.Size_u8 = pTxData;
		USCI3_HANDLE->pRxBuffPtr.Size_u8 = pRxData;
		/* Update the amount of data to be sent */
		USCI3_HANDLE->TxXferSize = USCI3_HANDLE->RxXferSize = Size;
		/* Reset the send counter to 0 */
		USCI3_HANDLE->TxXferCount = USCI3_HANDLE->RxXferCount = 0;

    while(USCI3_HANDLE->TxXferCount < USCI3_HANDLE->TxXferSize)
    {

      if((US0CON1 & USCI3_SPI_DATA16) != 0)
      {
				/* Send 16-bit data and increment address */
				USCI3_SPI_SendData_16(*(USCI3_HANDLE->pTxBuffPtr.Size_u16 + USCI3_HANDLE->TxXferCount));
        while(!USCI3_GetFlagStatus(USCI3_SPI_FLAG_SPIF))			/* Wait for transmission to complete */
        {
          /* Check if a timeout has occurred */
          if(TimeoutCnt++ > Timeout)
          {
						/* Receive error */
						USCI3_HANDLE->RxState = USCI3_STATE_TIMEOUT;
						/* Return a timeout error */
						return Status_TIMEOUT;				
          }
					/* Feed the watchdog to prevent WDT reset due to long wait */
					WDTCON |= 0x10;
        }
				/* Clear the flag before transmission */
				USCI3_ClearFlag(USCI3_SPI_FLAG_SPIF);
				*(USCI3_HANDLE->pRxBuffPtr.Size_u16 + USCI3_HANDLE->RxXferCount) = USCI3_SPI_ReceiveData_16();
      }
      else
      {
				/* Send 8-bit data and increment address */
				USCI3_SPI_SendData_8(*(USCI3_HANDLE->pTxBuffPtr.Size_u8 + USCI3_HANDLE->TxXferCount));
        while(!USCI3_GetFlagStatus(USCI3_SPI_FLAG_SPIF))			/* Wait for transmission to complete */
        {
          /* Check if a timeout has occurred */
          if(TimeoutCnt++ > Timeout)
          {
						/* Receive error */
						USCI3_HANDLE->RxState = USCI3_STATE_TIMEOUT;
						/* Return a timeout error */
						return Status_TIMEOUT;				
          }
					/* Feed the watchdog to prevent WDT reset due to long wait */
					WDTCON |= 0x10;
        }
				/* Clear the flag before transmission */
				USCI3_ClearFlag(USCI3_SPI_FLAG_SPIF);
				*(USCI3_HANDLE->pRxBuffPtr.Size_u8 + USCI3_HANDLE->RxXferCount) = USCI3_SPI_ReceiveData_8();
      }
			/* Clear the timeout counter */
			TimeoutCnt = 0;
			/* Increment data count */
			USCI3_HANDLE->TxXferCount++;
			/* Increment data count */
			USCI3_HANDLE->RxXferCount++;
    }
    if(USCI3_HANDLE->TxXferCount == USCI3_HANDLE->TxXferSize)
    {
			/* Transmission complete */
			USCI3_HANDLE->TxState = USCI3_HANDLE->RxState = USCI3_STATE_READY;
      return Status_OK;
    }
    else
    {
			/* Transmission error occurred */
			USCI3_HANDLE->TxState = USCI3_STATE_ERROR;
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
 * @param  USCI3_HANDLE[in]:Pointer to structure UART3_HandleInfoDef
 * @param  pTxData[in]:Pointer to the send data buffer
 * @param  pRxData[in]:Pointer to the receive data buffer
 * @param  Size[in]:Amount of Data to be Received
 * @retval Function Execution Status
 *          - Status_ERROR:ERROR
 *          - Status_OK:OK
 */
StatusTypeDef USCI3_SPI_TransmitReceive_IT(USCI3_HandleInfoDef* USCI3_HANDLE, uint8_t* pTxData, uint8_t* pRxData, uint8_t Size)
{
  if((USCI3_HANDLE->TxState == USCI3_STATE_READY) && (USCI3_HANDLE->RxState == USCI3_STATE_READY))
  {
		/* Select control of USCI3 */
		Select_USCI3();

    /* The amount of data to be transmitted and received must be greater than 0, otherwise return an error status */
    if((IE2 & 0x04 == 0) || (Size == 0U))
    {
      return  Status_ERROR;
    }

		USCI3_SPI_Cmd(DISABLE);
		/* The sending process is busy */
		USCI3_HANDLE->TxState = USCI3_HANDLE->RxState = USCI3_STATE_BUSY;			
		/* Clear the interrupt flag */
		USCI3_ClearFlag(USCI3_SPI_FLAG_SPIF);
		USCI3_HANDLE->pTxBuffPtr.Size_u8 = pTxData;
		/* Point to the data address to be sent */
		USCI3_HANDLE->pRxBuffPtr.Size_u8 = pRxData;
		/* Update the amount of data to be sent */
		USCI3_HANDLE->TxXferSize = USCI3_HANDLE->RxXferSize = Size;
		/* Reset the send counter */
		USCI3_HANDLE->TxXferCount = USCI3_HANDLE->RxXferCount = 0;
		USCI3_SPI_Cmd(ENABLE);

    /* Send the first byte of data */
    /* If SPI is in 16-bit communication mode */
    if((US3CON1 & USCI3_SPI_DATA16) != 0)
    {
			/* Send 16-bit data */
			USCI3_SPI_SendData_16(*(USCI3_HANDLE->pTxBuffPtr.Size_u16));
    }
    /* If SPI is in 8-bit communication mode */
    else
    {
			/* Send 8-bit data */
			USCI3_SPI_SendData_8(*(USCI3_HANDLE->pTxBuffPtr.Size_u8));
    }
    /* The state is busy */

    return  Status_OK;
  }
  else
  {
    return Status_ERROR;
  }
}

/******************************* TWI Function *************************************/
/**
 * @brief  USCI3 TWI Slave Initialization Configuration Function
 * @param  TWI_Address[in]: 7-bit slave address configuration when TWI operates as a slave
 * @retval None
 */
void USCI3_TWI_Slave_Init(uint8_t TWI_Address)
{
/* Select control of USCI3 */
Select_USCI3();
/* Configure USCI3 for TWI mode */
USCI3_SetTWI();
  US3CON2 = TWI_Address << 1;
}

/**
 * @brief  Set the communication rate in USCI3 TWI Master mode
 * @param  TWI_MasterCommunicationRate[in]: Communication rate in TWI Master mode
 *              - USCI3_TWI_1024: TWI communication rate Fhrc/1024
 *              - USCI3_TWI_512: TWI communication rate Fhrc/512
 *              - USCI3_TWI_256: TWI communication rate Fhrc/256
 *              - USCI3_TWI_128: TWI communication rate Fhrc/128
 *              - USCI3_TWI_64: TWI communication rate Fhrc/64
 *              - USCI3_TWI_32: TWI communication rate Fhrc/32
 *              - USCI3_TWI_16: TWI communication rate Fhrc/16
 * @retval None
 */
void USCI3_TWI_MasterCommunicationRate(USCI3_TWI_MasterCommunicationRate_TypeDef
                                       TWI_MasterCommunicationRate)
{
/* Select control of USCI3 */
Select_USCI3();
/* Configure USCI3 for TWI mode */
USCI3_SetTWI();

  US3CON1 = TWI_MasterCommunicationRate;
}

/**
 * @brief  USCI3 TWI Generate Start Condition
 * @param  None
 * @retval None
 */
void USCI3_TWI_Start(void)
{
/* Select control of USCI3 */
Select_USCI3();
  US3CON1 |= 0x20;
}

/**
 * @brief  USCI3 TWI Master mode stop condition generation
 * @param  None
 * @retval None
 */
void USCI3_TWI_MasterModeStop(void)
{
/* Select control of USCI3 */
Select_USCI3();
  US3CON1 |= 0x10;
}
/**
 * @brief  USCI3 TWI Slave Clock Stretching Feature
 * @param  NewState[in]:new state of the SPI interrupts.
 *                  - DISABLE:Function disable
 *                  - ENABLE:Function enable
 * @retval None
 */
void USCI3_TWI_SlaveClockExtension(FunctionalState NewState)
{
/* Select control of USCI3 */
Select_USCI3();
/* Configure USCI3 for TWI mode */
USCI3_SetTWI();

  if(NewState != DISABLE)
  {
    US3CON1 |= 0x40;
  }
  else
  {
    US3CON1 &= 0XBF;
  }
}

/**
 * @brief  USCI3 TWI Receive Acknowledge Enable Function
 * @param  NewState[in]:new state of the SPI interrupts.
 *                  - DISABLE:Function disable
 *                  - ENABLE:Function enable
 * @retval None
 */
void USCI3_TWI_AcknowledgeConfig(FunctionalState NewState)
{
	/* Select control of USCI3 */
	Select_USCI3();
	/* Configure USCI3 for TWI mode */
	USCI3_SetTWI();

  if(NewState != DISABLE)
  {
    US3CON0 |= 0X08;
  }
  else
  {
    US3CON0 &= 0XF7;
  }
}

/**
 * @brief  TWI General Address Response Enable Function
 * @param  NewState[in]:new state of the TWI interrupts.
 *                  - DISABLE:Function disable
 *                  - ENABLE:Function enable
 * @retval None
 */
void USCI3_TWI_GeneralCallCmd(FunctionalState NewState)
{
	/* Select control of USCI3 */
	Select_USCI3();
	/* Configure USCI3 for TWI mode */
	USCI3_SetTWI();

  if(NewState != DISABLE)
  {
    US3CON2 |= 0X01;
  }
  else
  {
    US3CON2 &= 0XFE;
  }
}

/**
 * @brief  Read TWI Status
 * @param  USCI3_TWIState[in]: TWI state machine status
 *              - USCI3_TWI_SlaveIdle: Slave is in idle state
 *              - USCI3_TWI_SlaveReceivedaAddress: Slave received address
 *              - USCI3_TWI_SlaveReceivedaData: Slave received data
 *              - USCI3_TWI_SlaveSendData: Slave sends data
 *              - USCI3_TWI_SlaveReceivedaUACK: Slave received UACK
 *              - USCI3_TWI_SlaveDisableACK: Slave disables ACK
 *              - USCI3_TWI_SlaveAddressError: Slave received address error
 *              - USCI3_TWI_MasterIdle: Master is in idle state
 *              - USCI3_TWI_MasterSendAddress: Master sends address
 *              - USCI3_TWI_MasterReceivedaData: Master received data
 *              - USCI3_TWI_MasterSendData: Master sends data
 *              - USCI3_TWI_MasterReceivedaUACK: Master received UACK
 * @retval USCI3_TWI Flag Status
 *              - RESET: Operation not successful
 *              - SET: Operation successful
 */
FlagStatus USCI3_GetTWIStatus(USCI3_TWIState_TypeDef USCI3_TWIState)
{
  if((US3CON0 & 0x07) == USCI3_TWIState)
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
void USCI3_TWI_Cmd(FunctionalState NewState)
{
	/* Select control of USCI3 */
	Select_USCI3();
	/* Configure USCI3 for TWI mode */
	USCI3_SetTWI();

  if(NewState != DISABLE)
  {
    US3CON0 |= 0X80;
  }
  else
  {
    US3CON0 &= (~0X80);
  }
}

/**
 * @brief  TWI Send Address and Read/Write Type
 * @param  Addr[in]: Address to be sent 0~127
 * @param  RW[in]: Read/Write Type
 *              - USCI3_TWI_Write: Write operation
 *              - USCI3_TWI_Read: Read operation
 * @retval None
 */
void USCI3_TWI_SendAddr(uint8_t Addr, USCI3_TWI_RWType RW)
{
  US3CON3 = (Addr << 1) | RW;
}


/**
 * @brief  TWI Send Data
 * @param  Data[in]: Data to be sent
 * @retval None
 */
void USCI3_TWI_SendData(uint8_t Data)
{
  US3CON3 = Data;
}


/**
 * @brief  Get the value from US3CON3 register
 * @param  None
 * @retval 8-bit data received by TWI
 */
uint8_t USCI3_TWI_ReceiveData(void)
{
  return US3CON3;
}

/**
 * @brief  Wait for the TWIF flag to be set
 * @param  USCI3_HANDLE[in]:Pointer to structure UART3_HandleInfoDef
 * @param  timeout[in]:Timeout Time Setting
 * @retval Function Execution Status
 *          - Status_OK:OK
 *          - Status_TIMEOUT:TIMEOUT
 */
StatusTypeDef USCI3_TWI_Wait_TWIF(USCI3_HandleInfoDef* USCI3_HANDLE, uint32_t Timeout)
{
  uint32_t TimeoutCnt = 0;
	/* Select control of USCI3 */
	Select_USCI3();
  while(!(USCI3_GetFlagStatus(USCI3_TWI_FLAG_TWIF)))			/* Wait for start signal transmission to complete */
  {
    TimeoutCnt++;
    if(TimeoutCnt > Timeout)
    {
      /* Update status on timeout */
      if(USCI3_HANDLE->TxState == USCI3_STATE_BUSY)
        USCI3_HANDLE->TxState = USCI3_STATE_TIMEOUT;
      if(USCI3_HANDLE->RxState == USCI3_STATE_BUSY)
        USCI3_HANDLE->RxState = USCI3_STATE_TIMEOUT;
      return Status_TIMEOUT;
    }
  }
	/* Clear flag */
	USCI3_ClearFlag(USCI3_TWI_FLAG_TWIF);
  return Status_OK;
}

/**
 * @brief  Send 8-bit data in master polling mode when sending a large amount of data
 * @param  USCI3_HANDLE[in]:Pointer to structure UART3_HandleInfoDef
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
StatusTypeDef USCI3_TWI_Master_Transmit(USCI3_HandleInfoDef* USCI3_HANDLE, uint8_t slaveAddr, uint8_t* pData, uint8_t Size, uint32_t Timeout)
{

  /* Check if a transmission process is ongoing */
  if(USCI3_HANDLE->TxState == USCI3_STATE_READY)
  {
    if((IE2 & 0x04 != 0) || (Size == 0U))
    {
      return Status_ERROR;
    }
    Select_USCI3();
    /* The sending process is busy */
    USCI3_HANDLE->TxState = USCI3_STATE_BUSY;
    /* Clear the flag before sending */
    USCI3_ClearFlag(USCI3_TWI_FLAG_TWIF);			  
		/* Point to the data to be sent */
		USCI3_HANDLE->pTxBuffPtr.Size_u8 = pData;
		/* Update the amount of data to be sent */
		USCI3_HANDLE->TxXferSize = Size;
		/* Reset the transmission counter */
		USCI3_HANDLE->TxXferCount = 0;

		/* Send start signal */
		USCI3_TWI_Start();
    if(USCI3_TWI_Wait_TWIF(USCI3_HANDLE, Timeout) == Status_TIMEOUT)           /* Wait for the start signal to be sent */
    {
      /* Regardless of whether the transmission is complete, a stop signal is sent to prevent the master from occupying the bus */
      USCI3_TWI_MasterModeStop();
      return Status_TIMEOUT;
    }

    if(USCI3_GetTWIStatus(USCI3_TWI_MasterSendAddress) == RESET)          /* Check state machine status */
    {
      USCI3_HANDLE->TxState = USCI3_STATE_ERROR;
      /* Regardless of whether the transmission is complete, a stop signal is sent to prevent the master from occupying the bus */
      USCI3_TWI_MasterModeStop();
      return Status_ERROR;
    }

		/* Send address and read/write bit */
		US3CON3 = (slaveAddr << 1) & 0xFE;
    if(USCI3_TWI_Wait_TWIF(USCI3_HANDLE, Timeout) == Status_TIMEOUT)           /* Wait for the signal to be sent */
    {
      /* Regardless of whether the transmission is complete, a stop signal is sent to prevent the master from occupying the bus */
      USCI3_TWI_MasterModeStop();
      return Status_TIMEOUT;
    }

    do
    {
      if(USCI3_GetTWIStatus(USCI3_TWI_MasterSendData) == RESET)          /* Check state machine status */
      {
        USCI3_HANDLE->TxState = USCI3_STATE_ERROR;
        /* Regardless of whether the transmission is complete, a stop signal is sent to prevent the master from occupying the bus */
        USCI3_TWI_MasterModeStop();
        return Status_ERROR;
      }
			/* TWI send data */
			US3CON3 = *(USCI3_HANDLE->pTxBuffPtr.Size_u8  + USCI3_HANDLE->TxXferCount);
      if(USCI3_TWI_Wait_TWIF(USCI3_HANDLE, Timeout) == Status_TIMEOUT)           /* Wait for the signal to be sent */
      {
        /* Regardless of whether the transmission is complete, a stop signal is sent to prevent the master from occupying the bus */
        USCI3_TWI_MasterModeStop();
        return Status_TIMEOUT;
      }
      USCI3_HANDLE->TxXferCount++;
    }
    while(USCI3_HANDLE->TxXferCount < USCI3_HANDLE->TxXferSize);

    /* Regardless of whether the transmission is complete, a stop signal is sent to prevent the master from occupying the bus */
    USCI3_TWI_MasterModeStop();

    if(USCI3_HANDLE->TxXferCount == USCI3_HANDLE->TxXferSize)
    {
			/* Transmission complete */
			USCI3_HANDLE->TxState = USCI3_STATE_READY;
      return Status_OK;
    }
    else
    {
			/* Transmission error occurred */
			USCI3_HANDLE->TxState = USCI3_STATE_ERROR;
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
 * @param  USCI3_HANDLE[in]:Pointer to structure UART3_HandleInfoDef
 * @param  timeout[in]:Timeout Time Setting
 * @retval Function Execution Status
 *          - Status_ERROR:ERROR
 *          - Status_OK:OK
 *          - Status_BUSY:BUSY
 *          - Status_TIMEOUT:TIMEOUT
 */
StatusTypeDef USCI3_TWI_Slave_Transmit(USCI3_HandleInfoDef* USCI3_HANDLE, uint8_t* pData, uint8_t Size, uint32_t Timeout)
{
  /* Check if a transmission process is ongoing */
  if(USCI3_HANDLE->TxState == USCI3_STATE_READY)
  {
    if((IE2 & 0x04 != 0) || (Size == 0U))
    {
      return Status_ERROR;
    }

    Select_USCI3();
    /* The sending process is busy */
    USCI3_HANDLE->TxState = USCI3_STATE_BUSY;	
    /* Clear the flag before sending */
    USCI3_ClearFlag(USCI3_TWI_FLAG_TWIF);			 
		/* Point to the data to be sent */
		USCI3_HANDLE->pTxBuffPtr.Size_u8 = pData;
		/* Update the amount of data to be sent */
		USCI3_HANDLE->TxXferSize = Size;
		/* Reset the transmission counter */
		USCI3_HANDLE->TxXferCount = 0;

		/* Enable clock stretching */
		USCI3_TWI_SlaveClockExtension(ENABLE);
		/* Enable AA bit */
		USCI3_TWI_AcknowledgeConfig(ENABLE);
    if(USCI3_TWI_Wait_TWIF(USCI3_HANDLE, Timeout) == Status_TIMEOUT)            /* Wait for address match */
    {
			/* Disable AA */
			USCI3_TWI_AcknowledgeConfig(DISABLE);
      return Status_TIMEOUT;
    }

    do
    {
      if(USCI3_GetTWIStatus(USCI3_TWI_SlaveSendData) == SET)           /* Check state machine status */
      {

				/* TWI send data */
				US3CON3 = *(USCI3_HANDLE->pTxBuffPtr.Size_u8 + USCI3_HANDLE->TxXferCount);

        if(USCI3_TWI_Wait_TWIF(USCI3_HANDLE, Timeout) == Status_TIMEOUT)             /* Wait for start signal to be sent */
        {
					/* Disable AA */
					USCI3_TWI_AcknowledgeConfig(DISABLE);
          return Status_TIMEOUT;
        }
        USCI3_HANDLE->TxXferCount++;

        if(USCI3_HANDLE->TxXferCount == USCI3_HANDLE->TxXferSize - 1)

					/* Disable AA */
					USCI3_TWI_AcknowledgeConfig(DISABLE);

      }
      else if(USCI3_GetTWIStatus(USCI3_TWI_SlaveDisableACK) == SET)
      {

        USCI3_HANDLE->TxXferCount++;
      }
      else
      {
        USCI3_HANDLE->TxState = USCI3_STATE_ERROR;
        return Status_ERROR;
      }
    }
    while(USCI3_HANDLE->TxXferCount < USCI3_HANDLE->TxXferSize);

    if(USCI3_GetTWIStatus(USCI3_TWI_SlaveDisableACK) == RESET)           /* Check state machine status */
    {
      USCI3_HANDLE->TxState = USCI3_STATE_ERROR;
      return Status_ERROR;
    }

    if(USCI3_HANDLE->TxXferCount == USCI3_HANDLE->TxXferSize)
    {
			/* Transmission complete */
			USCI3_HANDLE->TxState = USCI3_STATE_READY;
      return Status_OK;
    }
    else
    {
			/* Transmission error occurred */
			USCI3_HANDLE->TxState = USCI3_STATE_ERROR;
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
 * @param  USCI3_HANDLE[in]:Pointer to structure UART3_HandleInfoDef
 * @param  slaveAddr[in]:Slave address
 * @param  pData[out]:Storage Area for sent Data
 * @param  Size[in]:Amount of Data to be sent
 * @retval Function Execution Status
 *          - Status_ERROR:ERROR
 *          - Status_OK:OK
 *          - Status_BUSY:BUSY
 *          - Status_TIMEOUT:TIMEOUT
 */
StatusTypeDef USCI3_TWI_Master_Transmit_IT(USCI3_HandleInfoDef* USCI3_HANDLE, uint8_t slaveAddr, uint8_t* pData, uint8_t Size)
{
  if(USCI3_HANDLE->TxState == USCI3_STATE_READY)
  {
    if(((IE2 & 0x04) == 0) || (Size == 0U))
    {
      return Status_ERROR;
    }
    else
    {
			Select_USCI3();
			/* Disable interrupt */
			IE2 &= ~(0x04);
			/* The sending process is busy */
			USCI3_HANDLE->TxState = USCI3_STATE_WAIT;	
			/* Clear the flag before sending */
			USCI3_ClearFlag(USCI3_TWI_FLAG_TWIF);			  
			/* Point to the data to be sent */
			USCI3_HANDLE->pTxBuffPtr.Size_u8 = pData;
			/* Update the amount of data to be sent */
			USCI3_HANDLE->TxXferSize = Size;
			/* Reset the transmission counter */
			USCI3_HANDLE->TxXferCount = 0;

			/* Send start signal */
			USCI3_TWI_Start();

      if(USCI3_TWI_Wait_TWIF(USCI3_HANDLE, 0xFFFFFFFF) == Status_TIMEOUT)            /* Wait for start signal to be sent */
      {
        /* Regardless of whether the transmission is complete, a stop signal is sent to prevent the master from occupying the bus */
        USCI3_TWI_MasterModeStop();
				/* Enable interrupt */
				IE2 |= 0x04;
        return Status_TIMEOUT;
      }

      if(USCI3_GetTWIStatus(USCI3_TWI_MasterSendAddress) == RESET)           /* Check state machine status */
      {
        USCI3_HANDLE->TxState = USCI3_STATE_ERROR;
        /* Regardless of whether the transmission is complete, a stop signal is sent to prevent the master from occupying the bus */
        USCI3_TWI_MasterModeStop();
				/* Enable interrupt */
				IE2 |= 0x04;
        return Status_ERROR;
      }
			  
			/* Enable interrupt */
			IE2 |= 0x04;
			/* Send address and read/write bit */
			US3CON3 = (slaveAddr << 1) & 0xFE;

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
 * @param  USCI3_HANDLE[in]:Pointer to structure UART3_HandleInfoDef
 * @retval Function Execution Status
 *          - Status_ERROR:ERROR
 *          - Status_OK:OK
 *          - Status_BUSY:BUSY
 */
StatusTypeDef USCI3_TWI_Master_Transmit_IRQHandler(USCI3_HandleInfoDef* USCI3_HANDLE)
{
  if(USCI3_HANDLE->TxState == USCI3_STATE_BUSY)
  {
    if(USCI3_GetTWIStatus(USCI3_TWI_MasterSendData) == SET)
    {
      if(USCI3_HANDLE->TxXferCount < USCI3_HANDLE->TxXferSize)
      {
				/* Address frame also counted as data */
				USCI3_HANDLE->TxXferCount++;
				/* TWI send data */
				US3CON3 = *(USCI3_HANDLE->pTxBuffPtr.Size_u8 + USCI3_HANDLE->TxXferCount);
        return Status_BUSY;
      }
      else if(USCI3_HANDLE->RxXferCount == USCI3_HANDLE->RxXferSize)
      {
        /* Regardless of whether the transmission is complete, a stop signal is sent to prevent the master from occupying the bus */
        USCI3_TWI_MasterModeStop();
        USCI3_HANDLE->TxState = USCI3_STATE_READY;
        return Status_OK;
      }
      else
      {
        /* Regardless of whether the transmission is complete, a stop signal is sent to prevent the master from occupying the bus */
        USCI3_TWI_MasterModeStop();
        USCI3_HANDLE->TxState = USCI3_STATE_ERROR;
        return Status_OK;
      }
    }
    else if(USCI3_GetTWIStatus(USCI3_TWI_MasterReceivedaUACK) == SET)
    {
      /* Regardless of whether the transmission is complete, a stop signal is sent to prevent the master from occupying the bus */
      USCI3_HANDLE->TxXferCount++;
      USCI3_TWI_MasterModeStop();
      if(USCI3_HANDLE->TxXferCount == USCI3_HANDLE->TxXferSize)
      {
        USCI3_HANDLE->TxState = USCI3_STATE_READY;
        return Status_OK;
      }
      else
      {
        USCI3_HANDLE->TxState = USCI3_STATE_ERROR;
        return Status_ERROR;
      }
    }
    else
    {
      USCI3_TWI_MasterModeStop();
      USCI3_HANDLE->TxState = USCI3_STATE_ERROR;
      return Status_ERROR;
    }
  }
  else if(USCI3_HANDLE->TxState == USCI3_STATE_WAIT)
  {
    /* Address successfully responded */
    USCI3_HANDLE->TxState = USCI3_STATE_BUSY;
    US3CON3 = *(USCI3_HANDLE->pTxBuffPtr.Size_u8 + USCI3_HANDLE->TxXferCount);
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
 * @param  USCI3_HANDLE[in]:Pointer to structure UART3_HandleInfoDef
 * @param  pData[out]:Storage Area for sent Data
 * @param  Size[in]:Amount of Data to be sent
 * @retval Function Execution Status
 *          - Status_ERROR:ERROR
 *          - Status_OK:OK
 */
StatusTypeDef USCI3_TWI_Slave_Transmit_IT(USCI3_HandleInfoDef* USCI3_HANDLE, uint8_t* pData, uint8_t Size)
{
  /* Check if a sending process is ongoing */
  if(USCI3_HANDLE->TxState == USCI3_STATE_READY)
  {
    if(((IE2 & 0x04) == 0) || (Size == 0U))
    {
      return Status_ERROR;
    }
    else
    {
      Select_USCI3();

		/* Disable AA */
		USCI3_TWI_AcknowledgeConfig(DISABLE);
		/* Clear the flag before sending */
		USCI3_ClearFlag(USCI3_TWI_FLAG_TWIF);			 
		/* Enable clock extension */
		USCI3_TWI_SlaveClockExtension(ENABLE);
		/* The sending process is busy */
		USCI3_HANDLE->TxState = USCI3_STATE_WAIT;			
		/* Point to the address of the data to be sent */
		USCI3_HANDLE->pTxBuffPtr.Size_u8 = pData;
		/* Update the amount of data to be sent */
		USCI3_HANDLE->TxXferSize = Size;
		/* Clear the sending counter */
		USCI3_HANDLE->TxXferCount = 0;

		/* Enable AA */
		USCI3_TWI_AcknowledgeConfig(ENABLE);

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
 * @param  USCI3_HANDLE[in]:Pointer to structure UART3_HandleInfoDef
 * @retval Function Execution Status
 *          - Status_ERROR:ERROR
 *          - Status_OK:OK
 *          - Status_BUSY:BUSY
 */
StatusTypeDef USCI3_TWI_Slave_Transmit_IRQHandler(USCI3_HandleInfoDef* USCI3_HANDLE)
{
  if(USCI3_HANDLE->TxState == USCI3_STATE_BUSY)
  {

    if(USCI3_GetTWIStatus(USCI3_TWI_SlaveSendData) == SET)
    {
      if(USCI3_HANDLE->TxXferCount < USCI3_HANDLE->TxXferSize)
      {
				/* The first interrupt is when the address is received */
				USCI3_HANDLE->TxXferCount++;
        US3CON3 = *(USCI3_HANDLE->pTxBuffPtr.Size_u8 + USCI3_HANDLE->TxXferCount);
        if(USCI3_HANDLE->TxXferCount == USCI3_HANDLE->TxXferSize - 1)
        {
					/* Disable AA enable bit */
					USCI3_TWI_AcknowledgeConfig(DISABLE);
        }
        return Status_BUSY;
      }
      else
      {
				/* Disable AA enable bit */
				USCI3_TWI_AcknowledgeConfig(DISABLE);
        USCI3_HANDLE->TxState = USCI3_STATE_ERROR;
        return Status_ERROR;
      }
    }
    /*
    1. But during data transmission, other programs modified the AA control bit
    2. Received UACK from the master */
    else if((USCI3_GetTWIStatus(USCI3_TWI_SlaveDisableACK) == SET) || (USCI3_GetTWIStatus(USCI3_TWI_SlaveReceivedaUACK) == SET))
    {
			/* Disable AA enable bit */
			USCI3_TWI_AcknowledgeConfig(DISABLE);
      USCI3_HANDLE->TxXferCount++;
      if(USCI3_HANDLE->TxXferCount == USCI3_HANDLE->TxXferSize)			/* All data has been sent */
      {
        USCI3_HANDLE->TxState = USCI3_STATE_READY;
        return Status_OK;
      }
      else
      {
        USCI3_HANDLE->TxState = USCI3_STATE_ERROR;
        return Status_ERROR;
      }
    }
    else
    {
			/* Disable AA enable bit */
			USCI3_TWI_AcknowledgeConfig(DISABLE);
      /* The following situations indicate an error in the sending process
      1. After data is sent, UACK is received
      2. TWI is not operating in slave send state */
      USCI3_HANDLE->TxState = USCI3_STATE_ERROR;
      return Status_ERROR;
    }
  }
  else if(USCI3_HANDLE->TxState == USCI3_STATE_WAIT)
  {
    if(USCI3_GetTWIStatus(USCI3_TWI_SlaveSendData) == SET)
    {
      US3CON3 = *(USCI3_HANDLE->pTxBuffPtr.Size_u8 + USCI3_HANDLE->TxXferCount);
      USCI3_HANDLE->TxState = USCI3_STATE_BUSY;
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
 * @param  USCI3_HANDLE[in]:Pointer to structure UART3_HandleInfoDef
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
StatusTypeDef USCI3_TWI_Master_Receive(USCI3_HandleInfoDef* USCI3_HANDLE, uint8_t slaveAddr, uint8_t* pData, uint8_t Size, uint32_t Timeout)
{
  /* Check if a reception process is ongoing */
  if(USCI3_HANDLE->RxState == USCI3_STATE_READY)
  {
    if((IE2 & 0x04 != 0) || (Size == 0U))
    {
      return Status_ERROR;
    }
		Select_USCI3();
		/* The Receiving process is busy */
		USCI3_HANDLE->RxState = USCI3_STATE_BUSY;	
		/* Clear the flag before Receiving */
		USCI3_ClearFlag(USCI3_TWI_FLAG_TWIF);			 
		/* Enable AA enable bit */
		USCI3_TWI_AcknowledgeConfig(ENABLE);
		/* Point to the address of the data to be received */
		USCI3_HANDLE->pRxBuffPtr.Size_u8 = pData;
		/* Update the amount of data to be received */
		USCI3_HANDLE->RxXferSize = Size;
		/* Clear the reception counter */
		USCI3_HANDLE->RxXferCount = 0;

		/* Send start signal */
		USCI3_TWI_Start();
    if(USCI3_TWI_Wait_TWIF(USCI3_HANDLE, Timeout) == Status_TIMEOUT)            /* Wait for the start signal to complete */
    {
      USCI3_TWI_AcknowledgeConfig(DISABLE);
      return Status_TIMEOUT;
    }

    if(USCI3_GetTWIStatus(USCI3_TWI_MasterSendAddress) == RESET)           /* Check state machine status */
    {
      USCI3_HANDLE->RxState = USCI3_STATE_ERROR;
      USCI3_TWI_AcknowledgeConfig(DISABLE);
      return Status_ERROR;
    }

		/* Sending address frame process */
		/* Send address and read/write bit */
		US3CON3 = (slaveAddr << 1) | 0x01;
    if(USCI3_TWI_Wait_TWIF(USCI3_HANDLE, Timeout) == Status_TIMEOUT)            /* Wait for the signal to complete */
    {
			/* Regardless of whether the sending is completed, an end signal must be sent to prevent the master from occupying the bus */
			/* Disable AA enable bit */
			USCI3_TWI_AcknowledgeConfig(DISABLE);
			USCI3_TWI_MasterModeStop();
			return Status_TIMEOUT;
    }

    if(USCI3_GetTWIStatus(USCI3_TWI_MasterReceivedaData) == RESET)           /* Check state machine status */
    {
			USCI3_HANDLE->RxState = USCI3_STATE_ERROR;
			/* Disable AA enable bit */
			USCI3_TWI_AcknowledgeConfig(DISABLE);
			/* Regardless of whether the sending is completed, an end signal must be sent to prevent the master from occupying the bus */
			USCI3_TWI_MasterModeStop();
			return Status_ERROR;
    }

    /* Data reception process */
    do
    {
      if(USCI3_TWI_Wait_TWIF(USCI3_HANDLE, Timeout) == Status_TIMEOUT)            /* Wait for the signal to complete */
      {
				/* Regardless of whether the sending is completed, an end signal must be sent to prevent the master from occupying the bus */
				/* Disable AA enable bit */
				USCI3_TWI_AcknowledgeConfig(DISABLE);
				USCI3_TWI_MasterModeStop();
				return Status_TIMEOUT;
      }

      if(USCI3_GetTWIStatus(USCI3_TWI_MasterReceivedaData) == RESET)           /* Check state machine status */
      {
				USCI3_HANDLE->RxState = USCI3_STATE_ERROR;
				/* Regardless of whether the sending is completed, an end signal must be sent to prevent the master from occupying the bus */
				/* Disable AA enable bit */
				USCI3_TWI_AcknowledgeConfig(DISABLE);
				USCI3_TWI_MasterModeStop();
				return Status_ERROR;
      }

			/* TWI receive data */
			*(USCI3_HANDLE->pRxBuffPtr.Size_u8 + USCI3_HANDLE->RxXferCount) = US3CON3;
			USCI3_HANDLE->RxXferCount++;
      if(USCI3_HANDLE->RxXferCount == USCI3_HANDLE->RxXferSize - 1)
      {
				/* Disable AA */
				USCI3_TWI_AcknowledgeConfig(DISABLE);
        if(USCI3_TWI_Wait_TWIF(USCI3_HANDLE, Timeout) == Status_TIMEOUT)            /* Wait for the signal to complete */
        {
					/* Regardless of whether the sending is completed, an end signal must be sent to prevent the master from occupying the bus */
					/* Disable AA enable bit */
					USCI3_TWI_AcknowledgeConfig(DISABLE);
					USCI3_TWI_MasterModeStop();
					return Status_TIMEOUT;
        }
        if(USCI3_GetTWIStatus(USCI3_TWI_MasterReceivedaUACK) == RESET)           /* Check state machine status */
        {
					USCI3_HANDLE->RxState = USCI3_STATE_ERROR;
					/* Regardless of whether the sending is completed, an end signal must be sent to prevent the master from occupying the bus */
					/* Disable AA enable bit */
					USCI3_TWI_AcknowledgeConfig(DISABLE);
					USCI3_TWI_MasterModeStop();
					return Status_ERROR;
        }

				/* TWI receive data */
				*(USCI3_HANDLE->pRxBuffPtr.Size_u8 + USCI3_HANDLE->RxXferCount) = US3CON3;
				USCI3_HANDLE->RxXferCount++;
      }
    }
    while(USCI3_HANDLE->RxXferCount < USCI3_HANDLE->RxXferSize);
			/* Regardless of whether the sending is completed, an end signal must be sent to prevent the master from occupying the bus */
			/* Disable AA enable bit */
			USCI3_TWI_AcknowledgeConfig(DISABLE);
			USCI3_TWI_MasterModeStop();

    if(USCI3_HANDLE->RxXferCount == USCI3_HANDLE->RxXferSize)
    {
			/* Receiving completed */
			USCI3_HANDLE->RxState = USCI3_STATE_READY;
      return Status_OK;
    }
    else
    {
			/* Receiving error occurred */
			USCI3_HANDLE->RxState = USCI3_STATE_ERROR;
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
 * @param  USCI3_HANDLE[in]:Pointer to structure UART3_HandleInfoDef
 * @param  pData[out]:Storage Area for Received Data
 * @param  Size[in]:Amount of Data to be Received
 * @param  timeout[in]:Timeout Time Setting
 * @retval Function Execution Status
 *          - Status_ERROR:ERROR
 *          - Status_OK:OK
 *          - Status_BUSY:BUSY
 *          - Status_TIMEOUT:TIMEOUT
 */
StatusTypeDef USCI3_TWI_Slave_Receive(USCI3_HandleInfoDef* USCI3_HANDLE, uint8_t* pData, uint8_t Size, uint32_t Timeout)
{
  if(USCI3_HANDLE->RxState == USCI3_STATE_READY)
  {
    if((IE2 & 0x04 != 0) || (Size == 0U))
    {
      return Status_ERROR;
    }
    Select_USCI3();
	/* The receiving process is busy */
    USCI3_HANDLE->RxState = USCI3_STATE_BUSY;	
	/* Clear the flag before receiving */
	USCI3_ClearFlag(USCI3_TWI_FLAG_TWIF);			 
	/* Enable AA enable bit */
	USCI3_TWI_AcknowledgeConfig(ENABLE);
	/* Point to the address of the data to be received */
	USCI3_HANDLE->pRxBuffPtr.Size_u8 = pData;
	/* Update the amount of data to be received */
	USCI3_HANDLE->RxXferSize = Size;
	/* Clear the reception counter */
	USCI3_HANDLE->RxXferCount = 0;

    /* Receive address process */
    if(USCI3_TWI_Wait_TWIF(USCI3_HANDLE, Timeout) == Status_TIMEOUT)            /* Wait for the signal to complete */
    {
      /* Regardless of whether the sending is completed, an end signal must be sent to prevent the master from occupying the bus */
			/* Disable AA enable bit */
			USCI3_TWI_AcknowledgeConfig(DISABLE);
      return Status_TIMEOUT;
    }

    if(USCI3_GetTWIStatus(USCI3_TWI_SlaveReceivedaData) == RESET)           /* Check state machine status */
    {
      USCI3_HANDLE->RxState = USCI3_STATE_ERROR;
      /* Regardless of whether the sending is completed, an end signal must be sent to prevent the master from occupying the bus */
			/* Disable AA enable bit */
			USCI3_TWI_AcknowledgeConfig(DISABLE);
      return Status_ERROR;
    }

    /* Data reception process */
    do
    {
      if(USCI3_TWI_Wait_TWIF(USCI3_HANDLE, Timeout) == Status_TIMEOUT)            /* Wait for the start signal to complete */
      {
        return Status_TIMEOUT;
      }

      if(USCI3_GetTWIStatus(USCI3_TWI_SlaveReceivedaData) == SET)           /* Check state machine status */
      {
				/* TWI receive data */
				*(USCI3_HANDLE->pRxBuffPtr.Size_u8 + USCI3_HANDLE->RxXferCount) = US3CON3;
        USCI3_HANDLE->RxXferCount++;
        if(USCI3_HANDLE->RxXferCount == USCI3_HANDLE->RxXferSize - 1)
				/* Disable AA enable bit, send back UACK to master */
				USCI3_TWI_AcknowledgeConfig(DISABLE);
      }
      else if(USCI3_GetTWIStatus(USCI3_TWI_SlaveIdle) == SET)
      {
        if(USCI3_HANDLE->RxXferCount == USCI3_HANDLE->RxXferSize - 1)
        {
          *(USCI3_HANDLE->pRxBuffPtr.Size_u8 + USCI3_HANDLE->RxXferCount) = US3CON3;
          USCI3_HANDLE->RxXferCount++;
        }
        else
        {
          USCI3_HANDLE->RxState = USCI3_STATE_ERROR;
					/* Disable AA enable bit */
					USCI3_TWI_AcknowledgeConfig(DISABLE);
          return Status_ERROR;
        }
      }
      else
      {
        USCI3_HANDLE->RxState = USCI3_STATE_ERROR;
				/* Disable AA enable bit */
				USCI3_TWI_AcknowledgeConfig(DISABLE);
        return Status_ERROR;
      }

    }
    while(USCI3_HANDLE->RxXferCount < USCI3_HANDLE->RxXferSize);

    if(USCI3_HANDLE->RxXferCount == USCI3_HANDLE->RxXferSize)
    {
			/* Receiving completed */
			USCI3_HANDLE->RxState = USCI3_STATE_READY;
      return Status_OK;
    }
    else
    {
			/* Reading error occurred */
			USCI3_HANDLE->RxState = USCI3_STATE_ERROR;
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
 * @param  USCI3_HANDLE[in]:Pointer to structure UART3_HandleInfoDef
 * @param  slaveAddr[in]:Slave Address
 * @param  pData[out]:Storage Area for Received Data
 * @param  Size[in]:Amount of Data to be Received
 * @retval Function Execution Status
 *          - Status_ERROR:ERROR
 *          - Status_OK:OK
 *          - Status_BUSY:BUSY
 *          - Status_TIMEOUT:TIMEOUT
 */
StatusTypeDef USCI3_TWI_Master_Receive_IT(USCI3_HandleInfoDef* USCI3_HANDLE, uint8_t slaveAddr, uint8_t* pData, uint8_t Size)
{
  /* Check if a reception process is ongoing */
  if(USCI3_HANDLE->RxState == USCI3_STATE_READY)
  {
    if(((IE2 & 0x04) == 0) || (Size == 0U))
    {
      return Status_ERROR;
    }
		Select_USCI3();
		/* Disable interrupt */
		IE2 &= ~(0x04);
		/* The sending process is busy */
		USCI3_HANDLE->RxState = USCI3_STATE_WAIT;	
		/* Clear the flag before sending */
		USCI3_ClearFlag(USCI3_TWI_FLAG_TWIF);			 
		/* Point to the address of the data to be sent */
		USCI3_HANDLE->pRxBuffPtr.Size_u8 = pData;
		/* Update the amount of data to be received */
		USCI3_HANDLE->RxXferSize = Size;
		/* Clear the reception counter */
		USCI3_HANDLE->RxXferCount = 0;
		/* Enable AA */
		USCI3_TWI_AcknowledgeConfig(ENABLE);
		/* Send start signal */
		USCI3_TWI_Start();

    if(USCI3_TWI_Wait_TWIF(USCI3_HANDLE, 0xFFFF) == Status_TIMEOUT)            /* Wait for the start signal to complete */
    {
			/* Regardless of whether the sending is completed, an end signal must be sent to prevent the master from occupying the bus */
			/* Disable AA enable bit */
			USCI3_TWI_AcknowledgeConfig(DISABLE);
			USCI3_TWI_MasterModeStop();
			/* Enable interrupt */
			IE2 |= 0x04;
			return Status_TIMEOUT;
    }

    if(USCI3_GetTWIStatus(USCI3_TWI_MasterSendAddress) == RESET)           /* Check state machine status */
    {
			USCI3_HANDLE->TxState = USCI3_STATE_ERROR;
			/* Regardless of whether the sending is completed, an end signal must be sent to prevent the master from occupying the bus */
			/* Disable AA enable bit */
			USCI3_TWI_AcknowledgeConfig(DISABLE);
			USCI3_TWI_MasterModeStop();
			/* Enable interrupt */
			IE2 |= 0x04;
			return Status_ERROR;
    }

		/* Sending address frame process */
		/* Enable interrupt */
		IE2 |= 0x04;
		/* Send address and read/write bit */
		US3CON3 = (slaveAddr << 1) | 0x01;

    return Status_OK;
  }
  else
  {
    return Status_BUSY;
  }
}

/**
 * @brief  Receive 8-bit data in master interrupt mode when receiving a large amount of data
 * @param  USCI3_HANDLE[in]:Pointer to structure UART3_HandleInfoDef
 * @param  slaveAddr[in]:Slave Address
 * @retval Function Execution Status
 *          - Status_ERROR:ERROR
 *          - Status_OK:OK
 *          - Status_BUSY:BUSY
 */
StatusTypeDef USCI3_TWI_Master_Receive_IRQHandler(USCI3_HandleInfoDef* USCI3_HANDLE)
{
  if(USCI3_HANDLE->RxState == USCI3_STATE_BUSY)
  {
    if(USCI3_GetTWIStatus(USCI3_TWI_MasterReceivedaData) == SET)           /* Check state machine status */
    {
      if(USCI3_HANDLE->RxXferCount < USCI3_HANDLE->RxXferSize)
      {
				/* TWI receive data */
				*(USCI3_HANDLE->pRxBuffPtr.Size_u8 + USCI3_HANDLE->RxXferCount) = US3CON3;
        USCI3_HANDLE->RxXferCount++;
        if(USCI3_HANDLE->RxXferCount == USCI3_HANDLE->RxXferSize)
        {
          /* Regardless of whether the sending is completed, an end signal must be sent to prevent the master from occupying the bus */
					/* Disable AA enable bit */
					USCI3_TWI_AcknowledgeConfig(DISABLE);
          USCI3_TWI_MasterModeStop();
					/* Receiving completed */
					USCI3_HANDLE->RxState = USCI3_STATE_READY;
          return Status_OK;
        }
        return Status_BUSY;
      }
      else
      {
				/* Disable AA enable bit */
				USCI3_TWI_AcknowledgeConfig(DISABLE);
        USCI3_TWI_MasterModeStop();
				/* Sending error occurred */
				USCI3_HANDLE->RxState = USCI3_STATE_ERROR;
        return Status_ERROR;
      }
    }
  }
  else if(USCI3_HANDLE->RxState == USCI3_STATE_WAIT)
  {
    if(USCI3_GetTWIStatus(USCI3_TWI_MasterReceivedaData) == SET)
    {
      USCI3_HANDLE->RxState = USCI3_STATE_BUSY;
    }
    return Status_BUSY;
  }
  return Status_ERROR;
}

/**
 * @brief  Call this function in the main function when the slave is about to receive a large amount of data using interrupt mode
 * @param  USCI3_HANDLE[in]:Pointer to structure UART3_HandleInfoDef
 * @param  pData[out]:Storage Area for Received Data
 * @param  Size[in]:Amount of Data to be Received
 * @retval Function Execution Status
 *          - Status_ERROR:ERROR
 *          - Status_OK:OK
 *          - Status_BUSY:BUSY
 */
StatusTypeDef USCI3_TWI_Slave_Receive_IT(USCI3_HandleInfoDef* USCI3_HANDLE, uint8_t* pData, uint8_t Size)
{
  if(USCI3_HANDLE->RxState == USCI3_STATE_READY)
  {
    if(((IE2 & 0x04) == 0) || (Size == 0U))
    {
      return Status_ERROR;
    }
    Select_USCI3();
		/* Disable AA enable bit */
		USCI3_TWI_AcknowledgeConfig(DISABLE);
		/* Clear the flag before sending */
		USCI3_ClearFlag(USCI3_TWI_FLAG_TWIF);			  
		/* The sending process is busy */
		USCI3_HANDLE->RxState = USCI3_STATE_WAIT;			
		/* Point to the address of the data to be received */
		USCI3_HANDLE->pRxBuffPtr.Size_u8 = pData;
		/* Update the amount of data to be received */
		USCI3_HANDLE->RxXferSize = Size;
		/* Clear the reception counter */
		USCI3_HANDLE->RxXferCount = 0;
		/* Enable AA enable bit */
		USCI3_TWI_AcknowledgeConfig(ENABLE);

    return Status_OK;
  }
  else
  {
    return Status_BUSY;
  }
}

/**
 * @brief  Receive 8-bit data in slave interrupt mode when receiving a large amount of data
 * @param  USCI3_HANDLE[in]:Pointer to structure UART3_HandleInfoDef
 * @retval Function Execution Status
 *          - Status_ERROR:ERROR
 *          - Status_OK:OK
 *          - Status_BUSY:BUSY
 */
StatusTypeDef USCI3_TWI_Slave_Receive_IRQHandler(USCI3_HandleInfoDef* USCI3_HANDLE)
{
  if(USCI3_HANDLE->RxState == USCI3_STATE_BUSY)
  {
    if(USCI3_GetTWIStatus(USCI3_TWI_SlaveReceivedaData) == SET)           /* Check state machine status */
    {
      if(USCI3_HANDLE->RxXferCount < USCI3_HANDLE->RxXferSize)
      {
				/* TWI send data */
				*(USCI3_HANDLE->pRxBuffPtr.Size_u8 + USCI3_HANDLE->RxXferCount) = US3CON3;
				USCI3_HANDLE->RxXferCount++;
        if(USCI3_HANDLE->RxXferCount == USCI3_HANDLE->RxXferSize - 1)
        {
				/* Disable AA enable bit, send back UACK to master */
				USCI3_TWI_AcknowledgeConfig(DISABLE);
        }
      }
      else
      {
        USCI3_TWI_AcknowledgeConfig(DISABLE);
        return Status_ERROR;
      }
      return Status_BUSY;
    }
    else if(USCI3_GetTWIStatus(USCI3_TWI_SlaveIdle) == SET)
    {
      if(USCI3_HANDLE->RxXferCount == USCI3_HANDLE->RxXferSize - 1)
      {
				*(USCI3_HANDLE->pRxBuffPtr.Size_u8 + USCI3_HANDLE->RxXferCount) = US3CON3;
				USCI3_HANDLE->RxXferCount++;
				/* Disable AA enable bit, send back UACK to master */
				USCI3_TWI_AcknowledgeConfig(DISABLE);
				USCI3_HANDLE->RxState = USCI3_STATE_READY;
				return Status_OK;
      }
      else
      {
				/* Disable AA enable bit */
				USCI3_TWI_AcknowledgeConfig(DISABLE);
				USCI3_HANDLE->RxState = USCI3_STATE_ERROR;
				return Status_ERROR;
      }
    }
    else
    {
			USCI3_HANDLE->RxState = USCI3_STATE_ERROR;
			/* Disable AA enable bit */
			USCI3_TWI_AcknowledgeConfig(DISABLE);
			return Status_ERROR;
    }
  }
  else if(USCI3_HANDLE->RxState == USCI3_STATE_WAIT)
  {
    USCI3_HANDLE->RxState = USCI3_STATE_BUSY;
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
 * @param  Mode[in]: UART3 working mode
 *          - USCI3_UART_Mode_8B: UART is set to 8-bit mode
 *          - USCI3_UART_Mode_10B: UART is set to 10-bit mode
 *          - USCI3_UART_Mode_11B: UART is set to 11-bit mode
 * @param  RxMode[in]: Receive enable selection
 *          - USCI3_UART_RX_ENABLE: UART allows reception
 *          - USCI3_UART_RX_DISABLE: UART prohibits reception
 * @retval None
 */
void USCI3_UART_Init(uint32_t UARTFsys, uint32_t BaudRate, USCI3_UART_Mode_TypeDef Mode,
                     USCI3_UART_RX_TypeDef RxMode)
{
	/* Select control USCI3 */
	Select_USCI3();
	/* USCI3 configured as UART mode */
	USCI3_SetUART();
  US3CON0 = US3CON0 & 0X0F | Mode | RxMode;

  if(Mode == USCI3_UART_Mode_8B)
  {
    if(BaudRate == USCI3_UART_BaudRate_FsysDIV12)
    {
      US3CON0 &= 0XDF;
    }
    else if(BaudRate == USCI3_UART_BaudRate_FsysDIV4)
    {
      US3CON0 |= 0X20;
    }
  }
  else
  {
    US3CON2 = UARTFsys / BaudRate / 256;
    US3CON1 = UARTFsys / BaudRate % 256;
  }
}


/**
 * @brief  USCI3 UART1 Send 8-bit Data
 * @param  Data[in]:Data to be sent
 * @retval None
 */
void USCI3_UART_SendData8(uint8_t Data)
{
  US3CON3 = Data;
}

/**
 * @brief  Get the value from US3CON3
 * @param  None
 * @retval 8-bit data received by UART
 */
uint8_t USCI3_UART_ReceiveData8(void)
{
  return US3CON3;
}
/**
 * @brief  UART Send 9-bit Data
 * @param  Data[in]: Data to be sent
 * @retval None
 */
void USCI3_UART_SendData9(uint16_t Data)
{
  uint8_t Data_9Bit;
  Data_9Bit = (Data >> 8);

  if(Data_9Bit)
  {
    US3CON0 |= 0x08;
  }
  else
  {
    US3CON0 &= 0xf7;
  }

  US3CON3 = (uint8_t)Data;
}

/**
 * @brief  Get the value from US3CON3 and the ninth bit
 * @param  None
 * @retval Received data
 */
uint16_t USCI3_UART_ReceiveData9(void)
{
  uint16_t Data9;
  Data9 = US3CON3 + (((uint16_t)(US3CON0 & 0X04) & 0x00FF) << 6);
  return Data9;
}

/**
 * @brief  Send a large amount of data in UART polling mode
 * @param  USCI3_HANDLE[in]:Pointer to structure UART3_HandleInfoDef
 * @param  pData[out]:Storage Area for Received Data
 * @param  Size[in]:Amount of Data to be Received
 * @param  timeout[in]:Timeout Time Setting
 * @retval Function Execution Status
 *          - Status_ERROR:ERROR
 *          - Status_OK:OK
 *          - Status_BUSY:BUSY
 *          - Status_TIMEOUT:TIMEOUT
 */
StatusTypeDef USCI3_UART_Transmit(USCI3_HandleInfoDef* USCI3_HANDLE, uint8_t* pData, uint8_t Size, uint32_t Timeout)
{
  uint32_t delaytime = 0;
/* Select control USCI3 */
Select_USCI3();

  /* Check if a sending process is ongoing */
  if(USCI3_HANDLE->TxState == USCI3_STATE_READY)
  {
    /* Check if the amount of data to be sent is 0 */
    if((IE2 & 0x04 != 0) || (Size == 0U))
    {
      return  Status_ERROR;
    }
		/* The sending process is busy */
		USCI3_HANDLE->TxState = USCI3_STATE_BUSY;			
		/* Clear the transmit interrupt flag before sending, write 1/0 to clear */
		USCI3_ClearFlag(USCI3_UART_FLAG_TI);
		/* Point to the address of the data to be sent */
		USCI3_HANDLE->pTxBuffPtr.Size_u8 = pData;
		/* Update the amount of data to be sent */
		USCI3_HANDLE->TxXferSize = Size;
		/* Clear the sending counter */
		USCI3_HANDLE->TxXferCount = 0;

    while(USCI3_HANDLE->TxXferCount < USCI3_HANDLE->TxXferSize) /* Check if all data has been sent */
    {
      if((US3CON0 & 0xC0) == USCI3_UART_Mode_11B)
      {
        /* Send 9-bit data */
        USCI3_UART_SendData9(*(USCI3_HANDLE->pTxBuffPtr.Size_u16 + USCI3_HANDLE->TxXferCount));
      }
      else
      {
        /* Send 8-bit data */
        USCI3_UART_SendData8(*(USCI3_HANDLE->pTxBuffPtr.Size_u8 + USCI3_HANDLE->TxXferCount));
      }

      /* Wait for sending to complete */
      delaytime = 0;
      while(!(US3CON0 & 0x02))
      {
        if(delaytime++ > Timeout)
        {
					/* Sending timeout */
					USCI3_HANDLE->TxState = USCI3_STATE_TIMEOUT;
          return Status_TIMEOUT;
        }
      }

		/* Clear the transmit interrupt flag, write 1/0 to clear */
		USCI3_ClearFlag(USCI3_UART_FLAG_TI);
		/* Count the amount of data sent */
		USCI3_HANDLE->TxXferCount++;
    }

    if(USCI3_HANDLE->TxXferCount == USCI3_HANDLE->TxXferSize)
    {
			/* Sending completed */
			USCI3_HANDLE->TxState = USCI3_STATE_READY;
      return Status_OK;
    }
    else
    {
			/* Sending error occurred */
			USCI3_HANDLE->TxState = USCI3_STATE_ERROR;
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
 * @param  USCI3_HANDLE[in]:Pointer to structure UART3_HandleInfoDef
 * @param  pData[out]:Storage Area for Received Data
 * @param  Size[in]:Amount of Data to be Received
 * @retval Function Execution Status
 *          - Status_ERROR:ERROR
 *          - Status_OK:OK
 *          - Status_BUSY:BUSY
 */
StatusTypeDef USCI3_UART_Transmit_IT(USCI3_HandleInfoDef* USCI3_HANDLE, uint8_t* pData, uint8_t Size)
{
/* Select control USCI3 */
Select_USCI3();

  /* Check if a sending process is ongoing */
  if(USCI3_HANDLE->TxState == USCI3_STATE_READY)
  {
    /* If the USCI3 interrupt is not enabled or the amount of data to be sent is 0, return error */
    if(((IE2 & 0x04) == 0) || (Size == 0U))
    {
      return Status_ERROR;
    }

    USCI3_HANDLE->TxState = USCI3_STATE_BUSY;
		/* Point to the address of the data to be sent */
		USCI3_HANDLE->pTxBuffPtr.Size_u8 = pData;
		/* Update the amount of data to be sent */
		USCI3_HANDLE->TxXferSize = Size;
		/* Clear the sending counter */
		USCI3_HANDLE->TxXferCount = 0;

    /* Send the first frame of data */
    if((US3CON0 & 0xC0) == USCI3_UART_Mode_11B)
    {
      /* Send 9-bit data */
      USCI3_UART_SendData9(*(USCI3_HANDLE->pTxBuffPtr.Size_u16 + USCI3_HANDLE->TxXferCount));
    }
    else
    {
      /* Send 8-bit data */
      USCI3_UART_SendData8(*(USCI3_HANDLE->pTxBuffPtr.Size_u8 + USCI3_HANDLE->TxXferCount));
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
 * @param  USCI3_HANDLE[in]:Pointer to structure UART3_HandleInfoDef
 * @retval Function Execution Status
 *          - Status_ERROR:ERROR
 *          - Status_OK:OK
 *          - Status_BUSY:BUSY
 */
StatusTypeDef USCI3_UART_Transmit_IRQHandler(USCI3_HandleInfoDef* USCI3_HANDLE)
{
/* Select control USCI3 */
Select_USCI3();

  /* In the sending thread */
  if(USCI3_HANDLE->TxState == USCI3_STATE_BUSY)
  {
    USCI3_HANDLE->TxXferCount++;
    /* Check if the last sending was the last one */
    if(USCI3_HANDLE->TxXferCount < USCI3_HANDLE->TxXferSize)
    {
      /* The amount of data to be sent is not 0, continue sending */
      if((US3CON0 & 0xC0) == USCI3_UART_Mode_11B)
      {
        /* Send 9-bit data */
        USCI3_UART_SendData9(*(USCI3_HANDLE->pTxBuffPtr.Size_u16 + USCI3_HANDLE->TxXferCount));
      }
      else
      {
        /* Send 8-bit data */
        USCI3_UART_SendData8(*(USCI3_HANDLE->pTxBuffPtr.Size_u8 + USCI3_HANDLE->TxXferCount));
      }
      return Status_OK;
    }
    else if(USCI3_HANDLE->TxXferCount)
    {
      /* Sending completed */
      USCI3_HANDLE->TxState = USCI3_STATE_READY;
      return Status_OK;
    }
    else
    {
      /* Return error if data was sent when the amount of data is 0 */
      USCI3_HANDLE->TxState = USCI3_STATE_ERROR;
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
 * @param  USCI3_HANDLE[in]:Pointer to structure UART3_HandleInfoDef
 * @param  pData[out]:Storage Area for Received Data
 * @param  Size[in]:Amount of Data to be Received
 * @param  timeout[in]:Timeout Time Setting
 * @retval Function Execution Status
 *          - Status_ERROR:ERROR
 *          - Status_OK:OK
 *          - Status_BUSY:BUSY
 *          - Status_TIMEOUT:TIMEOUT
 */
StatusTypeDef USCI3_UART_Receive(USCI3_HandleInfoDef* USCI3_HANDLE, uint8_t* pData, uint8_t Size, uint32_t Timeout)
{
  uint32_t delaytime = 0;
/* Select control USCI3 */
Select_USCI3();

  /* Check if the reception process is ongoing */
  if(USCI3_HANDLE->RxState == USCI3_STATE_READY)
  {
    /* Check the size of the received data and whether receive enable is on */
    if((IE2 & 0x04 != 0) || (Size == 0U) || ((US3CON0 & 0x10) != USCI3_UART_RX_ENABLE))
    {
      return  Status_ERROR;
    }
    /* The sending process is busy */
    USCI3_HANDLE->RxState = USCI3_STATE_BUSY;			
		/* Clear the receive interrupt flag before receiving */
		USCI3_ClearFlag(USCI3_UART_FLAG_RI);
		/* Point to the address of the data to be received */
		USCI3_HANDLE->pRxBuffPtr.Size_u8 = pData;
		/* Update the amount of data to be received */
		USCI3_HANDLE->RxXferSize = Size;
		/* Clear the reception counter */
		USCI3_HANDLE->RxXferCount = 0;

    while(USCI3_HANDLE->RxXferCount < USCI3_HANDLE->RxXferSize)  /* Check if all data has been received */
    {
      if(USCI3_GetFlagStatus(USCI3_UART_FLAG_RI))  /* Check receive flag */
      {
				/* Clear receive flag */
				USCI3_ClearFlag(USCI3_UART_FLAG_RI);

        /* The amount of data to be received is not 0, continue receiving */
        if((US3CON0 & 0xC0) == USCI3_UART_Mode_11B)
        {
          /* Receive 9-bit data */
          *(USCI3_HANDLE->pRxBuffPtr.Size_u16 + USCI3_HANDLE->RxXferCount) = USCI3_UART_ReceiveData9();
        }
        else
        {
          /* Receive 8-bit data */
          *(USCI3_HANDLE->pRxBuffPtr.Size_u8 + USCI3_HANDLE->RxXferCount) = USCI3_UART_ReceiveData8();
        }

				/* Count the amount of data received */
				USCI3_HANDLE->RxXferCount++;
				/* Data received, clear timeout count */
				delaytime = 0;
      }
      if(delaytime++ > Timeout) /* Timeout */
      {
				/* Sending timeout */
				USCI3_HANDLE->RxState = USCI3_STATE_TIMEOUT;
				return Status_TIMEOUT;
      }
    }

    if(USCI3_HANDLE->RxXferCount == USCI3_HANDLE->RxXferSize)
    {
			/* Receiving completed */
			USCI3_HANDLE->RxState = USCI3_STATE_READY;
			return Status_OK;
    }
    else
    {
			/* Sending error occurred */
			USCI3_HANDLE->RxState = USCI3_STATE_ERROR;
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
 * @param  USCI3_HANDLE[in]:Pointer to structure UART3_HandleInfoDef
 * @param  pData[out]:Storage Area for Received Data
 * @param  Size[in]:Amount of Data to be Received
 * @retval Function Execution Status
 *          - Status_ERROR:ERROR
 *          - Status_OK:OK
 *          - Status_BUSY:BUSY
 */
StatusTypeDef USCI3_UART_Receive_IT(USCI3_HandleInfoDef* USCI3_HANDLE, uint8_t* pData, uint8_t Size)
{
/* Select control USCI3 */
Select_USCI3();

  /* Check if a reception process is ongoing */
  if(USCI3_HANDLE->RxState == USCI3_STATE_READY)
  {
    /* Check if the USCI3_UART interrupt is enabled or if the size of the data to be received is 0 or if receive enable is on, return error */
    if(((IE2 & 0x04) == 0) || (Size == 0U) || ((US3CON0 & 0x10) != USCI3_UART_RX_ENABLE))
    {
      return Status_ERROR;
    }

    USCI3_HANDLE->RxState = USCI3_STATE_BUSY;
		/* Point to the address for storing received data */
		USCI3_HANDLE->pRxBuffPtr.Size_u8 = pData;
		/* Update the amount of data to be received */
		USCI3_HANDLE->RxXferSize = Size;
		/* Clear the reception counter */
		USCI3_HANDLE->RxXferCount = 0;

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
 * @param  USCI3_HANDLE[in]:Pointer to structure UART3_HandleInfoDef
 * @retval Function Execution Status
 *          - Status_ERROR:ERROR
 *          - Status_OK:OK
 *          - Status_BUSY:BUSY
 */
StatusTypeDef USCI3_UART_Receive_IRQHandler(USCI3_HandleInfoDef* USCI3_HANDLE)
{
/* Select control USCI3 */
Select_USCI3();

  /* Check if a reception process is ongoing */
  if(USCI3_HANDLE->RxState == USCI3_STATE_BUSY)
  {
    /* In the reception thread, check if the amount of data to be received is 0 */
    if(USCI3_HANDLE->RxXferCount < USCI3_HANDLE->RxXferSize)
    {
      /* The amount of data to be received is not 0, continue receiving */
      if((US3CON0 & 0xC0) == USCI3_UART_Mode_11B)
      {
        /* Receive 9-bit data */
        *(USCI3_HANDLE->pRxBuffPtr.Size_u16 + USCI3_HANDLE->RxXferCount) = USCI3_UART_ReceiveData9();
      }
      else
      {
        /* Receive 8-bit data */
        *(USCI3_HANDLE->pRxBuffPtr.Size_u8 + USCI3_HANDLE->RxXferCount) = USCI3_UART_ReceiveData8();
      }
      USCI3_HANDLE->RxXferCount++;
      /* Check if the last reception was the last one */
      if(USCI3_HANDLE->RxXferCount == USCI3_HANDLE->RxXferSize)
      {
        /* Reception complete */
        USCI3_HANDLE->RxState = USCI3_STATE_READY;
        return Status_OK;
      }
      return Status_BUSY;
    }
    else
    {
      /* Return error if data was received when the amount of data is 0 */
      USCI3_HANDLE->RxState = USCI3_STATE_ERROR;
      return Status_ERROR;
    }
  }
  else
  {
    return Status_BUSY;
  }
}

/**
 * @brief  Get USCI3 Flag Status
 * @param  USCI3_FLAG[in]: The flag bit to be obtained
 *              - USCI3_SPI_FLAG_SPIF: SPI data transfer flag SPIF
 *              - USCI3_SPI_FLAG_WCOL: SPI write collision flag WCOL
 *              - USCI3_SPI_FLAG_TXE: SPI transmit buffer empty flag TXE
 *              - USCI3_TWI_FLAG_TWIF: TWI interrupt flag TWIF
 *              - USCI3_TWI_FLAG_GCA: TWI general call address flag GCA
 *              - USCI3_TWI_FLAG_MSTR: TWI master/slave flag MSTR
 *              - USCI3_TWI_FLAG_TXRXnE: TWI transmit/receive flag
 *              - USCI3_UART_FLAG_RI: UART receive interrupt flag RI
 *              - USCI3_UART_FLAG_TI: UART transmit interrupt flag TI
 * @retval USCI3 Interrupt Flag Status.
 *          - RESET
 *          - SET
 */
FlagStatus USCI3_GetFlagStatus(USCI3_Flag_TypeDef USCI3_FLAG)
{
  FlagStatus bitstatus = RESET;
  Select_USCI3();
  if((TMCON & 0xC0)==0x40)  /* SPI mode */
  {
    if((USCI3_FLAG == USCI3_SPI_FLAG_SPIF) || (USCI3_FLAG == USCI3_SPI_FLAG_WCOL) || (USCI3_FLAG == USCI3_SPI_FLAG_TXE))
    {
      if((USCI3_FLAG & US3CON1) != (uint8_t)RESET)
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
    if(USCI3_FLAG == USCI3_TWI_FLAG_TXRXnE)
    {
      if((USCI3_FLAG & US3CON1) != (uint8_t)RESET)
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
      if((USCI3_FLAG & US3CON0) != (uint8_t)RESET)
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
    if((USCI3_FLAG & US3CON0) != (uint8_t)RESET)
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
 * @brief  Clear USCI3 Flag Status
 * @param  USCI3_FLAG[in]: The flag bit to be cleared
 *              - USCI3_SPI_FLAG_SPIF: SPI data transfer flag SPIF
 *              - USCI3_SPI_FLAG_WCOL: SPI write collision flag WCOL
 *              - USCI3_SPI_FLAG_TXE: SPI transmit buffer empty flag TXE
 *              - USCI3_TWI_FLAG_TWIF: TWI interrupt flag TWIF
 *              - USCI3_TWI_FLAG_GCA: TWI general call address flag GCA
 *              - USCI3_TWI_FLAG_MSTR: TWI master/slave flag MSTR
 *              - USCI3_TWI_FLAG_TXRXnE: TWI transmit/receive flag
 *              - USCI3_UART_FLAG_RI: UART receive interrupt flag RI
 *              - USCI3_UART_FLAG_TI: UART transmit interrupt flag TI
 * @retval None
 */
void USCI3_ClearFlag(USCI3_Flag_TypeDef USCI3_FLAG)
{
  Select_USCI3();
  if((TMCON & 0xC0)==0x40)  /* SPI mode */
  {
    if((USCI3_FLAG == USCI3_SPI_FLAG_SPIF) || (USCI3_FLAG == USCI3_SPI_FLAG_WCOL) || (USCI3_FLAG == USCI3_SPI_FLAG_TXE))
    {
			/* Operate on register US3CON1 */
			US3CON1 &= (~USCI3_FLAG);
    }
  
  }else if((TMCON & 0xC0)==0x80)  /* TWI mode */
  {
    if(USCI3_FLAG == USCI3_TWI_FLAG_TXRXnE)
    {
			/* Operate on register US3CON1 */
			US3CON1 &= (~USCI3_FLAG);
    }
    else
    {
			/* Operate on register US3CON0 */
			US3CON0 &= (~USCI3_FLAG);
    }	
  
  }else if((TMCON & 0xC0)==0xC0)  /* UART mode */
  {
    if((USCI3_FLAG == USCI3_UART_FLAG_TI) || (USCI3_FLAG == USCI3_UART_FLAG_RI))
    {
#if defined(SC95F8x3x) || defined(SC95F7x3x) || defined (SC95F8x6x) || defined (SC95F7x6x)  || defined (SC95F8x1xB) || defined (SC95F7x1xB)\
        || defined (SC95R602)  || defined (SC95R605)
      if(((USCI3_FLAG & USCI3_UART_FLAG_TI)&US3CON0))
      {
        US3CON0 &=0xFE;
      }
      if(((USCI3_FLAG & USCI3_UART_FLAG_RI)&US3CON0))
      {
        US3CON0 &=0xFD;
      }
#else
/* Write 0 to clear */
US3CON0 &= (~USCI3_FLAG);
#endif
    }	
  }
}

/********************************* Interrupt-related function for UART operations **************************************************/
/**
 * @brief  USCI3 Interrupt Initialization
 * @param  NewState[in]:new state of the USCI3 interrupts.
 *                  - DISABLE:Function disable
 *                  - ENABLE:Function enable
 * @param  Priority[in]: Interrupt Priority Selection.
 *          - LOW:LOW
 *          - HIGH:HIGH
 * @retval None
 */
void USCI3_ITConfig(FunctionalState NewState, PriorityStatus Priority)
{
  if(NewState != DISABLE)
  {
    IE2 |= 0x04;
  }
  else
  {
    IE2 &= 0xFB;
  }

  /************************************************************/
  if(Priority != LOW)
  {
    IP2 |= 0x04;
  }
  else
  {
    IP2 &= 0xFB;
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
