/**
 ******************************************************************************
 * @file    sc95f_mdu.h
 * @author  SOC AE Team
 * @version V1.1.0
 * @date    2026-2-28
 * @brief   Header file of MDU module.
 *          -This document is for the SinOne SC95Fxx1x. SC95Fxx2x series microcontrollers.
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
#ifndef _sc95f_MDU_H_
#define _sc95f_MDU_H_
/* Includes ------------------------------------------------------------------*/
#include "sc95f.h"
/** @addtogroup sc92f_StdPeriph_Driver
 * @{
 */

/** @addtogroup MDU
 * @{
 */
 
 /** @defgroup MDU_Struct MDU Struct
 * @{
 */
typedef struct
{
  uint8_t MDU_EXA3Reg; /*!< EXA3 Register */
  uint8_t MDU_EXA2Reg; /*!< EXA2 Register */
  uint8_t MDU_EXA1Reg; /*!< EXA1 Register */
  uint8_t MDU_EXA0Reg; /*!< EXA0 Register */
} MDU_EXAxReg_Typedef;
/**
 * @}
 */

/**
 * @}
 */
/* End of Struct -----------------------------------------------------*/

typedef union
{
  MDU_EXAxReg_Typedef MDU_EXAxReg;
  uint32_t MDU_Temp;
} MDU_Temp_Union;

 /** @addtogroup MDU_Exported_Functions MDU Exported Functions
 * @{
 */
void MDU_DeInit(void);
void MDU_MultiplicationConfig(uint16_t Multiplicand, uint16_t Multiplier);
void MDU_DivisionConfig(uint32_t Dividend, uint16_t Divisor);
void MDU_StartOperation(void);
uint32_t MDU_GetProduct(void);
uint32_t MDU_GetQuotient(void);
uint16_t MDU_GetRemainder(void);
/**
 * @}
 */
/* End of MDU Functions.	*/

/**
 * @}
 */

/**
 * @}
 */
#endif
/******************* (C) COPYRIGHT 2025 SinOne Microelectronics *****END OF FILE****/
