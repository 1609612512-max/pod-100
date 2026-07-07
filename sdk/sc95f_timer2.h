/**
 ******************************************************************************
 * @file    sc95f_timer2.h
 * @author  SOC AE Team
 * @version V1.1.0
 * @date    2026-2-28
 * @brief   Header file of TIMER2 module.
 *          -This document is for the SinOne 95F series microcontrollers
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
#ifndef _sc95f_TIMER2_H_
#define _sc95f_TIMER2_H_
/* Includes ------------------------------------------------------------------*/
#include "sc95f.H"

/** @addtogroup sc95f_StdPeriph_Driver
 * @{
 */

/** @addtogroup TIMER2
 * @{
 */
 
/** @defgroup TIMER2_Enumerations
 * @{
 */
 
 /** @brief TIM2_PresSel_TypeDef TIM2 Prescaler
 * @{
 */
typedef enum
{
  TIM2_PRESSEL_FSYS_D12 = ((uint8_t)0x00), /*!< TIMER2 counter source is derived from Fsys/12 */
  TIM2_PRESSEL_FSYS_D1 = ((uint8_t)0x01)   /*!< TIMER2 counting source is derived from the system clock */
} TIM2_PresSel_TypeDef;
/**
 * @}
 */

/** @brief TIM2_CountMode_TypeDef TIM2 Count Mode
 * @{
 */
typedef enum
{
  TIM2_MODE_TIMER = ((uint8_t)0x01),  /*!< TIMER2 is used as a timer */
  TIM2_MODE_COUNTER = ((uint8_t)0x02) /*!< TIMER2 is used as a counter */
} TIM2_CountMode_TypeDef;
/**
 * @}
 */

/** @brief TIM_WorkMode TIM WorkMode
 * @{
 */
typedef enum
{
  TIM2_COUNTDIRECTION_UP = ((uint8_t)0x00),     /*!< Up-counting mode selected */
  TIM2_COUNTDIRECTION_DOWN_UP = ((uint8_t)0x10) /*!< Up/down-counting mode selected */
} TIM2_CountDirection_TypeDef;
/**
 * @}
 */

/** @brief TIM2_Flag_TypeDef TIM2 Flag
 * @{
 */
typedef enum
{
  TIM2_FLAG_TF2 = (uint8_t)0x80, /*!< The interrupt flag bit TF2 */
  TIM2_FLAG_EXF2 = (uint8_t)0x40 /*!< The interrupt flag bit EXF2 */
} TIM2_Flag_TypeDef;
/**
 * @}
 */

/** @brief TIM2_WorkMode_TypeDef TIM2 WorkMode
 * @{
 */
typedef enum
{
  TIM2_WORK_MODE0 = ((uint8_t)0x00), /*!< TIMER2 is set to work in mode 0 */
  TIM2_WORK_MODE1 = ((uint8_t)0x01), /*!< TIMER2 is set to work in mode 1 */
  TIM2_WORK_MODE3 = ((uint8_t)0x03), /*!< TIMER2 is set to work in mode 3 */
} TIM2_WorkMode_TypeDef;
/**
 * @}
 */
/* End of enumerations -----------------------------------------------------*/

/** @addtogroup TIM2_Functions TIM2 Functions
 * @{
 */
/* Initialization and Configuration functions ***********************************************/
void TIM2_DeInit();
void TIM2_PrescalerSelection(TIM2_PresSel_TypeDef TIM2_PrescalerSelection);
void TIM2_TimeBaseInit(TIM2_PresSel_TypeDef TIM2_PrescalerSelection,
                       TIM2_CountMode_TypeDef TIM2_CountMode,
                       TIM2_CountDirection_TypeDef TIM2_CountDirection);
void TIM2_WorkMode0Config(uint16_t TIM2_SetCounter);
void TIM2_WorkMode1Config(uint16_t TIM2_SetCounter);
void TIM2_WorkMode3Config(uint16_t TIM2_SetCounter);
void TIM2_WorkModeConfig(TIM2_WorkMode_TypeDef TIM2_WorkMode, uint16_t TIM2_SetCounter);
/* Time Base functions ********************************************************/
void TIM2_SetEXEN2(FunctionalState NewState);
void TIM2_Cmd(FunctionalState NewState);
uint16_t TIM2_GetCapture(void);
/* Interrupt Handler functions  ***********************************************/
void TIM2_ITConfig(FunctionalState NewState, PriorityStatus Priority);
FlagStatus TIM2_GetFlagStatus(TIM2_Flag_TypeDef TIM2_Flag);
void TIM2_ClearFlag(TIM2_Flag_TypeDef TIM2_Flag);
/**
 * @}
 */
/* End of exported functions --------------------------------------------------*/
#endif
/**
 * @}
 */

/**
 * @}
 */
/******************* (C) COPYRIGHT 2025 SinOne Microelectronics *****END OF FILE****/