/**
 ******************************************************************************
 * @file    Header file of SC95 Series
 * @author  SOC AE Team
 * @version V1.1.0
 * @date    2025-2-28
 * @brief   Header file of SC95 Series.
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
#ifndef _sc95f_H
#define _sc95f_H

#ifdef SC95F8x1x
  #include "SC95F8x1x_C.H"
#endif
#ifdef SC95F7x1x
  #include "SC95F7x1x_C.H"
#endif
#ifdef SC95F8x2x 
  #include "SC95F8x2x_C.H"
#endif
#ifdef SC95F7x2x
  #include "SC95F7x2x_C.H"
#endif
#ifdef SC95FWxx
  #include "SC95FWxx_C.H"
#endif
#ifdef SC95F8x3x
  #include "SC95F8x3x_C.H"
#endif
#ifdef SC95F7x3x
  #include "SC95F7x3x_C.H"
#endif
#ifdef SC95F8x6x
  #include "SC95F8x6x_C.H"
#endif
#ifdef SC95F7x6x
  #include "SC95F7x6x_C.H"
#endif
#ifdef SC95F8x1xB
  #include "SC95F8x1xB_C.H"
#endif
#ifdef SC95F7x1xB
  #include "SC95F7x1xB_C.H"
#endif
#ifdef SC95R751
  #include "SC95R751_C.H"
#endif
#ifdef SC95F7610B
  #include "SC95F7610B_C.H"
#endif
#ifdef SC95F7619B
  #include "SC95F7619B_C.H"
#endif
#ifdef SC95FS52x
  #include "SC95FS52x_C.H"
#endif
#ifdef SC95R602
  #include "SC95R602_C.H"
#endif
#ifdef SC95R605
  #include "SC95R605_C.H"
#endif
#ifdef SC95F8x7x
  #include "SC95F8x7x_C.H"
#endif
#ifdef SC95F7x7x
  #include "SC95F7x7x_C.H"
#endif
#ifdef SC95R503
  #include "SC95R503_C.H"
#endif
#ifdef SC95R506
  #include "SC95R506_C.H"
#endif

#define enableInterrupts()    EA=1	 /** Enable global interrupts	 **/
#define disableInterrupts()   EA=0	 /** Disable global interrupts	 **/

#define     __I     volatile const   /*!< defines 'read only' permissions     */
#define     __O     volatile         /*!< defines 'write only' permissions    */
#define     __IO    volatile         /*!< defines 'read / write' permissions  */

/*!< Signed integer types  */
typedef   signed char     int8_t;
typedef   signed short    int16_t;
typedef   signed long     int32_t;

/*!< Unsigned integer types  */
typedef unsigned char     uint8_t;
typedef unsigned short    uint16_t;
typedef unsigned long     uint32_t;

typedef int32_t  s32;
typedef int16_t  s16;
typedef int8_t   s8;

typedef uint32_t  u32;
typedef uint16_t  u16;
typedef uint8_t   u8;


typedef enum {FALSE = 0, TRUE = !FALSE} bool;

typedef enum {RESET = 0, SET = !RESET} FlagStatus, ITStatus, BitStatus;

typedef enum {DISABLE = 0, ENABLE = !DISABLE} FunctionalState;

typedef enum {ERROR = 0, SUCCESS = !ERROR} ErrorStatus;

typedef enum 
{
  Status_ERROR		= 0x00U,
  Status_OK			= 0x01U,
  Status_BUSY		= 0x02U,
  Status_TIMEOUT	= 0x03U
} StatusTypeDef;

typedef enum {LOW = 0, HIGH = !LOW} PriorityStatus;

#define SET_BIT(SFR,BIT)				((SFR) |= (BIT))

#define CLEAR_BIT(SFR,BIT)			((SFR) &= ~(BIT))

#define READ_BIT(SFR, BIT)    	((SFR) & (BIT))

#define CLEAR_REG(SFR)        	((SFR) = (0x0))

#define WRITE_REG(SFR, VAL)   	((SFR) = (VAL))

#endif
/******************* (C) COPYRIGHT 2025 SinOne Microelectronics *****END OF FILE****/