/**
 ******************************************************************************
 * @file    sc95f_INT.h
 * @author  SOC AE Team
 * @version V1.1.0
 * @date    2026-2-28
 * @brief   Header file of INT module.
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
#ifndef _sc95f_INT_H_
#define _sc95f_INT_H_
/* Includes ------------------------------------------------------------------*/
#include "sc95f.h"

/** @addtogroup sc95f_StdPeriph_Driver
 * @{
 */
 
 /** @addtogroup INT
 * @{
 */
 
/* Exported enumerations ------------------------------------------------------------*/
/** @defgroup INT_Exported_Enumerations INT Exported Enumerations
 * @{
 */
 
 /** @brief INT_TriggerMode_Typedef INT TriggerMode
 * @{
 */
typedef enum
{
  INT_TRIGGER_RISE_ONLY = (uint8_t)0x01, /*!< The external interrupt trigger mode is set to the rising edge  */
  INT_TRIGGER_FALL_ONLY = (uint8_t)0x02, /*!< The external interrupt trigger mode is set to the falling edge  */
  INT_TRIGGER_RISE_FALL = (uint8_t)0x03, /*!< The external interrupt trigger mode is set to both the rising and falling edges  */
  INT_TRIGGER_DISABLE = (uint8_t)0x04    /*!< Disable external interrupt triggering  */
} INT_TriggerMode_Typedef;
/**
 * @}
 */

/** @brief INTx_Typedef INTx Seclection
 * @{
 */
typedef enum
{
  INT0 = (uint8_t)0x00, /*!<  External Interrupt 0 */
  INT1 = (uint8_t)0x01, /*!<  External Interrupt 1 */
  INT2 = (uint8_t)0x02  /*!<  External Interrupt 2 */
} INTx_Typedef;
/**
 * @}
 */

/** @brief INT0x_Typedef INT0x Seclection
 * @{
 */
#if defined(SC95F8x1x) || defined(SC95F7x1x) || defined(SC95FWxx) || defined(SC95F8x3x) || defined(SC95F7x3x)\
		|| defined (SC95F8x6x) || defined (SC95F7x6x) || defined (SC95F8x1xB) || defined (SC95F7x1xB) || defined (SC95F7619B)\
		|| defined (SC95R602)  || defined (SC95R605)
typedef enum
{
  INT04 = (uint8_t)0x10, /*!<  Set P04 as the external interrupt pin */
  INT05 = (uint8_t)0x20, /*!<  Set P05 as the external interrupt pin */
  INT06 = (uint8_t)0x40, /*!<  Set P06 as the external interrupt pin */
  INT07 = (uint8_t)0x80  /*!<  Set P07 as the external interrupt pin */
} INT0x_Typedef;
#endif

#if defined(SC95F8x2x) || defined(SC95F7x2x) || defined(SC95FS52x) || defined (SC95F8x7x) || defined (SC95F7x7x) || defined(SC95R503)\
   || defined(SC95R506)
typedef enum
{
  INT01 = (uint8_t)0x02, /*!<  Set P01 as the external interrupt pin */
  INT02 = (uint8_t)0x04, /*!<  Set P02 as the external interrupt pin */
  INT03 = (uint8_t)0x08  /*!<  Set P03 as the external interrupt pin */
} INT0x_Typedef;
#endif

#if defined (SC95R751)
typedef enum
{
  INT06 = (uint8_t)0x40, /*!<  Set P06 as the external interrupt pin */
  INT07 = (uint8_t)0x80  /*!<  Set P07 as the external interrupt pin */
} INT0x_Typedef;
#endif

#if defined (SC95F7610B)
typedef enum
{
  INT06 = (uint8_t)0x40, /*!<  Set P06 as the external interrupt pin */
  INT07 = (uint8_t)0x80  /*!<  Set P07 as the external interrupt pin */
} INT0x_Typedef;
#endif

/**
 * @}
 */


/** @brief INT1x_Typedef INT1x Seclection
 * @{
 */
#if defined(SC95F8x1x) || defined(SC95F7x1x) || defined(SC95FWxx) || defined(SC95F8x3x) || defined(SC95F7x3x)\
		|| defined (SC95F8x6x) || defined (SC95F7x6x) || defined (SC95F8x1xB) || defined (SC95F7x1xB) || defined (SC95F7619B)\
		|| defined (SC95R602)  || defined (SC95R605)
typedef enum
{
  INT10 = (uint8_t)0x01, /*!<  Set P10 as the external interrupt pin */
  INT11 = (uint8_t)0x02, /*!<  Set P11 as the external interrupt pin */
  INT12 = (uint8_t)0x04, /*!<  Set P12 as the external interrupt pin */
  INT13 = (uint8_t)0x08, /*!<  Set P13 as the external interrupt pin */
  INT14 = (uint8_t)0x10, /*!<  Set P14 as the external interrupt pin */
  INT15 = (uint8_t)0x20, /*!<  Set P15 as the external interrupt pin */
  INT16 = (uint8_t)0x40, /*!<  Set P16 as the external interrupt pin */
  INT17 = (uint8_t)0x80  /*!<  Set P17 as the external interrupt pin */
} INT1x_Typedef;
#endif

#if defined(SC95F8x2x) || defined(SC95F7x2x) || defined(SC95FS52x) || defined (SC95F8x7x) || defined (SC95F7x7x) || defined(SC95R503)\
  || defined(SC95R506)
typedef enum
{
  INT10 = (uint8_t)0x01, /*!<  Set P14 as the external interrupt pin */
  INT11 = (uint8_t)0x02, /*!<  Set P11 as the external interrupt pin */
  INT12 = (uint8_t)0x04, /*!<  Set P12 as the external interrupt pin */
  INT13 = (uint8_t)0x08  /*!<  Set P13 as the external interrupt pin */
} INT1x_Typedef;
#endif

#if defined (SC95R751)
typedef enum
{
  INT11 = (uint8_t)0x02, /*!<  Set P11 as the external interrupt pin */
  INT12 = (uint8_t)0x04, /*!<  Set P12 as the external interrupt pin */
  INT13 = (uint8_t)0x08, /*!<  Set P13 as the external interrupt pin */
  INT14 = (uint8_t)0x10, /*!<  Set P14 as the external interrupt pin */
  INT15 = (uint8_t)0x20, /*!<  Set P15 as the external interrupt pin */
  INT16 = (uint8_t)0x40, /*!<  Set P16 as the external interrupt pin */
  INT17 = (uint8_t)0x80  /*!<  Set P17 as the external interrupt pin */
} INT1x_Typedef;
#endif

#if defined (SC95F7610B)
typedef enum
{
  INT10 = (uint8_t)0x01, /*!<  Set P10 as the external interrupt pin */
  INT11 = (uint8_t)0x02, /*!<  Set P11 as the external interrupt pin */
  INT12 = (uint8_t)0x04, /*!<  Set P12 as the external interrupt pin */
  INT13 = (uint8_t)0x08, /*!<  Set P13 as the external interrupt pin */
  INT14 = (uint8_t)0x10, /*!<  Set P14 as the external interrupt pin */
} INT1x_Typedef;
#endif
/**
 * @}
 */

/** @brief INT1x_Typedef INT1x Seclection
 * @{
 */
#if defined(SC95F8x1x) || defined(SC95F7x1x) || defined(SC95FWxx) || defined(SC95F8x3x) || defined(SC95F7x3x)\
		|| defined (SC95F8x6x) || defined (SC95F7x6x) || defined (SC95F8x1xB) || defined (SC95F7x1xB) || defined (SC95F7619B)\
		|| defined (SC95R602)  || defined (SC95R605)
typedef enum
{
  INT20 = (uint8_t)0x01, /*!<  Set P20 as the external interrupt pin */
  INT21 = (uint8_t)0x02, /*!<  Set P21 as the external interrupt pin */
  INT22 = (uint8_t)0x04, /*!<  Set P22 as the external interrupt pin */
  INT23 = (uint8_t)0x08  /*!<  Set P23 as the external interrupt pin */
} INT2x_Typedef;
#endif

#if defined(SC95F8x2x) || defined(SC95F7x2x) || defined(SC95FS52x) || defined (SC95F8x7x) || defined (SC95F7x7x) || defined(SC95R503)\
   || defined(SC95R506)
typedef enum
{
  INT20 = (uint8_t)0x01, /*!<  Set P20 as the external interrupt pin */
  INT21 = (uint8_t)0x02, /*!<  Set P21 as the external interrupt pin */
  INT22 = (uint8_t)0x04, /*!<  Set P22 as the external interrupt pin */
  INT23 = (uint8_t)0x08, /*!<  Set P23 as the external interrupt pin */
  INT24 = (uint8_t)0x10, /*!<  Set P24 as the external interrupt pin */
  INT25 = (uint8_t)0x20  /*!<  Set P25 as the external interrupt pin */
} INT2x_Typedef;
#endif

#if defined (SC95F7610B)
typedef enum
{
  INT20 = (uint8_t)0x01, /*!<  Set P20 as the external interrupt pin */
  INT21 = (uint8_t)0x02, /*!<  Set P21 as the external interrupt pin */
  INT22 = (uint8_t)0x04, /*!<  Set P22 as the external interrupt pin */
} INT2x_Typedef;
#endif
/**
 * @}
 */

/**
 * @}
 */
/* End of enumerations -----------------------------------------------------*/

/** @addtogroup INT_Exported_Functions INT Exported Functions
 * @{
 */

/* INT Base functions ********************************************************/void INT_DeInit(INTx_Typedef INTx);
void INT0_SetTriggerMode(uint8_t INT0x, INT_TriggerMode_Typedef TriggerMode);
void INT1_SetTriggerMode(uint8_t INT1x, INT_TriggerMode_Typedef TriggerMode);
#if !defined (SC95R751)
void INT2_SetTriggerMode(uint8_t INT2x, INT_TriggerMode_Typedef TriggerMode);
#endif
void INT0_ITConfig(FunctionalState NewState, PriorityStatus Priority);
void INT1_ITConfig(FunctionalState NewState, PriorityStatus Priority);
#if !defined (SC95R751)
void INT2_ITConfig(FunctionalState NewState, PriorityStatus Priority);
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
