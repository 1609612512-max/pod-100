/**
 ******************************************************************************
 * @file    sc95f_timer4.c
 * @author  SOC AE Team
 * @version V1.1.0
 * @date    2026-2-28
 * @brief   TIM4 function module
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
#include "sc95f_timer4.h"

/** @addtogroup sc95f_StdPeriph_Driver
 * @{
 */

/** @defgroup TIM4
 * @brief TIM4 driver modules
 * @{
 */

/** @defgroup TIM4_Functions
 * @{
 */
 
/** @defgroup TIM4_Group1 Configuration of the TIM4 computation unit functions
 *  @brief   Configuration of the TIM4 computation unit functions
 *
@verbatim
 ===============================================================================
                     ##### TIM4 configuration functions #####
 ===============================================================================
@endverbatim
  * @{
  */

/**
 * @brief  DeInitializes the TIMER4 peripheral
 * @param  None
 * @retval None
 */
void TIM4_DeInit()
{
  /* Select TIMER4 */
  TXINX = 0x04; 
  TXCON = 0X00;
  TXMOD = 0X00;
  RCAPXH = 0X00;
  RCAPXL = 0X00;
  THX = 0X00;
  TLX = 0X00;
  IE1 &= 0X7F;
  IP1 &= 0X7F;
  ET2 = 0;
  IPT2 = 0;
}

/**
 * @brief  TIMER4 Prescaler Selection
 * @param  TIM4_PrescalerSelection[in]:Prescaler Selection
 *          - TIM4_PRESSEL_FSYS_D12:TIMER4 counter source is derived from Fsys/12
 *          - TIM4_PRESSEL_FSYS_D1:TIMER4 counter source is derived from Fsys
 * @retval None
 */
void TIM4_PrescalerSelection(TIM4_PresSel_TypeDef TIM4_PrescalerSelection)
{
  TXINX = 0x04;

  if (TIM4_PrescalerSelection == TIM4_PRESSEL_FSYS_D12)
  {
    TXMOD &= 0X7F;
  }
  else if (TIM4_PrescalerSelection == TIM4_PRESSEL_FSYS_D1)
  {
    TXMOD |= 0X80;
  }
}

/**
 * @brief  TIMER4 Working Mode 1 Configuration Function
 * @param  TIM4_SetCounter[in]:Configure Initial Count Value
 * @retval None
 */ 
void TIM4_WorkMode1Config(uint16_t TIM4_SetCounter)
{
  TXINX = 0x04;
  RCAPXL = TIM4_SetCounter % 256;
  RCAPXH = TIM4_SetCounter / 256;

  TLX = RCAPXL;
  THX = RCAPXH;
}

/**
 * @brief  TIMER4 Function Enable/Disable Function
 * @param  NewState[in]:new state of the TIMER4 peripheral.
 *                  - DISABLE:Function disable
 *                  - ENABLE:Function enable
 * @retval None
 */
void TIM4_Cmd(FunctionalState NewState)
{
  TXINX = 0x04;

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
/* End of TIM4_Group1.	*/

/** @defgroup TIM4_Group2 Interrupts and flags management functions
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
 * @brief  TIMER4 Interrupt Initialization
 * @param  NewState[in]:new state of the TIMER4 interrupts.
 *                  - DISABLE:Function disable
 *                  - ENABLE:Function enable
 * @param  Priority[in]: Interrupt Priority Selection.
 *          - LOW:LOW
 *          - HIGH:HIGH
 * @retval None
 */
void TIM4_ITConfig(FunctionalState NewState, PriorityStatus Priority)
{
  TXINX = 0x04;

  if (NewState == DISABLE)
  {
    IE1 &= 0X7F;
  }
  else
  {
    IE1 |= 0X80;
  }

  if (Priority == LOW)
  {
    IP1 &= 0X7F;
  }
  else
  {
    IP1 |= 0X80;
  }
}

/**
 * @brief  Checks whether the specified TIM4 flag is set or not.
 * @param  TIM4_Flag:Interrupt Flag
 * SC95F8x1x,SC95F7x1x,SC95FWxx
 *              - TIM4_FLAG_TF4:Interrupt Flag Bit TF4
 * SC95F8x2x,SC95F7x2x,SC95F8x3x,SC95F7x3x,SC95F8x6x,SC95F7x6x\
 * SC95F8x1xB,SC95F7x1xB,SC95R751,SC95F7610B,SC95F7619B,SC95FS52x\
 * SC95R602,SC95R605,SC95F8x7x,SC95F7x7x,SC95R503,SC95R506
 *              - TIM4_FLAG_TF4:Interrupt Flag Bit TF4
 *              - TIM4_FLAG_EXF4:Interrupt Flag Bit EXF4
 * @retval TIM4 Interrupt Flag Status.
 *              - RESET
 *              - SET
 */
FlagStatus TIM4_GetFlagStatus(TIM4_Flag_TypeDef TIM4_Flag)
{
	unsigned char TXINX_Stack = TXINX;
  FlagStatus status = RESET;
  TXINX = 0x04;

  if ((TIM4_Flag & TXCON) != (uint8_t)RESET)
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
 * @brief  Clear the Status of TIM4 Fault Detection Flag. 
 * @param  TIM4_Flag:Interrupt Flag
 * SC95F8x1x,SC95F7x1x,SC95FWxx
 *              - TIM4_FLAG_TF4:Interrupt Flag Bit TF4
 * SC95F8x2x,SC95F7x2x,SC95F8x3x,SC95F7x3x,SC95F8x6x,SC95F7x6x\
 * SC95F8x1xB,SC95F7x1xB,SC95R751,SC95F7610B,SC95F7619B,SC95FS52x\
 * SC95R602,SC95R605,SC95F8x7x,SC95F7x7x,SC95R503,SC95R506
 *              - TIM4_FLAG_TF4:Interrupt Flag Bit TF4
 *              - TIM4_FLAG_EXF4:Interrupt Flag Bit EXF4
 * @retval None
 */
void TIM4_ClearFlag(TIM4_Flag_TypeDef TIM4_Flag)
{
	unsigned char TXINX_Stack = TXINX;
  TXINX = 0x04;
  TXCON &= (~TIM4_Flag);
	TXINX = TXINX_Stack;
}

/**
 * @}
 */
/* End of TIM4_Group2.	*/

/** @defgroup TIM4_Group3 Configuration of the TIM4 computation unit functions
 *  @brief   Configuration of the TIM4 Base functions
 *
@verbatim
 ===============================================================================
                     ##### TIM4 base functions #####
 ===============================================================================
@endverbatim
  * @{
  */
#if defined(SC95F8x2x) || defined(SC95F7x2x) || defined(SC95F8x3x) || defined(SC95F7x3x) || defined (SC95F8x6x) || defined (SC95F7x6x)\
		|| defined (SC95F8x1xB) || defined (SC95F7x1xB) || defined (SC95R751) || defined (SC95F7610B) || defined (SC95F7619B) || defined(SC95FS52x)\
		|| defined (SC95R602)  || defined (SC95R605) || defined(SC95F8x7x) || defined(SC95F7x7x)|| defined(SC95R503)  || defined	(SC95R506) 
/**
 * @brief  Initializes the time base unit of TIMER4
 * @param  TIM4_CountMode[in]:Counting/Timing Mode Selection
 *          - TIM4_MODE_TIMER:TIMER4 is used as a timer
 *          - TIM4_MODE_COUNTER:TIMER4 is used as a counter
 * @param  TIM4_CountDirection[in]:Select Timer Counting Direction
 *          - TIM4_COUNTDIRECTION_UP:Up-Counting Mode Selection
 *          - TIM4_COUNTDIRECTION_DOWN_UP:Up/Down Counting Mode
 * @retval None
 */
void TIM4_TimeBaseInit(TIM4_CountMode_TypeDef TIM4_CountMode,
                       TIM4_CountDirection_TypeDef TIM4_CountDirection)
{
  TXINX = 0x04;

  if (TIM4_CountMode == TIM4_MODE_TIMER)
  {
    TXCON &= 0XFD;
  }
  else if (TIM4_CountMode == TIM4_MODE_COUNTER)
  {
    TXCON |= 0X02;
  }

  if (TIM4_CountDirection == TIM4_COUNTDIRECTION_UP)
  {
    TXMOD &= 0XFE;
  }
  else if (TIM4_CountDirection == TIM4_COUNTDIRECTION_DOWN_UP)
  {
    TXMOD |= 0X01;
  }
}

/**
 * @brief  TIMER4 Working Mode 0 Configuration Function
 * @param  TIM4_SetCounter[in]:Configure Initial Count Value
 * @retval None
 */
void TIM4_WorkMode0Config(uint16_t TIM4_SetCounter)
{
  TXINX = 0x04;
  CP = 1;
  TLX = TIM4_SetCounter % 256;
  THX = TIM4_SetCounter / 256;
}

/**
 * @brief  TIMER4 Working Mode 3 Configuration Function
 * @param  TIM4_SetCounter[in]:Configure Initial Count Value
 * @retval None
 */
void TIM4_WorkMode3Config(uint16_t TIM4_SetCounter)
{
  TXINX = 0x04;
  RCAPXL = TIM4_SetCounter % 256;
  RCAPXH = TIM4_SetCounter / 256;
  TXMOD |= 0X02;
}

/**
 * @brief  TIMER4 Working Mode Configuration Function
 * @param  TIM4_WorkMode[in]:TIMER0 Operation Mode Selection
 *          - TIM4_WORK_MODE0:Select TIMER4 Working Mode 0
 *          - TIM4_WORK_MODE1:Select TIMER4 Working Mode 1
 *          - TIM4_WORK_MODE3:Select TIMER4 Working Mode 3
 * @param  TIM4_SetCounter1[in]:TIMER4 Initial Value Configuration
 * @retval None
 */
void TIM4_WorkModeConfig(TIM4_WorkMode_TypeDef TIM4_WorkMode, uint16_t TIM4_SetCounter)
{
  switch (TIM4_WorkMode)
  {
  case TIM4_WORK_MODE0:
    TIM4_WorkMode0Config(TIM4_SetCounter);
    break;

  case TIM4_WORK_MODE1:
    TIM4_WorkMode1Config(TIM4_SetCounter);
    break;

  case TIM4_WORK_MODE3:
    TIM4_WorkMode3Config(TIM4_SetCounter);
    break;

  default:
    break;
  }
}

/**
 * @brief  TIMER4_EXEN4 Configuration Function
 * @param  NewState[in]:EXEN3 Enable Selection
 *                  - DISABLE:Function disable
 *                  - ENABLE:Function enable
 * @retval None
 */
void TIM4_SetEXEN4(FunctionalState NewState)
{
  TXINX = 0x04;

  if (NewState == DISABLE)
  {
    EXENX = 0;
  }
  else
  {
    EXENX = 1;
  }
}

#endif

/**
 * @}
 */
/* End of TIM4_Group3.	*/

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