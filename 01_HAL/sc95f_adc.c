/**
 ******************************************************************************
 * @file    sc95f_adc.c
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

/* Includes ------------------------------------------------------------------*/
#include "sc95f_adc.h"

/** @addtogroup sc92f_StdPeriph_Driver
 * @{
 */
 
 /** @defgroup ADC
 * @brief ADC driver modules
 * @{
 */
 
 /** @defgroup ADC_Exported_Functions
 * @{
 */
 
 /** @defgroup ADC_Exported_Functions_Group1 Configuration of the ADC computation unit functions
 *  @brief   Configuration of the ADC computation unit functions
 *
@verbatim
 ===============================================================================
                     ##### ADC configuration functions #####
 ===============================================================================
@endverbatim
  * @{
  */
 
/**
 * @brief  DeInitializes the ADC peripheral
 * @param  None         
 * @retval None
 */
void ADC_DeInit(void)
{
  ADCCON = 0x00;
  ADCCFG0 = 0X00;
  ADCCFG1 = 0X00;
  ADCCFG2 = 0X00;
  ADCVL = 0X00;
  ADCVH = 0X00;
  EADC = 0;
  IPADC = 0;
}

/**
 * @brief  Initializes the ADC peripheral
 * @param  ADC_PrescalerSelection[in]: Select ADC prescaler.
 *                  - ADC_PRESSEL_3CLOCK: Sampling time is 3 system clocks.
 *                  - ADC_PRESSEL_6CLOCK: Sampling time is 6 system clocks.
 *                  - ADC_PRESSEL_16CLOCK: Sampling time is 16 system clocks.
 *                  - ADC_PRESSEL_32CLOCK: Sampling time is 32 system clocks.
 * @param  ADC_Cycle[in]:Select ADC sampling clock cyclef.
 *                  - ADC_Cycle_Null: Don't select ADC cycles.    
 * @retval None
 */
void ADC_Init(ADC_PresSel_TypeDef ADC_PrescalerSelection, ADC_Cycle_TypeDef ADC_Cycle)
{
  /* Configure ADC clock division*/
  ADCCFG2 = ADC_PrescalerSelection;
  /* The input parameter is invalid in the 95F series.*/
  ADC_Cycle = 0x00;
}

/**
 * @brief  Configure the ADC input channel
 * @param  ADC_Channel[in]: ADC input channel selection.
 * SC95F8x1x,SC95F7x1x,SC95FWxx,SC95F8x3x,SC95F7x3x,SC95F8x6x,SC95F7x6x,SC95F8x1xB,SC95F7x1xB,SC95R602,SC95R605
 *                         - ADC_CHANNEL_0 : ADC input channel 0 
 *                         - ADC_CHANNEL_1 : ADC input channel 1 
 *                         - ADC_CHANNEL_2 : ADC input channel 2 
 *                         - ADC_CHANNEL_3 : ADC input channel 3  
 *                         - ADC_CHANNEL_4 : ADC input channel 4  
 *                         - ADC_CHANNEL_5 : ADC input channel 5  
 *                         - ADC_CHANNEL_6 : ADC input channel 6  
 *                         - ADC_CHANNEL_7 : ADC input channel 7  
 *                         - ADC_CHANNEL_8 : ADC input channel 8 
 *                         - ADC_CHANNEL_9 : ADC input channel 9
 *                         - ADC_CHANNEL_10 :ADC input channel 10  
 *                         - ADC_CHANNEL_11 :ADC input channel 11 
 *                         - ADC_CHANNEL_12 :ADC input channel 12  
 *                         - ADC_CHANNEL_13 :ADC input channel 13 
 *                         - ADC_CHANNEL_14 :ADC input channel 14
 *                         - ADC_CHANNEL_15 :ADC input channel 15 
 *                         - ADC_CHANNEL_VDD_D4:ADC_CHANNEL VDD Divide 4
 * SC95F8x7x,SC95F7x7x,SC95R503,SC95R506
 *                      - selected range(ADC_CHANNEL_0 - ADC_CHANNEL_11, ADC_CHANNEL_VDD_D4)
 * SC95F8x2x,SC95F7x2x,SC95FS52x 
 *                      - selected range(ADC_CHANNEL_0 - ADC_CHANNEL_9, ADC_CHANNEL_VDD_D4)
 * SC95R751
 *                      - selected range(ADC_CHANNEL_0 - ADC_CHANNEL_3, ADC_CHANNEL_8 - ADC_CHANNEL_11, ADC_CHANNEL_13 - ADC_CHANNEL_15, ADC_CHANNEL_VDD_D4) 
 * SC95F7610B
 *                      - selected range(ADC_CHANNEL_0, ADC_CHANNEL_4 - ADC_CHANNEL_6, ADC_CHANNEL_8 - ADC_CHANNEL_15, ADC_CHANNEL_VDD_D4)
 * SC95F7619B
 *                      - selected range(ADC_CHANNEL_0 - ADC_CHANNEL_7, ADC_CHANNEL_12 - ADC_CHANNEL_15, ADC_CHANNEL_VDD_D4)
 * @param  NewState[in]: new state of the ADCx peripheral.
 *                  - DISABLE:Function disable
 *                  - ENABLE:Function enable  
 * @retval None
 */
void ADC_ChannelConfig(ADC_Channel_TypeDef ADC_Channel, FunctionalState NewState)
{
  uint16_t tmpreg;

  /*Configure ADC external sampling channel*/
  if(ADC_Channel < ADC_CHANNEL_VDD_D4)//Internal sampling channels do not need configuration
  {
	/*Obtain the ADCCFG register configuration value through bit-shifting*/
    tmpreg = (0x0001 << ADC_Channel);
	/*Disable ADC sampling channel*/
    if(NewState == DISABLE)
    {
      ADCCFG0 &= (~(uint8_t)tmpreg);
      ADCCFG1 &= (~(uint8_t)(tmpreg >> 8));
    }
	/*Enable ADC sampling channel*/
    else
    {
      ADCCFG0 |= ((uint8_t)tmpreg);
      ADCCFG1 |= ((uint8_t)(tmpreg >> 8));
    }
  }

  /* Set the ADC channel type */
  ADCCON = (ADCCON & 0XE0) | ADC_Channel;
}

/**
 * @brief  Configure ADC IO mode
 * @param  ADC_EAIN_Select[in]:Select the ADC port that needs to be configured.
 * SC95F8x1x,SC95F7x1x,SC95FWxx,SC95F8x3x,SC95F7x3x,SC95F8x6x,SC95F7x6x,SC95F8x1xB,SC95F7x1xB,SC95R602,SC95R605
 *                      - ADC_EAIN_0:Select AIN0.
 *                      - ADC_EAIN_1:Select AIN1.
 *                      - ADC_EAIN_2:Select AIN2.
 *                      - ADC_EAIN_3:Select AIN3.
 *                      - ADC_EAIN_4:Select AIN4.
 *                      - ADC_EAIN_5:Select AIN5.
 *                      - ADC_EAIN_6:Select AIN6.
 *                      - ADC_EAIN_7:Select AIN7.
 *                      - ADC_EAIN_8:Select AIN8.
 *                      - ADC_EAIN_9:Select AIN9.
 *                      - ADC_EAIN_10:Select AIN10.
 *                      - ADC_EAIN_11:Select AIN11.
 *                      - ADC_EAIN_12:Select AIN12.
 *                      - ADC_EAIN_13:Select AIN13.
 *                      - ADC_EAIN_14:Select AIN14.
 *                      - ADC_EAIN_15:Select AIN15.
 * SC95F8x7x,SC95F7x7x,SC95R503,SC95R506
 *                      - selected range(ADC_EAIN_0 - ADC_EAIN_11)
 * SC95F8x2x,SC95F7x2x,SC95FS52x 
 *                      - selected range(ADC_EAIN_0 - ADC_EAIN_9)
 * SC95R751
 *                      - selected range(ADC_EAIN_0 - ADC_EAIN_3, ADC_EAIN_8 - ADC_EAIN_15)
 * SC95F7610B
 *                      - selected range(ADC_EAIN_0, ADC_EAIN_4 - ADC_EAIN_15)
 * SC95F7619B
 *                      - selected range(ADC_EAIN_0 - ADC_EAIN_7, ADC_EAIN_12 - ADC_EAIN_15)
 * @param  NewState[in]:new state of the ADCx peripheral.
 *                  - DISABLE:Function disable
 *                  - ENABLE:Function enable
 * @retval None
 */
void ADC_EAINConfig(uint16_t ADC_EAIN_Select, FunctionalState NewState)
{
  /* DISABLE the channel as the sampling port */
  if(NewState == DISABLE)
  {
    ADCCFG0 &= (~(uint8_t)ADC_EAIN_Select);
    ADCCFG1 &= (~(uint8_t)(ADC_EAIN_Select >> 8));
  }
  /* ENABLE the channel as the sampling port */
  else
  {
    ADCCFG0 |= ((uint8_t)ADC_EAIN_Select);
    ADCCFG1 |= ((uint8_t)(ADC_EAIN_Select >> 8));
  }
}

/**
 * @brief  Returns the last ADCx conversion result data for regular channel.
 * @param  None
 * @retval the result of the latest ADCx conversion
 */
uint16_t ADC_GetConversionValue(void)
{
  return ((ADCVH << 4) + (ADCVL >> 4));
}


/**
 * @brief  Enables or disables the specified ADC peripheral.
 * @param  NewState[in]: new state of the ADCx peripheral.
 *                  - DISABLE:Function disable
 *                  - ENABLE:Function enable  
 * @retval None
 */
void ADC_Cmd(FunctionalState NewState)
{
  if(NewState == DISABLE)
  {
	/* Disable the ADC Counter */
    ADCCON &= 0X7F;
  }
  else
  {
	/* Enable the ADC Counter */
    ADCCON |= 0x80;
  }
}

/**
 * @}
 */
/* End of ADC_Group1.	*/

/** @defgroup ADC_Group2 Conversion management functions
 *  @brief   Conversion management functions
 *
@verbatim
 ===============================================================================
                     ##### ADC Conversion management functions #####
 ===============================================================================
@endverbatim
  * @{
  */

/**
 * @}
 */
/* End of ADC_Group2.	*/

/** @defgroup ADC_Group3 Temperature sensor and PGA management functions
 *  @brief    Temperature sensor  and PGA management functions
 *
@verbatim
 ===============================================================================
                     ##### Temperature sensor and PGA management functions #####
 ===============================================================================
@endverbatim
  * @{
  */

/**
 * @brief  ADC reference voltage selection
 * @param  ADC_Vref[in]:Select reference voltage.
 *                     - ADC_VREF_VDD:Select VDD as the reference voltage.
 *                     - ADC_VREF_1_024V:Select 1.024V as the reference voltage.
 *                     - ADC_VREF_2_048V:Select 2.048V as the reference voltage.
 *                     - ADC_VREF_2_4V:Select 2.4V as the reference voltage.
 * @retval None
 */
void ADC_VrefConfig(ADC_Vref_TypeDef ADC_Vref)
{
  OPINX = 0xC2;

  if(ADC_Vref == ADC_VREF_2_048V)
  {
    OPREG &= 0x3f;
	/* Select the internal reference voltage of 2.048V */
    OPREG |= 0x40; 
  }

  if(ADC_Vref == ADC_VREF_1_024V)
  {
    OPREG &= 0x3f;
	/* Select the internal reference voltage of 1.024V */
    OPREG |= 0x80; 
  }

  if (ADC_Vref == ADC_VREF_2_4V)
  {
      OPREG &= 0x3f;
      /* Select the internal reference voltage of 2.4V */
      OPREG |= 0xC0;
  }

  if(ADC_Vref == ADC_VREF_VDD)
  {
	/* Select the reference voltage VDD */
    OPREG &= 0x3f; 
  }
}

/**
 * @brief  Obtain the average value of ADC conversion.
 * @Note   During the process of obtaining the average value of the conversion, the ADC interrupts will be disabled  
 * @param  ADC_SamplesNum_TypeDef:ADC_SamplesNum
 *                  - ADC_SamplesNum_FourTimes:The number of samplings is 4 times
 *                  - ADC_SamplesNum_SixTimes:The number of samplings is 6 times  
 *                  - ADC_SamplesNum_EightTimes:The number of samplings is 8 times 
 *                  - ADC_SamplesNum_TenTimes:The number of samplings is 10 times
 * @retval The average value of multiple ADC samples.
 */
#include "sc95f_mdu.h"
uint16_t ADC_GetConversionAverageValue(ADC_SamplesNum_TypeDef ADC_SamplesNum)
{
  uint8_t tmpCnt;
  uint16_t tmpValueSum = 0, tmpValue;
  uint16_t tmpValue_Max = 0, tmpValue_Min = 0xFFFF;
  bit tmpStaus = EADC;
  EADC = 0;

  for(tmpCnt = 0; tmpCnt < ADC_SamplesNum; tmpCnt ++)
  {
		/* Start an ADC conversion */
    ADC_StartConversion();			
		/* Wait for ADC conversion to complete */
    while(!ADC_GetFlagStatus());			
		/* Clear the ADC conversion flag */
    ADC_ClearFlag();			
		/* Get the single conversion value */
    tmpValue = ADC_GetConversionValue();			

    /* Obtain the maximum value from multiple conversion values */
    if(tmpValue > tmpValue_Max)
      tmpValue_Max = tmpValue;
    /* Obtain the minimum value from multiple conversion values */
    if(tmpValue < tmpValue_Min)
      tmpValue_Min = tmpValue;
		/* Accumulate the sum of multiple conversion values */
    tmpValueSum += tmpValue;
  }

  /* Calculate the average using the hardware multiplier and divider */
  {
    OPERCON |= 0X40;
    /* The dividend is a 16-bit data */
    tmpValueSum -= (tmpValue_Max + tmpValue_Min);
    EXA0 = tmpValueSum;
    EXA1 = tmpValueSum >> 8;
		/* The divisor is an 8-bit data. */
    EXBL = ADC_SamplesNum - 2;			
		/* Start the division calculation. */
    OPERCON |= 0x80;				
		/* Wait for the calculation to complete */
    while(OPERCON & 0x80);			

    /* Obtain the quotient */
    tmpValue = (uint16_t)EXA0 & 0x00FF;
    tmpValue |= (uint16_t)EXA1 << 8;
  }
	/* Restore EADC */
  EADC = tmpStaus;			
	/* Return the average value. */
  return tmpValue;			
}

/**
 * @}
 */
/* End of ADC_Group3.	*/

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