/**
 ******************************************************************************
 * @file    IAP_Option_EW.h
 * @author  SOC AE Team
 * @version V1.5.0
 * @date    2025-5-7
 * @brief   Header file of IAP_Option_EW module.
 *          -This document is for the SinOne SC95F8x1xB¡¢SC95F7x1xB¡¢SC95F8x6x¡¢
 *          SC95F7x6x¡¢SC95R50x¡¢SC95F873x¡¢SC95F8x7x¡¢SC95F7x7x¡¢SC95R702¡¢
 *          SC95R61x¡¢SC95R60x series microcontrollers.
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
#ifndef _IAP_OPTION_EW_H_
#define	_IAP_OPTION_EW_H_

typedef enum{
	IAP_ENABLE =0x69,
	IAP_SOFTKEY1 =0x09,
	IAP_SOFTKEY2 =0x60,
	IAP_DISABLE=0x00,
}IAPOPTION_FLAG;

extern unsigned char IapWriteFlag;

/** @addtogroup CRC_Option_Functions CRC_Option Functions
 * @{
 */

/**
 * @brief  Single-Byte Write 
 * @Note   Operation Target: CODE Area
 * @param  Add[in] £ºAddress to be erased    
 * @param  Data[in] £ºByte to be written 
 * @retval None 
 */
void IAP_CodeProgramByteOption(unsigned long Add,unsigned char Data);

/**
 * @brief  Sector Erase 
 * @Note   Operation Target: CODE Area
 * @param  Add[in] £ºAddress to be erased      
 * @retval None 
 */
void IAP_CodeSectorEraseOption(unsigned long Add);

/**
 * @brief  Single-Byte Write
 * @Note   Operation Target: EEPROM Area
 * @param  Add[in] £ºAddress to be erased    
 * @param  Data[in] £ºByte to be written 
 * @retval None 
 */
void IAP_EEPROMProgramByteOption(unsigned int Add,unsigned char Data);

/**
 * @brief  Sector Erase 
 * @Note   Operation Target: EEPROM Area
 * @param  Add[in] £ºAddress to be erased      
 * @retval None 
 */
void IAP_EEPROMSectorEraseOption(unsigned int Add);

#endif

/**
 * @}
 */
/* End of functions --------------------------------------------------*/
/**
 * @}
 */
/******************* (C) COPYRIGHT 2025 SinOne Microelectronics *****END OF FILE****/