/**
 ******************************************************************************
 * @file    CRC_Option_EW.h
 * @author  SOC AE Team
 * @version V1.0005
 * @date   2024-11-26
 * @brief   Header file of CRC lib module.
 *          -This document is for the SinOne SC95FXX6X¡¢SC95FXX1XB¡¢SC95FXX7X
 *          ¡¢SC95R602¡¢SC95R605¡¢SC95R503 series microcontrollers.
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
 *  COPYRIGHT 2024 SinOne Microelectronics
 */
 /* Define to prevent recursive inclusion -------------------------------------*/
#ifndef _CRC_OPTION_EW_H_
#define	_CRC_OPTION_EW_H_

/** @addtogroup CRC_Option_Functions CRC_Option Functions
 * @{
 */

 /**
 * @brief  Calculate the CRC check value for the Code area
 * @param  None         
 * @retval Calculated CRC Value
 */
unsigned long CRC_CodeAllOption(void);

 /**
 * @brief  Reset the CRCDR register
 * @param  None         
 * @retval None
 */
void CRC_ResetDROption(void);

 /**
 * @brief  Calculate the specified CRC data
 * @param  Data[in]£ºByte to be calculated      
 * @retval None
 */
void CRC_CalcOption(unsigned char Data);

 /**
 * @brief  Obtain the CRC check value
 * @param  Data[in]£ºCalculated CRC Value    
 * @retval None
 */
unsigned long CRC_GetOption(void);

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
/******************* (C) COPYRIGHT 2024 SinOne Microelectronics *****END OF FILE****/