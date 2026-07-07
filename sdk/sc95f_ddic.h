/**
 ******************************************************************************
 * @file    sc95f_ddic.h
 * @author  SOC AE Team
 * @version V1.1.0
 * @date    2026-2-28
 * @brief   Header file of DDIC module.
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
#ifndef _sc95f_DDIC_H_
#define _sc95f_DDIC_H_
/* Includes ------------------------------------------------------------------*/
#include "sc95f.h"

/** @addtogroup sc92f_StdPeriph_Driver
 * @{
 */
 
 /** @addtogroup DDIC
 * @{
 */

 /* Exported enumerations ------------------------------------------------------------*/
/** @defgroup DDIC_Exported_Enumerations ADC Exported Enumerations
 * @{
 */
 
 /** @brief DDIC_Pin_TypeDef DDIC Function
 * @{
 */

typedef enum
{
  DDIC_PIN_X0 = ((uint8_t)0x01), /*!< Enable the display driver function of Px0 port */
  DDIC_PIN_X1 = ((uint8_t)0x02), /*!< Enable the display driver function of Px1 port */
  DDIC_PIN_X2 = ((uint8_t)0x04), /*!< Enable the display driver function of Px2 port */
  DDIC_PIN_X3 = ((uint8_t)0x08), /*!< Enable the display driver function of Px3 port */
  DDIC_PIN_X4 = ((uint8_t)0x10), /*!< Enable the display driver function of Px4 port */
  DDIC_PIN_X5 = ((uint8_t)0x20), /*!< Enable the display driver function of Px5 port */
  DDIC_PIN_X6 = ((uint8_t)0x40), /*!< Enable the display driver function of Px6 port */
  DDIC_PIN_X7 = ((uint8_t)0x80), /*!< Enable the display driver function of Px7 port */
} DDIC_Pin_TypeDef;
/**
 * @}
 */

 /** @brief DDIC_DutyCycle_TypeDef DDIC DutyCycle
 * @{
 */
typedef enum
{
  DDIC_DUTYCYCLE_D8 = (uint8_t)0x00, /*!< 1/8 Duty Cycle */
  DDIC_DUTYCYCLE_D6 = (uint8_t)0x10, /*!< 1/6 Duty Cycle */
  DDIC_DUTYCYCLE_D5 = (uint8_t)0x20, /*!< 1/5 Duty Cycle */
  DDIC_DUTYCYCLE_D4 = (uint8_t)0x30  /*!< 1/4 Duty Cycle */
} DDIC_DutyCycle_TypeDef;
/**
 * @}
 */

 /** @brief DDIC_ResSel_Typedef DDIC Internal voltage divider resistor
 * @{
 */
typedef enum
{
  DDIC_ResSel_100K = (uint8_t)0X00, /*!< Set the internal voltage dividing resistor to 100k ohms */
  DDIC_ResSel_200K = (uint8_t)0X04, /*!< Set the internal voltage dividing resistor to 200k ohms */
  DDIC_ResSel_400K = (uint8_t)0X08, /*!< Set the internal voltage dividing resistor to 400k ohms */
  DDIC_ResSel_800K = (uint8_t)0X0C  /*!< Set the internal voltage dividing resistor to 800k ohms */
} DDIC_ResSel_Typedef;
/**
 * @}
 */

 /** @brief DDIC_BiasVoltage_Typedef DDIC BiasVoltage
 * @{
 */
typedef enum
{
  DDIC_BIAS_D3 = 0X01, /*!< LCD Bias Voltage is 1/3 */
  DDIC_BIAS_D4 = 0X00  /*!< LCD Bias Voltage is 1/4 */
} DDIC_BiasVoltage_Typedef;
/**
 * @}
 */

 /** @brief DDIC_OutputPin_TypeDef DDIC OutputPin
 * @{
 */
typedef enum
{
  SEG0_27COM4_7 = (uint8_t)0x00, /*!< When the duty cycle is 1/4, S0-S27 are segments, and C4-C7 are commons */
  SEG4_27COM0_3 = (uint8_t)0x01  /*!< When the duty cycle is 1/4, S4-S27 are segments, and C0-C3 are commons */
} DDIC_OutputPin_TypeDef;
/**
 * @}
 */

 /** @brief DDIC_DMOD_TypeDef DDIC MODE
 * @{
 */
typedef enum
{
  DMOD_LCD = (uint8_t)0x00, /*!< LCD MOde */
  DMOD_LED = (uint8_t)0x01  /*!< LED MOde */
} DDIC_DMOD_TypeDef;
/**
 * @}
 */

 /** @brief DDIC_Control_SEG_TypeDef DDIC Segment
 * @{
 */
#if defined (SC95R751)
typedef enum
{
  DDIC_SEG0 = (uint8_t)0,  /*!< SEG0 */
  DDIC_SEG1 = (uint8_t)1,  /*!< SEG1 */
  DDIC_SEG2 = (uint8_t)2,  /*!< SEG2 */
  DDIC_SEG3 = (uint8_t)3,  /*!< SEG3 */
  DDIC_SEG4 = (uint8_t)4,  /*!< SEG4 */
  DDIC_SEG5 = (uint8_t)5,  /*!< SEG5 */
  DDIC_SEG6 = (uint8_t)6,  /*!< SEG6 */
  DDIC_SEG7 = (uint8_t)7,  /*!< SEG7 */
  DDIC_SEG8 = (uint8_t)8,  /*!< SEG8 */
  DDIC_SEG9 = (uint8_t)9,  /*!< SEG9 */
  DDIC_SEG10 = (uint8_t)10, /*!< SEG10 */
  DDIC_SEG11 = (uint8_t)11, /*!< SEG11 */
  DDIC_SEG16 = (uint8_t)16, /*!< SEG16 */
  DDIC_SEG17 = (uint8_t)17, /*!< SEG17 */
  DDIC_SEG18 = (uint8_t)18, /*!< SEG18 */
  DDIC_SEG19 = (uint8_t)19, /*!< SEG19 */
  DDIC_SEG26 = (uint8_t)26, /*!< SEG26 */
  DDIC_SEG27 = (uint8_t)27, /*!< SEG27 */
} DDIC_Control_SEG_TypeDef;

#elif defined (SC95F7610B)
typedef enum
{
  DDIC_SEG0 = (uint8_t)0,  /*!< SEG0 */
  DDIC_SEG1 = (uint8_t)1,  /*!< SEG1 */
  DDIC_SEG2 = (uint8_t)2,  /*!< SEG2 */
  DDIC_SEG3 = (uint8_t)3,  /*!< SEG3 */
  DDIC_SEG4 = (uint8_t)4,  /*!< SEG4 */
  DDIC_SEG5 = (uint8_t)5,  /*!< SEG5 */
  DDIC_SEG6 = (uint8_t)6,  /*!< SEG6 */
  DDIC_SEG7 = (uint8_t)7,  /*!< SEG7 */
  DDIC_SEG8 = (uint8_t)8,  /*!< SEG8 */
  DDIC_SEG12 = (uint8_t)12, /*!< SEG12 */
  DDIC_SEG13 = (uint8_t)13, /*!< SEG13 */
  DDIC_SEG14 = (uint8_t)14, /*!< SEG14 */
  DDIC_SEG26 = (uint8_t)26, /*!< SEG26 */
  DDIC_SEG27 = (uint8_t)27, /*!< SEG27 */
} DDIC_Control_SEG_TypeDef;

#else
typedef enum
{
  DDIC_SEG0 = (uint8_t)0,  /*!< SEG0 */
  DDIC_SEG1 = (uint8_t)1,  /*!< SEG1 */
  DDIC_SEG2 = (uint8_t)2,  /*!< SEG2 */
  DDIC_SEG3 = (uint8_t)3,  /*!< SEG3 */
  DDIC_SEG4 = (uint8_t)4,  /*!< SEG4 */
  DDIC_SEG5 = (uint8_t)5,  /*!< SEG5 */
  DDIC_SEG6 = (uint8_t)6,  /*!< SEG6 */
  DDIC_SEG7 = (uint8_t)7,  /*!< SEG7 */
  DDIC_SEG8 = (uint8_t)8,  /*!< SEG8 */
  DDIC_SEG9 = (uint8_t)9,  /*!< SEG9 */
  DDIC_SEG10 = (uint8_t)10, /*!< SEG10 */
  DDIC_SEG11 = (uint8_t)11, /*!< SEG11 */
  DDIC_SEG12 = (uint8_t)12, /*!< SEG12 */
  DDIC_SEG13 = (uint8_t)13, /*!< SEG13 */
  DDIC_SEG14 = (uint8_t)14, /*!< SEG14 */
  DDIC_SEG15 = (uint8_t)15, /*!< SEG15 */
  DDIC_SEG16 = (uint8_t)16, /*!< SEG16 */
  DDIC_SEG17 = (uint8_t)17, /*!< SEG17 */
  DDIC_SEG18 = (uint8_t)18, /*!< SEG18 */
  DDIC_SEG19 = (uint8_t)19, /*!< SEG19 */
  DDIC_SEG20 = (uint8_t)20, /*!< SEG20 */
  DDIC_SEG21 = (uint8_t)21, /*!< SEG21 */
  DDIC_SEG22 = (uint8_t)22, /*!< SEG22 */
  DDIC_SEG23 = (uint8_t)23, /*!< SEG23 */
  DDIC_SEG24 = (uint8_t)24, /*!< SEG24 */
  DDIC_SEG25 = (uint8_t)25, /*!< SEG25 */
  DDIC_SEG26 = (uint8_t)26, /*!< SEG26 */
  DDIC_SEG27 = (uint8_t)27, /*!< SEG27 */
} DDIC_Control_SEG_TypeDef;
#endif
/**
 * @}
 */

 /** @brief DDIC_Control_COM_TypeDef DDIC Common
 * @{
 */
typedef enum
{
  DDIC_COM0 = (uint8_t)0x01,	/*!< COM0 */
  DDIC_COM1 = (uint8_t)0x02,   	/*!< COM1 */
  DDIC_COM2 = (uint8_t)0x04,   	/*!< COM2 */
  DDIC_COM3 = (uint8_t)0x08,   	/*!< COM3 */
  DDIC_COM4 = (uint8_t)0x10,   	/*!< COM4 */
  DDIC_COM5 = (uint8_t)0x20,   	/*!< COM5 */
  DDIC_COM6 = (uint8_t)0x40,   	/*!< COM6 */
  DDIC_COM7 = (uint8_t)0x80   	/*!< COM7 */
} DDIC_Control_COM_TypeDef;

/**
 * @}
 */

 /** @brief DDIC_Control_Status DDIC Control Status
 * @{
 */
typedef enum
{
  DDIC_Control_ON = (uint8_t)0x01, /*!< Light up */
  DDIC_Control_OFF = (uint8_t)0x00 /*!< Extinguish */
} DDIC_Control_Status;
/**
 * @}
 */
/* End of Enumerations --------------------------------------------------*/

/** @addtogroup GPIO_Exported_Functions
 * @{
 */
/* Initialization and de-initialization functions *****************************/
void DDIC_DeInit(void);
void DDIC_Init(DDIC_DutyCycle_TypeDef DDIC_DutyCylce, uint8_t P0OutputPin, uint8_t P1OutputPin,
               uint8_t P2OutputPin, uint8_t P3OutputPin);
/* DDIC operation functions *****************************************************/
void DDIC_LEDConfig(void);
void DDIC_LCDConfig(uint8_t LCDVoltage, DDIC_ResSel_Typedef DDIC_ResSel,
                    DDIC_BiasVoltage_Typedef DDIC_BiasVoltage);
/* DDIC Base functions ********************************************************/
void DDIC_Cmd(FunctionalState NewState);
void DDIC_OutputPinOfDutycycleD4(DDIC_OutputPin_TypeDef DDIC_OutputPin);
void DDIC_DMOD_Selcet(DDIC_DMOD_TypeDef DDIC_DMOD);
void DDIC_Control(DDIC_Control_SEG_TypeDef DDIC_Seg, uint8_t DDIC_Com,
                  DDIC_Control_Status DDIC_Contr);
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