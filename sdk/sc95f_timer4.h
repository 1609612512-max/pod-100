/**
 ******************************************************************************
 * @file    sc95f_timer4.h
 * @author  SOC AE Team
 * @version V1.1.0
 * @date    2026-2-28
 * @brief   Header file of TIMER4 module.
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
#ifndef _sc95f_TIMER4_H_
#define _sc95f_TIMER4_H_
/* Includes ------------------------------------------------------------------*/
#include "sc95f.H"
/** @addtogroup sc95f_StdPeriph_Driver
 * @{
 */

/** @addtogroup TIMER4
 * @{
 */
 
/** @defgroup TIMER4_Enumerations
 * @{
 */
 
 /** @brief TIM4_PresSel_TypeDef TIM4 Prescaler
 * @{
 */
typedef enum
{
  TIM4_PRESSEL_FSYS_D12 = ((uint8_t)0x00), /*!< TIMER4 counter source is derived from Fsys/12 */
  TIM4_PRESSEL_FSYS_D1 = ((uint8_t)0x01)   /*!< TIMER4 counting source is derived from the system clock */
} TIM4_PresSel_TypeDef;
/**
 * @}
 */



/** @brief TIM4_Flag_TypeDef TIM4 Flag
 * @{
 */
#if defined(SC95F8x1x) || defined(SC95F7x1x) || defined(SC95FWxx)
typedef enum
{
  TIM4_FLAG_TF4 = (uint8_t)0x80, /*!< The interrupt flag bit TF4 */
} TIM4_Flag_TypeDef;
#endif
/**
 * @}
 */


/** @brief TIM4_CountMode_TypeDef TIM3 Count Mode
 * @{
 */
#if defined(SC95F8x2x) || defined(SC95F7x2x) || defined(SC95F8x3x) || defined(SC95F7x3x) || defined (SC95F8x6x) || defined (SC95F7x6x)\
		|| defined (SC95F8x1xB) || defined (SC95F7x1xB)  || defined (SC95R751) || defined (SC95F7610B) || defined (SC95F7619B) || defined(SC95FS52x)\
		|| defined (SC95R602)  || defined (SC95R605) || defined(SC95F8x7x) || defined(SC95F7x7x)|| defined(SC95R503)|| defined(SC95R506)
typedef enum
{
  TIM4_MODE_TIMER = ((uint8_t)0x01),  /*!< TIMER4 is used as a timer */
  TIM4_MODE_COUNTER = ((uint8_t)0x02) /*!< TIMER4 is used as a counter */
} TIM4_CountMode_TypeDef;
/**
 * @}
 */

/** @brief TIM4_CountDirection_TypeDef TIM4 CountDirection
 * @{
 */
typedef enum
{
  TIM4_COUNTDIRECTION_UP = ((uint8_t)0x00),     /*!< Up-counting mode selected */
  TIM4_COUNTDIRECTION_DOWN_UP = ((uint8_t)0x10) /*!< Up/down-counting mode selected */
} TIM4_CountDirection_TypeDef;
/**
 * @}
 */

/** @brief TIM4_Flag_TypeDef TIM4 Flag
 * @{
 */
typedef enum
{
  TIM4_FLAG_TF4 = (uint8_t)0x80, /*!< The interrupt flag bit TF4 */
  TIM4_FLAG_EXF4 = (uint8_t)0x40 /*!< The interrupt flag bit EXF4 */
} TIM4_Flag_TypeDef;
/**
 * @}
 */

/** @brief TIM4_WorkMode TIM4 WorkMode
 * @{
 */
typedef enum
{
  TIM4_WORK_MODE0 = ((uint8_t)0x00), /*!< TIMER4 is set to work in mode 0 */
  TIM4_WORK_MODE1 = ((uint8_t)0x01), /*!< TIMER4 is set to work in mode 1 */
  TIM4_WORK_MODE3 = ((uint8_t)0x03), /*!< TIMER4 is set to work in mode 3 */
} TIM4_WorkMode_TypeDef;
#endif
/**
 * @}
 */

/**
 * @}
 */
/* End of enumerations -----------------------------------------------------*/

/** @addtogroup TIM4_Functions TIM4 Functions
 * @{
 */
/* Initialization and Configuration functions ***********************************************/
void TIM4_DeInit();
void TIM4_PrescalerSelection(TIM4_PresSel_TypeDef TIM4_PrescalerSelection);
void TIM4_WorkMode1Config(uint16_t TIM4_SetCounter);
void TIM4_Cmd(FunctionalState NewState);
void TIM4_ITConfig(FunctionalState NewState, PriorityStatus Priority);
FlagStatus TIM4_GetFlagStatus(TIM4_Flag_TypeDef TIM4_Flag);
void TIM4_ClearFlag(TIM4_Flag_TypeDef TIM4_Flag);

#if defined(SC95F8x2x) || defined(SC95F7x2x) || defined(SC95F8x3x) || defined(SC95F7x3x) || defined (SC95F8x6x) || defined (SC95F7x6x)\
		|| defined (SC95F8x1xB) || defined (SC95F7x1xB) || defined (SC95R751) || defined (SC95F7610B) || defined (SC95F7619B) || defined(SC95FS52x)\
		|| defined (SC95R602)  || defined (SC95R605) || defined(SC95F8x7x) || defined(SC95F7x7x)|| defined(SC95R503)|| defined(SC95R506)
void TIM4_TimeBaseInit(TIM4_CountMode_TypeDef TIM4_CountMode,
                       TIM4_CountDirection_TypeDef TIM4_CountDirection);
void TIM4_WorkMode0Config(uint16_t TIM4_SetCounter);
void TIM4_WorkMode3Config(uint16_t TIM4_SetCounter);
void TIM4_WorkModeConfig(TIM4_WorkMode_TypeDef TIM4_WorkMode, uint16_t TIM4_SetCounter);
void TIM4_SetEXEN4(FunctionalState NewState);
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