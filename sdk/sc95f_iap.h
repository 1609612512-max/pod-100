/**
 ******************************************************************************
 * @file    sc95f_iap.h
 * @author  SOC AE Team
 * @version V1.1.0
 * @date    2026-2-28
 * @brief   Header file of IAP module.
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
#ifndef _sc95f_IAP_H_
#define _sc95f_IAP_H_
/* Includes ------------------------------------------------------------------*/
#include "sc95f.h"
#include "intrins.h"

#if defined (SC95F8x6x) || defined (SC95F7x6x) || defined (SC95F8x1xB) || defined (SC95F7x1xB) || defined (SC95R751)\
		|| defined (SC95F7610B) || defined (SC95F7619B) || defined (SC95R602)  || defined (SC95R605)  || defined (SC95F7x7x)\
		|| defined (SC95F8x7x)  || defined (SC95R503) || defined	(SC95R506) 
/* IAP Firmware library function header file */
#include "IAP_Option_EW.h"

#else
typedef enum{
	IAP_ENABLE =0x69,
	IAP_SOFTKEY1 =0x09,
	IAP_SOFTKEY2 =0x60,
	IAP_DISABLE=0x00,
}IAPOPTION_FLAG;

extern unsigned char IapWriteFlag;
#endif

/** @addtogroup sc95f_StdPeriph_Driver
 * @{
 */
 
 /** @addtogroup IAP
 * @{
 */
 
  /* Exported enumerations ------------------------------------------------------------*/
/** @defgroup IAP_Exported_Enumerations IAP Exported Enumerations
 * @{
 */
 
  /** @brief IAP_MemType_TypeDef IAP Operation Section
 * @{
 */
#if defined (SC95F8x3x) || defined (SC95F7x3x) || defined (SC95F8x6x) || defined (SC95F7x6x)  || defined (SC95F8x1xB) || defined (SC95F7x1xB)\
	|| defined (SC95R751) || defined (SC95F7610B) || defined (SC95F7619B) || defined (SC95R602)  || defined (SC95R605) || defined(SC95F8x7x) || defined(SC95F7x7x)\
	|| defined (SC95R503) || defined(SC95R506)
//IAP操作区域选择枚举
typedef enum
{
  IAP_MEMTYPE_ROM = (uint8_t)0x00, 		/*!< The IAP operation area is ROM */
  IAP_MEMTYPE_UID = (uint8_t)0x01, 		/*!< The IAP operation area is the UID, and read operations are the only ones permitted!!! */
  IAP_MEMTYPE_EEPROM = (uint8_t)0x02,	/*!< The IAP operation area is the EEPROM  */
  IAP_MEMTYPE_LDROM = (uint8_t)0x03,	/*!< Only effective when operating with LDROM program, read-only  */ 
} IAP_MemType_TypeDef;
#else
typedef enum
{
  IAP_MEMTYPE_ROM = (uint8_t)0x00, /*!< The IAP operation area is ROM */
  IAP_MEMTYPE_UID = (uint8_t)0x01, /*!< The IAP operation area is the UID, and read operations are the only ones permitted!!! */
} IAP_MemType_TypeDef;

#endif

/**
 * @}
 */

/** @brief IAP_BTLDType_TypeDef Reset Area
 * @{
 */
#if defined (SC95F8x3x) || defined (SC95F7x3x) || defined(SC95F8x7x) || defined(SC95F7x7x)|| defined(SC95R503) || defined(SC95R506)
typedef enum
{
  IAP_BTLDType_APPROM = (uint8_t)0x00, /*!<  After MCU reset, it restarts from the APROM */ 
  IAP_BTLDType_LDROM = (uint8_t)0x80,  /*!<  After MCU reset, it restarts from the LDROM */ 
} IAP_BTLDType_TypeDef;
#else
typedef enum
{
  IAP_BTLDType_APPROM = (uint8_t)0x00, /*!<  After MCU reset, it restarts from the APROM */ 
  IAP_BTLDType_LDROM = (uint8_t)0x01,  /*!<  After MCU reset, it restarts from the LDROM */ 
} IAP_BTLDType_TypeDef;
#endif
/**
 * @}
 */
#if defined (SC95F8x6x) || defined (SC95F7x6x) || defined (SC95F8x1xB) || defined (SC95F7x1xB) || defined (SC95R751)\
		|| defined (SC95F7610B) || defined (SC95F7619B) || defined (SC95R602)  || defined (SC95R605)  || defined (SC95F7x7x)\
		|| defined (SC95F8x7x)  || defined (SC95R503) || defined	(SC95R506) 
/* IAP Firmware library function header file */

/** @addtogroup sc95f_StdPeriph_Driver
 * @{
 */
 
/** @defgroup IAP
 * @brief IAP driver modules
 * @{
 */
 
 /** @defgroup IAP_Functions
 * @{
 */
 
 /** @defgroup IAP_Group1 Initialization and Configuration functions
 *  @brief Initialization and Configuration functions
 *
@verbatim
 ===============================================================================
                     ##### Initialization and Configuration functions #####
 ===============================================================================
@endverbatim
  * @{
  */
  
/**
 * @brief  IAP Sector Erase
 * @param  Address[in]: IAP operation address
 * @param  IAP_MemType[in]: IAP operation target
 *              SC95F8x3x, SC95F7x3x, SC95F8x6x, SC95F7x6x, SC95F8x1xB, SC95F7x1xB, SC95R751, SC95F7610B, SC95F7619B/
 *              SC95R602, SC95R605, SC95F8x7x, SC95F7x7x, SC95R503, SC95R506
 *                    Selection range (IAP_MEMTYPE_ROM, IAP_MEMTYPE_UID)
 *                     - IAP_MEMTYPE_ROM: IAP operation area is ROM
 *                     - IAP_MEMTYPE_UID: IAP operation area is UID, only read operations are allowed!!!
 *                     - IAP_MEMTYPE_EEPROM: IAP operation area is EEPROM
 *                     - IAP_MEMTYPE_LDROM: Only effective during LDROM program operation, read-only
 *              else
 *                    Selection range (IAP_MEMTYPE_ROM, IAP_MEMTYPE_UID)
 *                     - IAP_MEMTYPE_ROM: IAP operation area is ROM
 *                     - IAP_MEMTYPE_UID: IAP operation area is UID, only read operations are allowed!!!
 * @retval None
 */
#define IAP_SectorEraseOption(Address,IAP_MemType) \
do{\
if(IAP_MemType == IAP_MEMTYPE_ROM)\
{\
	IAP_CodeSectorEraseOption(Address);\
}\
else if(IAP_MemType == IAP_MEMTYPE_EEPROM)\
{\
	IAP_EEPROMSectorEraseOption(Address);\
}\
}while(0);


/**
 * @brief  IAP Single-Byte Write
 * @param  Address[in]: IAP operation address
 * @param  Data: Data to be written
 * @param  IAP_MemType[in]: IAP operation target
 *              SC95F8x3x, SC95F7x3x, SC95F8x6x, SC95F7x6x, SC95F8x1xB, SC95F7x1xB, SC95R751, SC95F7610B, SC95F7619B/
 *              SC95R602, SC95R605, SC95F8x7x, SC95F7x7x, SC95R503, SC95R506
 *                    Selection range (IAP_MEMTYPE_ROM, IAP_MEMTYPE_UID)
 *                     - IAP_MEMTYPE_ROM: IAP operation area is ROM
 *                     - IAP_MEMTYPE_UID: IAP operation area is UID, only read operations are allowed!!!
 *                     - IAP_MEMTYPE_EEPROM: IAP operation area is EEPROM
 *                     - IAP_MEMTYPE_LDROM: Only effective during LDROM program operation, read-only
 *              else
 *                    Selection range (IAP_MEMTYPE_ROM, IAP_MEMTYPE_UID)
 *                     - IAP_MEMTYPE_ROM: IAP operation area is ROM
 *                     - IAP_MEMTYPE_UID: IAP operation area is UID, only read operations are allowed!!!
 * @retval None
 */
#define IAP_ProgramByteOption(Address,Data,IAP_MemType) \
do{\
if(IAP_MemType == IAP_MEMTYPE_ROM)\
{\
	IAP_CodeProgramByteOption(Address,Data);\
}\
else if(IAP_MemType == IAP_MEMTYPE_EEPROM)\
{\
	IAP_EEPROMProgramByteOption(Address,Data);\
}\
}while(0);


#endif
/**
 * @}
 */
/* End of enumerations -----------------------------------------------------*/

/** @addtogroup ADC_Exported_Functions ADC Exported Functions
 * @{
 */

/* ADC Base functions ********************************************************/
void IAP_DeInit(void);
ErrorStatus IAP_ProgramByte(uint32_t Address, uint8_t Data, IAP_MemType_TypeDef IAP_MemType,
                            uint8_t WriteTimeLimit);
uint8_t IAP_ProgramByteArray(uint32_t Address, uint8_t* ByteArray, uint8_t ArraySize, IAP_MemType_TypeDef IAP_MemType,
                             uint8_t WriteTimeLimit);
uint8_t IAP_ReadByte(uint32_t Address, IAP_MemType_TypeDef IAP_MemType);
uint8_t IAP_ReadByteArray(uint32_t Address, uint8_t* ByteArray, uint8_t ArraySize, IAP_MemType_TypeDef IAP_MemType);
void IAP_SectorErase(IAP_MemType_TypeDef IAP_MemType, uint32_t IAP_SectorEraseAddress,
                     uint8_t WriteTimeLimit);
void IAP_BootLoaderControl(IAP_BTLDType_TypeDef IAP_BTLDType);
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