/**
 ******************************************************************************
 * @file    sc95f_timer1.h
 * @author  SOC AE Team
 * @version V1.1.0
 * @date    2026-2-28
 * @brief   Header file of TIMER1 module.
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
#ifndef _sc95f_TIMER1_H_
#define _sc95f_TIMER1_H_
/* Includes ------------------------------------------------------------------*/
#include "sc95f.h"

/** @addtogroup sc92f_StdPeriph_Driver
 * @{
 */

/** @addtogroup TIMER1
 * @{
 */
 
/** @defgroup TIMER1_Enumerations
 * @{
 */
 
 /** @brief TIM1_PresSel_TypeDef TIM1 Prescaler
 * @{
 */
typedef enum
{
  TIM1_PRESSEL_FSYS_D12 = ((uint8_t)0x00), /*!< TIMER1 counter source is derived from Fsys/12 */
  TIM1_PRESSEL_FSYS_D1 = ((uint8_t)0x01)   /*!< TIMER1 counting source is derived from the system clock */
} TIM1_PresSel_TypeDef;
/**
 * @}
 */

/** @brief TIM1_CountMode_TypeDef TIM1 Count Mode
 * @{
 */
typedef enum
{
  TIM1_MODE_TIMER = ((uint8_t)0x01),  /*!< TIMER1 is used as a timer */
  TIM1_MODE_COUNTER = ((uint8_t)0x02) /*!< TIMER1 is used as a counter */
} TIM1_CountMode_TypeDef;
/**
 * @}
 */

/** @brief TIM_WorkMode TIM WorkMode
 * @{
 */
typedef enum
{
  TIM1_WORK_MODE0 = ((uint8_t)0x00), /*!< TIMER1 is set to work in mode 0 */
  TIM1_WORK_MODE1 = ((uint8_t)0x01), /*!< TIMER1 is set to work in mode 1 */
  TIM1_WORK_MODE2 = ((uint8_t)0x02), /*!< TIMER1 is set to work in mode 2 */
} TIM1_WorkMode_TypeDef;
/**
 * @}
 */

/**
 * @}
 */
/* End of enumerations -----------------------------------------------------*/

/** @addtogroup TIM1_Functions TIM1 Functions
 * @{
 */

/*macro function********************************************************/

/**
 * @brief  Get the TIMER1 interrupt flag status
 * @param  None
 * @retval TIMER1 Interrupt Flag Status.
 *              - RESET
 *              - SET
 */ 
#define TIM1_GetFlagStatus() (TF1)

/**
 * @brief  Clear the TIMER0 interrupt flag status
 * @param  None
 * @retval None
 */	
#define TIM1_ClearFlag() (TF1 = 0)

/* Time Base functions ********************************************************/
void TIM1_DeInit(void);
void TIM1_TimeBaseInit(TIM1_PresSel_TypeDef TIM1_PrescalerSelection,
                       TIM1_CountMode_TypeDef TIM1_CountMode);
void TIM1_WorkMode0Config(uint16_t TIM1_SetCounter);
void TIM1_WorkMode1Config(uint16_t TIM1_SetCounter);
void TIM1_WorkMode2Config(uint8_t TIM1_SetCounter);
void TIM1_Mode0SetReloadCounter(uint16_t TIM1_SetCounter);
void TIM1_Mode1SetReloadCounter(uint16_t TIM1_SetCounter);
void TIM1_Cmd(FunctionalState NewState);
void TIM1_ITConfig(FunctionalState NewState, PriorityStatus Priority);
void TIM1_WorkModeConfig(TIM1_WorkMode_TypeDef TIM1_WorkMode, uint16_t TIM1_SetCounter);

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