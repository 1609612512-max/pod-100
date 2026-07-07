/**
 ******************************************************************************
 * @file    sc95f_timer3.c
 * @author  SOC AE Team
 * @version V1.1.0
 * @date    2026-2-28
 * @brief   TIM3 function module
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
#include "sc95f_timer3.h"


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
 * @brief  DeInitializes the TIMER3 peripheral
 * @param  None
 * @retval None
 */
void TIM3_DeInit()
{
  /* Select TIMER3 */
  TXINX = 0x03;    
  TXCON = 0X00;
  TXMOD = 0X00;
  RCAPXH = 0X00;
  RCAPXL = 0X00;
  THX = 0X00;
  TLX = 0X00;
  IE1 &= 0XBF;
  IP1 &= 0XBF;
  ET2 = 0;
  IPT2 = 0;
}

/**
 * @brief  TIMER3 Prescaler Selection
 * @param  TIM3_PrescalerSelection[in]:Prescaler Selection
 *          - TIM3_PRESSEL_FSYS_D12:TIMER3 counter source is derived from Fsys/12
 *          - TIM3_PRESSEL_FSYS_D1:TIMER3 counter source is derived from Fsys
 * @retval None
 */
void TIM3_PrescalerSelection(TIM3_PresSel_TypeDef TIM3_PrescalerSelection)
{
  TXINX = 0x03;

  if(TIM3_PrescalerSelection == TIM3_PRESSEL_FSYS_D12)
  {
    TXMOD &= 0X7F;
  }
  else
    if(TIM3_PrescalerSelection == TIM3_PRESSEL_FSYS_D1)
    {
      TXMOD |= 0X80;
    }
}

/**
 * @brief  TIMER3 Working Mode 1 Configuration Function
 * @param  TIM3_SetCounter[in]:Configure Initial Count Value
 * @retval None
 */ 
void TIM3_WorkMode1Config(uint16_t TIM3_SetCounter)
{
  TXINX = 0x03;
  RCAPXL = TIM3_SetCounter % 256;
  RCAPXH = TIM3_SetCounter / 256;

  TLX = RCAPXL;
  THX = RCAPXH;
}

/**
 * @brief  TIMER3 Function Enable/Disable Function
 * @param  NewState[in]:new state of the TIMER3 peripheral.
 *                  - DISABLE:Function disable
 *                  - ENABLE:Function enable
 * @retval None
 */
void TIM3_Cmd(FunctionalState NewState)
{
  TXINX = 0x03;

  if (NewState == DISABLE)
  {
    TRX = 0;
  }
  else
  {
    TRX = 1;
  }
}

/**
 * @}
 */
/* End of TIM3_Group1.	*/

/** @defgroup TIM3_Group2 Interrupts and flags management functions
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
 * @brief  TIMER3 Interrupt Initialization
 * @param  NewState[in]:new state of the TIMER3 interrupts.
 *                  - DISABLE:Function disable
 *                  - ENABLE:Function enable
 * @param  Priority[in]: Interrupt Priority Selection.
 *          - LOW:LOW
 *          - HIGH:HIGH
 * @retval None
 */
void TIM3_ITConfig(FunctionalState NewState, PriorityStatus Priority)
{
  TXINX = 0x03;

  if(NewState == DISABLE)
  {
    IE1 &= 0XBF;
  }
  else
  {
    IE1 |= 0X40;
  }

  if(Priority == LOW)
  {
    IP1 &= 0XBF;
  }
  else
  {
    IP1 |= 0X40;
  }
}

/**
 * @brief  Checks whether the specified TIM3 flag is set or not.
 * @param  TIM3_Flag:Interrupt Flag
 * SC95F8x1x,SC95F7x1x,SC95FWxx
 *              - TIM3_FLAG_TF3:Interrupt Flag Bit TF3
 * SC95F8x2x,SC95F7x2x,SC95F8x3x,SC95F7x3x,SC95F8x6x,SC95F7x6x\
 * SC95F8x1xB,SC95F7x1xB,SC95R751,SC95F7610B,SC95F7619B,SC95FS52x\
 * SC95R602,SC95R605,SC95F8x7x,SC95F7x7x,SC95R503,SC95R506
 *              - TIM3_FLAG_TF3:Interrupt Flag Bit TF3
 *              - TIM3_FLAG_EXF3:Interrupt Flag Bit EXF3
 * @retval TIM3 Interrupt Flag Status.
 *              - RESET
 *              - SET
 */
FlagStatus TIM3_GetFlagStatus(TIM3_Flag_TypeDef TIM3_Flag)
{
	unsigned char TXINX_Stack = TXINX;
  FlagStatus status = RESET;
  TXINX = 0x03;

  if((TIM3_Flag & TXCON) != (uint8_t)RESET)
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
 * @brief  Clear the Status of TIM3 Fault Detection Flag. 
 * @param  TIM3_Flag:Interrupt Flag
 * SC95F8x1x,SC95F7x1x,SC95FWxx
 *              - TIM3_FLAG_TF3:Interrupt Flag Bit TF3
 * SC95F8x2x,SC95F7x2x,SC95F8x3x,SC95F7x3x,SC95F8x6x,SC95F7x6x\
 * SC95F8x1xB,SC95F7x1xB,SC95R751,SC95F7610B,SC95F7619B,SC95FS52x\
 * SC95R602,SC95R605,SC95F8x7x,SC95F7x7x,SC95R503,SC95R506
 *              - TIM3_FLAG_TF3:Interrupt Flag Bit TF3
 *              - TIM3_FLAG_EXF3:Interrupt Flag Bit EXF3
 * @retval None
 */
void TIM3_ClearFlag(TIM3_Flag_TypeDef TIM3_Flag)
{
	unsigned char TXINX_Stack = TXINX;
  TXINX = 0x03;
  TXCON &= (~TIM3_Flag);
	TXINX = TXINX_Stack;
}
/**
 * @}
 */
/* End of TIM3_Group2.	*/

/** @defgroup TIM3_Group3 Configuration of the TIM3 computation unit functions
 *  @brief   Configuration of the TIM3 Base functions
 *
@verbatim
 ===============================================================================
                     ##### TIM3 base functions #####
 ===============================================================================
@endverbatim
  * @{
  */

#if defined (SC95F8x2x) || defined (SC95F7x2x) || defined(SC95F8x3x) || defined(SC95F7x3x) || defined (SC95F8x6x) || defined (SC95F7x6x)\
		|| defined (SC95F8x1xB) || defined (SC95F7x1xB) || defined (SC95R751) || defined (SC95F7610B) || defined (SC95F7619B)\
		|| defined (SC95R602)  || defined (SC95R605) || defined (SC95FS52x) || defined(SC95F8x7x) || defined(SC95F7x7x)|| defined(SC95R503)\
    || defined	(SC95R506) 
/**
 * @brief  Initializes the time base unit of TIMER3
 * @param  TIM3_CountMode[in]:Counting/Timing Mode Selection
 *          - TIM3_MODE_TIMER:TIMER3 is used as a timer
 *          - TIM3_MODE_COUNTER:TIMER3 is used as a counter
 * @param  TIM3_CountDirection[in]:Select Timer Counting Direction
 *          - TIM3_COUNTDIRECTION_UP:Up-Counting Mode Selection
 *          - TIM3_COUNTDIRECTION_DOWN_UP:Up/Down Counting Mode
 * @retval None
 */
void TIM3_TimeBaseInit(TIM3_CountMode_TypeDef TIM3_CountMode,
                       TIM3_CountDirection_TypeDef TIM3_CountDirection)
{
  TXINX = 0x03;

  if(TIM3_CountMode == TIM3_MODE_TIMER)
  {
    TXCON &= 0XFD;
  }
  else
    if(TIM3_CountMode == TIM3_MODE_COUNTER)
    {
      TXCON |= 0X02;
    }

  if(TIM3_CountDirection == TIM3_COUNTDIRECTION_UP)
  {
    TXMOD &= 0XFE;
  }
  else
    if(TIM3_CountDirection == TIM3_COUNTDIRECTION_DOWN_UP)
    {
      TXMOD |= 0X01;
    }
}

/**
 * @brief  TIMER3 Working Mode 0 Configuration Function
 * @param  TIM3_SetCounter[in]:Configure Initial Count Value
 * @retval None
 */ 
void TIM3_WorkMode0Config(uint16_t TIM3_SetCounter)
{
  TXINX = 0x03;
	CP = 1;
  TLX = TIM3_SetCounter % 256;
  THX = TIM3_SetCounter / 256;
}

/**
 * @brief  TIMER3 Working Mode 3 Configuration Function
 * @param  TIM3_SetCounter[in]:Configure Initial Count Value
 * @retval None
 */ 
void TIM3_WorkMode3Config(uint16_t TIM3_SetCounter)
{
  TXINX = 0x03;
  RCAPXL = TIM3_SetCounter % 256;
  RCAPXH = TIM3_SetCounter / 256;
  TXMOD |= 0X02;
}

/**
 * @brief  TIMER3 Working Mode Configuration Function
 * @param  TIM3_WorkMode[in]:TIMER0 Operation Mode Selection
 *          - TIM3_WORK_MODE0:Select TIMER3 Working Mode 0
 *          - TIM3_WORK_MODE1:Select TIMER3 Working Mode 1
 *          - TIM3_WORK_MODE3:Select TIMER3 Working Mode 3
 * @param  TIM3_SetCounter1[in]:TIMER3 Initial Value Configuration
 * @retval None
 */
void TIM3_WorkModeConfig(TIM3_WorkMode_TypeDef TIM3_WorkMode, uint16_t TIM3_SetCounter)
{
  switch (TIM3_WorkMode)
  {
    case TIM3_WORK_MODE0:
      TIM3_WorkMode0Config(TIM3_SetCounter);
      break;

    case TIM3_WORK_MODE1:
      TIM3_WorkMode1Config(TIM3_SetCounter);
      break;

    case TIM3_WORK_MODE3:
      TIM3_WorkMode3Config(TIM3_SetCounter);
      break;

    default:
      break;
  }
}
/**
 * @brief  TIMER3_EXEN3 Configuration Function
 * @param  NewState[in]:EXEN3 Enable Selection
 *                  - DISABLE:Function disable
 *                  - ENABLE:Function enable
 * @retval None
 */
void TIM3_SetEXEN3(FunctionalState NewState)
{
  TXINX = 0x03;

  if (NewState == DISABLE)
  {
    EXENX = 0;
  }
  else
  {
    EXENX = 1;
  }
}

/**
 * @}
 */
/* End of TIM3_Group3.	*/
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