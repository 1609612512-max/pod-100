/**
 ******************************************************************************
 * @file    sc92f_adc.h
 * @author  SOC AE Team
 * @version V1.1.0
 * @date    2026-2-28
 * @brief   ADC function module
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
#ifndef _sc95f_ADC_H_
#define _sc95f_ADC_H_
/* Includes ------------------------------------------------------------------*/
#include "sc95f.h"
/* note:the ADC reference voltage source enum is in sc95f_option.h. Make sure to include this file when using ADC */
#include "sc95f_option.h"

/** @addtogroup sc95f_StdPeriph_Driver
 * @{
 */
 
 /** @addtogroup ADC
 * @{
 */
 
 /* Exported enumerations ------------------------------------------------------------*/
/** @defgroup ADC_Exported_Enumerations ADC Exported Enumerations
 * @{
 */
 
 /** @brief ADC_Prescaler ADC Prescaler
 * @{
 */
typedef enum
{
  ADC_PRESSEL_3CLOCK = (uint8_t)0x10,  /*!< Sampling time is 3 system clocks  */
  ADC_PRESSEL_6CLOCK = (uint8_t)0x14,  /*!< Sampling time is 6 system clocks  */
  ADC_PRESSEL_16CLOCK = (uint8_t)0x18, /*!< Sampling time is 16 system clocks  */
  ADC_PRESSEL_32CLOCK = (uint8_t)0x1c  /*!< Sampling time is 16 system clocks  */
} ADC_PresSel_TypeDef;
/**
 * @}
 */

/** @brief ADC_Cycle ADC Cycle
 * @{
 */
typedef enum
{
  ADC_Cycle_Null = 0x00 //95系列该功能无效
} ADC_Cycle_TypeDef;

/**
 * @}
 */

/** @brief ADC_SamplesNum_TypeDef Average number of ADC conversion samples
 * @{
 */
typedef enum
{
  ADC_SamplesNum_FourTimes = 0x04,			/*!< Sampling frequency is 4 times */
  ADC_SamplesNum_SixTimes = 0x06,			/*!< Sampling frequency is 6 times */
  ADC_SamplesNum_EightTimes = 0x08,			/*!< Sampling frequency is 8 times */
  ADC_SamplesNum_TenTimes = 0x0A,			/*!< Sampling frequency is 10 times */
} ADC_SamplesNum_TypeDef;

/**
 * @}
 */


/** @brief ADC_ChannelTypedef ADC input channel
 * @{
 */
#if defined(SC95F8x1x) || defined(SC95F7x1x) || defined(SC95FWxx) || defined(SC95F8x3x) || defined(SC95F7x3x) || defined (SC95F8x6x) || defined (SC95F7x6x)\
		|| defined (SC95F8x1xB) || defined (SC95F7x1xB) || defined (SC95R602)  || defined (SC95R605)
//ADC采样通道选择
typedef enum
{
  ADC_CHANNEL_0 = (uint8_t)0x00,     /*!< Select AIN0 as the AD input port  */
  ADC_CHANNEL_1 = (uint8_t)0x01,     /*!< Select AIN1 as the AD input port  */
  ADC_CHANNEL_2 = (uint8_t)0x02,     /*!< Select AIN2 as the AD input port  */
  ADC_CHANNEL_3 = (uint8_t)0x03,     /*!< Select AIN3 as the AD input port  */
  ADC_CHANNEL_4 = (uint8_t)0x04,     /*!< Select AIN4 as the AD input port  */
  ADC_CHANNEL_5 = (uint8_t)0x05,     /*!< Select AIN5 as the AD input port  */
  ADC_CHANNEL_6 = (uint8_t)0x06,     /*!< Select AIN6 as the AD input port  */
  ADC_CHANNEL_7 = (uint8_t)0x07,     /*!< Select AIN7 as the AD input port  */
  ADC_CHANNEL_8 = (uint8_t)0x08,     /*!< Select AIN8 as the AD input port  */
  ADC_CHANNEL_9 = (uint8_t)0x09,     /*!< Select AIN9 as the AD input port  */
  ADC_CHANNEL_10 = (uint8_t)0x0A,    /*!< Select AIN10 as the AD input port  */
  ADC_CHANNEL_11 = (uint8_t)0x0B,    /*!< Select AIN11 as the AD input port  */
  ADC_CHANNEL_12 = (uint8_t)0x0C,    /*!< Select AIN12 as the AD input port  */
  ADC_CHANNEL_13 = (uint8_t)0x0D,    /*!< Select AIN13 as the AD input port  */
  ADC_CHANNEL_14 = (uint8_t)0x0E,    /*!< Select AIN14 as the AD input port  */
  ADC_CHANNEL_15 = (uint8_t)0x0F,    /*!< Select AIN15 as the AD input port  */
  ADC_CHANNEL_VDD_D4 = (uint8_t)0x1f /*!< Select  1/4 VDD as the AD input port  */
} ADC_Channel_TypeDef;
/**
 * @}
 */


/** @brief ADC_EAIN ADC Enable Input
 * @{
 */
typedef enum
{
  ADC_EAIN_0 = (uint16_t)0x0001,  /*!< Select AIN0  */
  ADC_EAIN_1 = (uint16_t)0x0002,  /*!< Select AIN1  */
  ADC_EAIN_2 = (uint16_t)0x0004,  /*!< Select AIN2  */
  ADC_EAIN_3 = (uint16_t)0x0008,  /*!< Select AIN3  */
  ADC_EAIN_4 = (uint16_t)0x0010,  /*!< Select AIN4  */
  ADC_EAIN_5 = (uint16_t)0x0020,  /*!< Select AIN5  */
  ADC_EAIN_6 = (uint16_t)0x0040,  /*!< Select AIN6  */
  ADC_EAIN_7 = (uint16_t)0x0080,  /*!< Select AIN7  */
  ADC_EAIN_8 = (uint16_t)0x0100,  /*!< Select AIN8  */
  ADC_EAIN_9 = (uint16_t)0x0200,  /*!< Select AIN9  */
  ADC_EAIN_10 = (uint16_t)0x0400, /*!< Select AIN10  */
  ADC_EAIN_11 = (uint16_t)0x0800, /*!< Select AIN11  */
  ADC_EAIN_12 = (uint16_t)0x1000, /*!< Select AIN12  */
  ADC_EAIN_13 = (uint16_t)0x2000, /*!< Select AIN13  */
  ADC_EAIN_14 = (uint16_t)0x4000, /*!< Select AIN14  */
  ADC_EAIN_15 = (uint16_t)0x8000  /*!< Select AIN15  */
} ADC_EAIN_TypeDef;
#endif
/**
 * @}
 */

/** @brief ADC_ChannelTypedef ADC input channel
 * @{
 */
#if defined(SC95F8x7x) || defined(SC95F7x7x) || defined(SC95R503) || defined(SC95R506) 
typedef enum
{
  ADC_CHANNEL_0 = (uint8_t)0x00,     /*!< Select AIN0 as the AD input port  */
  ADC_CHANNEL_1 = (uint8_t)0x01,     /*!< Select AIN1 as the AD input port  */
  ADC_CHANNEL_2 = (uint8_t)0x02,     /*!< Select AIN2 as the AD input port  */
  ADC_CHANNEL_3 = (uint8_t)0x03,     /*!< Select AIN3 as the AD input port  */
  ADC_CHANNEL_4 = (uint8_t)0x04,     /*!< Select AIN4 as the AD input port  */
  ADC_CHANNEL_5 = (uint8_t)0x05,     /*!< Select AIN5 as the AD input port  */
  ADC_CHANNEL_6 = (uint8_t)0x06,     /*!< Select AIN6 as the AD input port  */
  ADC_CHANNEL_7 = (uint8_t)0x07,     /*!< Select AIN7 as the AD input port  */
  ADC_CHANNEL_8 = (uint8_t)0x08,     /*!< Select AIN8 as the AD input port  */
  ADC_CHANNEL_9 = (uint8_t)0x09,     /*!< Select AIN9 as the AD input port  */
  ADC_CHANNEL_10 = (uint8_t)0x0A,    /*!< Select AIN10 as the AD input port  */
  ADC_CHANNEL_11 = (uint8_t)0x0B,    /*!< Select AIN11 as the AD input port  */
  ADC_CHANNEL_VDD_D4 = (uint8_t)0x1f /*!< Select  1/4 VDD as the AD input port  */
} ADC_Channel_TypeDef;
/**
 * @}
 */


/** @brief ADC_EAIN ADC Enable Input
 * @{
 */
typedef enum
{
  ADC_EAIN_0 = (uint16_t)0x0001,  /*!< Select AIN0  */
  ADC_EAIN_1 = (uint16_t)0x0002,  /*!< Select AIN1  */
  ADC_EAIN_2 = (uint16_t)0x0004,  /*!< Select AIN2  */
  ADC_EAIN_3 = (uint16_t)0x0008,  /*!< Select AIN3  */
  ADC_EAIN_4 = (uint16_t)0x0010,  /*!< Select AIN4  */
  ADC_EAIN_5 = (uint16_t)0x0020,  /*!< Select AIN5  */
  ADC_EAIN_6 = (uint16_t)0x0040,  /*!< Select AIN6  */
  ADC_EAIN_7 = (uint16_t)0x0080,  /*!< Select AIN7  */
  ADC_EAIN_8 = (uint16_t)0x0100,  /*!< Select AIN8  */
  ADC_EAIN_9 = (uint16_t)0x0200,  /*!< Select AIN9  */
  ADC_EAIN_10 = (uint16_t)0x0400, /*!< Select AIN10  */
  ADC_EAIN_11 = (uint16_t)0x0800, /*!< Select AIN11 */
} ADC_EAIN_TypeDef;
/**
 * @}
 */
#endif


#if defined(SC95F8x2x) || defined(SC95F7x2x) || defined(SC95FS52x)
/** @brief ADC_ChannelTypedef ADC input channel
 * @{
 */
typedef enum
{
  ADC_CHANNEL_0 = (uint8_t)0x00,     /*!< Select AIN0 as the AD input port  */
  ADC_CHANNEL_1 = (uint8_t)0x01,     /*!< Select AIN1 as the AD input port  */
  ADC_CHANNEL_2 = (uint8_t)0x02,     /*!< Select AIN2 as the AD input port  */
  ADC_CHANNEL_3 = (uint8_t)0x03,     /*!< Select AIN3 as the AD input port  */
  ADC_CHANNEL_4 = (uint8_t)0x04,     /*!< Select AIN4 as the AD input port  */
  ADC_CHANNEL_5 = (uint8_t)0x05,     /*!< Select AIN5 as the AD input port  */
  ADC_CHANNEL_6 = (uint8_t)0x06,     /*!< Select AIN6 as the AD input port  */
  ADC_CHANNEL_7 = (uint8_t)0x07,     /*!< Select AIN7 as the AD input port  */
  ADC_CHANNEL_8 = (uint8_t)0x08,     /*!< Select AIN8 as the AD input port  */
  ADC_CHANNEL_9 = (uint8_t)0x09,     /*!< Select AIN9 as the AD input port  */
  ADC_CHANNEL_VDD_D4 = (uint8_t)0x1f /*!< Select  1/4 VDD as the AD input port  */
} ADC_Channel_TypeDef;
/**
 * @}
 */

/** @brief ADC_EAIN ADC Enable Input
 * @{
 */
typedef enum
{
  ADC_EAIN_0 = (uint16_t)0x0001,  /*!< Select AIN0  */
  ADC_EAIN_1 = (uint16_t)0x0002,  /*!< Select AIN1  */
  ADC_EAIN_2 = (uint16_t)0x0004,  /*!< Select AIN2  */
  ADC_EAIN_3 = (uint16_t)0x0008,  /*!< Select AIN3  */
  ADC_EAIN_4 = (uint16_t)0x0010,  /*!< Select AIN4  */
  ADC_EAIN_5 = (uint16_t)0x0020,  /*!< Select AIN5  */
  ADC_EAIN_6 = (uint16_t)0x0040,  /*!< Select AIN6  */
  ADC_EAIN_7 = (uint16_t)0x0080,  /*!< Select AIN7  */
  ADC_EAIN_8 = (uint16_t)0x0100,  /*!< Select AIN8  */
  ADC_EAIN_9 = (uint16_t)0x0200,  /*!< Select AIN9  */
} ADC_EAIN_TypeDef;
/**
 * @}
 */
#endif

#if defined(SC95R751)
/** @brief ADC_ChannelTypedef ADC input channel
 * @{
 */
typedef enum
{
  ADC_CHANNEL_0 = (uint8_t)0x00,     /*!< Select AIN0 as the AD input port  */
  ADC_CHANNEL_1 = (uint8_t)0x01,     /*!< Select AIN1 as the AD input port  */
  ADC_CHANNEL_2 = (uint8_t)0x02,     /*!< Select AIN2 as the AD input port  */
  ADC_CHANNEL_3 = (uint8_t)0x03,     /*!< Select AIN3 as the AD input port  */
  ADC_CHANNEL_8 = (uint8_t)0x08,     /*!< Select AIN8 as the AD input port  */
  ADC_CHANNEL_9 = (uint8_t)0x09,     /*!< Select AIN9 as the AD input port  */
  ADC_CHANNEL_10 = (uint8_t)0x0A,    /*!< Select AIN10 as the AD input port  */
  ADC_CHANNEL_11 = (uint8_t)0x0B,    /*!< Select AIN11 as the AD input port  */
  ADC_CHANNEL_13 = (uint8_t)0x0D,    /*!< Select AIN13 as the AD input port  */
  ADC_CHANNEL_14 = (uint8_t)0x0E,    /*!< Select AIN14 as the AD input port  */
  ADC_CHANNEL_15 = (uint8_t)0x0F,    /*!< Select AIN15 as the AD input port  */
  ADC_CHANNEL_VDD_D4 = (uint8_t)0x1f /*!< Select  1/4 VDD as the AD input port  */
} ADC_Channel_TypeDef;
/**
 * @}
 */

/** @brief ADC_EAIN ADC Enable Input
 * @{
 */
typedef enum
{
  ADC_EAIN_0 = (uint16_t)0x0001,  /*!< Select AIN0  */
  ADC_EAIN_1 = (uint16_t)0x0002,  /*!< Select AIN1  */
  ADC_EAIN_2 = (uint16_t)0x0004,  /*!< Select AIN2  */
  ADC_EAIN_3 = (uint16_t)0x0008,  /*!< Select AIN3  */
  ADC_EAIN_8 = (uint16_t)0x0100,  /*!< Select AIN8  */
  ADC_EAIN_9 = (uint16_t)0x0200,  /*!< Select AIN9  */
  ADC_EAIN_10 = (uint16_t)0x0400, /*!< Select AIN10  */
  ADC_EAIN_11 = (uint16_t)0x0800, /*!< Select AIN11 */
  ADC_EAIN_13 = (uint16_t)0x2000, /*!< Select AIN13  */
  ADC_EAIN_14 = (uint16_t)0x4000, /*!< Select AIN14  */
  ADC_EAIN_15 = (uint16_t)0x8000  /*!< Select AIN15  */
} ADC_EAIN_TypeDef;
#endif
/**
 * @}
 */

#if defined(SC95F7610B)
/** @brief ADC_ChannelTypedef ADC input channel
 * @{
 */
typedef enum
{
  ADC_CHANNEL_0 = (uint8_t)0x00,     /*!< Select AIN0 as the AD input port  */
  ADC_CHANNEL_4 = (uint8_t)0x04,     /*!< Select AIN4 as the AD input port  */
  ADC_CHANNEL_5 = (uint8_t)0x05,     /*!< Select AIN5 as the AD input port  */
  ADC_CHANNEL_6 = (uint8_t)0x06,     /*!< Select AIN6 as the AD input port  */
  ADC_CHANNEL_8 = (uint8_t)0x08,     /*!< Select AIN8 as the AD input port  */
  ADC_CHANNEL_9 = (uint8_t)0x09,     /*!< Select AIN9 as the AD input port  */
  ADC_CHANNEL_10 = (uint8_t)0x0A,    /*!< Select AIN10 as the AD input port  */
  ADC_CHANNEL_11 = (uint8_t)0x0B,    /*!< Select AIN11 as the AD input port  */
  ADC_CHANNEL_12 = (uint8_t)0x0C,    /*!< Select AIN12 as the AD input port  */
  ADC_CHANNEL_13 = (uint8_t)0x0D,    /*!< Select AIN13 as the AD input port  */
  ADC_CHANNEL_14 = (uint8_t)0x0E,    /*!< Select AIN14 as the AD input port  */
  ADC_CHANNEL_15 = (uint8_t)0x0F,    /*!< Select AIN15 as the AD input port  */
  ADC_CHANNEL_VDD_D4 = (uint8_t)0x1f /*!< Select  1/4 VDD as the AD input port  */
} ADC_Channel_TypeDef;
/**
 * @}
 */

/** @brief ADC_EAIN ADC Enable Input
 * @{
 */
typedef enum
{
  ADC_EAIN_0 = (uint16_t)0x0001,  /*!< Select AIN0  */
  ADC_EAIN_4 = (uint16_t)0x0010,  /*!< Select AIN4  */
  ADC_EAIN_5 = (uint16_t)0x0020,  /*!< Select AIN5  */
  ADC_EAIN_6 = (uint16_t)0x0040,  /*!< Select AIN6  */
  ADC_EAIN_8 = (uint16_t)0x0100,  /*!< Select AIN8  */
  ADC_EAIN_9 = (uint16_t)0x0200,  /*!< Select AIN9  */
  ADC_EAIN_10 = (uint16_t)0x0400, /*!< Select AIN10  */
  ADC_EAIN_11 = (uint16_t)0x0800, /*!< Select AIN11 */
  ADC_EAIN_12 = (uint16_t)0x1000, /*!< Select AIN12  */
  ADC_EAIN_13 = (uint16_t)0x2000, /*!< Select AIN13  */
  ADC_EAIN_14 = (uint16_t)0x4000, /*!< Select AIN14  */
  ADC_EAIN_15 = (uint16_t)0x8000  /*!< Select AIN15  */
} ADC_EAIN_TypeDef;
#endif
/**
 * @}
 */

/** @brief ADC_ChannelTypedef ADC input channel
 * @{
 */
#if defined(SC95F7619B)
typedef enum
{
  ADC_CHANNEL_0 = (uint8_t)0x00,     /*!< Select AIN0 as the AD input port  */
  ADC_CHANNEL_1 = (uint8_t)0x01,     /*!< Select AIN1 as the AD input port  */
  ADC_CHANNEL_2 = (uint8_t)0x02,     /*!< Select AIN2 as the AD input port  */
  ADC_CHANNEL_3 = (uint8_t)0x03,     /*!< Select AIN3 as the AD input port  */
  ADC_CHANNEL_4 = (uint8_t)0x04,     /*!< Select AIN4 as the AD input port  */
  ADC_CHANNEL_5 = (uint8_t)0x05,     /*!< Select AIN5 as the AD input port  */
  ADC_CHANNEL_6 = (uint8_t)0x06,     /*!< Select AIN6 as the AD input port  */
  ADC_CHANNEL_7 = (uint8_t)0x07,     /*!< Select AIN7 as the AD input port  */
  ADC_CHANNEL_12 = (uint8_t)0x0C,    /*!< Select AIN12 as the AD input port  */
  ADC_CHANNEL_13 = (uint8_t)0x0D,    /*!< Select AIN13 as the AD input port  */
  ADC_CHANNEL_14 = (uint8_t)0x0E,    /*!< Select AIN14 as the AD input port  */
  ADC_CHANNEL_15 = (uint8_t)0x0F,    /*!< Select AIN15 as the AD input port  */
  ADC_CHANNEL_VDD_D4 = (uint8_t)0x1f /*!< Select  1/4 VDD as the AD input port  */
} ADC_Channel_TypeDef;
/**
 * @}
 */


/** @brief ADC_EAIN ADC Enable Input
 * @{
 */
typedef enum
{
  ADC_EAIN_0 = (uint16_t)0x0001,  /*!< Select AIN0  */
  ADC_EAIN_1 = (uint16_t)0x0002,  /*!< Select AIN1  */
  ADC_EAIN_2 = (uint16_t)0x0004,  /*!< Select AIN2  */
  ADC_EAIN_3 = (uint16_t)0x0008,  /*!< Select AIN3  */
  ADC_EAIN_4 = (uint16_t)0x0010,  /*!< Select AIN4  */
  ADC_EAIN_5 = (uint16_t)0x0020,  /*!< Select AIN5  */
  ADC_EAIN_6 = (uint16_t)0x0040,  /*!< Select AIN6  */
  ADC_EAIN_7 = (uint16_t)0x0080,  /*!< Select AIN7  */
  ADC_EAIN_12 = (uint16_t)0x1000, /*!< Select AIN12  */
  ADC_EAIN_13 = (uint16_t)0x2000, /*!< Select AIN13  */
  ADC_EAIN_14 = (uint16_t)0x4000, /*!< Select AIN14  */
  ADC_EAIN_15 = (uint16_t)0x8000  /*!< Select AIN15  */
} ADC_EAIN_TypeDef;
/**
 * @}
 */
#endif


/*macro function********************************************************/
 /**
 * @brief  Start an AD conversion.
 * @param  None
 * @retval None
 */ 
#define ADC_StartConversion() SET_BIT(ADCCON,0X40)

/**
 * @brief  ADC interrupt initialization.
 * @param  NewState[in]:Enable/Disable ADC Interrupt.
 *                     - DISABLE:Disable ADC interrupt.
 *                     - ENABLE:Enable ADC interrupt.
 * @param  Priority[in]:Select interrupt priority.
 *                     - LOW:low priority.
 *                     - HIGH:high priority.
 */
#define ADC_ITConfig(NewState,Priority)										\
					do{																	\
							EADC = (bit)NewState;									\
							IPADC = (bit)Priority;									\
					}while(0)

 /**
 * @brief  Get the ADC interrupt flag status
 * @param  None
 * @retval ADC Interrupt Flag Status.
 *              - RESET
 *              - SET
 */	
#define ADC_GetFlagStatus() ((READ_BIT(ADCCON,0x20)) ? (SET):(RESET))

 /**
 * @brief  Clear the ADC interrupt flag status
 * @param  None
 * @retval None
 */	
#define ADC_ClearFlag() CLEAR_BIT(ADCCON,0x20)
/* ADC Base functions ********************************************************/
void ADC_DeInit(void);
void ADC_Init(ADC_PresSel_TypeDef ADC_PrescalerSelection, ADC_Cycle_TypeDef ADC_Cycle);
void ADC_ChannelConfig(ADC_Channel_TypeDef ADC_Channel, FunctionalState NewState);
void ADC_EAINConfig(uint16_t ADC_EAIN_Select, FunctionalState NewState);
void ADC_Cmd(FunctionalState NewState);
uint16_t ADC_GetConversionValue(void);
void ADC_VrefConfig(ADC_Vref_TypeDef ADC_Vref);
uint16_t ADC_GetConversionAverageValue(ADC_SamplesNum_TypeDef ADC_SamplesNum);

#endif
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
/******************* (C) COPYRIGHT 2025 SinOne Microelectronics *****END OF FILE****/