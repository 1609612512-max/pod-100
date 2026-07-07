/**
 ******************************************************************************
 * @file    sc95f_gpio.h
 * @author  SOC AE Team
 * @version V1.1.0
 * @date    2026-2-28
 * @brief   Header file of GPIO module.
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
#ifndef _sc95f_GPIO_H_
#define _sc95f_GPIO_H_
/* Includes ------------------------------------------------------------------*/
#include "sc95f.h"
/* Sbit ------------------------------------------------------------------*/
sbit IO00 = P0^0;
sbit IO01 = P0^1;
sbit IO02 = P0^2;
sbit IO03 = P0^3;
sbit IO04 = P0^4;
sbit IO05 = P0^5;
sbit IO06 = P0^6;
sbit IO07 = P0^7;

sbit IO10 = P1^0;
sbit IO11 = P1^1;
sbit IO12 = P1^2;
sbit IO13 = P1^3;
sbit IO14 = P1^4;
sbit IO15 = P1^5;
sbit IO16 = P1^6;
sbit IO17 = P1^7;

sbit IO20 = P2^0;
sbit IO21 = P2^1;
sbit IO22 = P2^2;
sbit IO23 = P2^3;
sbit IO24 = P2^4;
sbit IO25 = P2^5;
sbit IO26 = P2^6;
sbit IO27 = P2^7;

#if !defined(SC95F8x2x) && !defined(SC95F7x2x) && !defined(SC95FS52x) && !defined(SC95F8x7x) && !defined(SC95F7x7x)&& !defined (SC95R503)&& !defined(SC95R506)
#if !defined(SC95F7619B) 
sbit IO30 = P3^0;
sbit IO31 = P3^1;
sbit IO32 = P3^2;
sbit IO33 = P3^3;
sbit IO34 = P3^4;
sbit IO35 = P3^5;
sbit IO36 = P3^6;
sbit IO37 = P3^7;
#endif
sbit IO40 = P4^0;
sbit IO41 = P4^1;
sbit IO42 = P4^2;
sbit IO43 = P4^3;
sbit IO44 = P4^4;
sbit IO45 = P4^5;
sbit IO46 = P4^6;
sbit IO47 = P4^7;
#endif

sbit IO50 = P5^0;
sbit IO51 = P5^1;
sbit IO52 = P5^2;
sbit IO53 = P5^3;
sbit IO54 = P5^4;
sbit IO55 = P5^5;


/** @addtogroup sc95f_StdPeriph_Driver
 * @{
 */

/** @addtogroup GPIO
 * @{
 */

/** @defgroup GPIO_Enumerations GPIO Enumerations
 * @{
 */


/** @brief GPIO port enumeration
 * @{
 */
#if defined(SC95F8x1x) || defined(SC95F7x1x) || defined(SC95FWxx) || defined(SC95F8x3x) || defined(SC95F7x3x)\
		|| defined (SC95F8x6x) || defined (SC95F7x6x)  || defined (SC95F8x1xB) || defined (SC95F7x1xB) || defined (SC95R751)\
		|| defined (SC95F7610B) || defined (SC95R602)  || defined (SC95R605)
typedef enum
{
  GPIO0 = (uint8_t)0x00,	   /*!< P0 selected    */
  GPIO1 = (uint8_t)0x01,	   /*!< P1 selected    */
  GPIO2 = (uint8_t)0x02,	   /*!< P2 selected    */
  GPIO3 = (uint8_t)0x03,	   /*!< P3 selected    */
  GPIO4 = (uint8_t)0x04,	   /*!< P4 selected    */
  GPIO5 = (uint8_t)0x05	       /*!< P5 selected    */
} GPIO_TypeDef;
#elif defined (SC95F7619B)
typedef enum
{
  GPIO0 = (uint8_t)0x00,	   /*!< P0 selected    */
  GPIO1 = (uint8_t)0x01,	   /*!< P1 selected    */
  GPIO2 = (uint8_t)0x02,	   /*!< P2 selected    */
  GPIO4 = (uint8_t)0x04,	   /*!< P4 selected    */
  GPIO5 = (uint8_t)0x05	       /*!< P5 selected    */
} GPIO_TypeDef;
#else
typedef enum
{
  GPIO0 = (uint8_t)0x00,	   /*!< P0 selected    */
  GPIO1 = (uint8_t)0x01,	   /*!< P1 selected    */
  GPIO2 = (uint8_t)0x02,	   /*!< P2 selected    */
  GPIO5 = (uint8_t)0x05	       /*!< P5 selected    */
} GPIO_TypeDef;
#endif
/**
 * @}
 */

/** @brief GPIO_Mode GPIO Mode
 * @{
 */
typedef enum
{
  GPIO_MODE_IN_HI  = (uint8_t)0x00, /*!< GPIO High-resistance Input Mode   */
  GPIO_MODE_IN_PU  = (uint8_t)0x01, /*!< GPIO Pull-up Input Mode  */
  GPIO_MODE_OUT_PP = (uint8_t)0x02  /*!< GPIO Strong push-pull Output Mode   */
} GPIO_Mode_TypeDef;
/**
 * @}
 */

/** @brief GPIO_DriveLevel GPIO DriveLevel
 * @{
 */
typedef enum
{
  IOH_Grade_0 = ((uint8_t)0x00), /*!< IOH Level 0 */
  IOH_Grade_1 = ((uint8_t)0x01), /*!< IOH Level 1 */
  IOH_Grade_2 = ((uint8_t)0x02), /*!< IOH Level 2 */
  IOH_Grade_3 = ((uint8_t)0x03), /*!< IOH Level 3 */
} GPIO_IOH_Grade_TypeDef;
/**
 * @}
 */

/** @brief GPIO_Pin GPIO Pins enumeration
 * @{
 */
typedef enum
{
  GPIO_PIN_0    = ((uint8_t)0x01),  /*!< Pin 0 selected    */
  GPIO_PIN_1    = ((uint8_t)0x02),  /*!< Pin 1 selected    */
  GPIO_PIN_2    = ((uint8_t)0x04),  /*!< Pin 2 selected    */
  GPIO_PIN_3    = ((uint8_t)0x08),  /*!< Pin 3 selected    */
  GPIO_PIN_4    = ((uint8_t)0x10),  /*!< Pin 4 selected    */
  GPIO_PIN_5    = ((uint8_t)0x20),  /*!< Pin 5 selected    */
  GPIO_PIN_6    = ((uint8_t)0x40),  /*!< Pin 6 selected    */
  GPIO_PIN_7    = ((uint8_t)0x80),  /*!< Pin 7 selected    */
  GPIO_PIN_LNIB = ((uint8_t)0x0F),  /*!< Pin 0~3 selected  */
  GPIO_PIN_HNIB = ((uint8_t)0xF0),  /*!< Pin 4~7 selected  */
  GPIO_PIN_ALL  = ((uint8_t)0xFF)   /*!< Pin 0~7 selected  */
} GPIO_Pin_TypeDef;
/**
 * @}
 */

/**
 * @}
 */
/* End of Enumerations --------------------------------------------------*/

/* Initialization and de-initialization functions *****************************/
void GPIO_IOH_Config(GPIO_TypeDef GPIOx, GPIO_Pin_TypeDef PortPins, GPIO_IOH_Grade_TypeDef GPIO_IOH_Grade);

void GPIO_DeInit(void);
void GPIO_Init(GPIO_TypeDef GPIOx, uint8_t PortPins, GPIO_Mode_TypeDef GPIO_Mode);
/* IO operation functions *****************************************************/
void GPIO_Write(GPIO_TypeDef GPIOx, uint8_t PortVal);
void GPIO_WriteHigh(GPIO_TypeDef GPIOx, uint8_t PortPins);
void GPIO_WriteLow(GPIO_TypeDef GPIOx, uint8_t PortPins);
void GPIO_TogglePin(GPIO_TypeDef GPIOx, uint8_t PortPins);
uint8_t GPIO_ReadPort(GPIO_TypeDef GPIOx);
uint8_t GPIO_ReadPin(GPIO_TypeDef GPIOx, uint8_t PortPins);

#endif
/**
 * @}
 */
/* End of functions --------------------------------------------------*/

/**
 * @}
 */

/**
 * @}
 */

/******************* (C) COPYRIGHT 2025 SinOne Microelectronics *****END OF FILE****/
