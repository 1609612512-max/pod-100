/**
 ******************************************************************************
 * @file    sc95f_pwr.c
 * @author  SOC AE Team
 * @version V1.1.0
 * @date    2026-2-28
 * @brief   PWR function module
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
#include "sc95f_pwr.h"

/** @addtogroup sc95f_StdPeriph_Driver
 * @{
 */
 
/** @defgroup PWR
 * @brief PWR driver modules
 * @{
 */

/** @defgroup PWR_Functions
 * @{
 */
 
 /** @defgroup PWR_Group1 Initialization and Configuration functions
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
 * @brief  DeInitializes the PWR peripheral
 * @param  None
 * @retval None
 */ 
void PWR_DeInit(void)
{
  PCON &= 0XFC;
}

/**
 * @}
 */
/* End of PWR_Group1.	*/

/** @defgroup PWR_Group2 Base functions
 *  @brief   Interrupts management functions
 *
@verbatim
 ===============================================================================
                     ##### Base functions #####
 ===============================================================================
@endverbatim
  * @{
  */

/**
 * @brief  MCU enters STOP mode
 * @param  None
 * @retval None
 */
void PWR_EnterSTOPMode(void)
{
  /* enters STOP mode */
  PCON |= 0X02;
  _nop_();
  _nop_();
  _nop_();
  _nop_();
  _nop_();
  _nop_();
  _nop_();
  _nop_();
  _nop_();
  _nop_();
  _nop_();
  _nop_();
  _nop_();
  _nop_();
	_nop_();
  _nop_();
}

/**
 * @brief  MCU enters IDLE mode
 * @param  None
 * @retval None
 */ 
void PWR_EnterIDLEMode(void)
{
  PCON |= 0X01;
  _nop_();
  _nop_();
  _nop_();
  _nop_();
  _nop_();
  _nop_();
  _nop_();
  _nop_();
  _nop_();
  _nop_();
	_nop_();
	_nop_();
  _nop_();
  _nop_();
	_nop_();
	_nop_();
}

/**
 * @brief  MCU enters software reset
 * @param  None
 * @retval None
 */ 
void PWR_SoftwareReset(void)
{
	/* software reset */
	PCON |= 0X08;	
	_nop_();		
	_nop_();
	_nop_();
	_nop_();
	_nop_();
	_nop_();
	_nop_();
	_nop_();
	_nop_();
  _nop_();
  _nop_();
	_nop_();
	_nop_();
	_nop_();
	_nop_();
	_nop_();
}
/**
 * @}
 */
/* End of PWR_Group2.	*/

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