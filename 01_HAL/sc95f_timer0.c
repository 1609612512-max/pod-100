/**
 ******************************************************************************
 * @file    sc95f_timer0.c
 * @author  SOC AE Team
 * @version V1.1.0
 * @date    2026-2-28
 * @brief   TIM0 function module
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
#include "sc95f_timer0.h"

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
 * @brief  DeInitializes the TIMER0 peripheral
 * @param  None
 * @retval None
 */
void TIM0_DeInit(void)
{
  TMOD &= 0XF0;
  TCON &= 0XCD;
  TMCON &= 0XFE;
  TH0 = 0X00;
  TL0 = 0X00;
  ET0 = 0;
  IPT0 = 0;
}

/**
 * @brief  Initializes the time base unit of TIMER0
 * @param  TIM0_PrescalerSelection[in]:Prescaler Selection
 *          - TIM0_PRESSEL_FSYS_D12:TIMER0 counter source is derived from Fsys/12
 *          - TIM0_PRESSEL_FSYS_D1:TIMER0 counter source is derived from Fsys
 * @param  TIM0_CountMode[in]:Counting/Timing Mode Selection
 *          - TIM0_MODE_TIMER:TIMER0 is used as a timer
 *          - TIM0_MODE_COUNTER:TIMER0 is used as a counter
 * @retval None
 */
void TIM0_TimeBaseInit(TIM0_PresSel_TypeDef TIM0_PrescalerSelection,
                       TIM0_CountMode_TypeDef TIM0_CountMode)
{
  if (TIM0_PrescalerSelection == TIM0_PRESSEL_FSYS_D12)
  {
    TMCON &= 0XFE;
  }
  else if (TIM0_PrescalerSelection == TIM0_PRESSEL_FSYS_D1)
  {
    TMCON |= 0X01;
  }

  if (TIM0_CountMode == TIM0_MODE_TIMER)
  {
    TMOD &= 0xFB;
  }
  else if (TIM0_CountMode == TIM0_MODE_COUNTER)
  {
    TMOD |= 0x04;
  }
}


/**
 * @brief  TIMER0 Working Mode 0 Configuration Function
 * @param  TIM0_SetCounter[in]:Configure Initial Count Value
 * @retval None
 */ 
void TIM0_WorkMode0Config(uint16_t TIM0_SetCounter)
{
  TMOD &= 0XFC;
  TL0 = (uint8_t)TIM0_SetCounter;
  TH0 = (TIM0_SetCounter >> 5);
}

/**
 * @brief  TIMER0 Working Mode 1 Configuration Function
 * @param  TIM0_SetCounter[in]:Configure Initial Count Value
 * @retval None
 */ 
void TIM0_WorkMode1Config(uint16_t TIM0_SetCounter)
{
  TMOD &= 0XFC;
  TMOD |= 0X01;
  TL0 = TIM0_SetCounter % 256;
  TH0 = TIM0_SetCounter / 256;
}

/**
 * @brief  TIMER0 Working Mode 2 Configuration Function
 * @param  TIM0_SetCounter[in]:Configure Initial Count Value
 * @retval None
 */ 
void TIM0_WorkMode2Config(uint8_t TIM0_SetCounter)
{
  TMOD &= 0XFC;
  TMOD |= 0X02;
  TL0 = TIM0_SetCounter;
  TH0 = TIM0_SetCounter;
}

/**
 * @brief  TIMER0 Working Mode Configuration Function
 * @param  TIM0_WorkMode[in]:TIMER0 Operation Mode Selection
 *          - TIM0_WORK_MODE0:Select TIMER0 Working Mode 0
 *          - TIM0_WORK_MODE1:Select TIMER0 Working Mode 1
 *          - TIM0_WORK_MODE2:Select TIMER0 Working Mode 2
 *          - TIM0_WORK_MODE3:Select TIMER0 Working Mode 3
 * @param  TIM0_SetCounter1[in]:TIMER0 Initial Value Configuration for Counting Mode 1
 * @param  TIM0_SetCounter2[in]:TIMER0 Initial Value Configuration for Counting Mode 2
 * @retval None
 */
void TIM0_WorkModeConfig(TIM0_WorkMode_TypeDef TIM0_WorkMode, uint16_t TIM0_SetCounter1,
                         uint16_t TIM0_SetCounter2)
{
  switch (TIM0_WorkMode)
  {
  case TIM0_WORK_MODE0:
    TIM0_WorkMode0Config(TIM0_SetCounter1);
    break;

  case TIM0_WORK_MODE1:
    TIM0_WorkMode1Config(TIM0_SetCounter1);
    break;

  case TIM0_WORK_MODE2:
    TIM0_WorkMode2Config(TIM0_SetCounter1);
    break;

  case TIM0_WORK_MODE3:
    TIM0_WorkMode3Config(TIM0_SetCounter1, TIM0_SetCounter2);
    break;

  default:
    break;
  }
}

/**
 * @brief  TIMER0 Working Mode 3 Configuration Function
 * @param  TIM0_SetCounter[in]:Configure the initial value of TIMER0_TL0 counter register
 * @param  TIM1_SetCounter[in]:Configure the initial value of TIMER0_TH0 counter register
 * @retval None
 */
void TIM0_WorkMode3Config(uint8_t TIM0_SetCounter, uint8_t TIM1_SetCounter)
{
  TMOD |= 0X03;
  TL0 = TIM0_SetCounter;
  TH0 = TIM1_SetCounter;
}

/**
 * @brief  TIMER0 Working Mode 0 Initial Value Reload Function
 * @param  TIM0_SetCounter[in]:Configure Initial Count Value
 * @retval None
 */
void TIM0_Mode0SetReloadCounter(uint16_t TIM0_SetCounter)
{
  TL0 = (uint8_t)TIM0_SetCounter;
  TH0 = (TIM0_SetCounter >> 5);
}

/**
 * @brief  TIMER0 Working Mode 1 Initial Value Reload Function
 * @param  TIM0_SetCounter[in]:Configure Initial Count Value
 * @retval None
 */
void TIM0_Mode1SetReloadCounter(uint16_t TIM0_SetCounter)
{
  TL0 = TIM0_SetCounter % 256;
  TH0 = TIM0_SetCounter / 256;
}

/**
 * @brief  TIMER0 Function Enable/Disable Function
 * @param  NewState[in]:new state of the TIMER0 peripheral.
 *                  - DISABLE:Function disable
 *                  - ENABLE:Function enable
 * @retval None
 */
void TIM0_Cmd(FunctionalState NewState)
{
  if (NewState == DISABLE)
  {
    TR0 = 0;
  }
  else
  {
    TR0 = 1;
  }
}

/**
 * @brief  TIMER0 TL0 Value Assignment Function
 * @param  TIM0_SetCounter[in]:Configure the initial value of the TL0 register
 * @retval None
 */
void TIM0_SetTL0Counter(uint8_t TIM0_SetCounter)
{
  TL0 = TIM0_SetCounter;
}

/**
 * @brief  TIMER0 TH0 Value Assignment Function
 * @param  TIM0_SetCounter[in]:Configure the initial value of the TH0 register
 * @retval None
 */
void TIM0_SetTH0Counter(uint8_t TIM0_SetCounter)
{
  TH0 = TIM0_SetCounter;
}

/**
 * @brief  TIMER0 Interrupt Initialization
 * @param  NewState[in]:new state of the TIMER0 interrupts.
 *                  - DISABLE:Function disable
 *                  - ENABLE:Function enable
 * @param  Priority[in]: Interrupt Priority Selection.
 *          - LOW:LOW
 *          - HIGH:HIGH
 * @retval None
 */
void TIM0_ITConfig(FunctionalState NewState, PriorityStatus Priority)
{
  if (NewState == DISABLE)
  {
    ET0 = 0;
  }
  else
  {
    ET0 = 1;
  }

  if (Priority == LOW)
  {
    IPT0 = 0;
  }
  else
  {
    IPT0 = 1;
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