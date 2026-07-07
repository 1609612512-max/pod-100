/**
 ******************************************************************************
 * @file    sc95f_option.h
 * @author  SOC AE Team
 * @version V1.1.0
 * @date    2026-2-28
 * @brief   Header file of OPTION module.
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
#ifndef _sc95f_OPTION_H_
#define _sc95f_OPTION_H_
/* Includes ------------------------------------------------------------------*/
#include "sc95f.h"
/** @addtogroup sc95f_StdPeriph_Driver
 * @{
 */

/** @addtogroup OPTION
 * @{
 */

/** @defgroup OPTION_Enumerations OPTION Enumerations
 * @{
 */
 
 /** @brief SYSCLK clock Source
 * @{
 */
typedef enum
{
  SYSCLK_PRESSEL_FOSC_D1  = (uint8_t)0x00,	/*!< Fsys = Fosc/1   */
  SYSCLK_PRESSEL_FOSC_D2  = (uint8_t)0x10,	/*!< Fsys = Fosc/2   */
  SYSCLK_PRESSEL_FOSC_D4  = (uint8_t)0x20,	/*!< Fsys = Fosc/4   */
  SYSCLK_PRESSEL_FOSC_D8  = (uint8_t)0x30 	/*!< Fsys = Fosc/8   */
} SYSCLK_PresSel_TypeDef;
/**
 * @}
 */

/** @brief OPTION_LVR  LVR stalls 
 * @{
 */
typedef enum
{
  LVR_INVALID	= (uint8_t)0x04,	/*!< LVR invalid  */
  LVR_1_9V    = (uint8_t)0x00,	    /*!< LVR 1.9V reset  */
  LVR_2_9V    = (uint8_t)0x01,	    /*!< LVR 2.9V reset  */
  LVR_3_7V    = (uint8_t)0x02,	    /*!< LVR 3.7V reset   */
  LVR_4_3V    = (uint8_t)0x03 	    /*!< LVR 4.3V reset   */
} LVR_Config_TypeDef;

/**
 * @}
 */

/** @brief IAP_OperateRange  Address range that allows IAP operations
 * @{
 */
#if defined(SC95F8x1x) || defined(SC95F7x1x) || defined(SC95FWxx)
typedef enum
{
  IAP_OPERATERANGE__LAST_1K_CODEREGION  = (uint8_t)0x00,	 /*!< Only IAP operations in the last 1k of FLASH  */
  IAP_OPERATERANGE__LAST_2K_CODEREGION  = (uint8_t)0x04,	 /*!< Only IAP operations in the last 2k of FLASH  */
  IAP_OPERATERANGE__LAST_4K_CODEREGION = (uint8_t)0x08, 	 /*!< Only IAP operations in the last 4k of FLASH  */
  IAP_OPERATERANGE__ALL_CODEREGION = (uint8_t)0x0c       	 /*!< Allow IAP operations in the all of FLASH */
} IAP_OperateRange_TypeDef;
#endif
#if defined(SC95F8x2x) || defined(SC95F7x2x) || defined(SC95F8x3x) || defined(SC95F7x3x) || defined (SC95F8x6x) || defined (SC95F7x6x)\
		|| defined (SC95F8x1xB) || defined (SC95F7x1xB) || defined (SC95R751) || defined (SC95F7610B) || defined (SC95F7619B) || defined(SC95FS52x)\
		|| defined (SC95R602)  || defined (SC95R605) || defined(SC95F8x7x) || defined(SC95F7x7x)|| defined(SC95R503) || defined(SC95R506)
typedef enum
{
  IAP_OPERATERANGE__LAST_0K_CODEREGION = (uint8_t)0x00, /*!<  IAP operations are not allowed  */
  IAP_OPERATERANGE__LAST_1K_CODEREGION = (uint8_t)0x04, /*!< Only IAP operations in the last 1k of FLASH  */
  IAP_OPERATERANGE__LAST_2K_CODEREGION = (uint8_t)0x08, /*!< Only IAP operations in the last 2k of FLASH  */
  IAP_OPERATERANGE__ALL_CODEREGION = (uint8_t)0x0c      /*!< Allow IAP operations in the all of FLASH */
} IAP_OperateRange_TypeDef;
#endif
/**
 * @}
 */

/** @brief ADC_Vref  Reference voltage value for ADC
 * @{
 */
#if defined (SC95F8x6x) || defined (SC95F7x6x)  || defined (SC95F8x1xB) || defined (SC95F7x1xB) || defined (SC95R751)\
		|| defined (SC95F7610B) || defined (SC95F7619B) || defined (SC95R602)  || defined (SC95R605) || defined(SC95F8x7x) || defined(SC95F7x7x)\
    || defined(SC95R503) || defined(SC95R506)
typedef enum
{
  ADC_VREF_VDD = 0x00,    /*!< VDD as the ADC reference voltage */
  ADC_VREF_2_048V = 0x40, /*!< the internal 2.048V as the ADC reference voltage value */
  ADC_VREF_1_024V = 0x80, /*!< the internal 1.024V as the ADC reference voltage value */
  ADC_VREF_2_4V = 0xC0    /*!< the internal 2.4V as the ADC reference voltage value */
} ADC_Vref_TypeDef;

#else
typedef enum
{
  ADC_VREF_VDD = 0x00,    /*!< VDD as the ADC reference voltage */
  ADC_VREF_2_048V = 0x40, /*!< the internal 2.048V as the ADC reference voltage value */
  ADC_VREF_1_024V = 0x80,  /*!< the internal 1.024V as the ADC reference voltage value */
  ADC_VREF_2_4V = 0xC0      /*!< the internal 2.4V as the ADC reference voltage value */
} ADC_Vref_TypeDef;
#endif
/**
 * @}
 */
/* End of enumerations -----------------------------------------------------*/


/** @addtogroup OPTION_Functions OPTION Functions
 * @{
 */

/* option configuration ********************************************************/
void OPTION_WDT_Cmd(FunctionalState NewState);
void OPTION_XTIPLL_Cmd(FunctionalState NewState);
void OPTION_SYSCLK_Init(SYSCLK_PresSel_TypeDef SYSCLK_PresSel);
void OPTION_LVR_Init(LVR_Config_TypeDef LVR_Config);
void OPTION_ADC_VrefConfig(ADC_Vref_TypeDef ADC_Vref);
void OPTION_IAP_SetOperateRange(IAP_OperateRange_TypeDef IAP_OperateRange);
void OPTION_JTG_Cmd(FunctionalState NewState);

#if defined(SC95F8x1x) || defined(SC95F7x1x) || defined(SC95FWxx) ||  defined(SC95F8x2x) || defined(SC95F7x2x) || defined(SC95FS52x)\
    || defined(SC95F8x7x) || defined(SC95F7x7x)|| defined(SC95R503) || defined(SC95R506)
void OPTION_RST_PIN_Cmd(FunctionalState NewState);
#endif
/* End of exported functions --------------------------------------------------*/

#endif

/**
 * @}
 */

/**
 * @}
 */
 /******************* (C) COPYRIGHT 2025 SinOne Microelectronics *****END OF FILE****/
 
