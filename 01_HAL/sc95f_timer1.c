/**
 ******************************************************************************
 * @file    sc95f_timer1.c
 * @author  SOC AE Team
 * @version V1.1.0
 * @date    2026-2-28
 * @brief   TIM1 function module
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
#include "sc95f_timer1.h"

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
 * @brief  DeInitializes the TIMER1 peripheral
 * @param  None
 * @retval None
 */
void TIM1_DeInit(void)
{
  TMOD &= 0X0F;
  TCON &= 0X37;
  TMCON &= 0XFD;
  TH1 = 0X00;
  TL1 = 0X00;
  ET1 = 0;
  IPT1 = 0;
}

/**
 * @brief  Initializes the time base unit of TIMER1
 * @param  TIM1_PrescalerSelection[in]:Prescaler Selection
 *          - TIM1_PRESSEL_FSYS_D12:TIMER1 counter source is derived from Fsys/12
 *          - TIM1_PRESSEL_FSYS_D1:TIMER1 counter source is derived from Fsys
 * @param  TIM1_CountMode[in]:Counting/Timing Mode Selection
 *          - TIM1_MODE_TIMER:TIMER0 is used as a timer
 *          - TIM1_MODE_COUNTER:TIMER0 is used as a counter
 * @retval None
 */
void TIM1_TimeBaseInit(TIM1_PresSel_TypeDef TIM1_PrescalerSelection,
                       TIM1_CountMode_TypeDef TIM1_CountMode)
{
  if(TIM1_PrescalerSelection == TIM1_PRESSEL_FSYS_D12)
  {
    TMCON &= 0xFD;
  }
  else if(TIM1_PrescalerSelection == TIM1_PRESSEL_FSYS_D1)
  {
    TMCON |= 0x02;
  }

  if(TIM1_CountMode == TIM1_MODE_TIMER)
  {
    TMOD &= 0xBF;
  }
  else if(TIM1_CountMode == TIM1_MODE_COUNTER)
  {
    TMOD |= 0x40;
  }
}

/**
 * @brief  TIMER1 Working Mode 0 Configuration Function
 * @param  TIM1_SetCounter[in]:Configure Initial Count Value
 * @retval None
 */ 
void TIM1_WorkMode0Config(uint16_t TIM1_SetCounter)
{
  TMOD &= 0XCF;
  TL1 = (uint8_t)TIM1_SetCounter;
  TH1 = (TIM1_SetCounter >> 5);
}

/**
 * @brief  TIMER1 Working Mode 1 Configuration Function
 * @param  TIM1_SetCounter[in]:Configure Initial Count Value
 * @retval None
 */
void TIM1_WorkMode1Config(uint16_t TIM1_SetCounter)
{
  TMOD &= 0XCF;
  TMOD |= 0X10;
  TL1 = TIM1_SetCounter % 256;
  TH1 = TIM1_SetCounter / 256;
}

/**
 * @brief  TIMER1 Working Mode 2 Configuration Function
 * @param  TIM1_SetCounter[in]:Configure Initial Count Value
 * @retval None
 */
void TIM1_WorkMode2Config(uint8_t TIM1_SetCounter)
{
  TMOD &= 0XCF;
  TMOD |= 0X20;
  TL1 = TIM1_SetCounter;
  TH1 = TIM1_SetCounter;
}

/**
 * @brief  TIMER1 Working Mode Configuration Function
 * @param  TIM1_WorkMode[in]:TIMER0 Operation Mode Selection
 *          - TIM1_WORK_MODE0:Select TIMER1 Working Mode 0
 *          - TIM1_WORK_MODE1:Select TIMER1 Working Mode 1
 *          - TIM1_WORK_MODE2:Select TIMER1 Working Mode 2
 * @param  TIM0_SetCounter1[in]:TIMER0 Initial Value Configuration
 * @retval None
 */
void TIM1_WorkModeConfig(TIM1_WorkMode_TypeDef TIM1_WorkMode, uint16_t TIM1_SetCounter)
{
  switch(TIM1_WorkMode)
  {
    case TIM1_WORK_MODE0:
      TIM1_WorkMode0Config(TIM1_SetCounter);
      break;

    case TIM1_WORK_MODE1:
      TIM1_WorkMode1Config(TIM1_SetCounter);
      break;

    case TIM1_WORK_MODE2:
      TIM1_WorkMode2Config(TIM1_SetCounter);
      break;

    default:
      break;
  }
}

/**
 * @brief  TIMER1 Working Mode 0 Initial Value Reload Function
 * @param  TIM1_SetCounter[in]:Configure Initial Count Value
 * @retval None
 */
void TIM1_Mode0SetReloadCounter(uint16_t TIM1_SetCounter)
{
  TL1 = (uint8_t)TIM1_SetCounter;
  TH1 = (TIM1_SetCounter >> 5);
}

/**
 * @brief  TIMER01 Working Mode 1 Initial Value Reload Function
 * @param  TIM1_SetCounter[in]:Configure Initial Count Value
 * @retval None
 */
void TIM1_Mode1SetReloadCounter(uint16_t TIM1_SetCounter)
{
  TL1 = TIM1_SetCounter % 256;
  TH1 = TIM1_SetCounter / 256;
}

/**
 * @brief  TIMER1 Function Enable/Disable Function
 * @param  NewState[in]:new state of the TIMER1 peripheral.
 *                  - DISABLE:Function disable
 *                  - ENABLE:Function enable
 * @retval None
 */
void TIM1_Cmd(FunctionalState NewState)
{
  if(NewState == DISABLE)
  {
    TR1 = 0;
  }
  else
  {
    TR1 = 1;
  }
}

/**
 * @brief  TIMER1 Interrupt Initialization
 * @param  NewState[in]:new state of the TIMER1 interrupts.
 *                  - DISABLE:Function disable
 *                  - ENABLE:Function enable
 * @param  Priority[in]: Interrupt Priority Selection.
 *          - LOW:LOW
 *          - HIGH:HIGH
 * @retval None
 */
void TIM1_ITConfig(FunctionalState NewState, PriorityStatus Priority)
{
  if(NewState == DISABLE)
  {
    ET1 = 0;
  }
  else
  {
    ET1 = 1;
  }

  if(Priority == LOW)
  {
    IPT1 = 0;
  }
  else
  {
    IPT1 = 1;
  }
}
/**
 * @}
 */
/* End of TIM_Group1.	*/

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