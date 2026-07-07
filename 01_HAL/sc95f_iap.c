/**
 ******************************************************************************
 * @file    sc95f_iap.c
 * @author  SOC AE Team
 * @version V1.1.0
 * @date    2026-2-28
 * @brief   Header file of IAP module.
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
 
/* Includes ------------------------------------------------------------------*/
#include "sc95f_iap.h"

/**
 * @brief  Reset IAP related registers to default values
 * @param  None
 * @retval None
 */ 
void IAP_DeInit(void)
{
  IAPKEY = 0X00;
  IAPADL = 0X00;
  IAPADH = 0X00;
  IAPADE = 0X00;
  IAPDAT = 0X00;
  IAPCTL = 0X00;
}


#if defined(SC95F8x3x) || defined(SC95F7x3x) || defined (SC95F8x6x) || defined (SC95F7x6x)
/* IAP operations for 128Kb Flash */
/**
 * @brief  IAP read 1 byte
 * @param  Address[in]: IAP operation address
 * @param  IAP_MemType[in]: IAP operation object
 *              SC95F8x3x,SC95F7x3x,SC95F8x6x,SC95F7x6x,SC95F8x1xB,SC95F7x1xB,SC95R751,SC95F7610B,SC95F7619B/
 *              SC95R602,SC95R605,SC95F8x7x,SC95F7x7x,SC95R503, SC95R506
 *                    Selection range (IAP_MEMTYPE_ROM,IAP_MEMTYPE_UID)
 *                     - IAP_MEMTYPE_ROM: IAP operation area is ROM
 *                     - IAP_MEMTYPE_UID: IAP operation area is UID, only read operation is allowed!!!
 *                     - IAP_MEMTYPE_EEPROM: IAP operation area is EEPROM
 *                     - IAP_MEMTYPE_LDROM: Only valid during LDROM program operation, read-only
 *               else
 *                    Selection range (IAP_MEMTYPE_ROM,IAP_MEMTYPE_UID)
 *                     - IAP_MEMTYPE_ROM: IAP operation area is ROM
 *                     - IAP_MEMTYPE_UID: IAP operation area is UID, only read operation is allowed!!!
 * @retval  uint8_t tmpbyte: The data read back
 */
uint8_t IAP_ReadByte(uint32_t Address, IAP_MemType_TypeDef IAP_MemType)
{
  uint8_t tmpbyte;
  BitStatus tmpbit;
  uint8_t xdata tmpROMBNK;
  uint8_t tmpIAPADE;
  /* Save the status of the interrupt flag */
  tmpbit = (BitStatus)EA;			
  /* Save the current IAP operation area and Bank partition */
  tmpIAPADE = IAPADE;
  tmpROMBNK = ROMBNK;

  /* If the global interrupt is enabled, it needs to be disabled to prevent IAP operation errors */
  if(tmpbit != RESET)
  {
    disableInterrupts();
  }

  /* Convert the logical address to the MCU address */
  /* If the address exceeds 64K, it is necessary to operate the Bank register to point to the target address */
  if(Address >= 0x10000)  
  {
    if(Address < 0x18000)
    {
      ROMBNK = (ROMBNK & 0xCF) | 0x20;
      Address = (Address - 0x8000);
    }
    else if(Address < 0x20000)
    {
      ROMBNK = (ROMBNK & 0xCF) | 0x30;
      Address = (Address - 0x10000);
    }
    else
    {
	  /* Out of the range of Flash ROM size, return 0x00 */
      return 0x00;			
    }
  }
  else
  {
    ROMBNK = (ROMBNK & 0xCF) | 0x10;
  }
  /* Select the IAP area that needs to be operated */
  IAPADE = IAP_MemType;				
  /* Read the data stored at the address */
  tmpbyte = *((uint8_t code*)Address);			

  /* Restore the original IAP operation area and Bank partition */
  IAPADE = tmpIAPADE;
  ROMBNK = tmpROMBNK;

  /* Restore the original interrupt master switch */
  if(tmpbit != RESET)
  {
    enableInterrupts();
  }
  /* Return the read data */
  return tmpbyte;			
}



/**
 * @brief  IAP reads a byte array with adjustable length
 * @param  Address[in]: IAP operation address
 * @param  IAP_MemType[in]: IAP operation object
 *              SC95F8x3x,SC95F7x3x,SC95F8x6x,SC95F7x6x,SC95F8x1xB,SC95F7x1xB,SC95R751,SC95F7610B,SC95F7619B/
 *              SC95R602,SC95R605,SC95F8x7x,SC95F7x7x,SC95R503,SC95R506
 *                    Selection range (IAP_MEMTYPE_ROM,IAP_MEMTYPE_UID)
 *                     - IAP_MEMTYPE_ROM: IAP operation area is ROM
 *                     - IAP_MEMTYPE_UID: IAP operation area is UID, only read operation is allowed!!!
 *                     - IAP_MEMTYPE_EEPROM: IAP operation area is EEPROM
 *                     - IAP_MEMTYPE_LDROM: Only valid during LDROM program operation, read-only
 *               else
 *                    Selection range (IAP_MEMTYPE_ROM,IAP_MEMTYPE_UID)
 *                     - IAP_MEMTYPE_ROM: IAP operation area is ROM
 *                     - IAP_MEMTYPE_UID: IAP operation area is UID, only read operation is allowed!!!
 * @param  ArraySize[in]: The length of the array to be read
 * @param  ByteArray[in]: Pointer to the array where the read data will be stored
 * @retval  uint8_t tmpCnt: The data read back
 */

uint8_t IAP_ReadByteArray(uint32_t Address, uint8_t* ByteArray, uint8_t ArraySize, IAP_MemType_TypeDef IAP_MemType)
{
  BitStatus tmpbit;
  uint8_t xdata tmpROMBNK;
  uint8_t tmpIAPADE;
  uint8_t tmpCnt;
  /* Save the current IAP operation area and Bank partition status */
  tmpbit = (BitStatus)EA;			
  /* Save the current IAP operation area and Bank partition */
  tmpIAPADE = IAPADE;
  tmpROMBNK = ROMBNK;

  /* If the global interrupt is enabled, it needs to be disabled to prevent IAP operation errors */
  if(tmpbit != RESET)
  {
    disableInterrupts();
  }

  /* Convert the logical address to the MCU address */
  /* If the address exceeds 64K, it is necessary to operate the Bank register to point to the target address */
  if(Address >= 0x10000)  
  {
    if(Address < 0x18000)
    {
      ROMBNK = (ROMBNK & 0xCF) | 0x20;
      Address = (Address - 0x8000);
    }
    else if(Address < 0x20000)
    {
      ROMBNK = (ROMBNK & 0xCF) | 0x30;
      Address = (Address - 0x10000);
    }
    else
    {
	  /* If exceeding the Flash ROM size limit, return 0x00 */
      return 0x00;			
    }
  }
  else
  {
    ROMBNK = (ROMBNK & 0xCF) | 0x10;
  }
  /* Select the IAP area to operate */
  IAPADE = IAP_MemType;				

  tmpCnt = 0;
  do
  {
    /* Address overflow occurred during the read process */
    if(Address >= 0x10000)
    {
      Address = (Address - 0x8000);
      ROMBNK = ROMBNK + 0x10;
    }
    /* Read the data stored at the address */
    ByteArray[tmpCnt] = *((uint8_t code*)Address);			
    Address++;
  }
  while(++tmpCnt < ArraySize);

  /* Restore the original IAP operation area and Bank partition */
  ROMBNK = tmpROMBNK;
  IAPADE = tmpIAPADE;

  /* Restore the original interrupt master switch */
  if(tmpbit != RESET)
  {
    enableInterrupts();
  }

  return tmpCnt;
}

#if defined(SC95F8x3x) || defined(SC95F7x3x)
unsigned char IapWriteFlag = IAP_DISABLE;  //写入0x69,允许IAP操作；IAP操作完后需清零

/**
 * @brief  IAP writes a byte
 * @param  Address[in]: IAP operation address
 * @param  IAP_MemType[in]: IAP operation object
 *              SC95F8x3x,SC95F7x3x,SC95F8x6x,SC95F7x6x,SC95F8x1xB,SC95F7x1xB,SC95R751,SC95F7610B,SC95F7619B/
 *              SC95R602,SC95R605,SC95F8x7x,SC95F7x7x,SC95R503,SC95R506
 *                    Selection range (IAP_MEMTYPE_ROM,IAP_MEMTYPE_UID)
 *                     - IAP_MEMTYPE_ROM: IAP operation area is ROM
 *                     - IAP_MEMTYPE_UID: IAP operation area is UID, only read operation is allowed!!!
 *                     - IAP_MEMTYPE_EEPROM: IAP operation area is EEPROM
 *                     - IAP_MEMTYPE_LDROM: Only valid during LDROM program operation, read-only
 *               else
 *                    Selection range (IAP_MEMTYPE_ROM,IAP_MEMTYPE_UID)
 *                     - IAP_MEMTYPE_ROM: IAP operation area is ROM
 *                     - IAP_MEMTYPE_UID: IAP operation area is UID, only read operation is allowed!!!
 * @param  WriteTimeLimit[in]: IAP operation time limit (value must be greater than or equal to 0x40)
 * @param  Data: Data to be written
 * @retval ErrorStatus: Write success/failure
 */

ErrorStatus IAP_ProgramByte(uint32_t Address, uint8_t Data, IAP_MemType_TypeDef IAP_MemType,
                            uint8_t WriteTimeLimit)
{
  BitStatus tmpbit;
  uint8_t xdata tmpROMBNK;
  uint8_t tmpIAPADE;
  uint8_t tmpData;
	uint8_t  WriteFlag1 = 0xA5;
  /* The UID area does not permit sector erase operations */
  if((IAP_MemType == IAP_MEMTYPE_UID))
    return ERROR;

  tmpbit = (BitStatus)EA;
  tmpIAPADE = IAPADE;
  tmpROMBNK = ROMBNK;

  if(tmpbit != RESET)
  {
    disableInterrupts();
  }

  /* Convert the logical address to the MCU address */
  /* If the address exceeds 64K, it is necessary to operate the Bank register to point to the target address */
  if(Address >= 0x10000)  
  {
    if(Address < 0x18000)
    {
      ROMBNK = (ROMBNK & 0xCF) | 0x20;
      Address = (Address - 0x8000);
    }
    else if(Address < 0x20000)
    {

      ROMBNK = (ROMBNK & 0xCF) | 0x30;
      Address = (Address - 0x10000);
    }
    else
    {
	  /* Exceeds the Flash ROM size range, return 0x00 */
      return 0x00;			
    }
  }
  else
  {
    ROMBNK = (ROMBNK & 0xCF) | 0x10;
  }

  IAPADE = IAP_MemType;
  IAPDAT = Data;
  IAPADH = (unsigned char)(Address >> 8);
  IAPADL = (unsigned char)(Address);
	
	if((IapWriteFlag==IAP_ENABLE)&&(WriteFlag1==0xA5))  //如果允许IAP操作，则开锁
	{
		IAPKEY = WriteTimeLimit;
		IAPCTL = 0x10;
	}
	if((IapWriteFlag==IAP_ENABLE)&&(WriteFlag1==0xA5))  //如果允许IAP操作，则开锁
  {
		IAPCTL |= 0x02;
	}
  _nop_();
  _nop_();
  _nop_();
  _nop_();
  _nop_();
  _nop_();
  _nop_();
  _nop_();
  _nop_();
  _nop_();
  _nop_();
  _nop_();
  _nop_();
  _nop_();
  _nop_();
  _nop_();
  /* Return the written data */
  tmpData = *((uint8_t code*)Address);			
	WriteFlag1 = 0;
  ROMBNK = tmpROMBNK;
  IAPADE = tmpIAPADE;
  EA = tmpbit;

  /* Determine if the actual written data matches the theoretical data */
  if(Data != tmpData)
    return ERROR;
  else
    return SUCCESS;
}

/**
 * @brief  IAP writes a byte array with adjustable length
 * @param  Address[in]: IAP operation address
 * @param  ByteArray[in]: The length of the array to be written
 * @param  ArraySize[out]: Pointer to the array of data to be written
 * @param  IAP_MemType[in]: IAP operation object (ROM, UID, EEPROM)
 *              SC95F8x3x,SC95F7x3x,SC95F8x6x,SC95F7x6x,SC95F8x1xB,SC95F7x1xB,SC95R751,SC95F7610B,SC95F7619B/
 *              SC95R602,SC95R605,SC95F8x7x,SC95F7x7x,SC95R503,SC95R506
 *                    Selection range (IAP_MEMTYPE_ROM,IAP_MEMTYPE_UID)
 *                     - IAP_MEMTYPE_ROM: IAP operation area is ROM
 *                     - IAP_MEMTYPE_UID: IAP operation area is UID, only read operation is allowed!!!
 *                     - IAP_MEMTYPE_EEPROM: IAP operation area is EEPROM
 *                     - IAP_MEMTYPE_LDROM: Only valid during LDROM program operation, read-only
 *               else
 *                    Selection range (IAP_MEMTYPE_ROM,IAP_MEMTYPE_UID)
 *                     - IAP_MEMTYPE_ROM: IAP operation area is ROM
 *                     - IAP_MEMTYPE_UID: IAP operation area is UID, only read operation is allowed!!!
 * @param  WriteTimeLimit[in]: IAP operation time limit (value must be greater than or equal to 0x40)
 * @retval tmpCnt: The length of data successfully written into the array
 */

uint8_t IAP_ProgramByteArray(uint32_t Address, uint8_t* ByteArray, uint8_t ArraySize, IAP_MemType_TypeDef IAP_MemType,
                             uint8_t WriteTimeLimit)
{
  BitStatus tmpbit;
  uint8_t xdata tmpROMBNK;
  uint8_t tmpIAPADE;
  uint8_t tmpCnt;
	uint8_t  WriteFlag2 = 0xA5;
	
  /* The UID area does not permit sector erase operations */
  if((IAP_MemType == IAP_MEMTYPE_UID))
    return 0;

  tmpbit = (BitStatus)EA;
  tmpIAPADE = IAPADE;
  tmpROMBNK = ROMBNK;
  if(tmpbit != RESET)
  {
    disableInterrupts();
  }

  
  /* Convert the logical address to the MCU address */
  /* If the address exceeds 64K, it is necessary to operate the Bank register to point to the target address */
  if(Address >= 0x10000)  
  {
    if(Address < 0x18000)
    {
      ROMBNK = (ROMBNK & 0xCF) | 0x20;
      Address = (Address - 0x8000);
    }
    else if(Address < 0x20000)
    {

      ROMBNK = (ROMBNK & 0xCF) | 0x30;
      Address = (Address - 0x10000);
    }
    else
    {
	  /* Exceeds the Flash ROM size limit, returns 0x00 */
      return 0x00;			
    }
  }
  else
  {
    ROMBNK = (ROMBNK & 0xCF) | 0x10;
  }

  IAPADE = IAP_MemType;

  tmpCnt = 0;
  do
  {
    /* Address overflow occurred during read process */
    if(Address >= 0x10000)
    {
      Address = (Address - 0x8000);
      ROMBNK = ROMBNK + 0x10;
    }

    IAPDAT = ByteArray[tmpCnt];
    IAPADH = (unsigned char)(Address >> 8);
    IAPADL = (unsigned char)(Address);
		if((IapWriteFlag==IAP_ENABLE)&&(WriteFlag2==0xA5))  //如果允许IAP操作，则开锁
    {
			IAPKEY = WriteTimeLimit;
			IAPCTL = 0x10;
		}
		if((IapWriteFlag==IAP_ENABLE)&&(WriteFlag2==0xA5))  //如果允许IAP操作，则开锁
    {
			IAPCTL |= 0x02;
		}
    _nop_();
    _nop_();
    _nop_();
    _nop_();
    _nop_();
    _nop_();
    _nop_();
    _nop_();
    _nop_();
    _nop_();
	  _nop_();
    _nop_();
    _nop_();
    _nop_();
	  _nop_();
    _nop_();
    if(ByteArray[tmpCnt] != *((uint8_t code*)Address))
      break;
    Address++;
  }
  while(++tmpCnt < ArraySize);
  ROMBNK = tmpROMBNK;
  IAPADE = tmpIAPADE;
	WriteFlag2 = 0;
  EA = tmpbit;

  return tmpCnt;
}

/**
 * @brief  IAP sector erase
 * @param  IAP_MemType[in]: IAP operation object (ROM, UID, EEPROM)
 *              SC95F8x3x,SC95F7x3x,SC95F8x6x,SC95F7x6x,SC95F8x1xB,SC95F7x1xB,SC95R751,SC95F7610B,SC95F7619B/
 *              SC95R602,SC95R605,SC95F8x7x,SC95F7x7x,SC95R503,SC95R506
 *                    Selection range (IAP_MEMTYPE_ROM,IAP_MEMTYPE_UID)
 *                     - IAP_MEMTYPE_ROM: IAP operation area is ROM
 *                     - IAP_MEMTYPE_UID: IAP operation area is UID, only read operation is allowed!!!
 *                     - IAP_MEMTYPE_EEPROM: IAP operation area is EEPROM
 *                     - IAP_MEMTYPE_LDROM: Only valid during LDROM program operation, read-only
 *               else
 *                    Selection range (IAP_MEMTYPE_ROM,IAP_MEMTYPE_UID)
 *                     - IAP_MEMTYPE_ROM: IAP operation area is ROM
 *                     - IAP_MEMTYPE_UID: IAP operation area is UID, only read operation is allowed!!!
 * @param  IAP_SectorEraseAddress[in]: IAP operation object
 * @param  WriteTimeLimit[in]: IAP operation time limit (value must be greater than or equal to 0x40)
 * @retval None
 */

void IAP_SectorErase(IAP_MemType_TypeDef IAP_MemType, uint32_t IAP_SectorEraseAddress,
                     uint8_t WriteTimeLimit)
{
  uint8_t tmpbit;
  uint8_t xdata tmpROMBNK;
  uint8_t tmpIAPADE;
	uint8_t  WriteFlag3=0xA5;
	
  /* The UID area does not permit sector erase operations */
  if((IAP_MemType == IAP_MEMTYPE_UID))
    return;

  tmpbit = (BitStatus)EA;
  tmpIAPADE = IAPADE;
  tmpROMBNK = ROMBNK;

  if(tmpbit != RESET)
  {
    disableInterrupts();
  }

  /* Convert the logical address to the MCU address */
  /* If the address exceeds 64K, it is necessary to operate the Bank register to point to the target address */
  if(IAP_SectorEraseAddress >= 0x10000)  
  {
    if(IAP_SectorEraseAddress < 0x18000)
    {
      ROMBNK = (ROMBNK & 0xCF) | 0x20;
      IAP_SectorEraseAddress = (IAP_SectorEraseAddress - 0x8000);
    }
    else if(IAP_SectorEraseAddress < 0x20000)
    {
      ROMBNK = (ROMBNK & 0xCF) | 0x30;
      IAP_SectorEraseAddress = (IAP_SectorEraseAddress - 0x10000);
    }
  }
  else
  {
    ROMBNK = (ROMBNK & 0xCF) | 0x10;
  }
  
  IAPADE = IAP_MemType;
  /* Erase the high-byte value of the IAP target address */
  IAPADH = (uint8_t)(IAP_SectorEraseAddress >> 8); 
  /* Erase the low-byte value of the IAP target address */
  IAPADL = (uint8_t)IAP_SectorEraseAddress;        
	if((IapWriteFlag==IAP_ENABLE)&&(WriteFlag3==0xA5))  //如果允许IAP操作，则开锁
	{
		IAPKEY = WriteTimeLimit;
		IAPCTL = 0x20;
	}
	if((IapWriteFlag==IAP_ENABLE)&&(WriteFlag3==0xA5))  //如果允许IAP操作，则开锁
	{
		IAPCTL |= 0x02;
	}
  _nop_();
  _nop_();
  _nop_();
  _nop_();
  _nop_();
  _nop_();
  _nop_();
  _nop_();
  _nop_();
  _nop_();
	_nop_();
  _nop_();
  _nop_();
  _nop_();
	_nop_();
  _nop_();
  IAPADE = tmpIAPADE;
	WriteFlag3 = 0;
	
  tmpROMBNK = ROMBNK;
  if(tmpbit != RESET)
  {
    enableInterrupts();
  }
}

#elif defined (SC95F8x6x) || defined (SC95F7x6x) || defined (SC95R751)

/**
 * @brief  IAP writes a byte
 * @param  Address[in]: IAP operation address
 * @param  IAP_MemType[in]: IAP operation object
 *              SC95F8x3x,SC95F7x3x,SC95F8x6x,SC95F7x6x,SC95F8x1xB,SC95F7x1xB,SC95R751,SC95F7610B,SC95F7619B/
 *              SC95R602,SC95R605,SC95F8x7x,SC95F7x7x,SC95R503,SC95R506
 *                    Selection range (IAP_MEMTYPE_ROM,IAP_MEMTYPE_UID)
 *                     - IAP_MEMTYPE_ROM: IAP operation area is ROM
 *                     - IAP_MEMTYPE_UID: IAP operation area is UID, only read operation is allowed!!!
 *                     - IAP_MEMTYPE_EEPROM: IAP operation area is EEPROM
 *                     - IAP_MEMTYPE_LDROM: Only valid during LDROM program operation, read-only
 *               else
 *                    Selection range (IAP_MEMTYPE_ROM,IAP_MEMTYPE_UID)
 *                     - IAP_MEMTYPE_ROM: IAP operation area is ROM
 *                     - IAP_MEMTYPE_UID: IAP operation area is UID, only read operation is allowed!!!
 * @param  WriteTimeLimit[in]: IAP operation time limit (value must be greater than or equal to 0x40)
 * @param  Data: Data to be written
 * @retval ErrorStatus: Write success/failure
 */

ErrorStatus IAP_ProgramByte(uint32_t Address, uint8_t Data, IAP_MemType_TypeDef IAP_MemType,
                            uint8_t WriteTimeLimit)
{
  uint8_t tmpData ;
	uint8_t tmpIAPADE;
	BitStatus tmpbit;
	
	tmpIAPADE = IAPADE;
	tmpbit = (BitStatus)EA;

	if(tmpbit != RESET)
  {
    disableInterrupts();
  }
	
  if(Address >= 0x20000)
  {
	/* Exceeds the Flash ROM size range, return 0x00 */
    return 0x00;			
  }
  /* The parameter is invalid in the 95 series models */
  WriteTimeLimit = 0x00;	
  IAP_ProgramByteOption(Address, Data, IAP_MemType);
  tmpData = IAP_ReadByte(Address, IAP_MemType);
	
	IAPADE = tmpIAPADE;
	if(tmpbit != RESET)
  {
    enableInterrupts();
  }
	
  if(tmpData != Data)
    return ERROR;
  else
    return SUCCESS;
}

/**
 * @brief  IAP writes a byte array with adjustable length
 * @param  Address[in]: IAP operation address
 * @param  ByteArray[in]: Length of the array to be written
 * @param  ArraySize[out]: Pointer to the array where the written data will be stored
 * @param  IAP_MemType[in]: IAP operation object (ROM, UID, EEPROM)
 *              SC95F8x3x,SC95F7x3x,SC95F8x6x,SC95F7x6x,SC95F8x1xB,SC95F7x1xB,SC95R751,SC95F7610B,SC95F7619B/
 *              SC95R602,SC95R605,SC95F8x7x,SC95F7x7x,SC95R503,SC95R506
 *                    Selection range (IAP_MEMTYPE_ROM,IAP_MEMTYPE_UID)
 *                     - IAP_MEMTYPE_ROM: IAP operation area is ROM
 *                     - IAP_MEMTYPE_UID: IAP operation area is UID, only read operation is allowed!!!
 *                     - IAP_MEMTYPE_EEPROM: IAP operation area is EEPROM
 *                     - IAP_MEMTYPE_LDROM: Only valid during LDROM program operation, read-only
 *               else
 *                    Selection range (IAP_MEMTYPE_ROM,IAP_MEMTYPE_UID)
 *                     - IAP_MEMTYPE_ROM: IAP operation area is ROM
 *                     - IAP_MEMTYPE_UID: IAP operation area is UID, only read operation is allowed!!!
 * @param  WriteTimeLimit[in]: IAP operation time limit (value must be greater than or equal to 0x40)
 * @retval tmpCnt: The length of data successfully written into the array
 */

uint8_t IAP_ProgramByteArray(uint32_t Address, uint8_t* ByteArray, uint8_t ArraySize, IAP_MemType_TypeDef IAP_MemType,
                             uint8_t WriteTimeLimit)
{
  uint8_t tmpCnt ;
  uint8_t tmpData;
  uint32_t tmpAddress;
	uint8_t tmpIAPADE;
	BitStatus tmpbit;
	
	tmpIAPADE = IAPADE;
	tmpbit = (BitStatus)EA;

	if(tmpbit != RESET)
  {
    disableInterrupts();
  }

  if(Address >= 0x20000)
  {
	/* Exceeds the Flash ROM size range, return 0x00 */
    return 0x00;			
  }
  /* The parameter is invalid in the 95 series models */
  WriteTimeLimit = 0x00;	

  tmpCnt = 0;
  do
  {
    tmpAddress = Address + tmpCnt;
    IAP_ProgramByteOption(tmpAddress, ByteArray[tmpCnt], IAP_MemType);
    tmpData = IAP_ReadByte(tmpAddress, IAP_MemType);
    if(tmpData != ByteArray[tmpCnt])
      break;
  }
  while(++tmpCnt < ArraySize);
	
	IAPADE = tmpIAPADE;
	if(tmpbit != RESET)
  {
    enableInterrupts();
  }
  return tmpCnt;
}

/**
 * @brief  IAP sector erase
 * @param  IAP_MemType[in]: IAP operation object (ROM, UID, EEPROM)
 *              SC95F8x3x,SC95F7x3x,SC95F8x6x,SC95F7x6x,SC95F8x1xB,SC95F7x1xB,SC95R751,SC95F7610B,SC95F7619B/
 *              SC95R602,SC95R605,SC95F8x7x,SC95F7x7x,SC95R503,SC95R506
 *                    Selection range (IAP_MEMTYPE_ROM,IAP_MEMTYPE_UID)
 *                     - IAP_MEMTYPE_ROM: IAP operation area is ROM
 *                     - IAP_MEMTYPE_UID: IAP operation area is UID, only read operation is allowed!!!
 *                     - IAP_MEMTYPE_EEPROM: IAP operation area is EEPROM
 *                     - IAP_MEMTYPE_LDROM: Only valid during LDROM program operation, read-only
 *               else
 *                    Selection range (IAP_MEMTYPE_ROM,IAP_MEMTYPE_UID)
 *                     - IAP_MEMTYPE_ROM: IAP operation area is ROM
 *                     - IAP_MEMTYPE_UID: IAP operation area is UID, only read operation is allowed!!!
 * @param  IAP_SectorEraseAddress[in]: IAP operation object
 * @param  WriteTimeLimit[in]: IAP operation time limit (value must be greater than or equal to 0x40)
 * @retval None
 */

void IAP_SectorErase(IAP_MemType_TypeDef IAP_MemType, uint32_t IAP_SectorEraseAddress,
                     uint8_t WriteTimeLimit)
{
  /* The parameter is invalid in the 95 series models */
  WriteTimeLimit = 0x00;	
  IAP_SectorEraseOption(IAP_SectorEraseAddress, IAP_MemType);
}

#endif

#else
/* IAP operations for Flash 64Kb and below */
/**
 * @brief  IAP read 1 byte
 * @param  Address[in]: IAP operation address
 * @param  IAP_MemType[in]: IAP operation object
 *              SC95F8x3x,SC95F7x3x,SC95F8x6x,SC95F7x6x,SC95F8x1xB,SC95F7x1xB,SC95R751,SC95F7610B,SC95F7619B/
 *              SC95R602,SC95R605,SC95F8x7x,SC95F7x7x,SC95R503,SC95R506
 *                    Selection range (IAP_MEMTYPE_ROM,IAP_MEMTYPE_UID)
 *                     - IAP_MEMTYPE_ROM: IAP operation area is ROM
 *                     - IAP_MEMTYPE_UID: IAP operation area is UID, only read operation is allowed!!!
 *                     - IAP_MEMTYPE_EEPROM: IAP operation area is EEPROM
 *                     - IAP_MEMTYPE_LDROM: Only valid during LDROM program operation, read-only
 *               Others
 *                    Selection range (IAP_MEMTYPE_ROM,IAP_MEMTYPE_UID)
 *                     - IAP_MEMTYPE_ROM: IAP operation area is ROM
 *                     - IAP_MEMTYPE_UID: IAP operation area is UID, only read operation is allowed!!!
 * @retval  uint8_t tmpbyte: The data read back
 */
uint8_t IAP_ReadByte(uint32_t Address, IAP_MemType_TypeDef IAP_MemType)
{
  uint8_t tmpbyte;
  BitStatus tmpbit;
	uint8_t tmpIAPADE;
	
	tmpIAPADE = IAPADE;
  tmpbit = (BitStatus)EA;

  if(tmpbit != RESET)
  {
    disableInterrupts();
  }

  IAPADE = IAP_MemType;
  tmpbyte = *((uint8_t code*)Address);
  IAPADE = tmpIAPADE;

  if(tmpbit != RESET)
  {
    enableInterrupts();
  }

  return tmpbyte;
}

/**
 * @brief  IAP reads a byte array with adjustable length
 * @param  Address[in]: IAP operation address
 * @param  IAP_MemType[in]: IAP operation object
 *              SC95F8x3x,SC95F7x3x,SC95F8x6x,SC95F7x6x,SC95F8x1xB,SC95F7x1xB,SC95R751,SC95F7610B,SC95F7619B/
 *              SC95R602,SC95R605,SC95F8x7x,SC95F7x7x,SC95R503,SC95R506
 *                    Selection range (IAP_MEMTYPE_ROM,IAP_MEMTYPE_UID)
 *                     - IAP_MEMTYPE_ROM: IAP operation area is ROM
 *                     - IAP_MEMTYPE_UID: IAP operation area is UID, only read operation is allowed!!!
 *                     - IAP_MEMTYPE_EEPROM: IAP operation area is EEPROM
 *                     - IAP_MEMTYPE_LDROM: Only valid during LDROM program operation, read-only
 *               else
 *                    Selection range (IAP_MEMTYPE_ROM,IAP_MEMTYPE_UID)
 *                     - IAP_MEMTYPE_ROM: IAP operation area is ROM
 *                     - IAP_MEMTYPE_UID: IAP operation area is UID, only read operation is allowed!!!
 * @param  ArraySize[in]: The length of the array to be read
 * @param  ByteArray[in]: Pointer to the array where the read data will be stored
 * @retval  uint8_t tmpCnt: The data read back
 */

uint8_t IAP_ReadByteArray(uint32_t Address, uint8_t* ByteArray, uint8_t ArraySize, IAP_MemType_TypeDef IAP_MemType)
{
  uint8_t tmpCnt;
  BitStatus tmpbit;
	uint8_t tmpIAPADE;
	
	tmpIAPADE = IAPADE;
  tmpbit = (BitStatus)EA;

  if(tmpbit != RESET)
  {
    disableInterrupts();
  }

  IAPADE = IAP_MemType;

  tmpCnt = 0;
  do
  {
    ByteArray[tmpCnt] = *((uint8_t code*)Address);
    Address++;
  }
  while(++tmpCnt < ArraySize);

  IAPADE = tmpIAPADE;
  if(tmpbit != RESET)
  {
    enableInterrupts();
  }

  return tmpCnt;
}

#if defined (SC95F8x1xB) || defined (SC95F7x1xB) || defined (SC95F7610B) || defined (SC95F7619B) || defined (SC95R602) || defined (SC95R605)\
    || defined (SC95F7x7x) || defined (SC95F8x7x)|| defined (SC95R503)|| defined (SC95R506)
/**
 * @brief  IAP writes a byte
 * @param  Address[in]: IAP operation address
 * @param  IAP_MemType[in]: IAP operation object
 *              SC95F8x3x,SC95F7x3x,SC95F8x6x,SC95F7x6x,SC95F8x1xB,SC95F7x1xB,SC95R751,SC95F7610B,SC95F7619B/
 *              SC95R602,SC95R605,SC95F8x7x,SC95F7x7x,SC95R503,SC95R506
 *                    Selection range (IAP_MEMTYPE_ROM,IAP_MEMTYPE_UID)
 *                     - IAP_MEMTYPE_ROM: IAP operation area is ROM
 *                     - IAP_MEMTYPE_UID: IAP operation area is UID, only read operation is allowed!!!
 *                     - IAP_MEMTYPE_EEPROM: IAP operation area is EEPROM
 *                     - IAP_MEMTYPE_LDROM: Only valid during LDROM program operation, read-only
 *               else
 *                    Selection range (IAP_MEMTYPE_ROM,IAP_MEMTYPE_UID)
 *                     - IAP_MEMTYPE_ROM: IAP operation area is ROM
 *                     - IAP_MEMTYPE_UID: IAP operation area is UID, only read operation is allowed!!!
 * @param  WriteTimeLimit[in]: IAP operation time limit (value must be greater than or equal to 0x40)
 * @param  Data: Data to be written
 * @retval ErrorStatus: Write success/failure
 */

ErrorStatus IAP_ProgramByte(uint32_t Address, uint8_t Data, IAP_MemType_TypeDef IAP_MemType,
                            uint8_t WriteTimeLimit)
{
  uint8_t tmpData;
	uint8_t tmpIAPADE;
	BitStatus tmpbit;
		/* For SC95F8x7x/7x7x, SC95R503, SC95R506 models, if using an external crystal oscillator, PWM0 should be enabled during IAP operations */

//#if defined(SC95F8x7x) || defined(SC95F7x7x)|| defined(SC95R503)|| defined(SC95R506)
//	uint8_t tempPWMCON1 = PWMCON1;
//	uint8_t tempPWMCON0 = PWMCON0;
//#endif
	/* Enable PWM0 when performing IAP operations with an external crystal oscillator on SC95F8x7x/7x7x, SC95R503, SC95R506 models */

//#if defined(SC95F8x7x) || defined(SC95F7x7x)|| defined(SC95R503)|| defined(SC95R506)
//	if(!(PWMCON0 & 0x80))
//	{
//    PWMCON1 = 0x00;
//	  PWMCON0 |= 0x80;
//	}	
//#endif	
	tmpIAPADE = IAPADE;
	tmpbit = (BitStatus)EA;

  if(tmpbit != RESET)
  {
    disableInterrupts();
  }
  /* The parameter is invalid in the 95 series models */
  WriteTimeLimit = 0x00;	
  IAP_ProgramByteOption(Address, Data, IAP_MemType);
  tmpData = IAP_ReadByte(Address, IAP_MemType);
 /* For models SC95F8x7x/7x7x and SC95R503, SC95R506 if an external crystal oscillator is used, PWM0 must be enabled during IAP operations */
	
//#if defined(SC95F8x7x) || defined(SC95F7x7x)|| defined(SC95R503)|| defined(SC95R506)
//	PWMCON1 = tempPWMCON1;
//	PWMCON0 = tempPWMCON0;
//#endif
	IAPADE = tmpIAPADE;
	if(tmpbit != RESET)
  {
    enableInterrupts();
  }
	
  if(tmpData != Data)
    return ERROR;
  else
    return SUCCESS;
}

/**
 * @brief  IAP writes a byte array with adjustable length
 * @param  Address[in]: IAP operation address
 * @param  ByteArray[in]: Length of the array to be written
 * @param  ArraySize[out]: Pointer to the array where the written data will be stored
 * @param  IAP_MemType[in]: IAP operation object (ROM, UID, EEPROM)
 *              SC95F8x3x,SC95F7x3x,SC95F8x6x,SC95F7x6x,SC95F8x1xB,SC95F7x1xB,SC95R751,SC95F7610B,SC95F7619B/
 *              SC95R602,SC95R605,SC95F8x7x,SC95F7x7x,SC95R503,SC95R506
 *                    Selection range (IAP_MEMTYPE_ROM,IAP_MEMTYPE_UID)
 *                     - IAP_MEMTYPE_ROM: IAP operation area is ROM
 *                     - IAP_MEMTYPE_UID: IAP operation area is UID, only read operation is allowed!!!
 *                     - IAP_MEMTYPE_EEPROM: IAP operation area is EEPROM
 *                     - IAP_MEMTYPE_LDROM: Only valid during LDROM program operation, read-only
 *               else
 *                    Selection range (IAP_MEMTYPE_ROM,IAP_MEMTYPE_UID)
 *                     - IAP_MEMTYPE_ROM: IAP operation area is ROM
 *                     - IAP_MEMTYPE_UID: IAP operation area is UID, only read operation is allowed!!!
 * @param  WriteTimeLimit[in]: IAP operation time limit (value must be greater than or equal to 0x40)
 * @retval tmpCnt: The length of data successfully written into the array
 */

uint8_t IAP_ProgramByteArray(uint32_t Address, uint8_t* ByteArray, uint8_t ArraySize, IAP_MemType_TypeDef IAP_MemType,
                             uint8_t WriteTimeLimit)
{
	uint8_t tmpIAPADE;
	BitStatus tmpbit;
  uint8_t tmpCnt ;
  uint8_t tmpData;
  uint32_t tmpAddress;
 /* For SC95F8x7x/7x7x, SC95R503, SC95R506 models, if using an external crystal oscillator, PWM0 should be enabled during IAP operations */

	//#if defined(SC95F8x7x) || defined(SC95F7x7x)|| defined(SC95R503)|| defined(SC95R506)
	//	uint8_t tempPWMCON1 = PWMCON1;
	//	uint8_t tempPWMCON0 = PWMCON0;
	//#endif
		/* For models SC95F8x7x/7x7x and SC95R503,SC95R506 if an external crystal oscillator is used, PWM0 must be enabled during IAP operations */

	//#if defined(SC95F8x7x) || defined(SC95F7x7x)|| defined(SC95R503)|| defined(SC95R506)
	//	if(!(PWMCON0 & 0x80))
	//	{
	//    PWMCON1 = 0x00;
	//	  PWMCON0 |= 0x80;
	//	}	
	//#endif
	
	tmpIAPADE = IAPADE;
	tmpbit = (BitStatus)EA;

  if(tmpbit != RESET)
  {
    disableInterrupts();
  }
  /* The parameter is invalid in the 95 series models */
  WriteTimeLimit = 0x00;	
  tmpCnt = 0;
  do
  {
    tmpAddress = Address + tmpCnt;
    IAP_ProgramByteOption(tmpAddress, ByteArray[tmpCnt], IAP_MemType);
    tmpData = IAP_ReadByte(tmpAddress, IAP_MemType);
    if(tmpData != ByteArray[tmpCnt])
      break;
  }
  while(++tmpCnt < ArraySize);
		
	/* For the SC95F8x7x/7x7x and SC95R503,SC95R506 models, if an external crystal oscillator is used, PWM0 must be enabled during IAP operations */
	
	//#if defined(SC95F8x7x) || defined(SC95F7x7x)|| defined(SC95R503)|| defined(SC95R506)
	//	PWMCON1 = tempPWMCON1;
	//	PWMCON0 = tempPWMCON0;
	//#endif
	
	
	IAPADE = tmpIAPADE;
	if(tmpbit != RESET)
  {
    enableInterrupts();
  }
  return tmpCnt;
}

/**
 * @brief  IAP sector erase
 * @param  IAP_MemType[in]: IAP operation object (ROM, UID, EEPROM)
 *              SC95F8x3x,SC95F7x3x,SC95F8x6x,SC95F7x6x,SC95F8x1xB,SC95F7x1xB,SC95R751,SC95F7610B,SC95F7619B/
 *              SC95R602,SC95R605,SC95F8x7x,SC95F7x7x,SC95R503,SC95R506
 *                    Selection range (IAP_MEMTYPE_ROM,IAP_MEMTYPE_UID)
 *                     - IAP_MEMTYPE_ROM: IAP operation area is ROM
 *                     - IAP_MEMTYPE_UID: IAP operation area is UID, only read operation is allowed!!!
 *                     - IAP_MEMTYPE_EEPROM: IAP operation area is EEPROM
 *                     - IAP_MEMTYPE_LDROM: Only valid during LDROM program operation, read-only
 *               else
 *                    Selection range (IAP_MEMTYPE_ROM,IAP_MEMTYPE_UID)
 *                     - IAP_MEMTYPE_ROM: IAP operation area is ROM
 *                     - IAP_MEMTYPE_UID: IAP operation area is UID, only read operation is allowed!!!
 * @param  IAP_SectorEraseAddress[in]: IAP operation object
 * @param  WriteTimeLimit[in]: IAP operation time limit (value must be greater than or equal to 0x40)
 * @retval None
 */
void IAP_SectorErase(IAP_MemType_TypeDef IAP_MemType, uint32_t IAP_SectorEraseAddress,
                     uint8_t WriteTimeLimit)
{
  /* The parameter is invalid in the 95 series models */
  WriteTimeLimit = 0x00;	
		/* For the SC95F8x7x/7x7x and SC95R503,SC95R506 models, if an external crystal oscillator is used, PWM0 must be enabled during IAP operations */

	//#if defined(SC95F8x7x) || defined(SC95F7x7x)|| defined(SC95R503)|| defined(SC95R506)
	//	uint8_t tempPWMCON1 = PWMCON1;
	//	uint8_t tempPWMCON0 = PWMCON0;
	//#endif	
		/* For the SC95F8x7x/7x7x and SC95R503,SC95R506 models, if an external crystal oscillator is used, PWM0 must be enabled during IAP operations */

	//#if defined(SC95F8x7x) || defined(SC95F7x7x)|| defined(SC95R503)|| defined(SC95R506)
	//	if(!(PWMCON0 & 0x80))
	//	{
	//    PWMCON1 = 0x00;
	//	  PWMCON0 |= 0x80;
	//	}	
	//#endif
	
  IAP_SectorEraseOption(IAP_SectorEraseAddress, IAP_MemType);
	/* For the SC95F8x7x/7x7x and SC95R503,SC95R506 models, if an external crystal oscillator is used, PWM0 must be enabled during IAP operations */
	
	//#if defined(SC95F8x7x) || defined(SC95F7x7x)|| defined(SC95R503)|| defined(SC95R506)
	//	PWMCON1 = tempPWMCON1;
	//	PWMCON0 = tempPWMCON0;
	//#endif	
}
#else
unsigned char IapWriteFlag = IAP_DISABLE;  //写入0x69,允许IAP操作；IAP操作完后需清零
/**
 * @brief  IAP sector erase
 * @param  IAP_MemType[in]: IAP operation object (ROM, UID, EEPROM)
 *              SC95F8x3x, SC95F7x3x, SC95F8x6x, SC95F7x6x, SC95F8x1xB, SC95F7x1xB, SC95R751, SC95F7610B, SC95F7619B/
 *              SC95R602, SC95R605, SC95F8x7x, SC95F7x7x, SC95R503, SC95R506
 *                    Selection range (IAP_MEMTYPE_ROM, IAP_MEMTYPE_UID)
 *                     - IAP_MEMTYPE_ROM: IAP operation area is ROM
 *                     - IAP_MEMTYPE_UID: IAP operation area is UID, only read operation is allowed!!!
 *                     - IAP_MEMTYPE_EEPROM: IAP operation area is EEPROM
 *                     - IAP_MEMTYPE_LDROM: Only valid during LDROM program operation, read-only
 *               else
 *                    Selection range (IAP_MEMTYPE_ROM, IAP_MEMTYPE_UID)
 *                     - IAP_MEMTYPE_ROM: IAP operation area is ROM
 *                     - IAP_MEMTYPE_UID: IAP operation area is UID, only read operation is allowed!!!
 * @param  IAP_SectorEraseAddress[in]: IAP operation object
 * @param  WriteTimeLimit[in]: IAP operation time limit (value must be greater than or equal to 0x40)
 * @retval None
 */

void IAP_SectorErase(IAP_MemType_TypeDef IAP_MemType, uint32_t IAP_SectorEraseAddress,
                     uint8_t WriteTimeLimit)
{
	uint8_t tmpIAPADE;
	BitStatus tmpbit;
	uint8_t  WriteFlag3=0xA5;
	tmpIAPADE = IAPADE;
	tmpbit = (BitStatus)EA;

  if(tmpbit != RESET)
  {
    disableInterrupts();
  }
	
  /* Erase the high-byte value of the IAP target address */
  if((IAP_MemType == IAP_MEMTYPE_UID))
    return;
	
	
  IAPADE = IAP_MemType;
  /* Erase the low-byte value of the IAP target address */
  IAPADH = (uint8_t)(IAP_SectorEraseAddress >> 8); 
  IAPADL = (uint8_t)IAP_SectorEraseAddress;
	if((IapWriteFlag==IAP_ENABLE)&&(WriteFlag3==0xA5))  //如果允许IAP操作，则开锁
	{
		IAPKEY = WriteTimeLimit;
		IAPCTL = 0x20;
	}
  if((IapWriteFlag==IAP_ENABLE)&&(WriteFlag3==0xA5))  //如果允许IAP操作，则开锁
  {
		IAPCTL |= 0x02;
	}
  _nop_();
  _nop_();
  _nop_();
  _nop_();
  _nop_();
  _nop_();
  _nop_();
  _nop_();
  _nop_();
  _nop_();
  _nop_();
  _nop_();
  _nop_();
  _nop_();
  _nop_();
  _nop_();
  IAPADE = tmpIAPADE;
	WriteFlag3 = 0;
	
	if(tmpbit != RESET)
  {
    enableInterrupts();
  }
}

/**
 * @brief  IAP writes a byte
 * @param  Address[in]: IAP operation address
 * @param  IAP_MemType[in]: IAP operation object
 *              SC95F8x3x, SC95F7x3x, SC95F8x6x, SC95F7x6x, SC95F8x1xB, SC95F7x1xB, SC95R751, SC95F7610B, SC95F7619B/
 *              SC95R602, SC95R605, SC95F8x7x, SC95F7x7x, SC95R503, SC95R506
 *                    Selection range (IAP_MEMTYPE_ROM, IAP_MEMTYPE_UID)
 *                     - IAP_MEMTYPE_ROM: IAP operation area is ROM
 *                     - IAP_MEMTYPE_UID: IAP operation area is UID, only read operation is allowed!!!
 *                     - IAP_MEMTYPE_EEPROM: IAP operation area is EEPROM
 *                     - IAP_MEMTYPE_LDROM: Only valid during LDROM program operation, read-only
 *               else
 *                    Selection range (IAP_MEMTYPE_ROM, IAP_MEMTYPE_UID)
 *                     - IAP_MEMTYPE_ROM: IAP operation area is ROM
 *                     - IAP_MEMTYPE_UID: IAP operation area is UID, only read operation is allowed!!!
 * @param  WriteTimeLimit[in]: IAP operation time limit (value must be greater than or equal to 0x40)
 * @param  Data: Data to be written
 * @retval ErrorStatus: Write success/failure
 */
ErrorStatus IAP_ProgramByte(uint32_t Address, uint8_t Data, IAP_MemType_TypeDef IAP_MemType,
                            uint8_t WriteTimeLimit)
{
  BitStatus tmpbit;
  uint8_t TmpIAPADE;
  uint8_t tmpData;
	uint8_t  WriteFlag2 = 0xA5;
  /* The UID area does not allow write operations */
  if((IAP_MemType == IAP_MEMTYPE_UID))
    return ERROR;

  tmpbit = (BitStatus)EA;
  TmpIAPADE = IAPADE;

  if(tmpbit != RESET)
  {
    disableInterrupts();
  }
	
  IAPADE = IAP_MemType;
  IAPDAT = Data;
  IAPADH = (uint8_t)(Address >> 8);
  IAPADL = (uint8_t)Address;
	if((IapWriteFlag==IAP_ENABLE)&&(WriteFlag2==0xA5))  //如果允许IAP操作，则开锁
  {
		IAPKEY = WriteTimeLimit;
		IAPCTL = 0x10;
	}
	if((IapWriteFlag==IAP_ENABLE)&&(WriteFlag2==0xA5))  //如果允许IAP操作，则开锁
	{
		IAPCTL |= 0x02;
	}
  _nop_();
  _nop_();
  _nop_();
  _nop_();
  _nop_();
  _nop_();
  _nop_();
  _nop_();
  _nop_();
  _nop_();
  _nop_();
  _nop_();
  _nop_();
  _nop_();
  _nop_();
  _nop_();	
  /* Return the written data */
  tmpData = *((uint8_t code*)Address);	
  IAPADE = TmpIAPADE;
	WriteFlag2 = 0;

  /* Restore the original interrupt master switch */
  if(tmpbit != RESET)
  {
    enableInterrupts();
  }
  /* Determine whether the actual written data matches the theoretical data*/
  if(Data != tmpData)
    return ERROR;
  else
    return SUCCESS;
}

/**
 * @brief  IAP writes a byte array with adjustable length
 * @param  Address[in]: IAP operation address
 * @param  ByteArray[in]: Length of the array to be written
 * @param  ArraySize[out]: Pointer to the array where the written data will be stored
 * @param  IAP_MemType[in]: IAP operation object (ROM, UID, EEPROM)
 *              SC95F8x3x, SC95F7x3x, SC95F8x6x, SC95F7x6x, SC95F8x1xB, SC95F7x1xB, SC95R751, SC95F7610B, SC95F7619B/
 *              SC95R602, SC95R605, SC95F8x7x, SC95F7x7x, SC95R503 ,SC95R506
 *                    Selection range (IAP_MEMTYPE_ROM, IAP_MEMTYPE_UID)
 *                     - IAP_MEMTYPE_ROM: IAP operation area is ROM
 *                     - IAP_MEMTYPE_UID: IAP operation area is UID, only read operation is allowed!!!
 *                     - IAP_MEMTYPE_EEPROM: IAP operation area is EEPROM
 *                     - IAP_MEMTYPE_LDROM: Only valid during LDROM program operation, read-only
 *               else
 *                    Selection range (IAP_MEMTYPE_ROM, IAP_MEMTYPE_UID)
 *                     - IAP_MEMTYPE_ROM: IAP operation area is ROM
 *                     - IAP_MEMTYPE_UID: IAP operation area is UID, only read operation is allowed!!!
 * @param  WriteTimeLimit[in]: IAP operation time limit (value must be greater than or equal to 0x40)
 * @retval tmpCnt: The length of data successfully written into the array
 */
uint8_t IAP_ProgramByteArray(uint32_t Address, uint8_t* ByteArray, uint8_t ArraySize, IAP_MemType_TypeDef IAP_MemType,
                             uint8_t WriteTimeLimit)
{
  BitStatus tmpbit;
  uint8_t TmpIAPADE;
  uint8_t tmpCnt;
	uint8_t  WriteFlag2 = 0xA5;
  /* The UID area does not allow write operations */
  if((IAP_MemType == IAP_MEMTYPE_UID))
    return 0;

  /* Get the master interrupt control bit, if the master interrupt control bit is */
  tmpbit = (BitStatus)EA;
  TmpIAPADE = IAPADE;

  if(tmpbit != RESET)
  {
    disableInterrupts();
  }

  IAPADE = IAP_MemType;

  tmpCnt = 0;
  do
  {

    IAPDAT = ByteArray[tmpCnt];
    IAPADH = (unsigned char)(Address >> 8);
    IAPADL = (unsigned char)(Address);
		if((IapWriteFlag==IAP_ENABLE)&&(WriteFlag2==0xA5))  //如果允许IAP操作，则开锁
		{
			IAPKEY = WriteTimeLimit;
			IAPCTL = 0x10;
		}
		if((IapWriteFlag==IAP_ENABLE)&&(WriteFlag2==0xA5))  //如果允许IAP操作，则开锁
    {
			IAPCTL |= 0x02;
		}
    _nop_();
    _nop_();
    _nop_();
    _nop_();
    _nop_();
    _nop_();
    _nop_();
    _nop_();
    _nop_();
    _nop_();
	  _nop_();
    _nop_();
    _nop_();
    _nop_();
	  _nop_();
    _nop_();
    if(ByteArray[tmpCnt] != *((uint8_t code*)Address))
      break;
    Address++;
  }
  while(++tmpCnt < ArraySize);
  IAPADE = TmpIAPADE;
	WriteFlag2 = 0;


  /* Restore the original interrupt master switch */
  if(tmpbit != RESET)
  {
    enableInterrupts();
  }
  return tmpCnt;
}

#endif

#endif

/**
 * @brief  Configure the startup area after MCU software reset, either APROM or LDROM can be selected for startup
 * @param  IAP_BTLDType_Ty	peDef:IAP_BTLDType: Startup area after soft reset
 *                     - IAP_BTLDType_APPROM: MCU resets and starts from APROM
 *                     - IAP_BTLDType_LDROM: MCU resets and starts from LDROM
 * @retval None
 */
#if defined (SC95F8x3x) || defined (SC95F7x3x) || defined(SC95F8x7x) || defined(SC95F7x7x)|| defined(SC95R503) || defined(SC95R506)
void IAP_BootLoaderControl(IAP_BTLDType_TypeDef IAP_BTLDType)
{
  IAPCTL = (IAPCTL & 0x7F) | IAP_BTLDType;
}
#else
void IAP_BootLoaderControl(IAP_BTLDType_TypeDef IAP_BTLDType)
{
  IAPCTL = (IAPCTL & 0xFE) | IAP_BTLDType;
}
#endif

/**
 * @}
 */
/* End of ADC_Group1.	*/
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