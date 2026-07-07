/**
 ******************************************************************************
 * @file    sc95f_option.c
 * @author  SOC AE Team
 * @version V1.1.0
 * @date    2026-2-28
 * @brief   option function module
 *          -This document is for the SinOne 95F series microcontrollers.
 *******************************************************************************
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
#include "sc95f_option.h"
/** @addtogroup sc92f_StdPeriph_Driver
 * @{
 */

/** @defgroup OPTION
 *  @brief option driver modules
 *  @{
 */
 
 /** @defgroup OPTION_Functions
 * @{
 */
 
 /** @defgroup OPTION_Group1 Configuration of the option computation unit functions
 *  @brief   Configuration of the option computation unit functions
 *
@verbatim
 ===============================================================================
                     ##### option configuration functions #####
 ===============================================================================
@endverbatim
  * @{
  */
  
  /**
  * @brief  Enables or disables the WDT peripheral.
  * @param  NewState[in]:  new state of the WDT peripheral.
  *                  - DISABLE:Function disable
  *                  - ENABLE:Function enable 
  * @retval None
  */
void OPTION_WDT_Cmd(FunctionalState NewState)
{
  OPINX = 0XC1;

  if (NewState == DISABLE)
  {
    OPREG &= 0X7F;
  }
  else
  {
    OPREG |= 0X80;
  }
}

/**
  * @brief  Enables or disables the XTIPLL clock.
  * @param  NewState[in]: new state of the XTIPLL clock. 
  *                   - DISABLE:Function disable
  *                   - ENABLE:Function enable   
  * @retval None
  */
void OPTION_XTIPLL_Cmd(FunctionalState NewState)
{
  OPINX = 0XC1;

  if (NewState == DISABLE)
  {
    OPREG &= 0XBF;
  }
  else
  {
    OPREG |= 0X40;
  }
}

/**
  * @brief  System clock frequency initialization.
  * @param  SYSCLK_PresSel[in]: specifies the SYSCLK crossover frequencies. 
  *                   - SYSCLK_PRESSEL_FOSC_D1:SYSCLK clock = SYSCLK/1
  *                   - SYSCLK_PRESSEL_FOSC_D2:SYSCLK clock = SYSCLK/2 
  *                   - SYSCLK_PRESSEL_FOSC_D4:SYSCLK clock = SYSCLK/4
  *                   - SYSCLK_PRESSEL_FOSC_D8:SYSCLK clock = SYSCLK/8
  * @retval None
  */
void OPTION_SYSCLK_Init(SYSCLK_PresSel_TypeDef SYSCLK_PresSel)
{
  OPINX = 0XC1;
  OPREG = OPREG & 0XCF | SYSCLK_PresSel;
}

#if defined(SC95F8x1x) || defined(SC95F7x1x) || defined(SC95FWxx) || defined(SC95F8x2x) || defined(SC95F7x2x) || defined(SC95FS52x) || defined(SC95F8x7x) || defined(SC95F7x7x)\
   || defined(SC95R503) || defined	(SC95R506) 
/**
  * @brief  Enables or disables the RST Pin.
  * @param  NewState[in]:  new state of the RST Pin.
  *                  - DISABLE:Function disable
  *                  - ENABLE:Function enable 
  * @retval None
  */
void OPTION_RST_PIN_Cmd(FunctionalState NewState)
{
  OPINX = 0XC1;

  if (NewState == DISABLE)
  {
    OPREG |= 0X08;
  }
  else
  {
    OPREG &= 0XF7;
  }
}
#endif

/**
 * @brief  Configures the LVR voltage gear.
 * @param  LVR_Config[in]: specifies the LVR voltage gear.
 *            - LVR_INVALID: LVR Reset: disable 
 *            - LVR_1_7V: LVR Reset: 1.9V  
 *            - LVR_2_7V: LVR Reset: 2.9V  
 *            - LVR_3_7V: LVR Reset: 3.7V  
 *            - LVR_4_3V: LVR Reset: 4.3V 
 * @retval None
 */
void OPTION_LVR_Init(LVR_Config_TypeDef LVR_Config)
{
  OPINX = 0XC1;
  OPREG = OPREG & 0XF8 | LVR_Config;
}

/**
 * @brief  Configures the ADC Reference voltage gear.
 * @param  ADC_Vref[in]: specifies the ADC Reference voltage.
 *            - ADC_VREF_VDD: ADC reference voltage is VDD 
 *            - ADC_VREF_2_4V: ADC reference voltage is 2.4V
 * SC95F8x6x,SC95F7x6x,SC95F8x1xB,SC95F7x1xB,SC95R751,SC95F7610B,SC95F7619B,SC95R602,SC95R605,SC95F8x7x,SC95F7x7x,SC95R503,SC95R506 Selection Range
 *            - ADC_VREF_VDD: ADC reference voltage is VDD 
 *            - ADC_VREF_1_024V: ADC reference voltage is 1.024V
 *            - ADC_VREF_2_4V: ADC reference voltage is 2.4V
 *            - ADC_VREF_2_048V: ADC reference voltage is 2.048V
 * SC92L840x Selection Range
 *            - ADC_VREF_VDD: ADC reference voltage is VDD 
 *            - ADC_VREF_1_024V: ADC reference voltage is 2.4V
 *            - ADC_VREF_2_048V: ADC reference voltage is 2.048V
 * @retval None
 */
void OPTION_ADC_VrefConfig(ADC_Vref_TypeDef ADC_Vref)
{
  OPINX = 0xC2;

  if (ADC_Vref == ADC_VREF_2_048V)
  {
    OPREG &= 0x3f;
		/* ADC reference voltage is 2.048V	*/
    OPREG |= 0x40; 
  }

  if (ADC_Vref == ADC_VREF_1_024V)
  {
    OPREG &= 0x3f;
		/* ADC reference voltage is 1.024V	*/
    OPREG |= 0x80; 
  }

  if (ADC_Vref == ADC_VREF_2_4V)
  {
    OPREG &= 0x3f;
		/* ADC reference voltage is 1.024V	*/
    OPREG |= 0xC0; 
  }
  
  if (ADC_Vref == ADC_VREF_VDD)
  {
		/* ADC reference voltage is VDD	*/
    OPREG &= 0x3f; 
  }
}

/**
 * @brief  Configures the IAP Operate Range.
 * @param  IAP_OperateRange[in]: specifies the IAP Operate Range.
 * SC95F8x1x,SC95F7x1x,SC95FWxx
 *            - IAP_OPERATERANGE__LAST_1K_CODEREGION: Only IAP operations in the last 1k of FLASH
 *            - IAP_OPERATERANGE__LAST_2K_CODEREGION: Only IAP operations in the last 2k of FLASH
 *            - IAP_OPERATERANGE__LAST_4K_CODEREGION: Only IAP operations in the last 4k of FLASH
 *            - IAP_OPERATERANGE__ALL_CODEREGION: Only IAP operations in the all of FLASH
 * SC95F8x2x,SC95F7x2x,SC95F8x3x,SC95F7x3x,SC95F8x6x,SC95F7x6x,SC95F8x1xB,SC95F7x1xB/
 * SC95R751,SC95F7610B,SC95F7619B,,SC95FS52x,SC95R602,SC95R605,SC95F8x7x,SC95F7x7x,SC95R503,SC95R506Selection Range
 *            - IAP_OPERATERANGE__LAST_0K_CODEREGION: Only IAP operations in the last 0k of FLASH
 *            - IAP_OPERATERANGE__LAST_1K_CODEREGION: Only IAP operations in the last 1k of FLASH
 *            - IAP_OPERATERANGE__LAST_2K_CODEREGION: Only IAP operations in the last 2k of FLASH
 *            - IAP_OPERATERANGE__ALL_CODEREGION: Only IAP operations in the all of FLASH
 * @retval None
 */
void OPTION_IAP_SetOperateRange(IAP_OperateRange_TypeDef IAP_OperateRange)
{
  OPINX = 0xC2;
  OPREG = (OPREG & 0xF3) | IAP_OperateRange;
}

/**
 * @brief  Enables or disables the JTAG function.
 * @param  NewState[in]: new state of the JTAG peripheral. 
 *                  - DISABLE:Function disable
 *                  - ENABLE:Function enable 
 * @retval None
 */
void OPTION_JTG_Cmd(FunctionalState NewState)
{
  OPINX = 0xC2;
  if (NewState == DISABLE)
  {
    OPREG |= 0X10;
  }
  else
  {
    OPREG &= 0XEF;
  }
}
/**
 * @}
 */
/* End of option_Group1.	*/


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