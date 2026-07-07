/**
 ******************************************************************************
 * @file    sc95f_timer2.h
 * @author  SOC AE Team
 * @version V1.1.0
 * @date    2026-2-28
 * @brief   Header file of TIMER2 module.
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
/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef _sc95f_TIMER3_H_
#define _sc95f_TIMER3_H_
/* Includes ------------------------------------------------------------------*/
#include "sc95f.H"
/** @addtogroup sc95f_StdPeriph_Driver
 * @{
 */

/** @addtogroup TIMER3
 * @{
 */
 
/** @defgroup TIMER3_Enumerations
 * @{
 */
 
 /** @brief TIM3_PresSel_TypeDef TIM2 Prescaler
 * @{
 */
typedef enum
{
  TIM3_PRESSEL_FSYS_D12 = ((uint8_t)0x00), /*!< TIMER3 counter source is derived from Fsys/12 */
  TIM3_PRESSEL_FSYS_D1 = ((uint8_t)0x01)   /*!< TIMER3 counting source is derived from the system clock */
} TIM3_PresSel_TypeDef;
/**
 * @}
 */


/** @brief TIM3_Flag_TypeDef TIM3 Flag
 * @{
 */
#if defined(SC95F8x1x) || defined(SC95F7x1x) || defined(SC95FWxx)
typedef enum
{
  TIM3_FLAG_TF3 = (uint8_t)0x80, /*!< The interrupt flag bit TF3 */
} TIM3_Flag_TypeDef;
#endif
/**
 * @}
 */

/** @brief TIM3_CountMode_TypeDef TIM3 Count Mode
 * @{
 */
#if defined(SC95F8x2x) || defined(SC95F7x2x) || defined(SC95F8x3x) || defined(SC95F7x3x) || defined (SC95F8x6x) || defined (SC95F7x6x)\
		|| defined (SC95F8x1xB) || defined (SC95F7x1xB) || defined (SC95R751) || defined (SC95F7610B) || defined (SC95F7619B) || defined(SC95FS52x)\
		|| defined (SC95R602)  || defined (SC95R605) || defined(SC95F8x7x) || defined(SC95F7x7x)|| defined(SC95R503)|| defined(SC95R506)
typedef enum
{
  TIM3_MODE_TIMER = ((uint8_t)0x01),  /*!< TIMER3 is used as a timer */
  TIM3_MODE_COUNTER = ((uint8_t)0x02) /*!< TIMER3 is used as a counter */
} TIM3_CountMode_TypeDef;
/**
 * @}
 */

/** @brief TIM3_CountDirection_TypeDef TIM3 CountDirection
 * @{
 */
typedef enum
{
  TIM3_COUNTDIRECTION_UP = ((uint8_t)0x00),     /*!< Up-counting mode selected */
  TIM3_COUNTDIRECTION_DOWN_UP = ((uint8_t)0x10) /*!< Up/down-counting mode selected */
} TIM3_CountDirection_TypeDef;
/**
 * @}
 */

/** @brief TIM3_Flag_TypeDef TIM3 Flag
 * @{
 */
typedef enum
{
  TIM3_FLAG_TF3 = (uint8_t)0x80, /*!< The interrupt flag bit TF3 */
  TIM3_FLAG_EXF3 = (uint8_t)0x40 /*!< The interrupt flag bit EXF3 */
} TIM3_Flag_TypeDef;
/**
 * @}
 */

/** @brief TIM3_WorkMode_TypeDef TIM3 WorkMode
 * @{
 */
typedef enum
{
  TIM3_WORK_MODE0 = ((uint8_t)0x00), /*!< TIMER3 is set to work in mode 0 */
  TIM3_WORK_MODE1 = ((uint8_t)0x01), /*!< TIMER3 is set to work in mode 1 */
  TIM3_WORK_MODE3 = ((uint8_t)0x03), /*!< TIMER3 is set to work in mode 3 */
} TIM3_WorkMode_TypeDef;
#endif
/**
 * @}
 */
/**
 * @}
 */
/* End of enumerations -----------------------------------------------------*/

/** @addtogroup TIM3_Functions TIM3 Functions
 * @{
 */
/* Initialization and Configuration functions ***********************************************/
void TIM3_DeInit();
void TIM3_PrescalerSelection(TIM3_PresSel_TypeDef TIM3_PrescalerSelection);
void TIM3_WorkMode1Config(uint16_t TIM3_SetCounter);
void TIM3_Cmd(FunctionalState NewState);
void TIM3_ITConfig(FunctionalState NewState, PriorityStatus Priority);
FlagStatus TIM3_GetFlagStatus(TIM3_Flag_TypeDef TIM3_Flag);
void TIM3_ClearFlag(TIM3_Flag_TypeDef TIM3_Flag);

#if defined(SC95F8x2x) || defined(SC95F7x2x) || defined(SC95F8x3x) || defined(SC95F7x3x) || defined (SC95F8x6x) || defined (SC95F7x6x)\
		|| defined (SC95F8x1xB) || defined (SC95F7x1xB) || defined (SC95R751) || defined (SC95F7610B) || defined (SC95F7619B) || defined(SC95FS52x)\
		|| defined (SC95R602)  || defined (SC95R605) || defined(SC95F8x7x) || defined(SC95F7x7x)|| defined(SC95R503)|| defined(SC95R506)
void TIM3_TimeBaseInit(TIM3_CountMode_TypeDef TIM3_CountMode,
                       TIM3_CountDirection_TypeDef TIM3_CountDirection);
void TIM3_WorkMode0Config(uint16_t TIM3_SetCounter);
void TIM3_WorkMode3Config(uint16_t TIM3_SetCounter);
void TIM3_WorkModeConfig(TIM3_WorkMode_TypeDef TIM3_WorkMode, uint16_t TIM3_SetCounter);
void TIM3_SetEXEN3(FunctionalState NewState);
#endif
/**
 * @}
 */
/* End of exported functions --------------------------------------------------*/
/**
 * @}
 */

/**
 * @}
 */

#endif
/******************* (C) COPYRIGHT 2025 SinOne Microelectronics *****END OF FILE****/