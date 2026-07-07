/**
 ******************************************************************************
 * @file    sc95f_usci0.c
 * @author  SOC AE Team
 * @version V1.1.0
 * @date    2026-2-28
 * @brief   usci0 function module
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
#include "sc95f_usci0.h"

/** @addtogroup sc95f_StdPeriph_Driver
 * @{
 */
 
/** @defgroup USCI0
 * @brief USCI0 driver modules
 * @{
 */

/** @defgroup USCI0_Functions
 * @{
 */
 
#if !defined (SC95R751) && !defined (SC95F7610B)
/** @defgroup USCI0_Group1 Initialization and Configuration functions
 *  @brief Initialization and Configuration functions
 *
@verbatim
 ====================================================================================================
                     ##### USCI0 SPI Initialization and Configuration functions #####
 ====================================================================================================
@endverbatim
  * @{
  */
  
  /**
 * @brief  DeInitializes the USCI0 peripheral 
 * @param  None
 * @retval None
 */ 
void USCI0_DeInit(void)
{
  OTCON &= 0XCF;
  US0CON0 = 0X00;
  US0CON1 = 0X00;
  US0CON2 = 0X00;
  US0CON3 = 0X00;
  IE1 &= (~0X01);
  IP1 &= (~0X01);
}

/******************************* SPI function *************************************/
/**
 * @brief  Initialize the SPI peripheral registers. 
 * @param  FirstBit[in]:Priority bit transmission selection£¨MSB/LSB£©
 *          - USCI0_SPI_FIRSTBIT_MSB:MSB is transmitted first
 *          - USCI0_SPI_FIRSTBIT_LSB:LSB is transmitted first
 * @param  BaudRatePrescaler[in]:SPI Clock Frequency Selection.
 *          - USCI0_SPI_BAUDRATEPRESCALER_1:SPI clock rate is set to the system clock divided by 1
 *          - USCI0_SPI_BAUDRATEPRESCALER_2:SPI clock rate is set to the system clock divided by 2
 *          - USCI0_SPI_BAUDRATEPRESCALER_4:SPI clock rate is set to the system clock divided by 4
 *          - USCI0_SPI_BAUDRATEPRESCALER_8:SPI clock rate is set to the system clock divided by 8
 *          - USCI0_SPI_BAUDRATEPRESCALER_16:SPI clock rate is set to the system clock divided by 16
 *          - USCI0_SPI_BAUDRATEPRESCALER_32:SPI clock rate is set to the system clock divided by 32
 *          - USCI0_SPI_BAUDRATEPRESCALER_64:SPI clock rate is set to the system clock divided by 64
 *          - USCI0_SPI_BAUDRATEPRESCALER_128:SPI clock rate is set to the system clock divided by 128
 * @param  Mode[in]:SPI Work Mode Selection
 *          - USCI0_SPI_MODE_MASTER:SPI Master Mode Selected
 *          - USCI0_SPI_MODE_SLAVE:SPI slave  Mode Selected
 * @param  ClockPolarity[in]:SPI Clock Polarity Selection
 *          - USCI0_SPI_CLOCKPOLARITY_LOW:SPI Clock Polarity is set to low level during idle state
 *          - USCI0_SPI_CLOCKPOLARITY_HIGH:SPI Clock Polarity is set to high level during idle state
 * @param  ClockPhase[in]:SPI Clock Phase Selection
 *          - USCI0_SPI_CLOCKPHASE_1EDGE:Data is captured on the first SCK edge
 *          - USCI0_SPI_CLOCKPHASE_2EDGE:Data is captured on the second SCK edge
 * @param  SPI_TXE_INT[in]:SPI Transmit Buffer Interrupt Enable Selection
 *          - USCI0_SPI_TXE_DISINT:Transmit interrupt is not allowed
 *          - USCI0_SPI_TXE_ENINT:Transmit interrupt is allowed
 * @param  TransmissionMode[in]:TransmissionMode
 *          - USCI0_SPI_DATA8:SPI 8-bit transmission mode
 *          - USCI0_SPI_DATA16:SPI 16-bit transmission mode
 * @retval None
 */
void USCI0_SPI_Init(USCI0_SPI_FirstBit_TypeDef FirstBit,
                    USCI0_SPI_BaudRatePrescaler_TypeDef BaudRatePrescaler, USCI0_SPI_Mode_TypeDef Mode,
                    USCI0_SPI_ClockPolarity_TypeDef ClockPolarity, USCI0_SPI_ClockPhase_TypeDef ClockPhase,
                    USCI0_SPI_TXE_INT_TypeDef SPI_TXE_INT, USCI0_TransmissionMode_TypeDef TransmissionMode)
{

  OTCON = (OTCON & 0XCF) | 0X10;
#if defined(SC95F8x1x) || defined(SC95F7x1x) || defined(SC95FWxx)
  /* The SPI_TXE_INT feature is invalid on the SC95FXX1X chip	*/
  SPI_TXE_INT = USCI0_SPI_TXE_DISINT; 
  US0CON1 = US0CON1 & (~0X06) | FirstBit | TransmissionMode;
#else
  US0CON1 = US0CON1 & (~0X0E) | FirstBit | SPI_TXE_INT | TransmissionMode;
#endif
  US0CON0 = US0CON0 & 0X80 | BaudRatePrescaler | Mode | ClockPolarity | ClockPhase;
}

/**
 * @}
 */
/* End of USCI0_Group1.	*/

/** @defgroup USCI0_Group2 Base functions
 *  @brief   USCI0 functions
 *
@verbatim
 ===============================================================================
                     ##### USCI0_SPI Base functions #####
 ===============================================================================
@endverbatim
  * @{
  */

/**
 * @brief  SPI Transmission Mode Configuration Function
 * @param  TransmissionMode[in]:Transmission Mode
 *          - USCI0_SPI_DATA8:SPI 8-bit transmission mode
 *          - USCI0_SPI_DATA16:SPI 16-bit transmission mode
 * @retval None
 */
void USCI0_TransmissionMode(USCI0_TransmissionMode_TypeDef TransmissionMode)
{
  if(TransmissionMode == USCI0_SPI_DATA8)
  {
    US0CON1 &= 0xFD;
  }
  else
  {
    US0CON1 |= 0x02;
  }
}

/**
 * @brief  SPI Function Switching Function
 * @param  NewState[in]:new state of the SPI peripheral.
 *                  - DISABLE:Function disable
 *                  - ENABLE:Function enable
 * @retval None
 */ 
void USCI0_SPI_Cmd(FunctionalState NewState)
{
  OTCON = (OTCON & 0XCF) | 0X10;

  if(NewState != DISABLE)
  {
    US0CON0 |= 0X80;
  }
  else
  {
    US0CON0 &= (~0X80);
  }
}

/**
 * @brief  USCI0 SPI Send Data Function
 * @param  Data[in]:Data to be sent
 * @retval None
 */
void USCI0_SPI_SendData_8(uint8_t Data)
{
  US0CON2 = Data;
}

/**
 * @brief  Get the value from US0CON2
 * @param  None
 * @retval The 8-bit data received by SPI
 */
uint8_t USCI0_SPI_ReceiveData_8(void)
{
  return US0CON2;
}

/**
 * @brief  SPI Send Data via US0CON2
 * @param  Data[in]: Data to be sent
 * @retval None
 */
void USCI0_SPI_SendData_16(uint16_t Data)
{
  US0CON3 = (uint8_t)(Data >> 8);
  US0CON2 = (uint8_t)Data;
}

/**
 * @brief  Get the value from the US0CON2 register.
 * @param  None
 * @retval The 16-bit data received by SPI.
 */
uint16_t USCI0_SPI_ReceiveData_16(void)
{
  uint16_t SPI_data;
	SPI_data = ((uint16_t)US0CON3 << 8) | US0CON2;
  return SPI_data;
}

/**
 * @brief  SPI0 Interrupt Handling
 * @param  USCI0_HANDLE[in]:Pointer to structure UART0_HandleInfoDef
 * @retval Function Execution Status
 *          - Status_ERROR:ERROR
 *          - Status_OK:OK
 *          - Status_BUSY:BUSY
 *          - Status_TIMEOUT:TIMEOUT
 */
StatusTypeDef USCI0_SPI_IRQHandler(USCI0_HandleInfoDef* USCI0_HANDLE)
{
  StatusTypeDef TempStatus = Status_ERROR;

  if(USCI0_HANDLE->RxState == USCI0_STATE_BUSY)
  {
    /* When the data has not been completely received */
    if(USCI0_HANDLE->RxXferCount < USCI0_HANDLE->RxXferSize)
    {
      /* SPI is in 16-bit communication mode */
      if((US0CON1 & USCI0_SPI_DATA16) != 0)
      {
		  /* Read 16-bit data */
        *(USCI0_HANDLE->pRxBuffPtr.Size_u16 + USCI0_HANDLE->RxXferCount) = USCI0_SPI_ReceiveData_16();			
      }
      /* SPI is in 8-bit communication mode */
      else
      {
		  /* Read 16-bit data */
        *(USCI0_HANDLE->pRxBuffPtr.Size_u8 + USCI0_HANDLE->RxXferCount) = USCI0_SPI_ReceiveData_8();			
      }

      TempStatus = Status_BUSY;
	  /* SPI is in 8-bit communication mode */
      USCI0_HANDLE->RxXferCount++;			

      /* Upon receiving data, increment the counter by 1 */
      if(USCI0_HANDLE->RxXferCount == USCI0_HANDLE->RxXferSize)
      {
        USCI0_HANDLE->RxState = USCI0_STATE_READY;
        TempStatus =  Status_OK;
      }
    }

    if(USCI0_HANDLE->TxState == USCI0_STATE_BUSY)
    {
      /* After data transmission is complete, increment the counter by 1 */
      USCI0_HANDLE->TxXferCount++;			
      /* When the data has not been completely sent */
      if(USCI0_HANDLE->TxXferCount < USCI0_HANDLE->TxXferSize)
      {
        /* SPI is in 16-bit communication mode */
        if((US0CON1 & USCI0_SPI_DATA16) != 0)
        {
					/* Send 16-bit data */
          USCI0_SPI_SendData_16(*(USCI0_HANDLE->pTxBuffPtr.Size_u16 + USCI0_HANDLE->TxXferCount));			
        }
        /* SPI is in 8-bit communication mode */
        else
        {
					/* Send 16-bit data */
          USCI0_SPI_SendData_8(*(USCI0_HANDLE->pTxBuffPtr.Size_u8 + USCI0_HANDLE->TxXferCount));			
        }
        TempStatus = Status_BUSY;
      }
      /*  After data transmission is complete, modify the status bit */
      else if(USCI0_HANDLE->TxXferCount == USCI0_HANDLE->TxXferSize)
      {
        USCI0_HANDLE->TxState = USCI0_STATE_READY;
        TempStatus = Status_OK;
      }
    }
    /* When SPI is in master mode, SPI needs to send data to receive data synchronously */
    else if(USCI0_HANDLE->RxXferSize)
    {
      USCI0_SPI_SendData_8(0x00);
    }
  }
  return TempStatus;
}

/**
 * @brief  SPI Polling Mode for Receiving Large Amounts of Data
 * @param  USCI0_HANDLE[in]:Pointer to structure UART0_HandleInfoDef
 * @param  pData[out]:Storage Area for Received Data
 * @param  Size[in]:Amount of Data to be Received
 * @param  timeout[in]:Timeout Time Setting
 * @retval Function Execution Status
 *          - USCI0_STATE_ERROR:USCI0_STATE_ERROR
 *          - Status_ERROR:ERROR
 *          - Status_OK:OK
 *          - Status_BUSY:BUSY
 *          - Status_TIMEOUT:TIMEOUT
 */
StatusTypeDef USCI0_SPI_Receive(USCI0_HandleInfoDef* USCI0_HANDLE, uint8_t* pData, uint8_t Size, uint32_t Timeout)
{
  uint32_t TimeoutCnt = 0;

  if(USCI0_HANDLE->RxState == USCI0_STATE_READY)
  {
    /* The length of the data to be sent must be greater than 0, otherwise return an error status */
    if((IE1 & 0x01 != 0) || (Size == 0U))
    {
      return USCI0_STATE_ERROR;
    }

    /* When SPI acts as a master, receiving data must be preceded by sending data */
    if((US0CON0 & USCI0_SPI_MODE_MASTER) != 0)
    {
			/* Jump to the blocking mode data transmission and reception function */
      return USCI0_SPI_TransmitReceive(USCI0_HANDLE, pData, pData, Size, Timeout);			
    }
		/* Transmission process is busy */
			USCI0_HANDLE->RxState = USCI0_STATE_BUSY;	
		/* Clear the receive interrupt flag before receiving */
			USCI0_ClearFlag(USCI0_SPI_FLAG_SPIF);			 
		/* Point to the address of the data to be sent */
			USCI0_HANDLE->pRxBuffPtr.Size_u8 = pData;			
		/* Update the amount of data to be sent */
			USCI0_HANDLE->RxXferSize = Size;			
		/* Reset the send counter to zero */
    USCI0_HANDLE->RxXferCount = 0;			

    while(USCI0_HANDLE->RxXferCount < USCI0_HANDLE->RxXferSize)
    {
      /* Wait for the SPI interrupt flag to be set */
      if(USCI0_GetFlagStatus(USCI0_SPI_FLAG_SPIF))
      {
        /* SPI is in 16-bit communication mode */
        if((US0CON1 & USCI0_SPI_DATA16) != 0)
        {
					/* Read 16-bit data with auto-incrementing address */
          *(USCI0_HANDLE->pRxBuffPtr.Size_u16 + USCI0_HANDLE->RxXferCount) = USCI0_SPI_ReceiveData_16();			
        }
        /* SPI is in 8-bit communication mode */
        else
        {
					/* Read 16-bit data with auto-incrementing address */
          *(USCI0_HANDLE->pRxBuffPtr.Size_u8 + USCI0_HANDLE->RxXferCount) = USCI0_SPI_ReceiveData_8();			
        }
				/* Clear the flag bit */
						USCI0_ClearFlag(USCI0_SPI_FLAG_SPIF);			
				/* Upon receiving data, increment the counter by 1 */
						USCI0_HANDLE->RxXferCount++;	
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
            USCI0_HANDLE->RxState = USCI0_STATE_TIMEOUT;
						/* Return a timeout error */
            return Status_TIMEOUT;				
          }
        }
				/* Feed the watchdog function to prevent watchdog resetr */
        WDTCON |= 0x10;         
      }
    }

    if(USCI0_HANDLE->RxXferCount == USCI0_HANDLE->RxXferSize)
    {
			/* Reception complete */
      USCI0_HANDLE->RxState = USCI0_STATE_READY;	
      return Status_OK;
    }
    else
    {
			/* Receive error */
      USCI0_HANDLE->RxState = USCI0_STATE_ERROR;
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
 * @param  USCI0_HANDLE[in]:Pointer to structure UART0_HandleInfoDef
 * @param  pData[out]:Storage Area for Received Data
 * @param  Size[in]:Amount of Data to be Received
 * @retval Function Execution Status
 *          - USCI0_STATE_ERROR:USCI0_STATE_ERROR
 *          - Status_ERROR:ERROR
 *          - Status_OK:OK
 *          - Status_BUSY:BUSY
 */
StatusTypeDef USCI0_SPI_Receive_IT(USCI0_HandleInfoDef* USCI0_HANDLE, uint8_t* pData, uint8_t Size)
{
  /* Check if a reception process is ongoing */
  if(USCI0_HANDLE->RxState == USCI0_STATE_READY)
  {
    if((IE1 & 0x01 == 0) || (Size == 0U))
    {
      return USCI0_STATE_ERROR;
    }

    /* When SPI acts as a master, receiving data must follow sending data */
    if((US0CON0 & USCI0_SPI_MODE_MASTER) != 0)
    {
			/* Jump to the interrupt mode data transmission and reception function */
			return USCI0_SPI_TransmitReceive_IT(USCI0_HANDLE, pData, pData, Size);
    }

		/* Update status to busy receiving */
		USCI0_HANDLE->RxState = USCI0_STATE_BUSY;
		/* Clear interrupt flag */
		USCI0_ClearFlag(USCI0_SPI_FLAG_SPIF);
		/* Point to the address of the data to be sent */
		USCI0_HANDLE->pRxBuffPtr.Size_u8 = pData;
		/* Update the amount of data to be sent */
		USCI0_HANDLE->RxXferSize = Size;
		/* Zero the transmission counter */
		USCI0_HANDLE->RxXferCount = 0;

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
 * @param  USCI0_HANDLE[in]:Pointer to structure UART0_HandleInfoDef
 * @param  pData[out]:Storage Area for sent Data
 * @param  Size[in]:Amount of Data to be sent
 * @param  timeout[in]:Timeout Time Setting
 * @retval Function Execution Status
 *          - Status_ERROR:ERROR
 *          - Status_OK:OK
 *          - Status_BUSY:BUSY
 *          - Status_TIMEOUT:TIMEOUT
 */
StatusTypeDef USCI0_SPI_Transmit(USCI0_HandleInfoDef* USCI0_HANDLE, uint8_t* pData, uint8_t Size, uint32_t Timeout)
{
  uint32_t TimeoutCnt = 0;
  /* Check if a transmission process is ongoing */
  if(USCI0_HANDLE->TxState == USCI0_STATE_READY)
  {
    if((IE1 & 0x01 != 0) || (Size == 0U))
    {
      return Status_ERROR;
    }
		/* The sending process is busy */
			USCI0_HANDLE->TxState = USCI0_STATE_BUSY;       
			/* Clear the flag before sending */
		USCI0_ClearFlag(USCI0_SPI_FLAG_SPIF);             
		
		/* Point to the address of the data to be sent */
		USCI0_HANDLE->pTxBuffPtr.Size_u8 = pData;
			
		/* Update the amount of data to be sent */
		USCI0_HANDLE->TxXferSize = Size;
			
		/* Zero the transmission counter */
		USCI0_HANDLE->TxXferCount = 0;

    while(USCI0_HANDLE->TxXferCount < USCI0_HANDLE->TxXferSize) /* Determine if all data has been received */
    {
      if((US0CON1 & USCI0_SPI_DATA16) != 0) /* SPI is in 16-bit communication mode */
      {
				/* Send 16-bit data and increase the data address */
				USCI0_SPI_SendData_16(*(USCI0_HANDLE->pTxBuffPtr.Size_u16 + USCI0_HANDLE->TxXferCount));
      }
      /* SPI is in 8-bit communication mode */
      else
      {
				/* Send 8-bit data and increase the data address */
				USCI0_SPI_SendData_8(*(USCI0_HANDLE->pTxBuffPtr.Size_u8 + USCI0_HANDLE->TxXferCount));
      }

      while(!USCI0_GetFlagStatus(USCI0_SPI_FLAG_SPIF)) /* Wait for the transmission to complete */
      {
        /* The timeout counter continuously accumulates until it exceeds the set timeout period */
        if(TimeoutCnt++ > Timeout)
        {
					/* Transmission timeout */
					USCI0_HANDLE->TxState = USCI0_STATE_TIMEOUT;
          return Status_TIMEOUT;
        }
			/* Feed the dog to prevent waiting time from being too long, causing WDT reset */
			WDTCON |= 0x10;
      }

		/* Clear the flag before sending */
		USCI0_ClearFlag(USCI0_SPI_FLAG_SPIF);
		/* Zero the timeout counter */
		TimeoutCnt = 0;
		/* Count the amount of data sent */
		USCI0_HANDLE->TxXferCount ++;
    }
    if(USCI0_HANDLE->TxXferCount == USCI0_HANDLE->TxXferSize)
    {
		/* Transmission complete */
		USCI0_HANDLE->TxState = USCI0_STATE_READY;
      return Status_OK;
    }
    else
    {
			/* Transmission error occurred */
			USCI0_HANDLE->TxState = USCI0_STATE_ERROR;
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
 * @param  USCI0_HANDLE[in]:Pointer to structure UART0_HandleInfoDef
 * @param  pData[out]:Storage Area for sent Data
 * @param  Size[in]:Amount of Data to be sent
 * @retval Function Execution Status
 *          - Status_ERROR:ERROR
 *          - Status_OK:OK
 *          - Status_BUSY:BUSY
 */
StatusTypeDef USCI0_SPI_Transmit_IT(USCI0_HandleInfoDef* USCI0_HANDLE, uint8_t* pData, uint8_t Size)
{
  /* Check if a transmission process is ongoing */
  if(USCI0_HANDLE->TxState == USCI0_STATE_READY)
  {
    /* If USCI0 interrupt is not enabled or the amount of data to be sent is 0, return an error */
    if((IE1 & 0x01 == 0) || (Size == 0U))
    {
      return Status_ERROR;
    }
		/* The sending process is busy */
		USCI0_HANDLE->TxState = USCI0_STATE_BUSY;			
		/* Clear interrupt flag */
		USCI0_ClearFlag(USCI0_SPI_FLAG_SPIF);
		/* Point to the address of the data to be sent */
		USCI0_HANDLE->pTxBuffPtr.Size_u8 = pData;
		/* Update the amount of data to be sent */
		USCI0_HANDLE->TxXferSize = Size;
		/* Set the transmission counter to 0 */
		USCI0_HANDLE->TxXferCount = 0;

    /* Send the 1st byte of data */
    /* SPI is in 16-bit communication mode */
    if((US0CON1 & USCI0_SPI_DATA16) != 0)
    {
		/* Send 16-bit data */
		USCI0_SPI_SendData_16(*(USCI0_HANDLE->pTxBuffPtr.Size_u16));
    }
    /* SPI is in 8-bit communication mode */
    else
    {
		/* Send 8-bit data */
		USCI0_SPI_SendData_8(*(USCI0_HANDLE->pTxBuffPtr.Size_u8));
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
 * @param  USCI0_HANDLE[in]:Pointer to structure UART0_HandleInfoDef
 * @param  pTxData[in]:Pointer to the send data buffer
 * @param  pRxData[in]:Pointer to the receive data buffer
 * @param  Size[in]:Amount of Data to be Received
 * @param  timeout[in]:Timeout Time Setting
 * @retval Function Execution Status
 *          - Status_ERROR:ERROR
 *          - Status_OK:OK
 *          - Status_TIMEOUT:TIMEOUT
 */
StatusTypeDef USCI0_SPI_TransmitReceive(USCI0_HandleInfoDef* USCI0_HANDLE, uint8_t* pTxData, uint8_t* pRxData, uint8_t Size, uint32_t Timeout)
{
  uint32_t TimeoutCnt = 0;
  /* Check if a transmission process is ongoing */
  if((USCI0_HANDLE->TxState == USCI0_STATE_READY) && (USCI0_HANDLE->RxState == USCI0_STATE_READY))
  {

    /* The length of data to be sent and received must be greater than 0, otherwise return an error status */
    if((IE1 & 0x01 != 0) || (Size == 0U))
    {
      return  Status_ERROR;
    }
		/* The sending process is busy */
		USCI0_HANDLE->TxState = USCI0_HANDLE->RxState = USCI0_STATE_BUSY;			
		/* Clear interrupt flag */
		USCI0_ClearFlag(USCI0_SPI_FLAG_SPIF);
		/* Point to the address of the data to be sent */
		USCI0_HANDLE->pTxBuffPtr.Size_u8 = pTxData;
		USCI0_HANDLE->pRxBuffPtr.Size_u8 = pRxData;
		/* Update the amount of data to be sent */
		USCI0_HANDLE->TxXferSize = USCI0_HANDLE->RxXferSize = Size;
		/* Zero the transmission counter */
		USCI0_HANDLE->TxXferCount = USCI0_HANDLE->RxXferCount = 0;

    while(USCI0_HANDLE->TxXferCount < USCI0_HANDLE->TxXferSize)
    {

      if((US0CON1 & USCI0_SPI_DATA16) != 0)
      {
				/* Send 16-bit data and increase the address */
				USCI0_SPI_SendData_16(*(USCI0_HANDLE->pTxBuffPtr.Size_u16 + USCI0_HANDLE->TxXferCount));
        while(!USCI0_GetFlagStatus(USCI0_SPI_FLAG_SPIF)) /* Wait for the transmission to complete */
        {
          /* Whether the waiting time has timed out */
          if(TimeoutCnt++ > Timeout)
          {
          /* Receive error */
            USCI0_HANDLE->RxState = USCI0_STATE_TIMEOUT;
          /* Return a timeout error */
            return Status_TIMEOUT;				
          }
				/* Feed the dog to prevent waiting time from being too long, causing WDT reset */
				WDTCON |= 0x10;
        }
				/* Clear the flag before sending */
				USCI0_ClearFlag(USCI0_SPI_FLAG_SPIF);
        *(USCI0_HANDLE->pRxBuffPtr.Size_u16 + USCI0_HANDLE->RxXferCount) = USCI0_SPI_ReceiveData_16();
      }
      else
      {
				/* Send 16-bit data and increase the address */
				USCI0_SPI_SendData_8(*(USCI0_HANDLE->pTxBuffPtr.Size_u8 + USCI0_HANDLE->TxXferCount));
        while(!USCI0_GetFlagStatus(USCI0_SPI_FLAG_SPIF)) /* Wait for the transmission to complete */
        {
          /* Whether the waiting time has timed out */
          if(TimeoutCnt++ > Timeout)
          {
						/* Receive error */
						USCI0_HANDLE->RxState = USCI0_STATE_TIMEOUT;
						/* Return a timeout error */
            return Status_TIMEOUT;				
          }
				/* Feed the dog to prevent waiting time from being too long, causing WDT reset */
				WDTCON |= 0x10;
        }
				/* Clear the flag before sending */
				USCI0_ClearFlag(USCI0_SPI_FLAG_SPIF);
        *(USCI0_HANDLE->pRxBuffPtr.Size_u8 + USCI0_HANDLE->RxXferCount) = USCI0_SPI_ReceiveData_8();
      }
		/* Zero the timeout value */
		TimeoutCnt = 0;
		/* Increase the data count value */
		USCI0_HANDLE->TxXferCount++;
		/* Increase the data count value */
		USCI0_HANDLE->RxXferCount++;
    }
    if(USCI0_HANDLE->TxXferCount == USCI0_HANDLE->TxXferSize)
    {
			/* Transmission complete */
			USCI0_HANDLE->TxState = USCI0_HANDLE->RxState = USCI0_STATE_READY;
			return Status_OK;
    }
    else
    {
			/* Transmission error occurred */
			USCI0_HANDLE->TxState = USCI0_STATE_ERROR;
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
 * @param  USCI0_HANDLE[in]:Pointer to structure UART0_HandleInfoDef
 * @param  pTxData[in]:Pointer to the send data buffer
 * @param  pRxData[in]:Pointer to the receive data buffer
 * @param  Size[in]:Amount of Data to be Received
 * @retval Function Execution Status
 *          - Status_ERROR:ERROR
 *          - Status_OK:OK
 */
StatusTypeDef USCI0_SPI_TransmitReceive_IT(USCI0_HandleInfoDef* USCI0_HANDLE, uint8_t* pTxData, uint8_t* pRxData, uint8_t Size)
{
  if((USCI0_HANDLE->TxState == USCI0_STATE_READY) && (USCI0_HANDLE->RxState == USCI0_STATE_READY))
  {

    /* The length of data to be sent and received must be greater than 0, otherwise return an error status */
    if((IE1 & 0x01 == 0) || (Size == 0U))
    {
      return  Status_ERROR;
    }
	
		USCI0_SPI_Cmd(DISABLE);
		/* The sending process is busy */
		USCI0_HANDLE->TxState = USCI0_HANDLE->RxState = USCI0_STATE_BUSY;			
		/* Clear interrupt flag */
		USCI0_ClearFlag(USCI0_SPI_FLAG_SPIF);
		USCI0_HANDLE->pTxBuffPtr.Size_u8 = pTxData;
		/* Point to the address of the data to be sent */
		USCI0_HANDLE->pRxBuffPtr.Size_u8 = pRxData;
		/* Update the amount of data to be sent */
		USCI0_HANDLE->TxXferSize = USCI0_HANDLE->RxXferSize = Size;
		/* Zero the transmission counter */
		USCI0_HANDLE->TxXferCount = USCI0_HANDLE->RxXferCount = 0;
		USCI0_SPI_Cmd(ENABLE);

    /* Send the 1st byte of data */
    /* SPI is in 16-bit communication mode */
    if((US0CON1 & USCI0_SPI_DATA16) != 0)
    {
			/* Send 16-bit data */
			USCI0_SPI_SendData_16(*(USCI0_HANDLE->pTxBuffPtr.Size_u16));
    }
    /* SPI is in 8-bit communication mode */
    else
    {
			/* Send 8-bit data */
			USCI0_SPI_SendData_8(*(USCI0_HANDLE->pTxBuffPtr.Size_u8));
    }
    /* The status is in a busy state */

    return  Status_OK;
  }
  else
  {
    return Status_ERROR;
  }
}

#if defined(SC95F8x2x) || defined(SC95F7x2x) || defined(SC95F8x3x) || defined(SC95F7x3x) || defined (SC95F8x6x) || defined (SC95F7x6x)\
    || defined (SC95F8x1xB) || defined (SC95F7x1xB) || defined(SC95FS52x) || defined (SC95R602)  || defined (SC95R605)\
    || defined(SC95F8x7x) || defined(SC95F7x7x)|| defined(SC95R503)  || defined	(SC95R506) 

/**
 * @brief  SPI0 Write to FIFO
 * @param  sbuf[in]: Pointer to the transmission buffer
 * @param  length[in]: Length of the data to be sent
 * @retval Return to Successful Modification Status Bit
 *          - ERROR
 *          - SUCCESS
 */
ErrorStatus USCI0_SPI_WriteFIFO(uint16_t* sbuf, uint8_t length)
{
  /* FIFO size is 8 levels */
  if(length > 8 || length < 1)
  {
    return ERROR;
  }
  else
  {
		uint8_t i = 0;
		/* Disable TBIE */
		US0CON1 &= ~0x01;
		/* Clear WCOL */
		US0CON1 &= ~USCI0_SPI_FLAG_WCOL;

    for(i = 0; i < length; i++)
    {
			/* Write the high byte of the data to be sent */
			US0CON3 = *(sbuf + i) >> 8;
			/* Write the low byte of the data to be sent */
			US0CON2 = *(sbuf + i);
    }

    if(length != 0x01)  /* If not a single write, need to clear TXE */
    {
			/* Clear TXE */
			US0CON1 &= (~0x08);
    }

    /* FIFO empty flag is set */
    if((US0CON1 & USCI0_SPI_FLAG_WCOL) != 0)
    {
      return ERROR;
    }

	/* Enable TBIE */
	US0CON1 |= SUCCESS;
	return SUCCESS;
  }
}

/**
 * @brief  SPI0 FIFO Mode Interrupt Service Routine
 * @param  USCI0_HANDLE[in]: Pointer to the structure UART0_HandleInfoDef
 * @retval None
 */
void USCI0_SPIFIFO_IRQHandler(USCI0_HandleInfoDef* USCI0_HANDLE)
{
  unsigned char i;
  /* Check if the transmit buffer is empty */
  if(US0CON1 & 0x08)
  {
    unsigned int m, n;
	/* Clear the transmit buffer empty flag */
	US0CON1 &= ~0x08;
    /* Get the remaining amount of transmit/receive data */
    m = USCI0_HANDLE->TxXferSize;
    n = USCI0_HANDLE->RxXferSize;
    i = 8;
    /* Check if there is still data to be sent and the write collision flag */
    if((m > 0) && ((US0CON1 & 0x40) == 0))
    {

      while((m > 0) && (i != 0))
      {
        /* 16-bit mode */
        if(US0CON1 & USCI0_SPI_DATA16)
        {
          US0CON3 = (uint8_t)((*USCI0_HANDLE->pTxBuffPtr.Size_u16) >> 8);
          US0CON2 = (uint8_t)(*USCI0_HANDLE->pTxBuffPtr.Size_u16);
          if(US0CON1 & 0X40)
          {
            US0CON1 &= ~0X40;
            break;
          }
          USCI0_HANDLE->pTxBuffPtr.Size_u16++;
          /* Data to be received is not zero */
          if(n != 0)
          {
            (*USCI0_HANDLE->pRxBuffPtr.Size_u16) = (uint16_t)((US0CON3 << 8) | US0CON2);
            USCI0_HANDLE->pRxBuffPtr.Size_u16++;
            n--;
          }
        }
        /* 8-bit mode */
        else
        {
          US0CON3 = (*USCI0_HANDLE->pTxBuffPtr.Size_u8);
          if(US0CON1 & 0X40)
          {
            US0CON1 &= ~0X40;
            break;
          }
          USCI0_HANDLE->pTxBuffPtr.Size_u8++;
          /* Data to be received is not zero */
          if(n != 0)
          {
            (*USCI0_HANDLE->pRxBuffPtr.Size_u8) = US0CON2;
            USCI0_HANDLE->pRxBuffPtr.Size_u8--;
            n--;
          }
        }
        m--;
        i--;
      }
      USCI0_HANDLE->TxXferSize = m;
      USCI0_HANDLE->RxXferSize = n;
    }
  }
  else if(US0CON1 & 0x80)
  {
    USCI0_ClearFlag(USCI0_SPI_FLAG_SPIF);

    if(USCI0_HANDLE->RxXferSize != 0)
    {
      /* Maximum of 8 data can be obtained at a time */
      for(i = 0; i < 8; i++)
      {
        if((US0CON1 & USCI0_SPI_DATA16) != 0)
        {
          (*USCI0_HANDLE->pRxBuffPtr.Size_u16) = USCI0_SPI_ReceiveData_16();
          USCI0_HANDLE->pRxBuffPtr.Size_u16++;
        }
        else
        {
          (*USCI0_HANDLE->pRxBuffPtr.Size_u8) = USCI0_SPI_ReceiveData_8();
          USCI0_HANDLE->pRxBuffPtr.Size_u8++;
        }
        USCI0_HANDLE->RxXferSize--;
        if(USCI0_HANDLE->RxXferSize == 0)
        {
          break;
        }
      }
    }
    /* Transmission complete, change status */
    if(USCI0_HANDLE->TxXferSize == 0)
    {
      USCI0_HANDLE->TxState = USCI0_STATE_READY;
    }
    if(USCI0_HANDLE->RxXferSize == 0)
    {
      USCI0_HANDLE->RxState = USCI0_STATE_READY;
    }
  }
}

/**
 * @brief  Receive a specific amount of data in FIFO mode
 * @param  USCI0_HANDLE[in]:Pointer to structure UART0_HandleInfoDef
 * @param  pData[out]:Storage Area for Received Data
 * @param  Size[in]:Amount of Data to be Received
 * @retval Function Execution Status
 *          - USCI0_STATE_ERROR:USCI0_STATE_ERROR
 *          - USCI0_STATE_BUSY:USCI0_STATE_BUSY
 */
StatusTypeDef USCI0_SPI_Receive_FIFO(USCI0_HandleInfoDef* USCI0_HANDLE)
{
  return USCI0_SPI_TransmitReceive_FIFO(USCI0_HANDLE);
}

/**
 * @brief  Transmit a specific amount of data in FIFO mode
 * @param  USCI0_HANDLE[in]:Pointer to structure UART0_HandleInfoDef
 * @retval Function Execution Status
 *          - USCI0_STATE_ERROR:USCI0_STATE_ERROR
 *          - USCI0_STATE_BUSY:USCI0_STATE_BUSY
 */
StatusTypeDef USCI0_SPI_Transmit_FIFO(USCI0_HandleInfoDef* USCI0_HANDLE)
{
  uint8_t i, length;
  /* The length of data to be sent/received must not be 0 */
  if(USCI0_HANDLE->TxXferSize == 0)
  {
    USCI0_HANDLE->TxState = USCI0_STATE_ERROR;
    USCI0_HANDLE->RxState = USCI0_STATE_ERROR;
    return USCI0_STATE_ERROR;
  }

	/* Disable TBIE */
	US0CON1 &= ~0x01;
	/* Clear WCOL */
	USCI0_ClearFlag(USCI0_SPI_FLAG_WCOL);
  if(USCI0_HANDLE->TxXferSize)
  {
    length = USCI0_HANDLE->TxXferSize;
  }
  else
  {
    length = 8;
  }
  /* Fill the FIFO for the 1st time */
  for(i = 0; i < length; i++)
  {
    if((US0CON1 & USCI0_SPI_DATA16) != 0)
    {
      USCI0_SPI_SendData_16(*USCI0_HANDLE->pTxBuffPtr.Size_u16);
      USCI0_HANDLE->pTxBuffPtr.Size_u16++;
    }
    else
    {
      USCI0_SPI_SendData_8(*USCI0_HANDLE->pTxBuffPtr.Size_u8);
      USCI0_HANDLE->pTxBuffPtr.Size_u8++;
    }
    USCI0_HANDLE->TxXferSize--;
  }
  /* Return error if an error occurs */
  if((US0CON1 & USCI0_SPI_FLAG_WCOL) != 0)
  {
    USCI0_HANDLE->TxState = USCI0_STATE_ERROR;
    USCI0_HANDLE->RxState = USCI0_STATE_ERROR;
    return USCI0_STATE_ERROR;
  }

	/* Clear SPIF */
	USCI0_ClearFlag(USCI0_SPI_FLAG_SPIF);
	/* Clear TXE */
	USCI0_ClearFlag(USCI0_SPI_FLAG_TXE);
	/* Enable TBIE */
	US0CON1 |= 0x01;

  /* Update status to busy */
  USCI0_HANDLE->TxState = USCI0_STATE_BUSY;
  USCI0_HANDLE->RxState = USCI0_STATE_BUSY;
  return USCI0_STATE_BUSY;
}

/**
 * @brief  Transmit and receive a specific amount of data in FIFO mode
 * @param  USCI0_HANDLE[in]:Pointer to structure UART0_HandleInfoDef
 * @retval Function Execution Status
 *          - USCI0_STATE_ERROR:USCI0_STATE_ERROR
 *          - USCI0_STATE_BUSY:USCI0_STATE_BUSY
 */
StatusTypeDef USCI0_SPI_TransmitReceive_FIFO(USCI0_HandleInfoDef* USCI0_HANDLE)
{
  uint8_t i, length;

  IE1 &= 0xFE;
  if((USCI0_HANDLE->RxXferSize == 0) || (USCI0_HANDLE->TxXferSize == 0))
  {
    USCI0_HANDLE->TxState = USCI0_STATE_ERROR;
    USCI0_HANDLE->RxState = USCI0_STATE_ERROR;
    return USCI0_STATE_ERROR;
  }
	/* Disable TBIE */
	US0CON1 &= ~0x01;

	/* Clear WCOL */
	USCI0_ClearFlag(USCI0_SPI_FLAG_WCOL);
	/* Clear SPIF */
	USCI0_ClearFlag(USCI0_SPI_FLAG_SPIF);
	/* Clear TXE */
	USCI0_ClearFlag(USCI0_SPI_FLAG_TXE);
  if(USCI0_HANDLE->TxXferSize <= 8)
  {
    length = USCI0_HANDLE->TxXferSize;
  }
  else
  {
    length = 8;
  }

  if((US0CON1 & USCI0_SPI_DATA16) != 0)
  {
    for(i = 0; i < length; i++)
    {
      USCI0_SPI_SendData_16(*USCI0_HANDLE->pTxBuffPtr.Size_u16);
      USCI0_HANDLE->pTxBuffPtr.Size_u16++;
    }
  }
  else
  {
    for(i = 0; i < length; i++)
    {
      USCI0_SPI_SendData_8(*USCI0_HANDLE->pTxBuffPtr.Size_u8);
      USCI0_HANDLE->pTxBuffPtr.Size_u8++;
    }
  }
  USCI0_HANDLE->TxXferSize -= length;

  if((US0CON1 & USCI0_SPI_FLAG_WCOL) != 0)
  {
    USCI0_HANDLE->TxState = USCI0_STATE_ERROR;
    USCI0_HANDLE->RxState = USCI0_STATE_ERROR;
    return USCI0_STATE_ERROR;
  }

	/* Enable TBIE */
	US0CON1 |= 0x01;
  USCI0_HANDLE->TxState = USCI0_STATE_BUSY;
  USCI0_HANDLE->RxState = USCI0_STATE_BUSY;
  IE1 |= 0x01;
  return USCI0_STATE_BUSY;
}

#endif



/******************************* TWI Function ************************************/
/**
 * @brief  USCI0 TWI Slave Initialization Configuration Function
 * @param  TWI_Address[in]: 7-bit slave address configuration when TWI operates as a slave
 * @retval None
 */
void USCI0_TWI_Slave_Init(uint8_t TWI_Address)
{
  OTCON = OTCON & 0XCF | 0X20;
  US0CON2 = TWI_Address << 1;
}

/**
 * @brief  Set the communication rate in USCI0 TWI Master mode
 * @param  TWI_MasterCommunicationRate[in]: Communication rate in TWI Master mode
 *              - USCI0_TWI_1024: TWI communication rate Fsys/1024
 *              - USCI0_TWI_512: TWI communication rate Fsys/512
 *              - USCI0_TWI_256: TWI communication rate Fsys/256
 *              - USCI0_TWI_128: TWI communication rate Fsys/128
 *              - USCI0_TWI_64: TWI communication rate Fsys/64
 *              - USCI0_TWI_32: TWI communication rate Fsys/32
 *              - USCI0_TWI_16: TWI communication rate Fsys/16
 * @retval None
 */
void USCI0_TWI_MasterCommunicationRate(USCI0_TWI_MasterCommunicationRate_TypeDef
                                       TWI_MasterCommunicationRate)
{
  OTCON = OTCON & 0XCF | 0X20;
  US0CON1 |= TWI_MasterCommunicationRate;
}

/**
 * @brief  USCI0 TWI Generate Start Condition
 * @param  None
 * @retval None
 */
void USCI0_TWI_Start(void)
{
  US0CON1 |= 0x20;
}

/**
 * @brief  USCI0 TWI Master mode stop condition generation
 * @param  None
 * @retval None
 */
void USCI0_TWI_MasterModeStop(void)
{
  US0CON1 |= 0x10;
}

/**
 * @brief  USCI0 TWI Slave Clock Stretching Feature
 * @param  NewState[in]:new state of the SPI interrupts.
 *                  - DISABLE:Function disable
 *                  - ENABLE:Function enable
 * @retval None
 */
void USCI0_TWI_SlaveClockExtension(FunctionalState NewState)
{
  OTCON = OTCON & 0XCF | 0X20;

  if(NewState != DISABLE)
  {
    US0CON1 |= 0x40;
  }
  else
  {
    US0CON1 &= 0XBF;
  }
}

/**
 * @brief  USCI0 TWI Receive Acknowledge Enable Function
 * @param  NewState[in]:new state of the SPI interrupts.
 *                  - DISABLE:Function disable
 *                  - ENABLE:Function enable
 * @retval None
 */
void USCI0_TWI_AcknowledgeConfig(FunctionalState NewState)
{
  OTCON = OTCON & 0XCF | 0X20;

  if(NewState != DISABLE)
  {
    US0CON0 |= 0X08;
  }
  else
  {
    US0CON0 &= 0XF7;
  }
}

/**
 * @brief  TWI General Address Response Enable Function
 * @param  NewState[in]:new state of the TWI interrupts.
 *                  - DISABLE:Function disable
 *                  - ENABLE:Function enable
 * @retval None
 */
void USCI0_TWI_GeneralCallCmd(FunctionalState NewState)
{
  OTCON = OTCON & 0XCF | 0X20;

  if(NewState != DISABLE)
  {
    US0CON2 |= 0X01;
  }
  else
  {
    US0CON2 &= 0XFE;
  }
}

/**
 * @brief  Read TWI Status
 * @param  USCI0_TWIState[in]: TWI state machine status
 *              - USCI0_TWI_SlaveIdle: Slave is in idle state
 *              - USCI0_TWI_SlaveReceivedaAddress: Slave receives address
 *              - USCI0_TWI_SlaveReceivedaData: Slave receives data
 *              - USCI0_TWI_SlaveSendData: Slave sends data
 *              - USCI0_TWI_SlaveReceivedaUACK: Slave receives UACK
 *              - USCI0_TWI_SlaveDisableACK: Slave disables ACK
 *              - USCI0_TWI_SlaveAddressError: Slave receives address error
 *              - USCI0_TWI_MasterIdle: Master is in idle state
 *              - USCI0_TWI_MasterSendAddress: Master sends address
 *              - USCI0_TWI_MasterReceivedaData: Master receives data
 *              - USCI0_TWI_MasterSendData: Master sends data
 *              - USCI0_TWI_MasterReceivedaUACK: Master receives UACK
 * @retval USCI0_TWI Flag Status
 *              - RESET: Operation not successful
 *              - SET: Operation successful
 */
FlagStatus USCI0_GetTWIStatus(USCI0_TWIState_TypeDef USCI0_TWIState)
{
  if((US0CON0 & 0x07) == USCI0_TWIState)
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
void USCI0_TWI_Cmd(FunctionalState NewState)
{
  OTCON = OTCON & 0XCF | 0X20;

  if(NewState != DISABLE)
  {
    US0CON0 |= 0X80;
  }
  else
  {
    US0CON0 &= (~0X80);
  }
}

/**
 * @brief  TWI Send Data
 * @param  Data[in]: Data to be sent
 * @retval None
 */
void USCI0_TWI_SendData(uint8_t Data)
{
  US0CON3 = Data;
}

/**
 * @brief  Get the value from US0CON3 register
 * @param  None
 * @retval 8-bit data received by TWI
 */
uint8_t USCI0_TWI_ReceiveData(void)
{
  return US0CON3;
}

/**
 * @brief  Wait for the TWIF flag to be set
 * @param  USCI0_HANDLE[in]:Pointer to structure UART0_HandleInfoDef
 * @param  timeout[in]:Timeout Time Setting
 * @retval Function Execution Status
 *          - Status_OK:OK
 *          - Status_TIMEOUT:TIMEOUT
 */
StatusTypeDef USCI0_TWI_Wait_TWIF(USCI0_HandleInfoDef* USCI0_HANDLE, uint32_t Timeout)
{
  uint32_t TimeoutCnt = 0;
  /* Wait for the start signal to be sent completely */
  while(!(USCI0_GetFlagStatus(USCI0_TWI_FLAG_TWIF)))			
  {
    TimeoutCnt++;
    if(TimeoutCnt > Timeout)
    {
      /* Update status on timeout */
      if(USCI0_HANDLE->TxState == USCI0_STATE_BUSY)
        USCI0_HANDLE->TxState = USCI0_STATE_TIMEOUT;
      if(USCI0_HANDLE->RxState == USCI0_STATE_BUSY)
        USCI0_HANDLE->RxState = USCI0_STATE_TIMEOUT;
      return Status_TIMEOUT;
    }
  }
	/* Clear the flag */
	USCI0_ClearFlag(USCI0_TWI_FLAG_TWIF);
  return Status_OK;
}

/**
 * @brief  Send 8-bit data in master polling mode when sending a large amount of data
 * @param  USCI0_HANDLE[in]:Pointer to structure USCI0_HandleInfoDef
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
StatusTypeDef USCI0_TWI_Master_Transmit(USCI0_HandleInfoDef* USCI0_HANDLE, uint8_t slaveAddr, uint8_t* pData, uint8_t Size, uint32_t Timeout)
{
  /* Check if a transmission process is ongoing */
  if(USCI0_HANDLE->TxState == USCI0_STATE_READY)
  {
    if((IE1 & 0x01 != 0) || (Size == 0U))
    {
      return Status_ERROR;
    }
		/* The sending process is busy */
		USCI0_HANDLE->TxState = USCI0_STATE_BUSY;
		/* Clear the flag before sending */
		USCI0_ClearFlag(USCI0_TWI_FLAG_TWIF);			
		/* Point to the address of the data to be sent */
		USCI0_HANDLE->pTxBuffPtr.Size_u8 = pData;
		/* Update the amount of data to be sent */
		USCI0_HANDLE->TxXferSize = Size;
		/* Zero the transmission counter */
		USCI0_HANDLE->TxXferCount = 0;

		/* Send start signal */
		USCI0_TWI_Start();
    if(USCI0_TWI_Wait_TWIF(USCI0_HANDLE, Timeout) == Status_TIMEOUT)           /* Wait for the start signal to be sent completely */
    {
      /* Whether or not the transmission is complete, an end signal must be sent to prevent the master from occupying the bus */
      USCI0_TWI_MasterModeStop();
      return Status_TIMEOUT;
    }

    if(USCI0_GetTWIStatus(USCI0_TWI_MasterSendAddress) == RESET)          /* Check the status machine status */
    {
      USCI0_HANDLE->TxState = USCI0_STATE_ERROR;
      /* Whether or not the transmission is complete, an end signal must be sent to prevent the master from occupying the bus */
      USCI0_TWI_MasterModeStop();
      return Status_ERROR;
    }

		/* Send address and read/write bit */
		US0CON3 = (slaveAddr << 1) & 0xFE;
    if(USCI0_TWI_Wait_TWIF(USCI0_HANDLE, Timeout) == Status_TIMEOUT)           /* Wait for the signal to be sent completely */
    {
      /* Whether or not the transmission is complete, an end signal must be sent to prevent the master from occupying the bus */
      USCI0_TWI_MasterModeStop();
      return Status_TIMEOUT;
    }

    do
    {
      if(USCI0_GetTWIStatus(USCI0_TWI_MasterSendData) == RESET)          /* Check the status machine status */
      {
        USCI0_HANDLE->TxState = USCI0_STATE_ERROR;
        /* Whether or not the transmission is complete, an end signal must be sent to prevent the master from occupying the bus */
        USCI0_TWI_MasterModeStop();
        return Status_ERROR;
      }
			/* TWI send data */
			US0CON3 = *(USCI0_HANDLE->pTxBuffPtr.Size_u8  + USCI0_HANDLE->TxXferCount);
      if(USCI0_TWI_Wait_TWIF(USCI0_HANDLE, Timeout) == Status_TIMEOUT)           /* Wait for the signal to be sent completely */
      {
        /* Whether or not the transmission is complete, an end signal must be sent to prevent the master from occupying the bus */
        USCI0_TWI_MasterModeStop();
        return Status_TIMEOUT;
      }
      USCI0_HANDLE->TxXferCount++;
    }
    while(USCI0_HANDLE->TxXferCount < USCI0_HANDLE->TxXferSize);

    /* Whether or not the transmission is complete, an end signal must be sent to prevent the master from occupying the bus */
    USCI0_TWI_MasterModeStop();

    if(USCI0_HANDLE->TxXferCount == USCI0_HANDLE->TxXferSize)
    {
			/* Transmission complete */
			USCI0_HANDLE->TxState = USCI0_STATE_READY;
      return Status_OK;
    }
    else
    {
			/* Transmission error occurred */
			USCI0_HANDLE->TxState = USCI0_STATE_ERROR;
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
 * @param  USCI0_HANDLE[in]:Pointer to structure UART0_HandleInfoDef
 * @param  pData[out]:Storage Area for Received Data
 * @param  Size[in]:Amount of Data to be Received
 * @param  timeout[in]:Timeout Time Setting
 * @retval Function Execution Status
 *          - Status_ERROR:ERROR
 *          - Status_OK:OK
 *          - Status_TIMEOUT:TIMEOUT
 */
StatusTypeDef USCI0_TWI_Slave_Transmit(USCI0_HandleInfoDef* USCI0_HANDLE, uint8_t* pData, uint8_t Size, uint32_t Timeout)
{
  /* Check if a sending process is ongoing */
  if(USCI0_HANDLE->TxState == USCI0_STATE_READY)
  {
    if((IE1 & 0x01 != 0) || (Size == 0U))
    {
      return Status_ERROR;
    }
    else
    {
			/* The sending process is busy */
			USCI0_HANDLE->TxState = USCI0_STATE_BUSY;	
			/* Clear the flag before sending */		
			USCI0_ClearFlag(USCI0_TWI_FLAG_TWIF);			 
			/* Point to the address of the data to be sent */
			USCI0_HANDLE->pTxBuffPtr.Size_u8 = pData;
			/* Update the amount of data to be sent */
			USCI0_HANDLE->TxXferSize = Size;
			/* Zero the send counter */
			USCI0_HANDLE->TxXferCount = 0;

			/* Enable clock stretching */
			USCI0_TWI_SlaveClockExtension(ENABLE);
			/* Enable acknowledge */
			USCI0_TWI_AcknowledgeConfig(ENABLE);

      if(USCI0_TWI_Wait_TWIF(USCI0_HANDLE, Timeout) == Status_TIMEOUT)            /* Wait for address match */
      {
				/* Disable acknowledge */
				USCI0_TWI_AcknowledgeConfig(DISABLE);
        return Status_TIMEOUT;
      }

      do
      {
        if(USCI0_GetTWIStatus(USCI0_TWI_SlaveSendData) == SET)           /* Check the status of the state machine */
        {

					/* TWI send data */
					US0CON3 = *(USCI0_HANDLE->pTxBuffPtr.Size_u8 + USCI0_HANDLE->TxXferCount);

          if(USCI0_TWI_Wait_TWIF(USCI0_HANDLE, Timeout) == Status_TIMEOUT)             /* Wait for the start signal to be sent completely */
          {
						/* Disable acknowledge */
						USCI0_TWI_AcknowledgeConfig(DISABLE);
            return Status_TIMEOUT;
          }
          USCI0_HANDLE->TxXferCount++;

          if(USCI0_HANDLE->TxXferCount == USCI0_HANDLE->TxXferSize - 1)

					/* Disable acknowledge */
					USCI0_TWI_AcknowledgeConfig(DISABLE);

        }
        else if(USCI0_GetTWIStatus(USCI0_TWI_SlaveDisableACK) == SET)
        {

          USCI0_HANDLE->TxXferCount++;
        }
        else
        {
          USCI0_HANDLE->TxState = USCI0_STATE_ERROR;
          return Status_ERROR;
        }
      }
      while(USCI0_HANDLE->TxXferCount < USCI0_HANDLE->TxXferSize);

      if(USCI0_GetTWIStatus(USCI0_TWI_SlaveDisableACK) == RESET)           /* Check the status of the state machine */
      {
        USCI0_HANDLE->TxState = USCI0_STATE_ERROR;
        return Status_ERROR;
      }

      if(USCI0_HANDLE->TxXferCount == USCI0_HANDLE->TxXferSize)
      {
				/* Transmission complete */
				USCI0_HANDLE->TxState = USCI0_STATE_READY;
        return Status_OK;
      }
      else
      {
				/* Transmission error occurred */
				USCI0_HANDLE->TxState = USCI0_STATE_ERROR;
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
 * @param  USCI0_HANDLE[in]:Pointer to structure UART0_HandleInfoDef
 * @param  slaveAddr[in]:Slave address
 * @param  pData[out]:Storage Area for sent Data
 * @param  Size[in]:Amount of Data to be sent
 * @retval Function Execution Status
 *          - Status_ERROR:ERROR
 *          - Status_OK:OK
 *          - Status_BUSY:BUSY
 *          - Status_TIMEOUT:TIMEOUT
 */
StatusTypeDef USCI0_TWI_Master_Transmit_IT(USCI0_HandleInfoDef* USCI0_HANDLE, uint8_t slaveAddr, uint8_t* pData, uint8_t Size)
{
  if(USCI0_HANDLE->TxState == USCI0_STATE_READY)
  {
    if(((IE1 & 0x01) == 0) || (Size == 0U))
    {
      return Status_ERROR;
    }
    else
    {

		/* Disable interrupt */
		IE1 &= ~0x01;
		/* The sending process is busy */
		USCI0_HANDLE->TxState = USCI0_STATE_WAIT;
		/* Clear the flag before sending */
		USCI0_ClearFlag(USCI0_TWI_FLAG_TWIF);			
		/* Point to the address of the data to be sent */
		USCI0_HANDLE->pTxBuffPtr.Size_u8 = pData;
		/* Update the amount of data to be sent */
		USCI0_HANDLE->TxXferSize = Size;
		/* Zero the send counter */
		USCI0_HANDLE->TxXferCount = 0;

		/* Send start signal */
		USCI0_TWI_Start();

      if(USCI0_TWI_Wait_TWIF(USCI0_HANDLE, 0xFFFFFFFF) == Status_TIMEOUT)            /* Wait for the start signal to be sent completely */
      {
				/* Whether or not the transmission is complete, an end signal must be sent to prevent the master from occupying the bus */
				USCI0_TWI_MasterModeStop();
				/* Enable interrupt */
				IE1 |= 0x01;
        return Status_TIMEOUT;
      }

      if(USCI0_GetTWIStatus(USCI0_TWI_MasterSendAddress) == RESET)           /* Check the status of the state machine */
      {
				USCI0_HANDLE->TxState = USCI0_STATE_ERROR;
				/* Whether or not the transmission is complete, an end signal must be sent to prevent the master from occupying the bus */
				USCI0_TWI_MasterModeStop();
				/* Enable interrupt */
				IE1 |= 0x01;
				return Status_ERROR;
      }

			/* Enable interrupt */
			IE1 |= 0x01;
			/* Send address and read/write bit */
			US0CON3 = (slaveAddr << 1) & 0xFE;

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
 * @param  USCI0_HANDLE[in]:Pointer to structure UART0_HandleInfoDef
 * @retval Function Execution Status
 *          - Status_ERROR:ERROR
 *          - Status_OK:OK
 *          - Status_BUSY:BUSY
 */
StatusTypeDef USCI0_TWI_Master_Transmit_IRQHandler(USCI0_HandleInfoDef* USCI0_HANDLE)
{
  if(USCI0_HANDLE->TxState == USCI0_STATE_BUSY)
  {
    if(USCI0_GetTWIStatus(USCI0_TWI_MasterSendData) == SET)
    {
      if(USCI0_HANDLE->TxXferCount < USCI0_HANDLE->TxXferSize)
      {
				/* The address frame is also counted as data */
				USCI0_HANDLE->TxXferCount++;
				/* TWI send data */
				US0CON3 = *(USCI0_HANDLE->pTxBuffPtr.Size_u8 + USCI0_HANDLE->TxXferCount);
				return Status_BUSY;
      }
      else if(USCI0_HANDLE->RxXferCount == USCI0_HANDLE->RxXferSize)
      {
        /* Whether or not the transmission is complete, an end signal must be sent to prevent the master from occupying the bus */
        USCI0_TWI_MasterModeStop();
        USCI0_HANDLE->TxState = USCI0_STATE_READY;
        return Status_OK;
      }
      else
      {
        /* Whether or not the transmission is complete, an end signal must be sent to prevent the master from occupying the bus */
        USCI0_TWI_MasterModeStop();
        USCI0_HANDLE->TxState = USCI0_STATE_ERROR;
        return Status_OK;
      }
    }
    else if(USCI0_GetTWIStatus(USCI0_TWI_MasterReceivedaUACK) == SET)
    {
      /* Whether or not the transmission is complete, an end signal must be sent to prevent the master from occupying the bus */
      USCI0_HANDLE->TxXferCount++;
      USCI0_TWI_MasterModeStop();
      if(USCI0_HANDLE->TxXferCount == USCI0_HANDLE->TxXferSize)
      {
        USCI0_HANDLE->TxState = USCI0_STATE_READY;
        return Status_OK;
      }
      else
      {
        USCI0_HANDLE->TxState = USCI0_STATE_ERROR;
        return Status_ERROR;
      }
    }
    else
    {
      USCI0_TWI_MasterModeStop();
      USCI0_HANDLE->TxState = USCI0_STATE_ERROR;
      return Status_ERROR;
    }
  }
  else if(USCI0_HANDLE->TxState == USCI0_STATE_WAIT)
  {
    /* Address successfully responded */
    USCI0_HANDLE->TxState = USCI0_STATE_BUSY;
    US0CON3 = *(USCI0_HANDLE->pTxBuffPtr.Size_u8 + USCI0_HANDLE->TxXferCount);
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
 * @param  USCI0_HANDLE[in]:Pointer to structure USCI0_HandleInfoDef
 * @param  pData[out]:Storage Area for sent Data
 * @param  Size[in]:Amount of Data to be sent
 * @retval Function Execution Status
 *          - Status_ERROR:ERROR
 *          - Status_OK:OK
 */
StatusTypeDef USCI0_TWI_Slave_Transmit_IT(USCI0_HandleInfoDef* USCI0_HANDLE, uint8_t* pData, uint8_t Size)
{
  /* Check if a sending process is ongoing */
  if(USCI0_HANDLE->TxState == USCI0_STATE_READY)
  {
    if(((IE1 & 0x01) == 0) || (Size == 0U))
    {
      return Status_ERROR;
    }
    else
    {

			/* Disable AA */
			USCI0_TWI_AcknowledgeConfig(DISABLE);
			/* Clear the flag before sending */
			USCI0_ClearFlag(USCI0_TWI_FLAG_TWIF);			 
			/* Enable clock stretching */
			USCI0_TWI_SlaveClockExtension(ENABLE);
			/* The sending process is busy */
			USCI0_HANDLE->TxState = USCI0_STATE_WAIT;			
			/* Point to the address of the data to be sent */
			USCI0_HANDLE->pTxBuffPtr.Size_u8 = pData;
			/* Update the amount of data to be sent */
			USCI0_HANDLE->TxXferSize = Size;
			/* Zero the send counter */
			USCI0_HANDLE->TxXferCount = 0;

			/* Enable AA */
			USCI0_TWI_AcknowledgeConfig(ENABLE);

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
 * @param  USCI0_HANDLE[in]:Pointer to structure UART0_HandleInfoDef
 * @retval Function Execution Status
 *          - Status_ERROR:ERROR
 *          - Status_OK:OK
 *          - Status_BUSY:BUSY
 */
StatusTypeDef USCI0_TWI_Slave_Transmit_IRQHandler(USCI0_HandleInfoDef* USCI0_HANDLE)
{
  if(USCI0_HANDLE->TxState == USCI0_STATE_BUSY)
  {

    if(USCI0_GetTWIStatus(USCI0_TWI_SlaveSendData) == SET)
    {
      if(USCI0_HANDLE->TxXferCount < USCI0_HANDLE->TxXferSize)
      {
		/* The first interrupt is receiving the address */
		USCI0_HANDLE->TxXferCount++;
        US0CON3 = *(USCI0_HANDLE->pTxBuffPtr.Size_u8 + USCI0_HANDLE->TxXferCount);
        if(USCI0_HANDLE->TxXferCount == USCI0_HANDLE->TxXferSize - 1)
        {
		/* Disable AA enable bit */
		USCI0_TWI_AcknowledgeConfig(DISABLE);
        }
        return Status_BUSY;
      }
      else
      {
				/* Disable AA enable bit */
				USCI0_TWI_AcknowledgeConfig(DISABLE);
				USCI0_HANDLE->TxState = USCI0_STATE_ERROR;
				return Status_ERROR;
      }
    }
    /*
    1. But during the data transfer process, other programs modify the AA control bit
    2. Received UACK from the host */
    else if((USCI0_GetTWIStatus(USCI0_TWI_SlaveDisableACK) == SET) || (USCI0_GetTWIStatus(USCI0_TWI_SlaveReceivedaUACK) == SET))
    {
			/* Disable AA enable bit */
			USCI0_TWI_AcknowledgeConfig(DISABLE);
			USCI0_HANDLE->TxXferCount++;
      if(USCI0_HANDLE->TxXferCount == USCI0_HANDLE->TxXferSize)			/* All data has been sent */
      {
        USCI0_HANDLE->TxState = USCI0_STATE_READY;
        return Status_OK;
      }
      else
      {
        USCI0_HANDLE->TxState = USCI0_STATE_ERROR;
        return Status_ERROR;
      }
    }
    else
    {
		/* Disable AA enable bit */
		USCI0_TWI_AcknowledgeConfig(DISABLE);
      /* The following situations result in an error during the sending process
      1. Received UACK after data transmission
      2. TWI is not working in slave send state */
      USCI0_HANDLE->TxState = USCI0_STATE_ERROR;
      return Status_ERROR;
    }
  }
  else if(USCI0_HANDLE->TxState == USCI0_STATE_WAIT)
  {
    if(USCI0_GetTWIStatus(USCI0_TWI_SlaveSendData) == SET)
    {
      US0CON3 = *(USCI0_HANDLE->pTxBuffPtr.Size_u8 + USCI0_HANDLE->TxXferCount);
      USCI0_HANDLE->TxState = USCI0_STATE_BUSY;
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
 * @param  USCI0_HANDLE[in]:Pointer to structure UART0_HandleInfoDef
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
StatusTypeDef USCI0_TWI_Master_Receive(USCI0_HandleInfoDef* USCI0_HANDLE, uint8_t slaveAddr, uint8_t* pData, uint8_t Size, uint32_t Timeout)
{
  /* Check if a reception process is ongoing */
  if(USCI0_HANDLE->RxState == USCI0_STATE_READY)
  {
    /* The length of data to be received must be greater than 0, otherwise return an error status */
    if((IE1 & 0x01 != 0) || (Size == 0U))
    {
      return Status_ERROR;
    }
		/* The receiving process is busy */
		USCI0_HANDLE->RxState = USCI0_STATE_BUSY;	
		/* Clear the flag before sending */
		USCI0_ClearFlag(USCI0_TWI_FLAG_TWIF);			 
		/* Enable AA enable bit */
		USCI0_TWI_AcknowledgeConfig(ENABLE);
		/* Point to the address of the data to be received */
		USCI0_HANDLE->pRxBuffPtr.Size_u8 = pData;
		/* Update the amount of data to be received */
		USCI0_HANDLE->RxXferSize = Size;
		/* Zero the receive counter */
		USCI0_HANDLE->RxXferCount = 0;

		/* Send start signal */
		USCI0_TWI_Start();
    if(USCI0_TWI_Wait_TWIF(USCI0_HANDLE, Timeout) == Status_TIMEOUT)            /* Wait for the start signal to be sent completely */
    {
      USCI0_TWI_AcknowledgeConfig(DISABLE);
      return Status_TIMEOUT;
    }

    if(USCI0_GetTWIStatus(USCI0_TWI_MasterSendAddress) == RESET)           /* Check the status of the state machine */
    {
      USCI0_HANDLE->RxState = USCI0_STATE_ERROR;
      USCI0_TWI_AcknowledgeConfig(DISABLE);
      return Status_ERROR;
    }

		/* Send address frame process */
		/* Send address and read/write bit */
		US0CON3 = (slaveAddr << 1) | 0x01;
    if(USCI0_TWI_Wait_TWIF(USCI0_HANDLE, Timeout) == Status_TIMEOUT)            /* Wait for the signal to be sent completely */
    {
			/* Whether or not the transmission is complete, an end signal must be sent to prevent the master from occupying the bus */
			/* Disable AA enable bit */
			USCI0_TWI_AcknowledgeConfig(DISABLE);
			USCI0_TWI_MasterModeStop();
			return Status_TIMEOUT;
    }

    if(USCI0_GetTWIStatus(USCI0_TWI_MasterReceivedaData) == RESET)           /* Check the status of the state machine */
    {
			USCI0_HANDLE->RxState = USCI0_STATE_ERROR;
			/* Whether or not the transmission is complete, an end signal must be sent to prevent the master from occupying the bus */
			/* Disable AA enable bit */
			USCI0_TWI_AcknowledgeConfig(DISABLE);
			USCI0_TWI_MasterModeStop();
			return Status_ERROR;
    }

    /* Data reception process */
    do
    {
		if(USCI0_TWI_Wait_TWIF(USCI0_HANDLE, Timeout) == Status_TIMEOUT)            /* Wait for the signal to be sent completely */
      {
				/* Whether or not the transmission is complete, an end signal must be sent to prevent the master from occupying the bus */
				/* Disable AA enable bit */
				USCI0_TWI_AcknowledgeConfig(DISABLE);
				USCI0_TWI_MasterModeStop();
				return Status_TIMEOUT;
      }

      if(USCI0_GetTWIStatus(USCI0_TWI_MasterReceivedaData) == RESET)           /* Check the status of the state machine */
      {
				USCI0_HANDLE->RxState = USCI0_STATE_ERROR;
				/* Whether or not the reception is complete, an end signal must be sent to prevent the master from occupying the bus */
				/* Disable AA enable bit */
				USCI0_TWI_AcknowledgeConfig(DISABLE);
				USCI0_TWI_MasterModeStop();
				return Status_ERROR;
      }

			/* TWI receive data */
			*(USCI0_HANDLE->pRxBuffPtr.Size_u8 + USCI0_HANDLE->RxXferCount) = US0CON3;
			USCI0_HANDLE->RxXferCount++;
      if(USCI0_HANDLE->RxXferCount == USCI0_HANDLE->RxXferSize - 1)
      {
				/* Disable AA */
				USCI0_TWI_AcknowledgeConfig(DISABLE);
        if(USCI0_TWI_Wait_TWIF(USCI0_HANDLE, Timeout) == Status_TIMEOUT)            /* Wait for the signal to be sent completely */
        {
					/* Whether or not the reception is complete, an end signal must be sent to prevent the master from occupying the bus */
					/* Disable AA enable bit */
					USCI0_TWI_AcknowledgeConfig(DISABLE);
					USCI0_TWI_MasterModeStop();
					return Status_TIMEOUT;
        }
        if(USCI0_GetTWIStatus(USCI0_TWI_MasterReceivedaUACK) == RESET)           /* Check the status of the state machine */
        {
					USCI0_HANDLE->RxState = USCI0_STATE_ERROR;
					/* Whether or not the reception is complete, an end signal must be sent to prevent the master from occupying the bus */
					/* Disable AA enable bit */
					USCI0_TWI_AcknowledgeConfig(DISABLE);
					USCI0_TWI_MasterModeStop();
					return Status_ERROR;
        }

				/* TWI receive data */
				*(USCI0_HANDLE->pRxBuffPtr.Size_u8 + USCI0_HANDLE->RxXferCount) = US0CON3;
				USCI0_HANDLE->RxXferCount++;
      }
    }
    while(USCI0_HANDLE->RxXferCount < USCI0_HANDLE->RxXferSize);
		/* Whether or not the reception is complete, an end signal must be sent to prevent the master from occupying the bus */
		/* Disable AA enable bit */
		USCI0_TWI_AcknowledgeConfig(DISABLE);
		USCI0_TWI_MasterModeStop();

    if(USCI0_HANDLE->RxXferCount == USCI0_HANDLE->RxXferSize)
    {
			/* Transmission complete */
			USCI0_HANDLE->RxState = USCI0_STATE_READY;
			return Status_OK;
    }
    else
    {
			/* Transmission error occurred */
			USCI0_HANDLE->RxState = USCI0_STATE_ERROR;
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
 * @param  USCI0_HANDLE[in]:Pointer to structure UART0_HandleInfoDef
 * @param  pData[out]:Storage Area for Received Data
 * @param  Size[in]:Amount of Data to be Received
 * @param  timeout[in]:Timeout Time Setting
 * @retval Function Execution Status
 *          - Status_ERROR:ERROR
 *          - Status_OK:OK
 *          - Status_BUSY:BUSY
 *          - Status_TIMEOUT:TIMEOUT
 */
StatusTypeDef USCI0_TWI_Slave_Receive(USCI0_HandleInfoDef* USCI0_HANDLE, uint8_t* pData, uint8_t Size, uint32_t Timeout)
{
  if(USCI0_HANDLE->RxState == USCI0_STATE_READY)
  {
    if((IE1 & 0x01 != 0) || (Size == 0U))
    {
      return Status_ERROR;
    }
		/* The reception process is busy */
		USCI0_HANDLE->RxState = USCI0_STATE_BUSY;	
		/* Clear the flag before receiving */
		USCI0_ClearFlag(USCI0_TWI_FLAG_TWIF);			
		/* Enable AA enable bit */
		USCI0_TWI_AcknowledgeConfig(ENABLE);
		/* Point to the address of the data to be received */
		USCI0_HANDLE->pRxBuffPtr.Size_u8 = pData;
		/* Update the amount of data to be received */
		USCI0_HANDLE->RxXferSize = Size;
		/* Zero the receive counter */
		USCI0_HANDLE->RxXferCount = 0;

    /* Address reception process */
    if(USCI0_TWI_Wait_TWIF(USCI0_HANDLE, Timeout) == Status_TIMEOUT)            /* Wait for the signal to be sent completely */
    {
			/* Whether or not the reception is complete, an end signal must be sent to prevent the master from occupying the bus */
			/* Disable AA enable bit */
			USCI0_TWI_AcknowledgeConfig(DISABLE);
			return Status_TIMEOUT;
    }

    if(USCI0_GetTWIStatus(USCI0_TWI_SlaveReceivedaData) == RESET)           /* Check the status of the state machine */
    {
			USCI0_HANDLE->RxState = USCI0_STATE_ERROR;
			/* Whether or not the reception is complete, an end signal must be sent to prevent the master from occupying the bus */
			/* Disable AA enable bit */
			USCI0_TWI_AcknowledgeConfig(DISABLE);

			return Status_ERROR;
    }

    /* Data reception process */
    do
    {
      if(USCI0_TWI_Wait_TWIF(USCI0_HANDLE, Timeout) == Status_TIMEOUT)            /* Wait for the start signal to be sent completely */
      {
        return Status_TIMEOUT;
      }

      if(USCI0_GetTWIStatus(USCI0_TWI_SlaveReceivedaData) == SET)           /* Check the status of the state machine */
      {
				/* TWI receive data */
				*(USCI0_HANDLE->pRxBuffPtr.Size_u8 + USCI0_HANDLE->RxXferCount) = US0CON3;
				USCI0_HANDLE->RxXferCount++;
        if(USCI0_HANDLE->RxXferCount == USCI0_HANDLE->RxXferSize - 1)
				/* Disable AA enable bit, send NACK to master */
				USCI0_TWI_AcknowledgeConfig(DISABLE);
      }
      else if(USCI0_GetTWIStatus(USCI0_TWI_SlaveIdle) == SET)
      {
        if(USCI0_HANDLE->RxXferCount == USCI0_HANDLE->RxXferSize - 1)
        {
          *(USCI0_HANDLE->pRxBuffPtr.Size_u8 + USCI0_HANDLE->RxXferCount) = US0CON3;
          USCI0_HANDLE->RxXferCount++;
        }
        else
        {
					USCI0_HANDLE->RxState = USCI0_STATE_ERROR;
					/* Disable AA enable bit */
					USCI0_TWI_AcknowledgeConfig(DISABLE);
					return Status_ERROR;
        }
      }
      else
      {
				USCI0_HANDLE->RxState = USCI0_STATE_ERROR;
				/* Disable AA enable bit */
				USCI0_TWI_AcknowledgeConfig(DISABLE);
				return Status_ERROR;
      }

    }
    while(USCI0_HANDLE->RxXferCount < USCI0_HANDLE->RxXferSize);

    if(USCI0_HANDLE->RxXferCount == USCI0_HANDLE->RxXferSize)
    {
			/* Reception complete */
			USCI0_HANDLE->RxState = USCI0_STATE_READY;
			return Status_OK;
    }
    else
    {
			/* Reception error occurred */
			USCI0_HANDLE->RxState = USCI0_STATE_ERROR;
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
 * @param  USCI0_HANDLE[in]:Pointer to structure UART0_HandleInfoDef
 * @param  slaveAddr[in]:Slave Address
 * @param  pData[out]:Storage Area for Received Data
 * @param  Size[in]:Amount of Data to be Received
 * @retval Function Execution Status
 *          - Status_ERROR:ERROR
 *          - Status_OK:OK
 *          - Status_BUSY:BUSY
 *          - Status_TIMEOUT:TIMEOUT
 */
StatusTypeDef USCI0_TWI_Master_Receive_IT(USCI0_HandleInfoDef* USCI0_HANDLE, uint8_t slaveAddr, uint8_t* pData, uint8_t Size)
{
  /* Check if a reception process is ongoing */
  if(USCI0_HANDLE->RxState == USCI0_STATE_READY)
  {
    /* The length of data to be received must be greater than 0, otherwise return an error status */
    if(((IE1 & 0x01) == 0) || (Size == 0U))
    {
      return Status_ERROR;
    }

		/* Disable interrupt */
		IE1 &= ~0x01;
		/* The reception process is busy */
			USCI0_HANDLE->RxState = USCI0_STATE_WAIT;	
		/* Clear the flag before sending */
			USCI0_ClearFlag(USCI0_TWI_FLAG_TWIF);			 
		/* Point to the address of the data to be received */
		USCI0_HANDLE->pRxBuffPtr.Size_u8 = pData;
		/* Update the amount of data to be received */
		USCI0_HANDLE->RxXferSize = Size;
		/* Zero the receive counter */
		USCI0_HANDLE->RxXferCount = 0;
		/* Enable AA */
		USCI0_TWI_AcknowledgeConfig(ENABLE);
		/* Send start signal */
		USCI0_TWI_Start();

    if(USCI0_TWI_Wait_TWIF(USCI0_HANDLE, 0xFFFF) == Status_TIMEOUT)            /* Wait for the start signal to be sent completely */
    {
			/* Whether or not the transmission is complete, an end signal must be sent to prevent the master from occupying the bus */
			/* Disable AA enable bit */
			USCI0_TWI_AcknowledgeConfig(DISABLE);
			USCI0_TWI_MasterModeStop();
			/* Enable interrupt */
			IE1 |= 0x01;
			return Status_TIMEOUT;
    }

    if(USCI0_GetTWIStatus(USCI0_TWI_MasterSendAddress) == RESET)           /* Check the status of the state machine */
    {
			USCI0_HANDLE->TxState = USCI0_STATE_ERROR;
			/* Whether or not the transmission is complete, an end signal must be sent to prevent the master from occupying the bus */
			/* Disable AA enable bit */
			USCI0_TWI_AcknowledgeConfig(DISABLE);
			USCI0_TWI_MasterModeStop();
			/* Enable interrupt */
			IE1 |= 0x01;
			return Status_ERROR;
	   }

		/* Send address frame process */
		/* Enable interrupt */
		IE1 |= 0x01;
		/* Send address and read/write bit */
		US0CON3 = (slaveAddr << 1) | 0x01;

		return Status_OK;
  }
  else
  {
    return Status_BUSY;
  }
}

/**
 * @brief  Receive 8-bit data in master interrupt mode when receiving a large amount of data
 * @param  USCI0_HANDLE[in]:Pointer to structure UART0_HandleInfoDef
 * @retval Function Execution Status
 *          - Status_ERROR:ERROR
 *          - Status_OK:OK
 *          - Status_BUSY:BUSY
 */
StatusTypeDef USCI0_TWI_Master_Receive_IRQHandler(USCI0_HandleInfoDef* USCI0_HANDLE)
{
  if(USCI0_HANDLE->RxState == USCI0_STATE_BUSY)
  {
    if(USCI0_GetTWIStatus(USCI0_TWI_MasterReceivedaData) == SET)           /* Check the status of the state machine */
    {
      if(USCI0_HANDLE->RxXferCount < USCI0_HANDLE->RxXferSize)
      {
				/* TWI receive data */
				*(USCI0_HANDLE->pRxBuffPtr.Size_u8 + USCI0_HANDLE->RxXferCount) = US0CON3;
				USCI0_HANDLE->RxXferCount++;
        if(USCI0_HANDLE->RxXferCount == USCI0_HANDLE->RxXferSize)
        {
					/* Whether or not the transmission is complete, an end signal must be sent to prevent the master from occupying the bus */
					/* Disable AA enable bit */
					USCI0_TWI_AcknowledgeConfig(DISABLE);
					USCI0_TWI_MasterModeStop();
					/* Transmission complete */
					USCI0_HANDLE->RxState = USCI0_STATE_READY;
					return Status_OK;
        }
        return Status_BUSY;
      }
      else
      {
			/* Disable AA enable bit */
			USCI0_TWI_AcknowledgeConfig(DISABLE);
			USCI0_TWI_MasterModeStop();
			/* Transmission error occurred */
			USCI0_HANDLE->RxState = USCI0_STATE_ERROR;
			return Status_ERROR;
      }
    }
  }
  else if(USCI0_HANDLE->RxState == USCI0_STATE_WAIT)
  {
    if(USCI0_GetTWIStatus(USCI0_TWI_MasterReceivedaData) == SET)
    {
      USCI0_HANDLE->RxState = USCI0_STATE_BUSY;
    }
    return Status_BUSY;
  }
  return Status_ERROR;
}

/**
 * @brief  Call this function in the main function when the slave is about to receive a large amount of data using interrupt mode
 * @param  USCI0_HANDLE[in]:Pointer to structure UART0_HandleInfoDef
 * @param  pData[out]:Storage Area for Received Data
 * @param  Size[in]:Amount of Data to be Received
 * @retval Function Execution Status
 *          - Status_ERROR:ERROR
 *          - Status_OK:OK
 *          - Status_BUSY:BUSY
 */
StatusTypeDef USCI0_TWI_Slave_Receive_IT(USCI0_HandleInfoDef* USCI0_HANDLE, uint8_t* pData, uint8_t Size)
{
  if(USCI0_HANDLE->RxState == USCI0_STATE_READY)
  {
    if(((IE1 & 0x01) == 0) || (Size == 0U))
    {
      return Status_ERROR;
    }

		/* Disable AA enable bit */
		USCI0_TWI_AcknowledgeConfig(DISABLE);
		/* Clear the flag before sending */
		USCI0_ClearFlag(USCI0_TWI_FLAG_TWIF);			 
		/* The receiving process is busy */
		USCI0_HANDLE->RxState = USCI0_STATE_WAIT;			
		/* Point to the address of the data to be received */
		USCI0_HANDLE->pRxBuffPtr.Size_u8 = pData;
		/* Update the amount of data to be received */
		USCI0_HANDLE->RxXferSize = Size;
		/* Zero the receive counter */
		USCI0_HANDLE->RxXferCount = 0;
		/* Enable AA enable bit */
		USCI0_TWI_AcknowledgeConfig(ENABLE);

    return Status_OK;
  }
  else
  {
    return Status_BUSY;
  }
}

/**
 * @brief  Receive 8-bit data in slave interrupt mode when receiving a large amount of data
 * @param  USCI0_HANDLE[in]:Pointer to structure UART0_HandleInfoDef
 * @retval Function Execution Status
 *          - Status_ERROR:ERROR
 *          - Status_OK:OK
 *          - Status_BUSY:BUSY
 */
StatusTypeDef USCI0_TWI_Slave_Receive_IRQHandler(USCI0_HandleInfoDef* USCI0_HANDLE)
{
  if(USCI0_HANDLE->RxState == USCI0_STATE_BUSY)
  {
    if(USCI0_GetTWIStatus(USCI0_TWI_SlaveReceivedaData) == SET)           /* Check the status of the state machine */
    {
      if(USCI0_HANDLE->RxXferCount < USCI0_HANDLE->RxXferSize)
      {
				/* TWI send data */
				*(USCI0_HANDLE->pRxBuffPtr.Size_u8 + USCI0_HANDLE->RxXferCount) = US0CON3;
				USCI0_HANDLE->RxXferCount++;
        if(USCI0_HANDLE->RxXferCount == USCI0_HANDLE->RxXferSize - 1)
        {
				/* Disable AA enable bit, reply to the host UACK */
				USCI0_TWI_AcknowledgeConfig(DISABLE);
        }
      }
      else
      {
        USCI0_TWI_AcknowledgeConfig(DISABLE);
        return Status_ERROR;
      }
      return Status_BUSY;
    }
    else if(USCI0_GetTWIStatus(USCI0_TWI_SlaveIdle) == SET)
    {
      if(USCI0_HANDLE->RxXferCount == USCI0_HANDLE->RxXferSize - 1)
      {
				*(USCI0_HANDLE->pRxBuffPtr.Size_u8 + USCI0_HANDLE->RxXferCount) = US0CON3;
				USCI0_HANDLE->RxXferCount++;
				/* Disable AA enable bit, reply to the host UACK */
				USCI0_TWI_AcknowledgeConfig(DISABLE);
				USCI0_HANDLE->RxState = USCI0_STATE_READY;
				return Status_OK;
      }
      else
      {
				/* Disable AA enable bit */
				USCI0_TWI_AcknowledgeConfig(DISABLE);
				USCI0_HANDLE->RxState = USCI0_STATE_ERROR;
				return Status_ERROR;
      }
    }
    else
    {
			USCI0_HANDLE->RxState = USCI0_STATE_ERROR;
			/* Disable AA enable bit */
			USCI0_TWI_AcknowledgeConfig(DISABLE);
			return Status_ERROR;
    }
  }
  else if(USCI0_HANDLE->RxState == USCI0_STATE_WAIT)
  {
    USCI0_HANDLE->RxState = USCI0_STATE_BUSY;
    return Status_BUSY;
  }
  else
  {
    return Status_ERROR;
  }
}

/******************************* UART function ************************************/
/**
 * @brief  UART Initialization Configuration Function
 * @param  UARTFsys[in]: System clock frequency
 * @param  BaudRate[in]: Baud rate
 * @param  Mode[in]: UART0 working mode
 *          - USCI0_UART_Mode_8B: UART set to 8-bit mode
 *          - USCI0_UART_Mode_10B: UART set to 10-bit mode
 *          - USCI0_UART_Mode_11B: UART set to 11-bit mode
 * @param  RxMode[in]: Receive enable selection
 *          - USCI0_UART_RX_ENABLE: UART allows reception
 *          - USCI0_UART_RX_DISABLE: UART prohibits reception
 * @retval None
 */
void USCI0_UART_Init(uint32_t UARTFsys, uint32_t BaudRate, USCI0_UART_Mode_TypeDef Mode,
                     USCI0_UART_RX_TypeDef RxMode)
{
  OTCON |= 0x30;
  US0CON0 = US0CON0 & 0X0F | Mode | RxMode;

  if(Mode == USCI0_UART_Mode_8B)
  {
    if(BaudRate == USCI0_UART_BaudRate_FsysDIV12)
    {
      US0CON0 &= 0XDF;
    }
    else if(BaudRate == USCI0_UART_BaudRate_FsysDIV4)
    {
      US0CON0 |= 0X20;
    }
  }
  else
  {
    US0CON2 = UARTFsys / BaudRate / 256;
    US0CON1 = UARTFsys / BaudRate % 256;
  }
}

/**
 * @brief  USCI0 UART1 Send 8-bit Data
 * @param  Data[in]:Data to be sent
 * @retval None
 */
void USCI0_UART_SendData8(uint8_t Data)
{
  US0CON3 = Data;
}

/**
 * @brief  Get the value from US0CON3
 * @param  None
 * @retval 8-bit data received by UART
 */
uint8_t USCI0_UART_ReceiveData8(void)
{
  return US0CON3;
}

/**
 * @brief  UART Send 9-bit Data
 * @param  Data[in]: Data to be sent
 * @retval None
 */
void USCI0_UART_SendData9(uint16_t Data)
{
  uint8_t Data_9Bit;
  Data_9Bit = (Data >> 8);

  if(Data_9Bit)
  {
    US0CON0 |= 0x08;
  }
  else
  {
    US0CON0 &= 0xf7;
  }

  US0CON3 = (uint8_t)Data;
}

/**
 * @brief  Get the value from US0CON3 and the ninth bit
 * @param  None
 * @retval Received data
 */
uint16_t USCI0_UART_ReceiveData9(void)
{
  uint16_t Data9;
  Data9 = US0CON3 + (((uint16_t)(US0CON0 & 0X04) & 0x00FF) << 6);
  return Data9;
}

/**
 * @brief  Send a large amount of data in UART polling mode
 * @param  USCI0_HANDLE[in]:Pointer to structure UART0_HandleInfoDef
 * @param  pData[out]:Storage Area for Received Data
 * @param  Size[in]:Amount of Data to be Received
 * @param  timeout[in]:Timeout Time Setting
 * @retval Function Execution Status
 *          - Status_ERROR:ERROR
 *          - Status_OK:OK
 *          - Status_BUSY:BUSY
 *          - Status_TIMEOUT:TIMEOUT
 */
StatusTypeDef USCI0_UART_Transmit(USCI0_HandleInfoDef* USCI0_HANDLE, uint8_t* pData, uint8_t Size, uint32_t Timeout)
{
  uint32_t delaytime = 0;
  /* Check if a sending process is ongoing */
  if(USCI0_HANDLE->TxState == USCI0_STATE_READY)
  {
    /* Check if the amount of data to be sent is 0 */
    if((IE1 & 0x01 != 0) || (Size == 0U))
    {
      return  Status_ERROR;
    }
		/* The sending process is busy */
		USCI0_HANDLE->TxState = USCI0_STATE_BUSY;			
		/* Clear the transmission interrupt flag before sending, write 1/0 to clear */
		USCI0_ClearFlag(USCI0_UART_FLAG_TI);
		/* Point to the address of the data to be sent */
		USCI0_HANDLE->pTxBuffPtr.Size_u8 = pData;
		/* Update the amount of data to be sent */
		USCI0_HANDLE->TxXferSize = Size;
		/* Zero the send counter */
		USCI0_HANDLE->TxXferCount = 0;

    while(USCI0_HANDLE->TxXferCount < USCI0_HANDLE->TxXferSize)/* Determine if all data has been received */
    {
      if((US0CON0 & 0xC0) == USCI0_UART_Mode_11B)
      {
        /* Send 9-bit data */
        USCI0_UART_SendData9(*(USCI0_HANDLE->pTxBuffPtr.Size_u16 + USCI0_HANDLE->TxXferCount));
      }
      else
      {
        /* Send 8-bit data */
        USCI0_UART_SendData8(*(USCI0_HANDLE->pTxBuffPtr.Size_u8 + USCI0_HANDLE->TxXferCount));
      }

      /* Wait for transmission to complete */
      delaytime = 0;
      while(!(US0CON0 & 0x02))
      {
        if(delaytime++ > Timeout)
        {
					/* Transmission timeout */
					USCI0_HANDLE->TxState = USCI0_STATE_TIMEOUT;
					return Status_TIMEOUT;
        }
      }

	/* Clear the transmission interrupt flag, write 1/0 to clear */
	USCI0_ClearFlag(USCI0_UART_FLAG_TI);
	/* Count the amount of data sent */
	USCI0_HANDLE->TxXferCount ++;
    }

    if(USCI0_HANDLE->TxXferCount == USCI0_HANDLE->TxXferSize)
    {
		/* Transmission complete */
		USCI0_HANDLE->TxState = USCI0_STATE_READY;
      return Status_OK;
    }
    else
    {
		/* Transmission error occurred */
		USCI0_HANDLE->TxState = USCI0_STATE_ERROR;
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
 * @param  USCI0_HANDLE[in]:Pointer to structure UART0_HandleInfoDef
 * @param  pData[out]:Storage Area for Received Data
 * @param  Size[in]:Amount of Data to be Received
 * @retval Function Execution Status
 *          - Status_ERROR:ERROR
 *          - Status_OK:OK
 *          - Status_BUSY:BUSY
 */
StatusTypeDef USCI0_UART_Transmit_IT(USCI0_HandleInfoDef* USCI0_HANDLE, uint8_t* pData, uint8_t Size)
{
  /* Check if a sending process is ongoing */
  if(USCI0_HANDLE->TxState == USCI0_STATE_READY)
  {
    /* If USCI0 interrupt is not enabled or the amount of data to be sent is 0, return an error */
    if(((IE1 & 0x01) == 0) || (Size == 0U))
    {
      return Status_ERROR;
    }

		USCI0_HANDLE->TxState = USCI0_STATE_BUSY;
		/* Point to the address of the data to be sent */
		USCI0_HANDLE->pTxBuffPtr.Size_u8 = pData;
		/* Update the amount of data to be sent */
		USCI0_HANDLE->TxXferSize = Size;
		/* Zero the send counter */
		USCI0_HANDLE->TxXferCount = 0;

    /* Send the 1st frame of data */
    if((US0CON0 & 0xC0) == USCI0_UART_Mode_11B)
    {
      /* Send 9-bit data */
      USCI0_UART_SendData9(*(USCI0_HANDLE->pTxBuffPtr.Size_u16 + USCI0_HANDLE->TxXferCount));
    }
    else
    {
      /* Send 8-bit data */
      USCI0_UART_SendData8(*(USCI0_HANDLE->pTxBuffPtr.Size_u8 + USCI0_HANDLE->TxXferCount));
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
 * @param  USCI0_HANDLE[in]:Pointer to structure UART0_HandleInfoDef
 * @retval Function Execution Status
 *          - Status_ERROR:ERROR
 *          - Status_OK:OK
 *          - Status_BUSY:BUSY
 */
StatusTypeDef USCI0_UART_Transmit_IRQHandler(USCI0_HandleInfoDef* USCI0_HANDLE)
{
  /* In the sending thread */
  if(USCI0_HANDLE->TxState == USCI0_STATE_BUSY)
  {
    USCI0_HANDLE->TxXferCount++;
    /* Determine if the last transmission was the last time */
    if(USCI0_HANDLE->TxXferCount < USCI0_HANDLE->TxXferSize)
    {
      /* If the amount of data to be sent is not 0, continue sending */
      if((US0CON0 & 0xC0) == USCI0_UART_Mode_11B)
      {
        /* Send 9-bit data */
        USCI0_UART_SendData9(*(USCI0_HANDLE->pTxBuffPtr.Size_u16 + USCI0_HANDLE->TxXferCount));
      }
      else
      {
        /* Send 8-bit data */
        USCI0_UART_SendData8(*(USCI0_HANDLE->pTxBuffPtr.Size_u8 + USCI0_HANDLE->TxXferCount));
      }
      return Status_BUSY;
    }
    else if(USCI0_HANDLE->TxXferCount == USCI0_HANDLE->TxXferSize)
    {
      /* Transmission complete */
      USCI0_HANDLE->TxState = USCI0_STATE_READY;
      return Status_OK;
    }
    else
    {
      /* If the amount of data to be sent is 0 and data is still being sent, return an error */
      USCI0_HANDLE->TxState = USCI0_STATE_ERROR;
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
 * @param  USCI0_HANDLE[in]:Pointer to structure UART0_HandleInfoDef
 * @param  pData[out]:Storage Area for Received Data
 * @param  Size[in]:Amount of Data to be Received
 * @param  timeout[in]:Timeout Time Setting
 * @retval Function Execution Status
 *          - Status_ERROR:ERROR
 *          - Status_OK:OK
 *          - Status_BUSY:BUSY
 *          - Status_TIMEOUT:TIMEOUT
 */
StatusTypeDef USCI0_UART_Receive(USCI0_HandleInfoDef* USCI0_HANDLE, uint8_t* pData, uint8_t Size, uint32_t Timeout)
{
  uint32_t delaytime = 0;
  /* Check if a reception process is ongoing */
  if(USCI0_HANDLE->RxState == USCI0_STATE_READY)
  {
    /* Check the size of the received data and whether the receive enable is active */
    if((IE1 & 0x01 != 0) || (Size == 0U) || ((US0CON0 & 0x10) != USCI0_UART_RX_ENABLE))
    {
      return  Status_ERROR;
    }
		/* The receiving process is busy */
		USCI0_HANDLE->RxState = USCI0_STATE_BUSY;			
		/* Clear the receive interrupt flag before receiving */
		USCI0_ClearFlag(USCI0_UART_FLAG_RI);
		/* Point to the address of the data to be received */
		USCI0_HANDLE->pRxBuffPtr.Size_u8 = pData;
		/* Update the amount of data to be received */
		USCI0_HANDLE->RxXferSize = Size;
		/* Zero the receive counter */
		USCI0_HANDLE->RxXferCount = 0;

    while(USCI0_HANDLE->RxXferCount < USCI0_HANDLE->RxXferSize) /* Determine if all data has been received */
    {
      if(USCI0_GetFlagStatus(USCI0_UART_FLAG_RI)) /* Check the receive flag */
      {
				/* Clear the receive flag */
				USCI0_ClearFlag(USCI0_UART_FLAG_RI);

        /* If the amount of data to be received is not 0, continue receiving */
        if((US0CON0 & 0xC0) == USCI0_UART_Mode_11B)
        {
          /* Receive 9-bit data */
          *(USCI0_HANDLE->pRxBuffPtr.Size_u16 + USCI0_HANDLE->RxXferCount) = USCI0_UART_ReceiveData9();
        }
        else
        {
          /* Receive 8-bit data */
          *(USCI0_HANDLE->pRxBuffPtr.Size_u8 + USCI0_HANDLE->RxXferCount) = USCI0_UART_ReceiveData8();
        }

			/* Count the amount of data received */
			USCI0_HANDLE->RxXferCount++;
			/* Upon receiving data, reset the timeout counter */
			delaytime = 0;
      }
      if(delaytime++ > Timeout)/* Timer overflow */
      {
				/* Receiving timeout */
				USCI0_HANDLE->RxState = USCI0_STATE_TIMEOUT;
				return Status_TIMEOUT;
      }
    }

    if(USCI0_HANDLE->RxXferCount == USCI0_HANDLE->RxXferSize)
    {
			/* Reception complete */
			USCI0_HANDLE->RxState = USCI0_STATE_READY;
			return Status_OK;
    }
    else
    {
			/* Reception error occurred */
			USCI0_HANDLE->RxState = USCI0_STATE_ERROR;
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
 * @param  USCI0_HANDLE[in]:Pointer to structure UART0_HandleInfoDef
 * @param  pData[out]:Storage Area for Received Data
 * @param  Size[in]:Amount of Data to be Received
 * @retval Function Execution Status
 *          - Status_ERROR:ERROR
 *          - Status_OK:OK
 *          - Status_BUSY:BUSY
 */
StatusTypeDef USCI0_UART_Receive_IT(USCI0_HandleInfoDef* USCI0_HANDLE, uint8_t* pData, uint8_t Size)
{
  /* Check if a reception process is ongoing */
  if(USCI0_HANDLE->RxState == USCI0_STATE_READY)
  {
    /* Check if USCI0_UART interrupt is enabled, or the amount of data to be sent is 0 or if the receive enable is active, return an error */
    if(((IE1 & 0x01) == 0) || (Size == 0U) || ((US0CON0 & 0x10) != USCI0_UART_RX_ENABLE))
    {
      return Status_ERROR;
    }

		USCI0_HANDLE->RxState = USCI0_STATE_BUSY;
		/* Point to the address where the received data will be stored */
		USCI0_HANDLE->pRxBuffPtr.Size_u8 = pData;
		/* Update the amount of data to be received */
		USCI0_HANDLE->RxXferSize = Size;
		/* Zero the receive counter */
		USCI0_HANDLE->RxXferCount = 0;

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
 * @param  USCI0_HANDLE[in]:Pointer to structure UART0_HandleInfoDef
 * @retval Function Execution Status
 *          - Status_ERROR:ERROR
 *          - Status_OK:OK
 *          - Status_BUSY:BUSY
 */
StatusTypeDef USCI0_UART_Receive_IRQHandler(USCI0_HandleInfoDef* USCI0_HANDLE)
{
  /* Check if a reception process is ongoing */
  if(USCI0_HANDLE->RxState == USCI0_STATE_BUSY)
  {
    /* In the reception thread, check if the amount of data to be received is 0 */
    if(USCI0_HANDLE->RxXferCount < USCI0_HANDLE->RxXferSize)
    {
      /* If the amount of data to be received is not 0, continue receiving */
      if((US0CON0 & 0xC0) == USCI0_UART_Mode_11B)
      {
        /* Receive 9-bit data */
        *(USCI0_HANDLE->pRxBuffPtr.Size_u16 + USCI0_HANDLE->RxXferCount) = USCI0_UART_ReceiveData9();
      }
      else
      {
        /* Receive 8-bit data */
        *(USCI0_HANDLE->pRxBuffPtr.Size_u8 + USCI0_HANDLE->RxXferCount) = USCI0_UART_ReceiveData8();
      }
      USCI0_HANDLE->RxXferCount ++;
      /* Determine if the last transmission was the last time */
      if(USCI0_HANDLE->RxXferCount == USCI0_HANDLE->RxXferSize)
      {
        /* Reception complete */
        USCI0_HANDLE->RxState = USCI0_STATE_READY;
        return Status_OK;
      }
      return Status_BUSY;
    }
    else
    {
      /* If the amount of data to be received is 0 and data is still being received, return an error */
      USCI0_HANDLE->RxState = USCI0_STATE_ERROR;
      return Status_ERROR;
    }
  }
  else
  {
    return Status_BUSY;
  }
}

/********************************* Interrupt-related function for UART operations *************************************************
/**
 * @brief  USCI0 Interrupt Initialization
 * @param  NewState[in]:new state of the USCI0 interrupts.
 *                  - DISABLE:Function disable
 *                  - ENABLE:Function enable
 * @param  Priority[in]: Interrupt Priority Selection.
 *          - LOW:LOW
 *          - HIGH:HIGH
 * @retval None
 */  
void USCI0_ITConfig(FunctionalState NewState, PriorityStatus Priority)
{
  if(NewState != DISABLE)
  {
    IE1 |= 0x01;
  }
  else
  {
    IE1 &= 0xFE;
  }

  /************************************************************/
  if(Priority != LOW)
  {
    IP1 |= 0x01;
  }
  else
  {
    IP1 &= 0xFE;
  }
}

/**
 * @brief  Get USCI0 Flag Status
 * @param  USCI0_FLAG[in]: The flag bit to be obtained
 *              - USCI0_SPI_FLAG_SPIF: SPI data transfer flag SPIF
 *              - USCI0_SPI_FLAG_WCOL: SPI write collision flag WCOL
 *              - USCI0_SPI_FLAG_TXE: SPI transmit buffer empty flag TXE
 *              - USCI0_TWI_FLAG_TWIF: TWI interrupt flag TWIF
 *              - USCI0_TWI_FLAG_GCA: TWI general call address flag GCA
 *              - USCI0_TWI_FLAG_MSTR: TWI master/slave flag MSTR
 *              - USCI0_TWI_FLAG_TXRXnE: TWI transmit/receive flag
 *              - USCI0_UART_FLAG_RI: UART receive interrupt flag RI
 *              - USCI0_UART_FLAG_TI: UART transmit interrupt flag TI
 * @retval USCI0 Interrupt Flag Status.
 *          - RESET
 *          - SET
 */
FlagStatus USCI0_GetFlagStatus(USCI0_Flag_TypeDef USCI0_FLAG)
{
  FlagStatus bitstatus = RESET;
  if((OTCON & 0x30)==0x10)      /* SPI mode */
  {
#if defined(SC95F8x1x) || defined(SC95F7x1x) || defined(SC95FWxx)
    
    if((USCI0_FLAG == USCI0_SPI_FLAG_SPIF) || (USCI0_FLAG == USCI0_SPI_FLAG_WCOL))
            
#elif   defined(SC95F8x2x) || defined(SC95F7x2x) || defined(SC95F8x3x) || defined(SC95F7x3x) || defined (SC95F8x6x) || defined (SC95F7x6x)\
    || defined (SC95F8x1xB) || defined (SC95F7x1xB)   || defined (SC95F7619B) || defined(SC95FS52x) || defined (SC95R602)  || defined (SC95R605) \
    || defined	(SC95F8x7x) || defined(SC95F7x7x)|| defined(SC95R503)  || defined	(SC95R506) 
      
      if((USCI0_FLAG == USCI0_SPI_FLAG_SPIF) || (USCI0_FLAG == USCI0_SPI_FLAG_WCOL) || (USCI0_FLAG == USCI0_SPI_FLAG_TXE))
#endif	
      {
        if((USCI0_FLAG & US0CON1) != (uint8_t)RESET)
        {
          bitstatus = SET;
        }
        else
        {
          bitstatus = RESET;
        }		
      }	
  }else if((OTCON & 0x30)==0x20)  /* TWI mode */
  {
    if(USCI0_FLAG == USCI0_TWI_FLAG_TXRXnE)
    {
      if((USCI0_FLAG & US0CON1) != (uint8_t)RESET)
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
      if((USCI0_FLAG & US0CON0) != (uint8_t)RESET)
      {
        bitstatus = SET;
      }
      else
      {
        bitstatus = RESET;
      }
    }
  }else if((OTCON & 0x30)==0x30)  /* UART mode */
  {
    if((USCI0_FLAG & US0CON0) != (uint8_t)RESET)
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
 * @brief  Clear USCI0 Flag Status
 * @param  USCI0_FLAG[in]: The flag bit to be cleared
 *              - USCI0_SPI_FLAG_SPIF: SPI data transfer flag SPIF
 *              - USCI0_SPI_FLAG_WCOL: SPI write collision flag WCOL
 *              - USCI0_SPI_FLAG_TXE: SPI transmit buffer empty flag TXE
 *              - USCI0_TWI_FLAG_TWIF: TWI interrupt flag TWIF
 *              - USCI0_TWI_FLAG_GCA: TWI general call address flag GCA
 *              - USCI0_TWI_FLAG_MSTR: TWI master/slave flag MSTR
 *              - USCI0_TWI_FLAG_TXRXnE: TWI transmit/receive flag
 *              - USCI0_UART_FLAG_RI: UART receive interrupt flag RI
 *              - USCI0_UART_FLAG_TI: UART transmit interrupt flag TI
 * @retval None
 */
void USCI0_ClearFlag(USCI0_Flag_TypeDef USCI0_FLAG)
{
  if((OTCON & 0x30)==0x10)  /* SPI mode */
  {
#if defined(SC95F8x1x) || defined(SC95F7x1x) || defined(SC95FWxx)
    
    if((USCI0_FLAG == USCI0_SPI_FLAG_SPIF) || (USCI0_FLAG == USCI0_SPI_FLAG_WCOL))
            
#elif defined(SC95F8x2x) || defined(SC95F7x2x) || defined(SC95F8x3x) || defined(SC95F7x3x) || defined (SC95F8x6x) || defined (SC95F7x6x)\
  || defined (SC95F8x1xB) || defined (SC95F7x1xB) || defined (SC95F7619B) || defined(SC95FS52x) || defined (SC95R602)  || defined (SC95R605) \
  || defined	(SC95F8x7x) || defined(SC95F7x7x)|| defined(SC95R503)  || defined	(SC95R506) 
    
    if((USCI0_FLAG == USCI0_SPI_FLAG_SPIF) || (USCI0_FLAG == USCI0_SPI_FLAG_WCOL) || (USCI0_FLAG == USCI0_SPI_FLAG_TXE))
#endif
    {
			/* Operation register US0CON1 */
			US0CON1 &= (~USCI0_FLAG);
    }

  }else if((OTCON & 0x30)==0x20)  /* TWI mode */
  {	
    if(USCI0_FLAG == USCI0_TWI_FLAG_TXRXnE)
    {
			/* Operation register US0CON1 */
			US0CON1 &= (~USCI0_FLAG);
    }
    else
    {
			/* Operation register US0CON0 */
			US0CON0 &= (~USCI0_FLAG);
    }	
  }else if((OTCON & 0x30)==0x30)  /* UART mode */
  {
    if((USCI0_FLAG == USCI0_UART_FLAG_TI) || (USCI0_FLAG == USCI0_UART_FLAG_RI))
    {
#if defined(SC95F8x3x) || defined(SC95F7x3x) || defined (SC95F8x6x) || defined (SC95F7x6x)  || defined (SC95F8x1xB) || defined (SC95F7x1xB)\
    || defined (SC95R602)  || defined (SC95R605) || defined (SC95F8x7x) || defined (SC95F7x7x)|| defined(SC95R503)  || defined	(SC95R506) 
      if(((USCI0_FLAG & USCI0_UART_FLAG_TI)&US0CON0))
      {
        US0CON0 &=0xFE;
      }
      if(((USCI0_FLAG & USCI0_UART_FLAG_RI)&US0CON0))
      {
        US0CON0 &=0xFD;
      }		
#else    
/* Write 0 to clear */
US0CON0 &= (~USCI0_FLAG);
#endif
    }	
  }
}

/**
 * @brief  TWI send address, read and write type
 * @param  Addr[in]: The address to be sent 0~127
 * @param  RW[in]: Read and write type
 *              - USCI0_TWI_Write: Write operation
 *              - USCI0_TWI_Read: Read operation
 * @retval None
 */	
void USCI0_TWI_SendAddr(uint8_t Addr, USCI0_TWI_RWType RW)
{
  US0CON3 = (Addr << 1) | RW;
}

#if defined(SC95F8x2x) || defined(SC95F7x2x) || defined(SC95FS52x)
/**
 * @brief  Smart card initialization configuration function 
 * @param  ClockEnable[in]: new state of the Clock
 *              - DISABLE:Function disable
 *              - ENABLE:Function enable
 * @param  ErrorSignal[in]: ErrorSignal length
 *              - USCI0_SC_ERS_2_ETU: Stop and Error Signal length are both 2 ETUs
 *              - USCI0_SC_ERS_1P5_ETU: Stop and Error Signal length are both 1.5 ETUs
 *              - USCI0_SC_ERS_1_ETU: Stop and Error Signal length are both 1 ETU
 * @param  TrenMode[in]: Transmission/reception enable, only one of sending and receiving can be selected
 *              - USCI0_SC_RECE: Receive enable, send prohibited
 *              - USCI0_SC_SEND: Send enable, receive prohibited
 * @param  ConsMod[in]: Coding method selection
 *              - USCI0_SC_Cons_Forward: Forward agreement method, logical level is consistent with the actual
 *              - USCI0_SC_Cons_Reverse: Reverse agreement method, logical level is opposite to the actual
 * @param  ReSend[in]: new state of data transmission and reception verification error retransmission
 *              - DISABLE: Function disable
 *              - ENABLE: Function enable
 * @param  CheckType[in]: Check type
 *              - USCI0_SC_NoCheck: No check
 *              - USCI0_SC_EvenCheck: Even check
 * @retval None
 */	
void USCI0_SC_Init(FunctionalState ClockEnable,
                   USCI0_SC_ERS_TypeDef ErrorSignal,
                   USCI0_SC_TREN_TypeDef TrenMode,
                   USCI0_SC_CONS_TypeDef ConsMode,
                   FunctionalState ReSend,
                   USCI0_SC_Check_TypeDef CheckType)
{
  if(ClockEnable != DISABLE)
  {
    US0CON0 |= 0x40;
  }
  else
  {
    US0CON0 &= ~0x40;
  }

  US0CON0 &= ~0x3d;
  US0CON0 |= TrenMode | ConsMode | CheckType | (ErrorSignal << 3);

  if(ReSend != DISABLE)
  {
    US0CON0 |= 0x02;
  }
  else
  {
    US0CON0 &= ~0x02;
  }
}

/**
 * @brief  Smart card extended protection time setting
 * @param  EgtCount[in]: Extended protection time count: EgtCount ETUs
 * @retval None
 */	
void USCI0_SC_EGT(uint8_t EgtCount)
{
  US0CON4 = EgtCount;
}

/**
 * @brief  ETU setting, setting the time length of one ETU
 * @param  SC_PrescalerSelection[in]: SC Clock source
 *              - USCI0_SC_PRESSEL_FSYS_D2: SC prescaler set to Fsys/1
 *              - USCI0_SC_PRESSEL_FSYS_D4: SC prescaler set to Fsys/4
 *              - USCI0_SC_PRESSEL_FSYS_D6: SC prescaler set to Fsys/6
 *              - USCI0_SC_PRESSEL_FSYS_D8: SC prescaler set to Fsys/8
 *              - USCI0_SC_PRESSEL_FSYS_D10: SC prescaler set to Fsys/10
 *              - USCI0_SC_PRESSEL_FSYS_D12: SC prescaler set to Fsys/12
 *              - USCI0_SC_PRESSEL_FSYS_D14: SC prescaler set to Fsys/14
 *              - USCI0_SC_PRESSEL_FSYS_D16: SC prescaler set to Fsys/16
 *              - USCI0_SC_PRESSEL_FSYS_D18: SC prescaler set to Fsys/18
 *              - USCI0_SC_PRESSEL_FSYS_D20: SC prescaler set to Fsys/20
 *              - USCI0_SC_PRESSEL_FSYS_D22: SC prescaler set to Fsys/22
 *              - USCI0_SC_PRESSEL_FSYS_D24: SC prescaler set to Fsys/24
 *              - USCI0_SC_PRESSEL_FSYS_D26: SC prescaler set to Fsys/26
 *              - USCI0_SC_PRESSEL_FSYS_D28: SC prescaler set to Fsys/28
 *              - USCI0_SC_PRESSEL_FSYS_D30: SC prescaler set to Fsys/30
 *              - USCI0_SC_PRESSEL_FSYS_D32: SC prescaler set to Fsys/32
 * @param  EtuCk[in]: One ETU is (EtuCk+1) SC Clock. Must be greater than 0x004
 * @retval None
 */	
void USCI0_SC_ETU_SET(USCI0_SC_PresSel_TypeDef SC_PrescalerSelection, uint16_t EtuCk)
{
  US0CON2 = (EtuCk >> 8);
  US0CON1 = (uint8_t)EtuCk;
  US0CON2 = (SC_PrescalerSelection << 4);
}

/**
 * @brief  Smart card function switch function
 * @param  NewState[in]: new state of the SC peripheral.
 *                  - DISABLE: Function disable
 *                  - ENABLE: Function enable
 * @retval None
 */ 
void USCI0_SC_Cmd(FunctionalState NewState)
{
  if(NewState == DISABLE)
  {
    US0CON0 &= 0X7F;
  }
  else
  {
    US0CON0 |= 0x80;
  }
}

/**
 * @brief  Get SC flag status
 * @param  USCI0_SC_FLAG[in]: The flag bit to be obtained
 *              - USCI0_SC_FLAG_TC: Transmission complete flag, set to 1 by hardware upon completion of transmission, software reset required
 *              - USCI0_SC_FLAG_RC: Reception complete flag, set to 1 by hardware upon completion of reception, software reset required
 *              - USCI0_SC_FLAG_WTRT: Waiting for data retransmission flag
 *              - USCI0_SC_FLAG_TBUSY: Data transmission busy flag
 *              - USCI0_SC_FLAG_RBUSY: Data reception busy flag
 *              - USCI0_SC_FLAG_WTER: Waiting for timeout flag
 *              - USCI0_SC_FLAG_FER: Frame error reception flag
 *              - USCI0_SC_FLAG_TPER: Transmission data parity error flag
 *              - USCI0_SC_FLAG_RPER: Reception data parity error flag
 *              - USCI0_SC_FLAG_ROVF: Reception overflow flag
 * @retval USCI0 Interrupt Flag Status.
 *          - RESET
 *          - SET
 */
FlagStatus USCI0_SC_GetFlagStatus(USCI0_SC_Flag_TypeDef USCI0_SC_FLAG)
{
  // 	  Control bit for register switching:
  // 	  0 :US0CON5 (B7H) is the read/write status register
  // 	  1 :US0CON5 (B7H) is the read/write error information register
  US0CON5 |= (USCI0_SC_FLAG & 0X80);
  return USCI0_SC_FLAG & US0CON5;
}

/**
 * @brief  USCI0 SC sends 8-bit data
 * @param  Data[in]: The data to be sent
 * @retval None
 */ 
void USCI0_SC_SendData(uint8_t Data)
{
  US0CON3 = Data;
}

/**
 * @brief  Obtain the value in the receive buffer
 * @param  None
 * @retval The received data
 */
uint8_t USCI0_SC_ReceiveData(void)
{
  return US0CON3;
}

#endif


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
