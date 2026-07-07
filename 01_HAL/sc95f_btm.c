/**
 ******************************************************************************
 * @file    sc95f_btm.c
 * @author  SOC AE Team
 * @version V1.1.0
 * @date    2026-2-28
 * @brief   BTM function module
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
#include "sc95f_btm.h"

/** @addtogroup sc95f_StdPeriph_Driver
 * @{
 */

/** @defgroup BTM
 * @brief BTM driver modules
 * @{
 */

/** @defgroup BTM_Exported_Functions
 * @{
 */

/** @defgroup BTM_Exported_Functions_Group1 Configuration of the BTM computation unit functions
 *  @brief   Configuration of the BTM computation unit functions
 *
@verbatim
 ===============================================================================
                     ##### BTM configuration functions #####
 ===============================================================================
@endverbatim
  * @{
  */

/**
 * @brief  Initialize the BTMx peripheral registers.
 * @param  BTM_Timebase[in]: BTM overflow time selection
 *                   - BTM_TIMEBASE_15_625MS:Every 15.625 milliseconds generates one interrupt.
 *                   - BTM_TIMEBASE_31_25MS:Every 31.25 milliseconds generates one interrupt.
 *                   - BTM_TIMEBASE_62_5MS:Every 62.5 milliseconds generates one interrupt.
 *                   - BTM_TIMEBASE_125MS:Every 125 milliseconds generates one interrupt.
 *                   - BTM_TIMEBASE_250MS:Every 250 milliseconds generates one interrupt.
 *                   - BTM_TIMEBASE_500MS:Every 500 milliseconds generates one interrupt.
 *                   - BTM_TIMEBASE_1S:Every 1 seconds generates one interrupt.
 *                   - BTM_TIMEBASE_2S:Every 2 seconds generates one interrupt.
 *                   - BTM_TIMEBASE_8S:Every 8 seconds generates one interrupt.
 *                   - BTM_TIMEBASE_16S:Every 16 seconds generates one interrupt.
 *                   - BTM_TIMEBASE_32S:Every 32 seconds generates one interrupt.
 * @retval None
 */
void BTM_Init(BTM_Timebase_TypeDef BTM_Timebase)
{
  BTMCON = (BTMCON & 0xF0) | BTM_Timebase;//configure overflow time
}

/**
 * @brief  Enables or disables the specified BTM peripheral.
 * @param  NewState[in]: new state of the BTMx peripheral.
 *                  - DISABLE:Function disable
 *                  - ENABLE:Function enable 
 * @retval None
 */
void BTM_Cmd(FunctionalState NewState)
{
  if (NewState == DISABLE)
  {
	/*Disable BTM*/
    BTMCON &= 0x7f;			
  }
  else
  {
	/*Enable BTM*/
    BTMCON |= 0x80;		
  }
}

/**
 * @}
 */
/* End of BTM_Group1.	*/

/** @defgroup BTM_Group2 Interrupts management functions
 *  @brief   Interrupts management functions
 *
@verbatim
 ===============================================================================
            ##### Interrupts management functions #####
 ===============================================================================
@endverbatim
  * @{
  */

/**
 * @brief  Enables or disables the specified BTM interrupts.
 * @param  NewState[in]: new state of the BTM interrupts.
 *                  - DISABLE:Function disable
 *                  - ENABLE:Function enable 
 * @param  Priority[in]: priority of the BTM interrupts.
 *                  - LOW:Low priority
 *                  - HIGH:High priority
 * @retval None
 */
void BTM_ITConfig(FunctionalState NewState, PriorityStatus Priority)
{
  /*interrupt configuration*/
  if (NewState == DISABLE)
  {
    IE1 &= 0xfb;
  }
  else
  {
    IE1 |= 0x04;
  }

  /*Interrupt Priority Setting*/
  if (Priority == LOW)
  {
    IP1 &= 0xfb;
  }
  else
  {
    IP1 |= 0x04;
  }
}
/**
 * @}
 */
/* End of BTM_Group2.	*/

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