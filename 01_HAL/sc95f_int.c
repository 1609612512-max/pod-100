/**
 ******************************************************************************
 * @file    sc95f_int.c
 * @author  SOC AE Team
 * @version V1.1.0
 * @date    2026-2-28
 * @brief   INT function module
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

#include "sc95f_int.h"

/** @addtogroup sc95f_StdPeriph_Driver
 * @{
 */
 
/** @defgroup INT
 * @brief INT driver modules
 * @{
 */

 /** @defgroup INT_Functions
 * @{
 */

 /** @defgroup INT_Group1 Initialization and Configuration functions
 *  @brief Initialization and Configuration functions
 *
@verbatim
 ===============================================================================
                     ##### Initialization and Configuration functions #####
 ===============================================================================
@endverbatim
  * @{
  */

/**
 * @brief The INTx related register is reset to the default value
 * @param  INTx[in]: INTx Selection
 *              - INT0:External interrupt 0
 *              - INT1:External interrupt 1
 *              - INT2:External interrupt 2
 * @retval None
 */ 
void INT_DeInit(INTx_Typedef INTx)
{
  switch (INTx)
  {
  case INT0:
    INT0R = 0x00;
    INT0F = 0x00;
    IE &= (~0X01);
    IP &= ~0X01;
    TCON &= (~0X02);
    break;

  case INT1:
    INT1R = 0x00;
    INT1F = 0x00;
    IE &= (~0X04);
    IP &= ~0X04;
    TCON &= (~0X08);
    break;

  case INT2:
    INT2R = 0x00;
    INT2F = 0x00;
    IE1 &= (~0X08);
    IP1 &= ~0X08;
    break;

  default:
    break;
  }
}

/**
 * @brief  INT0x Interrupt trigger configuration function
 * @param  INT0x[in]: INT0x Select
 * @param  TriggerMode[in]: 
 *              - INT_TRIGGER_RISE_ONLY:The external interrupt triggering mode is ascending edge
 *              - INT_TRIGGER_FALL_ONLY:The external interrupt triggering mode is falling edge
 *              - INT_TRIGGER_RISE_FALL:The external interrupt triggering modes are rising edge and falling edge
 *              - INT_TRIGGER_DISABLE:Disable external interrupt triggering
 * @retval None
 */ 
void INT0_SetTriggerMode(uint8_t INT0x, INT_TriggerMode_Typedef TriggerMode)
{
  switch (TriggerMode)
  {
  case INT_TRIGGER_RISE_ONLY:
    INT0R |= INT0x;
    INT0F &= (~INT0x);
    break;

  case INT_TRIGGER_FALL_ONLY:
    INT0R &= (~INT0x);
    INT0F |= INT0x;
    break;

  case INT_TRIGGER_RISE_FALL:
    INT0R |= INT0x;
    INT0F |= INT0x;
    break;

  case INT_TRIGGER_DISABLE:
    INT0R &= (~INT0x);
    INT0F &= (~INT0x);

  default:
    break;
  }
}

/**
 * @brief  INT1x Configures the interrupt triggering mode
 * @param  INT1x[in]: INT1x selection
 * @param  TriggerMode[in]: 
 *              - INT_TRIGGER_RISE_ONLY:The external interrupt triggering mode is ascending edge
 *              - INT_TRIGGER_FALL_ONLY:The external interrupt triggering mode is falling edge
 *              - INT_TRIGGER_RISE_FALL:The external interrupt triggering modes are rising edge and falling edge
 *              - INT_TRIGGER_DISABLE:Disable external interrupt triggering
 * @retval None
 */ 
void INT1_SetTriggerMode(uint8_t INT1x, INT_TriggerMode_Typedef TriggerMode)
{
  switch (TriggerMode)
  {
  case INT_TRIGGER_RISE_ONLY:
    INT1R |= INT1x;
    INT1F &= (~INT1x);
    break;

  case INT_TRIGGER_FALL_ONLY:
    INT1R &= (~INT1x);
    INT1F |= INT1x;
    break;

  case INT_TRIGGER_RISE_FALL:
    INT1R |= INT1x;
    INT1F |= INT1x;
    break;

  case INT_TRIGGER_DISABLE:
    INT1R &= (~INT1x);
    INT1F &= (~INT1x);

  default:
    break;
  }
}

#if !defined (SC95R751)
/**
 * @brief INT2x Configures the interrupt triggering mode
 * @param  INT2x[in]:  INT1x selection
 * @param  TriggerMode[in]: 
 *              - INT_TRIGGER_RISE_ONLY:The external interrupt triggering mode is ascending edge
 *              - INT_TRIGGER_FALL_ONLY:The external interrupt triggering mode is falling edge
 *              - INT_TRIGGER_RISE_FALL:The external interrupt triggering modes are rising edge and falling edge
 *              - INT_TRIGGER_DISABLE:Disable external interrupt triggering

 * @retval None
 */ 
void INT2_SetTriggerMode(uint8_t INT2x, INT_TriggerMode_Typedef TriggerMode)
{
  switch (TriggerMode)
  {
  case INT_TRIGGER_RISE_ONLY:
    INT2R |= INT2x;
    INT2F &= (~INT2x);
    break;

  case INT_TRIGGER_FALL_ONLY:
    INT2R &= (~INT2x);
    INT2F |= INT2x;
    break;

  case INT_TRIGGER_RISE_FALL:
    INT2R |= INT2x;
    INT2F |= INT2x;
    break;

  case INT_TRIGGER_DISABLE:
    INT2R &= (~INT2x);
    INT2F &= (~INT2x);

  default:
    break;
  }
}
#endif

/**
 * @brief INT0 interrupts initialization
 * @param  NewState[in]: Disable Enable/Disable selection
 *              - DISABLE:Off
 *              - ENABLE:enable
 * @param  Priority[in]: Interrupt priority selection
 *              - LOW:low
 *              - HIGH:high
 * @retval None
 */ 
void INT0_ITConfig(FunctionalState NewState, PriorityStatus Priority)
{
  if (NewState != DISABLE)
  {
    IE |= 0X01;
  }
  else
  {
    IE &= (~0X01);
  }

  if (Priority == LOW)
  {
    IP &= ~0X01;
  }
  else
  {
    IP |= 0X01;
  }
}

/**
 * @brief INT1 Interrupt initialization
 * @param NewState[in]: disables the enable/disable selection
 *                -DISABLE: disables the function
 *                -ENABLE: enables the function
 * @param Priority[in]: indicates the interrupt priority
 *                -LOW: indicates the low value
 *                -HIGH: High
 * @retval None
*/
void INT1_ITConfig(FunctionalState NewState, PriorityStatus Priority)
{
  if (NewState != DISABLE)
  {
    IE |= 0X04;
  }
  else
  {
    IE &= (~0X04);
  }

  if (Priority == LOW)
  {
    IP &= ~0X04;
  }
  else
  {
    IP |= 0X04;
  }
}

#if !defined (SC95R751)
/**
 * @brief INT2 Interrupt initialization
 * @param NewState[in]: disables the enable/disable selection
 *                -DISABLE: disables the function
 *                -ENABLE: enables the function
 * @param Priority[in]: indicates the interrupt priority
 *                -LOW: indicates the low value
 *                -HIGH: High
 * @retval None
*/
void INT2_ITConfig(FunctionalState NewState, PriorityStatus Priority)
{
  if (NewState != DISABLE)
  {
    IE1 |= 0X08;
  }
  else
  {
    IE1 &= (~0X08);
  }

  if (Priority == LOW)
  {
    IP1 &= ~0X08;
  }
  else
  {
    IP1 |= 0X08;
  }
}
#endif
/**
 * @}
 */
/* End of ADC_Group1.	*/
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
