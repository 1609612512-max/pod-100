/**
 ******************************************************************************
 * @file    sc95f_timer2.c
 * @author  SOC AE Team
 * @version V1.1.0
 * @date    2026-2-28
 * @brief   TIM2 function module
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
#include "sc95f_timer2.h"

/** @addtogroup sc95f_StdPeriph_Driver
 * @{
 */

/** @defgroup TIM
 * @brief TIM driver modules
 * @{
 */

/** @defgroup TIM_Functions
 * @{
 */
 
/** @defgroup TIM_Group1 Configuration of the TIM computation unit functions
 *  @brief   Configuration of the TIM computation unit functions
 *
@verbatim
 ===============================================================================
                     ##### TIM configuration functions #####
 ===============================================================================
@endverbatim
  * @{
  */
  
/**
 * @brief  DeInitializes the TIMER2 peripheral
 * @param  None
 * @retval None
 */
void TIM2_DeInit()
{
  /* Select TIMER2 */
  TXINX = 0x02; 
  TXCON = 0X00;
  TXMOD = 0X00;
  RCAPXH = 0X00;
  RCAPXL = 0X00;
  THX = 0X00;
  TLX = 0X00;
  IE &= 0XDF;
  IP &= 0XDF;
  ET2 = 0;
  IPT2 = 0;
}

/**
 * @brief  TIMER2 Prescaler Selection
 * @param  TIM2_PrescalerSelection[in]:Prescaler Selection
 *          - TIM2_PRESSEL_FSYS_D12:TIMER2 counter source is derived from Fsys/12
 *          - TIM2_PRESSEL_FSYS_D1:TIMER2 counter source is derived from Fsys
 * @retval None
 */
void TIM2_PrescalerSelection(TIM2_PresSel_TypeDef TIM2_PrescalerSelection)
{
  TXINX = 0x02;

  if(TIM2_PrescalerSelection == TIM2_PRESSEL_FSYS_D12)
  {
    TXMOD &= 0X7F;
  }
  else if(TIM2_PrescalerSelection == TIM2_PRESSEL_FSYS_D1)
  {
    TXMOD |= 0X80;
  }
}

/**
 * @brief  Initializes the time base unit of TIMER2
 * @param  TIM2_PrescalerSelection[in]:Prescaler Selection
 *          - TIM2_PRESSEL_FSYS_D12:TIMER2 counter source is derived from Fsys/12
 *          - TIM2_PRESSEL_FSYS_D1:TIMER2 counter source is derived from Fsys
 * @param  TIM2_CountMode[in]:Counting/Timing Mode Selection
 *          - TIM2_MODE_TIMER:TIMER2 is used as a timer
 *          - TIM2_MODE_COUNTER:TIMER2 is used as a counter
 * @param  TIM2_CountDirection[in]:Select Timer Counting Direction
 *          - TIM2_COUNTDIRECTION_UP:Up-Counting Mode Selection
 *          - TIM2_COUNTDIRECTION_DOWN_UP:Up/Down Counting Mode
 * @retval None
 */
void TIM2_TimeBaseInit(TIM2_PresSel_TypeDef
                       TIM2_PrescalerSelection,
                       TIM2_CountMode_TypeDef TIM2_CountMode,
                       TIM2_CountDirection_TypeDef TIM2_CountDirection)
{
  TXINX = 0x02;
  /* Backward Compatible Function Usage */
  if((TIM2_CountMode == TIM2_COUNTDIRECTION_UP) || (TIM2_CountMode == TIM2_COUNTDIRECTION_DOWN_UP))
  {
    /* The first parameter is Counting/Timing Mode Selection */
    if(TIM2_PrescalerSelection == TIM2_MODE_TIMER)
    {
      TXCON &= 0XFD;
    }
    else if(TIM2_PrescalerSelection == TIM2_MODE_COUNTER)
    {
      TXCON |= 0X02;
    }
    /* The second parameter is Counting Direction Selection */
    if(TIM2_CountMode == TIM2_COUNTDIRECTION_UP)
    {
      TXMOD &= 0XFE;
    }
    else if(TIM2_CountMode == TIM2_COUNTDIRECTION_DOWN_UP)
    {
      TXMOD |= 0X01;
    }
  }
  /* In the new version of the function, the number of input parameters has been expanded from two to three */
  else 
  {
    /* Prescaler Configuration */
    if(TIM2_PrescalerSelection == TIM2_PRESSEL_FSYS_D12)
    {
      TXMOD &= 0X7F;
    }
    else if(TIM2_PrescalerSelection == TIM2_PRESSEL_FSYS_D1)
    {
      TXMOD |= 0X80;
    }
    /* Timer Mode Configuration */
    if(TIM2_CountMode == TIM2_MODE_TIMER)
    {
      TXCON &= 0XFD;
    }
    else if(TIM2_CountMode == TIM2_MODE_COUNTER)
    {
      TXCON |= 0X02;
    }
    if(TIM2_CountDirection == TIM2_COUNTDIRECTION_UP)
    {
      TXMOD &= 0XFE;
    }
    else if(TIM2_CountDirection == TIM2_COUNTDIRECTION_DOWN_UP)
    {
      TXMOD |= 0X01;
    }
  }
}

/**
 * @brief  TIMER2 Working Mode 0 Configuration Function
 * @param  TIM2_SetCounter[in]:Configure Initial Count Value
 * @retval None
 */ 
void TIM2_WorkMode0Config(uint16_t TIM2_SetCounter)
{
  TXINX = 0x02;
  CP = 1;
  TLX = TIM2_SetCounter % 256;
  THX = TIM2_SetCounter / 256;
}

/**
 * @brief  TIMER2 Working Mode 1 Configuration Function
 * @param  TIM2_SetCounter[in]:Configure Initial Count Value
 * @retval None
 */
void TIM2_WorkMode1Config(uint16_t TIM2_SetCounter)
{
  TXINX = 0x02;
  RCAPXL = TIM2_SetCounter % 256;
  RCAPXH = TIM2_SetCounter / 256;

  TLX = RCAPXL;
  THX = RCAPXH;
}

/**
 * @brief  TIMER2 Working Mode 3 Configuration Function
 * @param  TIM2_SetCounter[in]:Configure Initial Count Value
 * @retval None
 */
void TIM2_WorkMode3Config(uint16_t TIM2_SetCounter)
{
  TXINX = 0x02;
  RCAPXL = TIM2_SetCounter % 256;
  RCAPXH = TIM2_SetCounter / 256;
  TXMOD |= 0X02;
}

/**
 * @brief  TIMER2 Working Mode Configuration Function
 * @param  TIM2_WorkMode[in]:TIMER0 Operation Mode Selection
 *          - TIM2_WORK_MODE0:Select TIMER2 Working Mode 0
 *          - TIM2_WORK_MODE1:Select TIMER2 Working Mode 1
 *          - TIM2_WORK_MODE3:Select TIMER2 Working Mode 3
 * @param  TIM2_SetCounter1[in]:TIMER2 Initial Value Configuration
 * @retval None
 */
void TIM2_WorkModeConfig(TIM2_WorkMode_TypeDef TIM2_WorkMode, uint16_t TIM2_SetCounter)
{
  switch(TIM2_WorkMode)
  {
    case TIM2_WORK_MODE0:
      TIM2_WorkMode0Config(TIM2_SetCounter);
      break;

    case TIM2_WORK_MODE1:
      TIM2_WorkMode1Config(TIM2_SetCounter);
      break;

    case TIM2_WORK_MODE3:
      TIM2_WorkMode3Config(TIM2_SetCounter);
      break;

    default:
      break;
  }
}

/**
 * @brief  TIMER2_EXEN2 Configuration Function
 * @param  NewState[in]:EXEN2 Enable Selection
 *                  - DISABLE:Function disable
 *                  - ENABLE:Function enable
 * @retval None
 */
void TIM2_SetEXEN2(FunctionalState NewState)
{
  TXINX = 0x02;

  if(NewState == DISABLE)
  {
    EXENX = 0;
  }
  else
  {
    EXENX = 1;
  }
}

/**
 * @brief  TIMER2 Function Enable/Disable Function
 * @param  NewState[in]:new state of the TIMER2 peripheral.
 *                  - DISABLE:Function disable
 *                  - ENABLE:Function enable
 * @retval None
 */
void TIM2_Cmd(FunctionalState NewState)
{
  TXINX = 0x02;

  if(NewState == DISABLE)
  {
    TRX = 0;
  }
  else
  {
    TRX = 1;
  }
}


/**
 * @brief  TIM2 is configured in Mode 2 to capture the value
 * @param  None
 * @retval Capture Value Obtained
 */
uint16_t TIM2_GetCapture(void)
{
  unsigned char TXINX_Stack ;
  uint8_t CaptureH ;
  uint8_t CaptureL ;
  TXINX_Stack = TXINX;	
  TXINX = 0x02;
  CaptureH = RCAPXH;
  CaptureL = RCAPXL;	
	
  TXINX = TXINX_Stack;
  return (((uint16_t)CaptureH << 8) | CaptureL);
}

/**
 * @brief  Obtain the Current Count Value of TIM2
 * @param  None
 * @retval Capture Value Obtained
 */
uint16_t TIM2_GetCounter(void)
{
  unsigned char TXINX_Stack;
  uint8_t CounterH ;
  uint8_t CounterL ;
	TXINX_Stack = TXINX;	
  TXINX = 0x02;
	CounterH = THX;
	CounterL = TLX;
	
  TXINX = TXINX_Stack;
  return (((uint16_t)CounterH << 8) | CounterL);
}


/**
 * @}
 */
/* End of TIM2_Group1.	*/

/** @defgroup TIM2_Group2 Interrupts and flags management functions
 *  @brief   Interrupts and flags management functions
 *
@verbatim
 ===============================================================================
                     ##### Interrupts and flags management functions #####
 ===============================================================================
@endverbatim
  * @{
  */



/**
 * @brief  TIMER2 Interrupt Initialization
 * @param  NewState[in]:new state of the TIMER2 interrupts.
 *                  - DISABLE:Function disable
 *                  - ENABLE:Function enable
 * @param  Priority[in]: Interrupt Priority Selection.
 *          - LOW:LOW
 *          - HIGH:HIGH
 * @retval None
 */
void TIM2_ITConfig(FunctionalState NewState, PriorityStatus Priority)
{
  TXINX = 0x02;

  if(NewState == DISABLE)
  {
    ET2 = 0;
  }
  else
  {
    ET2 = 1;
  }

  if(Priority == LOW)
  {
    IPT2 = 0;
  }
  else
  {
    IPT2 = 1;
  }
}

/**
 * @brief  Checks whether the specified TIM2 flag is set or not.
 * @param  TIM2_Flag:Interrupt Flag
 *              - TIM2_FLAG_TF2:Interrupt Flag Bit TF2
 *              - TIM2_FLAG_EXF2:Interrupt Flag Bit EXF2
 * @retval TIM2 Interrupt Flag Status.
 *              - RESET
 *              - SET
 */
FlagStatus TIM2_GetFlagStatus(TIM2_Flag_TypeDef TIM2_Flag)
{
	unsigned char TXINX_Stack = TXINX;
  FlagStatus status = RESET;
  TXINX = 0x02;

  if((TIM2_Flag & TXCON) != (uint8_t)RESET)
  {
    status = SET;
  }
  else
  {
    status = RESET;
  }
  TXINX = TXINX_Stack;
  return status;
}

/**
 * @brief  Clear the Status of TIM2 Fault Detection Flag. 
 * @param  TIM2_Flag:Interrupt Flag
 *              - TIM2_FLAG_TF2:Interrupt Flag Bit TF2
 *              - TIM2_FLAG_EXF2:Interrupt Flag Bit EXF2
 * @retval None
 */
void TIM2_ClearFlag(TIM2_Flag_TypeDef TIM2_Flag)
{
	unsigned char TXINX_Stack = TXINX;
    TXINX = 0x02;
    TXCON &= (~TIM2_Flag);
	TXINX = TXINX_Stack;
}

/**
 * @}
 */
/* End of TIM2_Group2.	*/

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