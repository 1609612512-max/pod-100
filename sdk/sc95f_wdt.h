/**
 ******************************************************************************
 * @file    sc95f_wdt.h
 * @author  SOC AE Team
 * @version V1.1.0
 * @date    2026-2-28
 * @brief   Header file of WDT module.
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
#ifndef _sc95f_WDT_H_
#define _sc95f_WDT_H_
/* Includes ------------------------------------------------------------------*/
#include "sc95f.h"

/** @addtogroup sc95f_StdPeriph_Driver
 * @{
 */
 
 /** @addtogroup WDT
 * @{
 */
 
 /** @defgroup WDT_Enumerations WDT Enumerations
 * @{
 */
typedef enum
{
  WDT_OverflowTime_500MS = (uint8_t)0x00,   /*!< The watchdog timer overflow time is set to 500MS */
  WDT_OverflowTime_250MS = (uint8_t)0x01,   /*!< The watchdog timer overflow time is set to 250MS */
  WDT_OverflowTime_125MS = (uint8_t)0x02,   /*!< The watchdog timer overflow time is set to 125MS */
  WDT_OverflowTime_62_5MS = (uint8_t)0x03,  /*!< The watchdog timer overflow time is set to 62.5MS */
  WDT_OverflowTime_31_5MS = (uint8_t)0x04,  /*!< The watchdog timer overflow time is set to 31.5MS */
  WDT_OverflowTime_15_75MS = (uint8_t)0x05, /*!< The watchdog timer overflow time is set to 15.75MS */
  WDT_OverflowTime_7_88MS = (uint8_t)0x06,  /*!< The watchdog timer overflow time is set to 7.88MS */
  WDT_OverflowTime_3_94MS = (uint8_t)0x07   /*!< The watchdog timer overflow time is set to 3.94MS */
} WDT_OverflowTime_TypeDef;
/**
 * @}
 */

/**
 * @}
 */
/* End of enumerations -----------------------------------------------------*/

/** @addtogroup WDT_Exported_Functions WDT Exported Functions
 * @{
 */

/*macro function********************************************************/

/**
 * @brief  Watchdog Timer (WDT) feed operation
 * @param  None
 * @retval None
 */
#define WDT_SetReload() SET_BIT(WDTCON,0x10)

/* WDT Base functions ********************************************************/
void WDT_DeInit(void);
void WDT_Init(WDT_OverflowTime_TypeDef OverflowTime);
void WDT_Cmd(FunctionalState NewState);

#endif
/**
 * @}
 */
/* End of WDT Functions.	*/

/**
 * @}
 */

/**
 * @}
 */
/******************* (C) COPYRIGHT 2025 SinOne Microelectronics *****END OF FILE****/