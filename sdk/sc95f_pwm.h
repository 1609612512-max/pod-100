/**
 ******************************************************************************
 * @file    sc95f_pwm.h
 * @author  SOC AE Team
 * @version V1.1.0
 * @date    2026-2-28
 * @brief   Header file of PWM module.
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
#ifndef _sc95f_PWM_H_
#define _sc95f_PWM_H_
/* Includes ------------------------------------------------------------------*/
#include "sc95f.h"
/** @addtogroup sc92f_StdPeriph_Driver
 * @{
 */

/** @addtogroup PWM
 * @{
 */

/** @defgroup PWM_Enumerations PWM Enumerations
 * @{
 */
 

#if defined(SC95F8x1x) || defined(SC95F7x1x)
 /** @brief PWM_OutputPin_TypeDef PWM Output Pin
 * @{
 */
typedef enum
{
  PWM40 = (uint8_t)0x01, /*!< PWM output channel selection: PWM40 */
  PWM41 = (uint8_t)0x02, /*!< PWM output channel selection: PWM41 */
  PWM42 = (uint8_t)0x04, /*!< PWM output channel selection: PWM42 */
  PWM43 = (uint8_t)0x08, /*!< PWM output channel selection: PWM43 */
  PWM50 = (uint8_t)0x10, /*!< PWM output channel selection: PWM50 */
  PWM51 = (uint8_t)0x20, /*!< PWM output channel selection: PWM51 */
  PWM52 = (uint8_t)0x40, /*!< PWM output channel selection: PWM52 */
  PWM53 = (uint8_t)0x80  /*!< PWM output channel selection: PWM53 */
} PWM_OutputPin_TypeDef;
/**
 * @}
 */

/** @brief PWM_Prescaler PWM Prescaler
 * @{
 */
typedef enum
{
  PWM_PRESSEL_FHRC_D1 = (uint8_t)0x00, /*!< PWM prescaler set to Fhrc/1 */ 
  PWM_PRESSEL_FHRC_D2 = (uint8_t)0x10, /*!< PWM prescaler set to Fhrc/2 */ 
  PWM_PRESSEL_FHRC_D4 = (uint8_t)0x20, /*!< PWM prescaler set to Fhrc/4 */ 
  PWM_PRESSEL_FHRC_D8 = (uint8_t)0x30  /*!< PWM prescaler set to Fhrc/8 */ 
} PWM_PresSel_TypeDef;
/**
 * @}
 */

/** @brief PWM_ComplementaryOutputPin_TypeDef PWM Complementary OutputPin
 * @{
 */
typedef enum
{
  PWM40PWM41 = (uint8_t)0x00, /*!< PWM complementary mode channel selection: PWM40, PWM41 */
  PWM42PWM43 = (uint8_t)0x02, /*!< PWM complementary mode channel selection: PWM42, PWM43 */
  PWM50PWM51 = (uint8_t)0x04, /*!< PWM complementary mode channel selection: PWM50, PWM51 */
  PWM52PWM53 = (uint8_t)0x06  /*!< PWM complementary mode channel selection: PWM52, PWM53 */
} PWM_ComplementaryOutputPin_TypeDef;
/**
 * @}
 */

/** @brief PWM_FaultDetectionMode_TypeDef PWM Fault Detection Mode
 * @{
 */
typedef enum
{
  PWM_Latch_Mode = ((uint8_t)0x00),    /*!<  PWM Fault Detection Mode: Latch Mode */
  PWM_Immediate_Mode = ((uint8_t)0x20) /*!<  PWM Fault Detection Mode: Immediate Mode */
} PWM_FaultDetectionMode_TypeDef;
/**
 * @}
 */


/** @brief PWM_FaultDetectionVoltageSelect_TypeDef PWM Fault Detection Voltage Select
 * @{
 */
typedef enum
{
  PWM_FaultDetectionVoltage_Low = ((uint8_t)0x00), /*!<  PWM Fault Detection set to Low-Level Sensitivity */
  PWM_FaultDetectionVoltage_high = ((uint8_t)0x10) /*!<  PWM Fault Detection set to High-Level Sensitivity */
} PWM_FaultDetectionVoltageSelect_TypeDef;
/**
 * @}
 */

/** @brief PWM_FaultDetectionWaveFilteringTime_TypeDef PWM Fault Detection WaveFiltering Time
 * @{
 */
typedef enum 
{
  PWM_WaveFilteringTime_0us = ((uint8_t)0x00), /*!<  PWM Fault Detection Input Signal Filter Time is set to 0us */
  PWM_WaveFilteringTime_1us = ((uint8_t)0x01), /*!<  PWM Fault Detection Input Signal Filter Time is set to 1us */
  PWM_WaveFilteringTime_4us = ((uint8_t)0x02), /*!<  PWM Fault Detection Input Signal Filter Time is set to 4us */
  PWM_WaveFilteringTime_16us = ((uint8_t)0x03) /*!<  PWM Fault Detection Input Signal Filter Time is set to 16us */
} PWM_FaultDetectionWaveFilteringTime_TypeDef;
/**
 * @}
 */


/** @brief PWM_Aligned_Mode_TypeDef PWM Aligned Mode
 * @{
 */
typedef enum
{
  PWM_Edge_Aligned_Mode = (uint8_t)0x00,    /*!<  PWM Edge Alignment Mode Selected */
  PWM_Center_Alignment_Mode = (uint8_t)0x01 /*!<  PWM Center-Aligned Mode Selected */
} PWM_Aligned_Mode_TypeDef;
/**
 * @}
 */

#endif

#if defined(SC95F8x2x) || defined(SC95F7x2x) || defined(SC95FS52x)
/** @brief PWM_Prescaler PWM Prescaler
 * @{
 */
typedef enum
{
  PWM_PRESSEL_FHRC_D1 = (uint8_t)0x00, /*!< PWM prescaler set to Fhrc/1 */ 
  PWM_PRESSEL_FHRC_D2 = (uint8_t)0x10, /*!< PWM prescaler set to Fhrc/2 */ 
  PWM_PRESSEL_FHRC_D4 = (uint8_t)0x20, /*!< PWM prescaler set to Fhrc/4 */ 
  PWM_PRESSEL_FHRC_D8 = (uint8_t)0x30  /*!< PWM prescaler set to Fhrc/8 */ 
} PWM_PresSel_TypeDef;
/**
 * @}
 */

 /** @brief PWM_OutputPin_TypeDef PWM Output Pin
 * @{
 */
typedef enum
{
  PWM0 = (uint8_t)0x01, /*!< PWM output channel selection: PWM0 */
  PWM1 = (uint8_t)0x02, /*!< PWM output channel selection: PWM1 */
  PWM2 = (uint8_t)0x04, /*!< PWM output channel selection: PWM2 */
  PWM3 = (uint8_t)0x08, /*!< PWM output channel selection: PWM3 */
  PWM4 = (uint8_t)0x10, /*!< PWM output channel selection: PWM4 */
  PWM5 = (uint8_t)0x20, /*!< PWM output channel selection: PWM5 */
  PWM6 = (uint8_t)0x40, /*!< PWM output channel selection: PWM6 */
  PWM7 = (uint8_t)0x80, /*!< PWM output channel selection: PWM7 */
} PWM_OutputPin_TypeDef;
/**
 * @}
 */

/** @brief PWM_Aligned_Mode_TypeDef PWM Aligned Mode
 * @{
 */
typedef enum
{
  PWM_Edge_Aligned_Mode = (uint8_t)0x00,    /*!<  PWM Edge Alignment Mode Selected */
  PWM_Center_Alignment_Mode = (uint8_t)0x01 /*!<  PWM Center-Aligned Mode Selected */
} PWM_Aligned_Mode_TypeDef;
/**
 * @}
 */

/** @brief PWM_FaultDetectionMode_TypeDef PWM Fault Detection Mode
 * @{
 */
typedef enum
{
  PWM_Latch_Mode = ((uint8_t)0x00),    /*!<  PWM Fault Detection Mode: Latch Mode */
  PWM_Immediate_Mode = ((uint8_t)0x20) /*!<  PWM Fault Detection Mode: Immediate Mode */
} PWM_FaultDetectionMode_TypeDef;
/**
 * @}
 */

/** @brief PWM_FaultDetectionVoltageSelect_TypeDef PWM Fault Detection Voltage Select
 * @{
 */
typedef enum
{
  PWM_FaultDetectionVoltage_Low = ((uint8_t)0x00), /*!<  PWM Fault Detection set to Low-Level Sensitivity */
  PWM_FaultDetectionVoltage_high = ((uint8_t)0x10) /*!<  PWM Fault Detection set to High-Level Sensitivity */
} PWM_FaultDetectionVoltageSelect_TypeDef;
/**
 * @}
 */

/** @brief PWM_FaultDetectionWaveFilteringTime_TypeDef PWM Fault Detection WaveFiltering Time
 * @{
 */
typedef enum
{
  PWM_WaveFilteringTime_0us = ((uint8_t)0x00), /*!<  PWM Fault Detection Input Signal Filter Time is set to 0us */
  PWM_WaveFilteringTime_1us = ((uint8_t)0x01), /*!<  PWM Fault Detection Input Signal Filter Time is set to 1us */
  PWM_WaveFilteringTime_4us = ((uint8_t)0x02), /*!<  PWM Fault Detection Input Signal Filter Time is set to 4us */
  PWM_WaveFilteringTime_16us = ((uint8_t)0x03) /*!<  PWM Fault Detection Input Signal Filter Time is set to 16us */
} PWM_FaultDetectionWaveFilteringTime_TypeDef;
/**
 * @}
 */

/** @brief PWM_ComplementaryOutputPin_TypeDef PWM Complementary OutputPin
 * @{
 */
typedef enum
{
  PWM0PWM1 = (uint8_t)0x00, /*!< PWM complementary mode channel selection: PWM0、PWM1 */
  PWM2PWM3 = (uint8_t)0x01, /*!< PWM complementary mode channel selection: PWM2、PWM3 */
  PWM4PWM5 = (uint8_t)0x02, /*!< PWM complementary mode channel selection: PWM4、PWM5 */
  PWM6PWM7 = (uint8_t)0x03  /*!< PWM complementary mode channel selection: PWM6、PWM7 */
} PWM_ComplementaryOutputPin_TypeDef;
/**
 * @}
 */

#endif

#if defined(SC95FWxx)
/** @brief PWM_Prescaler PWM Prescaler
 * @{
 */
typedef enum
{
  PWM0_PRESSEL_FHRC_D1 = (uint8_t)0x00, /*!< PWM0 prescaler set to Fhrc/1 */ 
  PWM0_PRESSEL_FHRC_D2 = (uint8_t)0x10, /*!< PWM0 prescaler set to Fhrc/2 */ 
  PWM0_PRESSEL_FHRC_D4 = (uint8_t)0x20, /*!< PWM0 prescaler set to Fhrc/4 */ 
  PWM0_PRESSEL_FHRC_D8 = (uint8_t)0x30, /*!< PWM0 prescaler set to Fhrc/8 */
  PWM1_PRESSEL_FHRC_D1 = (uint8_t)0x01, /*!< PWM1 prescaler set to Fhrc/1 */ 
  PWM1_PRESSEL_FHRC_D2 = (uint8_t)0x11, /*!< PWM1 prescaler set to Fhrc/2 */ 
  PWM1_PRESSEL_FHRC_D4 = (uint8_t)0x21, /*!< PWM1 prescaler set to Fhrc/4 */ 
  PWM1_PRESSEL_FHRC_D8 = (uint8_t)0x31, /*!< PWM1 prescaler set to Fhrc/8 */
} PWM_PresSel_TypeDef;
/**
 * @}
 */

 /** @brief PWM_OutputPin_TypeDef PWM Output Pin
 * @{
 */
typedef enum
{
  PWM00 = (uint8_t)0x00, /*!< PWM output channel selection: PWM00 */
  PWM01 = (uint8_t)0x02, /*!< PWM output channel selection: PWM01 */
  PWM02 = (uint8_t)0x04, /*!< PWM output channel selection: PWM02 */
  PWM03 = (uint8_t)0x06, /*!< PWM output channel selection: PWM03 */
  PWM04 = (uint8_t)0x08, /*!< PWM output channel selection: PWM04 */
  PWM05 = (uint8_t)0x0A, /*!< PWM output channel selection: PWM05 */
  PWM06 = (uint8_t)0x0C, /*!< PWM output channel selection: PWM06 */
  PWM07 = (uint8_t)0x0E, /*!< PWM output channel selection: PWM07 */
  PWM10 = (uint8_t)0x10, /*!< PWM output channel selection: PWM10 */
  PWM11 = (uint8_t)0x12, /*!< PWM output channel selection: PWM11 */
  PWM12 = (uint8_t)0x14, /*!< PWM output channel selection: PWM12 */
  PWM13 = (uint8_t)0x16, /*!< PWM output channel selection: PWM13 */
  PWM14 = (uint8_t)0x18, /*!< PWM output channel selection: PWM14 */
  PWM15 = (uint8_t)0x1A, /*!< PWM output channel selection: PWM15 */
  PWM16 = (uint8_t)0x1C, /*!< PWM output channel selection: PWM16 */
  PWM17 = (uint8_t)0x1E, /*!< PWM output channel selection: PWM17 */
  PWM20 = (uint8_t)0x20, /*!< PWM output channel selection: PWM20 */
  PWM21 = (uint8_t)0x22, /*!< PWM output channel selection: PWM21 */
  PWM22 = (uint8_t)0x24, /*!< PWM output channel selection: PWM22 */
  PWM23 = (uint8_t)0x26, /*!< PWM output channel selection: PWM23 */
  PWM24 = (uint8_t)0x28, /*!< PWM output channel selection: PWM24 */
  PWM25 = (uint8_t)0x2A, /*!< PWM output channel selection: PWM25 */
  PWM26 = (uint8_t)0x2C, /*!< PWM output channel selection: PWM26 */
  PWM27 = (uint8_t)0x2E, /*!< PWM output channel selection: PWM27 */
  PWM30 = (uint8_t)0x30, /*!< PWM output channel selection: PWM30 */
  PWM31 = (uint8_t)0x32, /*!< PWM output channel selection: PWM31 */
  PWM32 = (uint8_t)0x34, /*!< PWM output channel selection: PWM32 */
  PWM33 = (uint8_t)0x36, /*!< PWM output channel selection: PWM33 */
  PWM34 = (uint8_t)0x38, /*!< PWM output channel selection: PWM34 */
  PWM35 = (uint8_t)0x3A, /*!< PWM output channel selection: PWM35 */ 
  PWM36 = (uint8_t)0x3C, /*!< PWM output channel selection: PWM36 */ 
  PWM37 = (uint8_t)0x3E, /*!< PWM output channel selection: PWM37 */ 
  PWM40 = (uint8_t)0x40, /*!< PWM output channel selection: PWM40 */ 
  PWM41 = (uint8_t)0x42, /*!< PWM output channel selection: PWM41 */ 
  PWM42 = (uint8_t)0x44, /*!< PWM output channel selection: PWM42 */ 
  PWM43 = (uint8_t)0x46, /*!< PWM output channel selection: PWM43 */ 
  PWM50 = (uint8_t)0x48, /*!< PWM output channel selection: PWM50 */ 
  PWM51 = (uint8_t)0x4A, /*!< PWM output channel selection: PWM51 */
  PWM52 = (uint8_t)0x4C, /*!< PWM output channel selection: PWM52 */ 
  PWM53 = (uint8_t)0x4E, /*!< PWM output channel selection: PWM53 */ 
} PWM_OutputPin_TypeDef;
/**
 * @}
 */

/** @brief PWM_Aligned_Mode_TypeDef PWM Aligned Mode
 * @{
 */
typedef enum
{
  PWM0_Edge_Aligned_Mode = (uint8_t)0x00,     /*!<  PWM0 Edge Alignment Mode Selected */
  PWM0_Center_Alignment_Mode = (uint8_t)0x01, /*!<  PWM0 Center-Aligned Mode Selected */
  PWM1_Edge_Aligned_Mode = (uint8_t)0x10,     /*!<  PWM1 Edge Alignment Mode Selected */
  PWM1_Center_Alignment_Mode = (uint8_t)0x11  /*!<  PWM1 Center-Aligned Mode Selected */
} PWM_Aligned_Mode_TypeDef;
/**
 * @}
 */

/** @brief PWM_FaultDetectionMode_TypeDef PWM Fault Detection Mode
 * @{
 */
typedef enum
{
  PWM1_Latch_Mode = ((uint8_t)0x00),    /*!<  PWM1 Fault Detection Mode: Latch Mode */
  PWM1_Immediate_Mode = ((uint8_t)0x20) /*!<  PWM1 Fault Detection Mode: Immediate Mode */
} PWM_FaultDetectionMode_TypeDef;
/**
 * @}
 */

/** @brief PWM_FaultDetectionVoltageSelect_TypeDef PWM Fault Detection Voltage Select
 * @{
 */
typedef enum
{
  PWM1_FaultDetectionVoltage_Low = ((uint8_t)0x00), /*!<  PWM Fault Detection set to Low-Level Sensitivity */
  PWM1_FaultDetectionVoltage_high = ((uint8_t)0x10) /*!<  PWM Fault Detection set to High-Level Sensitivity */
} PWM_FaultDetectionVoltageSelect_TypeDef;

/** @brief PWM_FaultDetectionWaveFilteringTime_TypeDef PWM Fault Detection WaveFiltering Time
 * @{
 */
typedef enum
{
  PWM1_WaveFilteringTime_0us = ((uint8_t)0x00), /*!<  PWM1 Fault Detection Input Signal Filter Time is set to 0us */
  PWM1_WaveFilteringTime_1us = ((uint8_t)0x01), /*!<  PWM1 Fault Detection Input Signal Filter Time is set to 1us */
  PWM1_WaveFilteringTime_4us = ((uint8_t)0x02), /*!<  PWM1 Fault Detection Input Signal Filter Time is set to 4us */
  PWM1_WaveFilteringTime_16us = ((uint8_t)0x03) /*!<  PWM1 Fault Detection Input Signal Filter Time is set to 16us */
} PWM_FaultDetectionWaveFilteringTime_TypeDef;
/**
 * @}
 */

/** @brief PWM_ComplementaryOutputPin_TypeDef PWM Complementary OutputPin
 * @{
 */
typedef enum
{
  PWM40PWM41 = (uint8_t)0x00, /*!< PWM complementary mode channel selection: PWM40, PWM41 */
  PWM42PWM43 = (uint8_t)0x01, /*!< PWM complementary mode channel selection: PWM42, PWM43 */
  PWM50PWM51 = (uint8_t)0x02, /*!< PWM complementary mode channel selection: PWM50, PWM51 */
  PWM52PWM53 = (uint8_t)0x03  /*!< PWM complementary mode channel selection: PWM52, PWM53 */
} PWM_ComplementaryOutputPin_TypeDef;
/**
 * @}
 */

/** @brief PWM_Type_TypeDef PWM Type
 * @{
 */
typedef enum
{
  PWM0_Type = (uint8_t)0x00, /*!<  Operating PWM0 */
  PWM1_Type = (uint8_t)0x01, /*!<  Operating PWM1 */
} PWM_Type_TypeDef;
#endif
/**
 * @}
 */

#if defined(SC95F8x3x) || defined(SC95F7x3x) || defined (SC95F8x6x) || defined (SC95F7x6x)  || defined (SC95F8x1xB) || defined (SC95F7x1xB)\
	 || defined (SC95R602)  || defined (SC95R605) || defined (SC95F8x7x) || defined (SC95F7x7x)|| defined(SC95R503)|| defined(SC95R506)
/** @brief PWM_Prescaler PWM Prescaler
 * @{
 */
#if defined (SC95F8x7x) || defined (SC95F7x7x)|| defined(SC95R503)|| defined(SC95R506)
typedef enum
{
  PWM0_PRESSEL_FOSC_D1 = (uint8_t)0x00, /*!< PWM0 prescaler set to Fosc/1 */ 
  PWM0_PRESSEL_FOSC_D2 = (uint8_t)0x10, /*!< PWM0 prescaler set to Fosc/2 */ 
  PWM0_PRESSEL_FOSC_D4 = (uint8_t)0x20, /*!< PWM0 prescaler set to Fosc/4 */ 
  PWM0_PRESSEL_FOSC_D8 = (uint8_t)0x30, /*!< PWM0 prescaler set to Fosc/8 */ 
  PWM2_PRESSEL_FSYS_D1 = (uint8_t)0x02, /*!< PWM2 prescaler set to Fsys/1 */ 
  PWM3_PRESSEL_FSYS_D1 = (uint8_t)0x03, /*!< PWM3 prescaler set to Fsys/1 */
  PWM4_PRESSEL_FSYS_D1 = (uint8_t)0x04, /*!< PWM4 prescaler set to Fsys/1 */
} PWM_PresSel_TypeDef;
#else
typedef enum
{
  PWM0_PRESSEL_FHRC_D1 = (uint8_t)0x00, /*!< PWM0 prescaler set to Fhrc/1 */ 
  PWM0_PRESSEL_FHRC_D2 = (uint8_t)0x10, /*!< PWM0 prescaler set to Fhrc/2 */ 
  PWM0_PRESSEL_FHRC_D4 = (uint8_t)0x20, /*!< PWM0 prescaler set to Fhrc/4 */ 
  PWM0_PRESSEL_FHRC_D8 = (uint8_t)0x30, /*!< PWM0 prescaler set to Fhrc/8 */
  PWM2_PRESSEL_FHRC_D1 = (uint8_t)0x02, /*!< PWM2 prescaler set to Fhrc/1 */
  PWM3_PRESSEL_FHRC_D1 = (uint8_t)0x03, /*!< PWM3 prescaler set to Fhrc/1 */
  PWM4_PRESSEL_FHRC_D1 = (uint8_t)0x04, /*!< PWM4 prescaler set to Fhrc/1 */
} PWM_PresSel_TypeDef;
#endif
/**
 * @}
 */

 /** @brief PWM_OutputPin_TypeDef PWM Output Pin
 * @{
 */
typedef enum
{
  PWM00 = (uint8_t)0x00, /*!< PWM output channel selection: PWM00 */
  PWM01 = (uint8_t)0x01, /*!< PWM output channel selection: PWM01 */
  PWM02 = (uint8_t)0x02, /*!< PWM output channel selection: PWM02 */
  PWM03 = (uint8_t)0x03, /*!< PWM output channel selection: PWM03 */
  PWM04 = (uint8_t)0x04, /*!< PWM output channel selection: PWM04 */
  PWM05 = (uint8_t)0x05, /*!< PWM output channel selection: PWM05 */
  PWM06 = (uint8_t)0x06, /*!< PWM output channel selection: PWM06 */
  PWM07 = (uint8_t)0x07, /*!< PWM output channel selection: PWM07 */
  PWM20 = (uint8_t)0x20, /*!< PWM output channel selection: PWM20 */
  PWM21 = (uint8_t)0x21, /*!< PWM output channel selection: PWM21 */
  PWM30 = (uint8_t)0x32, /*!< PWM output channel selection: PWM30 */
  PWM31 = (uint8_t)0x33, /*!< PWM output channel selection: PWM31 */
  PWM40 = (uint8_t)0x44, /*!< PWM output channel selection: PWM40 */ 
  PWM41 = (uint8_t)0x45, /*!< PWM output channel selection: PWM41 */ 
} PWM_OutputPin_TypeDef;
/**
 * @}
 */

/** @brief PWM_ComplementaryOutputPin_TypeDef PWM Complementary OutputPin
 * @{
 */
typedef enum
{
  PWM00PWM01 = (uint8_t)0x00, /*!< PWM complementary mode channel selection: PWM00、PWM01 */
  PWM02PWM03 = (uint8_t)0x02, /*!< PWM complementary mode channel selection: PWM02、PWM03 */
  PWM04PWM05 = (uint8_t)0x04, /*!< PWM complementary mode channel selection: PWM04、PWM05 */
  PWM06PWM07 = (uint8_t)0x06  /*!< PWM complementary mode channel selection: PWM06、PWM07 */
} PWM_ComplementaryOutputPin_TypeDef;
/**
 * @}
 */

/** @brief PWM_Aligned_Mode_TypeDef PWM Aligned Mode
 * @{
 */
typedef enum
{
  PWM0_Edge_Aligned_Mode = (uint8_t)0x00,     /*!<  PWM0 Edge Alignment Mode Selected */
  PWM0_Center_Alignment_Mode = (uint8_t)0x01, /*!<  PWM0 Center-Aligned Mode Selected */
} PWM_Aligned_Mode_TypeDef;
/**
 * @}
 */

/** @brief PWM_FaultDetectionMode_TypeDef PWM Fault Detection Mode
 * @{
 */
typedef enum
{
  PWM0_Latch_Mode = ((uint8_t)0x00),    /*!<  PWM0 Fault Detection Mode: Latch Mode */
  PWM0_Immediate_Mode = ((uint8_t)0x20) /*!<  PWM0 Fault Detection Mode: Immediate Mode */
} PWM_FaultDetectionMode_TypeDef;
/**
 * @}
 */

/** @brief PWM_FaultDetectionVoltageSelect_TypeDef PWM Fault Detection Voltage Select
 * @{
 */
typedef enum
{
  PWM0_FaultDetectionVoltage_Low = ((uint8_t)0x00), /*!<  PWM Fault Detection set to Low-Level Sensitivity */
  PWM0_FaultDetectionVoltage_high = ((uint8_t)0x10) /*!<  PWM Fault Detection set to High-Level Sensitivity */
} PWM_FaultDetectionVoltageSelect_TypeDef;
/**
 * @}
 */

/** @brief PWM_FaultDetectionWaveFilteringTime_TypeDef PWM Fault Detection WaveFiltering Time
 * @{
 */
typedef enum
{
  PWM0_WaveFilteringTime_0us = ((uint8_t)0x00), /*!<  PWM0 Fault Detection Input Signal Filter Time is set to 0us */
  PWM0_WaveFilteringTime_1us = ((uint8_t)0x01), /*!<  PWM0 Fault Detection Input Signal Filter Time is set to 1us */
  PWM0_WaveFilteringTime_4us = ((uint8_t)0x02), /*!<  PWM0 Fault Detection Input Signal Filter Time is set to 4us */
  PWM0_WaveFilteringTime_16us = ((uint8_t)0x03) /*!<  PWM0 Fault Detection Input Signal Filter Time is set to 16us */
} PWM_FaultDetectionWaveFilteringTime_TypeDef;
/**
 * @}
 */

/** @brief PWM_Type_TypeDef PWM Type
 * @{
 */
typedef enum
{
  PWM0_Type = (uint8_t)0x00, /*!<  Operating PWM0 */
  PWM2_Type = (uint8_t)0x02, /*!<  Operating PWM2 */
  PWM3_Type = (uint8_t)0x03, /*!<  Operating PWM3 */
  PWM4_Type = (uint8_t)0x04, /*!<  Operating PWM4 */
} PWM_Type_TypeDef;
#endif
/**
 * @}
 */

#if defined (SC95R751)
/** @brief PWM_Prescaler PWM Prescaler
 * @{
 */
typedef enum
{
  PWM0_PRESSEL_FHRC_D1 = (uint8_t)0x00, /*!< PWM0 prescaler set to Fhrc/1 */ 
  PWM0_PRESSEL_FHRC_D2 = (uint8_t)0x10, /*!< PWM0 prescaler set to Fhrc/2 */ 
  PWM0_PRESSEL_FHRC_D4 = (uint8_t)0x20, /*!< PWM0 prescaler set to Fhrc/4 */ 
  PWM0_PRESSEL_FHRC_D8 = (uint8_t)0x30, /*!< PWM0 prescaler set to Fhrc/8 */
  PWM3_PRESSEL_FHRC_D1 = (uint8_t)0x03, /*!< PWM3 prescaler set to Fhrc/1 */
} PWM_PresSel_TypeDef;
/**
 * @}
 */

 /** @brief PWM_OutputPin_TypeDef PWM Output Pin
 * @{
 */
typedef enum
{
  PWM00 = (uint8_t)0x00, /*!< PWM output channel selection: PWM00 */
  PWM01 = (uint8_t)0x02, /*!< PWM output channel selection: PWM01 */
  PWM02 = (uint8_t)0x04, /*!< PWM output channel selection: PWM02 */
  PWM04 = (uint8_t)0x08, /*!< PWM output channel selection: PWM04 */
  PWM05 = (uint8_t)0x0A, /*!< PWM output channel selection: PWM05 */
  PWM06 = (uint8_t)0x0C, /*!< PWM output channel selection: PWM06 */
  PWM30 = (uint8_t)0x34, /*!< PWM output channel selection: PWM30 */
  PWM31 = (uint8_t)0x36, /*!< PWM output channel selection: PWM31 */
} PWM_OutputPin_TypeDef;
/**
 * @}
 */

/** @brief PWM_Aligned_Mode_TypeDef PWM Aligned Mode
 * @{
 */
typedef enum
{
  PWM0_Edge_Aligned_Mode = (uint8_t)0x00,     /*!<  PWM0 Edge Alignment Mode Selected */
  PWM0_Center_Alignment_Mode = (uint8_t)0x01, /*!<  PWM0 Center-Aligned Mode Selected */
} PWM_Aligned_Mode_TypeDef;
/**
 * @}
 */

/** @brief PWM_FaultDetectionMode_TypeDef PWM Fault Detection Mode
 * @{
 */
typedef enum
{
  PWM0_Latch_Mode = ((uint8_t)0x00),    /*!<  PWM0 Fault Detection Mode: Latch Mode */
  PWM0_Immediate_Mode = ((uint8_t)0x20) /*!<  PWM0 Fault Detection Mode: Immediate Mode */
} PWM_FaultDetectionMode_TypeDef;
/**
 * @}
 */

/** @brief PWM_FaultDetectionVoltageSelect_TypeDef PWM Fault Detection Voltage Select
 * @{
 */
typedef enum
{
  PWM0_FaultDetectionVoltage_Low = ((uint8_t)0x00), /*!<  PWM Fault Detection set to Low-Level Sensitivity */
  PWM0_FaultDetectionVoltage_high = ((uint8_t)0x10) /*!<  PWM Fault Detection set to High-Level Sensitivity */
} PWM_FaultDetectionVoltageSelect_TypeDef;
/**
 * @}
 */

/** @brief PWM_FaultDetectionWaveFilteringTime_TypeDef PWM Fault Detection WaveFiltering Time
 * @{
 */
typedef enum
{
  PWM0_WaveFilteringTime_0us = ((uint8_t)0x00), /*!<  PWM0 Fault Detection Input Signal Filter Time is set to 0us */
  PWM0_WaveFilteringTime_1us = ((uint8_t)0x01), /*!<  PWM0 Fault Detection Input Signal Filter Time is set to 1us */
  PWM0_WaveFilteringTime_4us = ((uint8_t)0x02), /*!<  PWM0 Fault Detection Input Signal Filter Time is set to 4us */
  PWM0_WaveFilteringTime_16us = ((uint8_t)0x03) /*!<  PWM0 Fault Detection Input Signal Filter Time is set to 16us */
} PWM_FaultDetectionWaveFilteringTime_TypeDef;
/**
 * @}
 */

/** @brief PWM_ComplementaryOutputPin_TypeDef PWM Complementary OutputPin
 * @{
 */
typedef enum
{
  PWM00PWM01 = (uint8_t)0x00, /*!< PWM complementary mode channel selection: PWM00、PWM01 */
  PWM04PWM05 = (uint8_t)0x08, /*!< PWM complementary mode channel selection: PWM04、PWM05 */
} PWM_ComplementaryOutputPin_TypeDef;
/**
 * @}
 */

/** @brief PWM_Type_TypeDef PWM Type
 * @{
 */
typedef enum
{
  PWM0_Type = (uint8_t)0x00, /*!<  Operating PWM0 */
  PWM3_Type = (uint8_t)0x03, /*!<  Operating PWM3 */
} PWM_Type_TypeDef;
#endif
/**
 * @}
 */

#if defined(SC95F7610B)
/** @brief PWM_Prescaler PWM Prescaler
 * @{
 */
typedef enum
{
  PWM0_PRESSEL_FHRC_D1 = (uint8_t)0x00, /*!< PWM0 prescaler set to Fhrc/1 */ 
  PWM0_PRESSEL_FHRC_D2 = (uint8_t)0x10, /*!< PWM0 prescaler set to Fhrc/2 */ 
  PWM0_PRESSEL_FHRC_D4 = (uint8_t)0x20, /*!< PWM0 prescaler set to Fhrc/4 */ 
  PWM0_PRESSEL_FHRC_D8 = (uint8_t)0x30, /*!< PWM0 prescaler set to Fhrc/8 */
  PWM2_PRESSEL_FHRC_D1 = (uint8_t)0x02, /*!< PWM2 prescaler set to Fhrc/1 */
  PWM3_PRESSEL_FHRC_D1 = (uint8_t)0x03, /*!< PWM3 prescaler set to Fhrc/1 */
} PWM_PresSel_TypeDef;
/**
 * @}
 */

 /** @brief PWM_OutputPin_TypeDef PWM Output Pin
 * @{
 */
typedef enum
{
  PWM00 = (uint8_t)0x00, /*!< PWM output channel selection: PWM00 */
  PWM01 = (uint8_t)0x02, /*!< PWM output channel selection: PWM01 */
  PWM02 = (uint8_t)0x04, /*!< PWM output channel selection: PWM02 */
  PWM04 = (uint8_t)0x08, /*!< PWM output channel selection: PWM04 */
  PWM05 = (uint8_t)0x0A, /*!< PWM output channel selection: PWM05 */
  PWM06 = (uint8_t)0x0C, /*!< PWM output channel selection: PWM06 */
  PWM07 = (uint8_t)0x0E, /*!< PWM output channel selection: PWM07 */
  PWM20 = (uint8_t)0x20, /*!< PWM output channel selection: PWM20 */ 
  PWM21 = (uint8_t)0x22, /*!< PWM output channel selection: PWM21 */ 
  PWM30 = (uint8_t)0x34, /*!< PWM output channel selection: PWM30 */
  PWM31 = (uint8_t)0x36, /*!< PWM output channel selection: PWM31 */
} PWM_OutputPin_TypeDef;
/**
 * @}
 */

/** @brief PWM_Aligned_Mode_TypeDef PWM Aligned Mode
 * @{
 */
typedef enum
{
  PWM0_Edge_Aligned_Mode = (uint8_t)0x00,     /*!<  PWM0 Edge Alignment Mode Selected */
  PWM0_Center_Alignment_Mode = (uint8_t)0x01, /*!<  PWM0 Center-Aligned Mode Selected */
} PWM_Aligned_Mode_TypeDef;
/**
 * @}
 */
/**
 * @}
 */

/** @brief PWM_ComplementaryOutputPin_TypeDef PWM Complementary OutputPin
 * @{
 */
typedef enum
{
  PWM00PWM01 = (uint8_t)0x00, /*!< PWM complementary mode channel selection: PWM00、PWM01 */
  PWM04PWM05 = (uint8_t)0x08, /*!< PWM complementary mode channel selection: PWM04、PWM05 */
  PWM06PWM07 = (uint8_t)0x0C  /*!< PWM complementary mode channel selection: PWM06、PWM07 */
} PWM_ComplementaryOutputPin_TypeDef;
/**
 * @}
 */

/** @brief PWM_Type_TypeDef PWM Type
 * @{
 */
typedef enum
{
  PWM0_Type = (uint8_t)0x00, /*!<  Operating PWM0 */
  PWM2_Type = (uint8_t)0x02, /*!<  Operating PWM2 */
  PWM3_Type = (uint8_t)0x03, /*!<  Operating PWM3 */
} PWM_Type_TypeDef;
#endif
/**
 * @}
 */

#if defined(SC95F7619B)
/** @brief PWM_Prescaler PWM Prescaler
 * @{
 */
typedef enum
{
  PWM0_PRESSEL_FHRC_D1 = (uint8_t)0x00, /*!< PWM0 prescaler set to Fhrc/1 */ 
  PWM0_PRESSEL_FHRC_D2 = (uint8_t)0x10, /*!< PWM0 prescaler set to Fhrc/2 */ 
  PWM0_PRESSEL_FHRC_D4 = (uint8_t)0x20, /*!< PWM0 prescaler set to Fhrc/4 */ 
  PWM0_PRESSEL_FHRC_D8 = (uint8_t)0x30, /*!< PWM0 prescaler set to Fhrc/8 */
  PWM2_PRESSEL_FHRC_D1 = (uint8_t)0x02, /*!< PWM2 prescaler set to Fhrc/1 */
  PWM3_PRESSEL_FHRC_D1 = (uint8_t)0x03, /*!< PWM3 prescaler set to Fhrc/1 */
} PWM_PresSel_TypeDef;
/**
 * @}
 */

 /** @brief PWM_OutputPin_TypeDef PWM Output Pin
 * @{
 */
typedef enum
{
  PWM00 = (uint8_t)0x00, /*!< PWM output channel selection: PWM00 */ 
  PWM01 = (uint8_t)0x02, /*!< PWM output channel selection: PWM01 */ 
  PWM04 = (uint8_t)0x08, /*!< PWM output channel selection: PWM04 */ 
  PWM05 = (uint8_t)0x0A, /*!< PWM output channel selection: PWM05 */ 
  PWM06 = (uint8_t)0x0C, /*!< PWM output channel selection: PWM06 */ 
  PWM07 = (uint8_t)0x0E, /*!< PWM output channel selection: PWM07 */ 
  PWM20 = (uint8_t)0x20, /*!< PWM output channel selection: PWM20 */ 
  PWM21 = (uint8_t)0x22, /*!< PWM output channel selection: PWM21 */ 
  PWM30 = (uint8_t)0x34, /*!< PWM output channel selection: PWM30 */ 
  PWM31 = (uint8_t)0x36, /*!< PWM output channel selection: PWM31 */ 
} PWM_OutputPin_TypeDef;
/**
 * @}
 */

/** @brief PWM_Aligned_Mode_TypeDef PWM Aligned Mode
 * @{
 */
typedef enum
{
  PWM0_Edge_Aligned_Mode = (uint8_t)0x00,     /*!<  PWM0 Edge Alignment Mode Selected */
  PWM0_Center_Alignment_Mode = (uint8_t)0x01, /*!<  PWM0 Center-Aligned Mode Selected */
} PWM_Aligned_Mode_TypeDef;
/**
 * @}
 */

/** @brief PWM_ComplementaryOutputPin_TypeDef PWM Complementary OutputPin
 * @{
 */
typedef enum
{
  PWM00PWM01 = (uint8_t)0x00, /*!< PWM complementary mode channel selection: PWM00、PWM01 */
  PWM04PWM05 = (uint8_t)0x08, /*!< PWM complementary mode channel selection: PWM04、PWM05 */
  PWM06PWM07 = (uint8_t)0x0C  /*!< PWM complementary mode channel selection: PWM06、PWM07 */
} PWM_ComplementaryOutputPin_TypeDef;
/**
 * @}
 */


/** @brief PWM_Type_TypeDef PWM Type
 * @{
 */
typedef enum
{
  PWM0_Type = (uint8_t)0x00, /*!<  Operating PWM0 */
  PWM2_Type = (uint8_t)0x02, /*!<  Operating PWM2 */
  PWM3_Type = (uint8_t)0x03, /*!<  Operating PWM3 */
} PWM_Type_TypeDef;
#endif
/**
 * @}
 */


/** @brief PWM_FaultDetectionWaveFilteringTime_TypeDef PWM Fault Detection WaveFiltering Time
 * @{
 */
typedef enum
{
  PWM_OUTPUTSTATE_DISABLE = ((uint8_t)0x00), /*!<  This PIN is used as a GPIO */
  PWM_OUTPUTSTATE_ENABLE = ((uint8_t)0x01)   /*!<  This PIN is used as a PWM */
} PWM_OutputState_TypeDef;
/**
 * @}
 */

/** @brief PWM_Polarity_TypeDef PWM Polarity
 * @{
 */
typedef enum
{
  PWM_POLARITY_NON_INVERT = ((uint8_t)0x00), /*!<  PWM output is not inverted */
  PWM_POLARITY_INVERT = ((uint8_t)0x01)      /*!<  PWM output is inverted */
} PWM_Polarity_TypeDef;
/**
 * @}
 */

/** @brief PWM_DutyChange_TypeDef PWM DutyChange
 * @{
 */
typedef enum
{
  PWM_DutyChange_Up = (uint8_t)0x01, 		/*!<  PWM duty cycle is increased */
	PWM_DutyChange_Dowm = (uint8_t)0x00, 	/*!<  PWM duty cycle is decreased */
} PWM_DutyChange_TypeDef;
/**
 * @}
 */

/**
 * @}
 */
/**
 * @}
 */
/**
 * @}
 */
/* End of enumerations -----------------------------------------------------*/

/** @addtogroup PWM_Functions PWM Functions
 * @{
 */

/* PWM Base functions ********************************************************/
#if defined(SC95FWxx) || defined(SC95F8x3x) || defined(SC95F7x3x) || defined (SC95F8x6x) || defined (SC95F7x6x)\
		|| defined (SC95F8x1xB) || defined (SC95F7x1xB) || defined (SC95R751) || defined (SC95F7610B) || defined (SC95F7619B)\
		|| defined (SC95R602)  || defined (SC95R605) || defined (SC95F8x7x) || defined (SC95F7x7x)|| defined(SC95R503)\
		|| defined(SC95R506)
//Function declarations for SC95FWxx SC95F8x3x SC95FWxx
void PWM_CmdEX(PWM_Type_TypeDef PWM_Type, FunctionalState NewState);
FlagStatus PWM_GetFlagStatusEX(PWM_Type_TypeDef PWM_Type);
void PWM_ClearFlagEX(PWM_Type_TypeDef PWM_Type);
void PWM_IndependentModeConfigEX(PWM_OutputPin_TypeDef PWM_OutputPin, uint16_t PWM_DutyCycle,
                                 PWM_OutputState_TypeDef PWM_OutputState);
void PWM_ComplementaryModeConfigEX(PWM_ComplementaryOutputPin_TypeDef PWM_ComplementaryOutputPin,
                                   uint16_t PWM_DutyCycle,
                                   PWM_OutputState_TypeDef PWM_OutputState);

void PWM_DeadTimeConfigEX(PWM_Type_TypeDef PWM_Type, uint8_t PWM_RisingDeadTime, uint8_t PWM_FallingDeadTime);
#if !defined (SC95F7610B) && !defined (SC95F7619B)
FlagStatus PWM_GetFaultDetectionFlagStatusEX(PWM_Type_TypeDef PWM_Type);
void PWM_ClearFaultDetectionFlagEX(PWM_Type_TypeDef PWM_Type);
void PWM_FaultDetectionConfigEX(PWM_Type_TypeDef PWM_Type, FunctionalState NewState);
void PWM_FaultDetectionModeConfigEX(PWM_Type_TypeDef PWM_Type,
                                    PWM_FaultDetectionMode_TypeDef FaultDetectionMode,
                                    PWM_FaultDetectionVoltageSelect_TypeDef FaultDetectionVoltageSelect,
                                    PWM_FaultDetectionWaveFilteringTime_TypeDef FaultDetectionWaveFilteringTime);
#endif
void PWM_ITConfigEX(PWM_Type_TypeDef PWM_Type, FunctionalState NewState, PriorityStatus Priority);
#endif

void PWM_DeInit(void);
void PWM_Init(PWM_PresSel_TypeDef PWM_PresSel, uint16_t PWM_Period);
void PWM_OutputStateConfig(uint8_t PWM_OutputPin, PWM_OutputState_TypeDef PWM_OutputState);
void PWM_PolarityConfig(uint8_t PWM_OutputPin, PWM_Polarity_TypeDef PWM_Polarity);
void PWM_IndependentModeConfig(PWM_OutputPin_TypeDef PWM_OutputPin, uint16_t PWM_DutyCycle);
void PWM_ComplementaryModeConfig(PWM_ComplementaryOutputPin_TypeDef PWM_ComplementaryOutputPin,
                                 uint16_t PWM_DutyCycle);
void PWM_DeadTimeConfig(uint8_t PWM_RisingDeadTime, uint8_t PWM_fallingDeadTime);
void PWM_Cmd(FunctionalState NewState);
void PWM_ITConfig(FunctionalState NewState, PriorityStatus Priority);

void PWM_Aligned_Mode_Select(PWM_Aligned_Mode_TypeDef PWM_Aligned_Mode);
FlagStatus PWM_GetFlagStatus(void);
void PWM_ClearFlag(void);
#if !defined (SC95F7610B) && !defined (SC95F7619B)
void PWM_ClearFaultDetectionFlag(void);
void PWM_FaultDetectionConfig(FunctionalState NewState);
void PWM_FaultDetectionModeConfig(PWM_FaultDetectionMode_TypeDef FaultDetectionMode,
                                  PWM_FaultDetectionVoltageSelect_TypeDef FaultDetectionVoltageSelect,
                                  PWM_FaultDetectionWaveFilteringTime_TypeDef FaultDetectionWaveFilteringTime);
ErrorStatus PWM_IndependentMode_DutyChange(PWM_OutputPin_TypeDef PWM_OutputPin, PWM_DutyChange_TypeDef Change_Direction, uint16_t DutyIncremental);
ErrorStatus PWM_ComplementaryMode_DutyChange(PWM_ComplementaryOutputPin_TypeDef PWM_ComplementaryOutputPin,PWM_DutyChange_TypeDef Change_Direction, uint16_t DutyIncremental);
//Shared Function Declaration
FlagStatus PWM_GetFaultDetectionFlagStatus(void);
#endif
/**
 * @}
 */
/* End of functions --------------------------------------------------*/
#endif

/**
 * @}
 */

/**
 * @}
 */
/******************* (C) COPYRIGHT 2025 SinOne Microelectronics *****END OF FILE****/