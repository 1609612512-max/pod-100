/**
 ******************************************************************************
 * @file    sc95f_CRC.h
 * @author  SOC AE Team
 * @version V1.1.0
 * @date    2026-2-28
 * @brief   Header file of CRC module.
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
#ifndef _sc95f_CRC_H_
#define _sc95f_CRC_H_
/* Includes ------------------------------------------------------------------*/
#include "sc95f.h"

/** @addtogroup sc92f_StdPeriph_Driver
 * @{
 */

/** @addtogroup CRC
 * @{
 */
 
/** @addtogroup CRC_Exported_Functions CRC Exported Functions
 * @{
 */
uint32_t CRC_All(void); /*!< Perform a hardware CRC calculation on the CODE content based on the IAP Range option and return the CRC result   */
uint32_t CRC_Frame(uint8_t *buff,
                   uint8_t Length); /*!< Software CRC, perform CRC calculation on the array pointed to by buff and return the CRC result   */

#endif

/**
 * @}
 */
/* End of CRC Functions.	*/

/**
 * @}
 */

/**
 * @}
 */

/******************* (C) COPYRIGHT 2025 SinOne Microelectronics *****END OF FILE****/