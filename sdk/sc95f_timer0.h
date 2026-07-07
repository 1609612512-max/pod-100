/**
 ******************************************************************************
 * @file    sc95f_timer0.h
 * @author  SOC AE Team
 * @version V1.1.0
 * @date    2026-2-28
 * @brief   Header file of TIMER0 module.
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
#ifndef _sc95f_TIMER0_H_
#define _sc95f_TIMER0_H_
/* Includes ------------------------------------------------------------------*/
#include "sc95f.h"
/** @addtogroup sc92f_StdPeriph_Driver
 * @{
 */

/** @addtogroup TIMER0
 * @{
 */
 
/** @defgroup TIMER0_Enumerations
 * @{
 */
 
/** @brief TIM0_PresSel_TypeDef TIM0 Prescaler
 * @{
 */
typedef enum
{
  TIM0_PRESSEL_FSYS_D12 = ((uint8_t)0x00), /*!< TIMER0 counter source is derived from Fsys/12 */
  TIM0_PRESSEL_FSYS_D1 = ((uint8_t)0x01)   /*!< TIMER0 counting source is derived from the system clock */
} TIM0_PresSel_TypeDef;
/**
 * @}
 */

/** @brief TIM0_CountMode_TypeDef TIM Count Mode
 * @{
 */
typedef enum
{
  TIM0_MODE_TIMER = ((uint8_t)0x01),  /*!< TIMER0 is used as a timer */
  TIM0_MODE_COUNTER = ((uint8_t)0x02) /*!< TIMER0 is used as a counter */
} TIM0_CountMode_TypeDef;
/**
 * @}
 */

/** @brief TIM0_WorkMode TIM0 WorkMode
 * @{
 */
typedef enum
{
  TIM0_WORK_MODE0 = ((uint8_t)0x00), /*!< TIMER0 is set to work in mode 0 */
  TIM0_WORK_MODE1 = ((uint8_t)0x01), /*!< TIMER0 is set to work in mode 1 */
  TIM0_WORK_MODE2 = ((uint8_t)0x02), /*!< TIMER0 is set to work in mode 2 */
  TIM0_WORK_MODE3 = ((uint8_t)0x03)  /*!< TIMER0 is set to work in mode 3 */
} TIM0_WorkMode_TypeDef;
/**
 * @}
 */

/**
 * @}
 */
/* End of enumerations -----------------------------------------------------*/

/** @addtogroup TIM0_Functions TIM0 Functions
 * @{
 */

/*macro function********************************************************/


/**
 * @brief  Get the TIMER0 interrupt flag status
 * @param  None
 * @retval TIMER0 Interrupt Flag Status.
 *              - RESET
 *              - SET
 */ 
#define TIM0_GetFlagStatus() (TF0)

 /**
 * @brief  Clear the TIMER0 interrupt flag status
 * @param  None
 * @retval None
 */		
#define TIM0_ClearFlag() (TF0 = 0)
/* Time Base functions ********************************************************/
void TIM0_DeInit(void);
void TIM0_TimeBaseInit(TIM0_PresSel_TypeDef TIM0_PrescalerSelection,
                       TIM0_CountMode_TypeDef TIM0_CountMode);
void TIM0_WorkMode0Config(uint16_t TIM0_SetCounter);
void TIM0_WorkMode1Config(uint16_t TIM0_SetCounter);
void TIM0_WorkMode2Config(uint8_t TIM0_SetCounter);
void TIM0_WorkMode3Config(uint8_t TIM0_SetCounter, uint8_t TIM1_SetCounter);
void TIM0_Mode0SetReloadCounter(uint16_t TIM0_SetCounter);
void TIM0_Mode1SetReloadCounter(uint16_t TIM0_SetCounter);
void TIM0_SetTL0Counter(uint8_t TIM0_SetCounter);
void TIM0_SetTH0Counter(uint8_t TIM0_SetCounter);
void TIM0_Cmd(FunctionalState NewState);
void TIM0_ITConfig(FunctionalState NewState, PriorityStatus Priority);
void TIM0_WorkModeConfig(TIM0_WorkMode_TypeDef TIM0_WorkMode, uint16_t TIM0_SetCounter1,
                         uint16_t TIM0_SetCounter2);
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