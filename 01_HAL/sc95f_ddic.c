/*
 ******************************************************************************
 * @file    sc95f_ddic.c
 * @author  SOC AE Team
 * @version V1.1.0
 * @date    2026-2-28
 * @brief   DDIC function module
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
#include "sc95f_ddic.h"

/** @addtogroup sc92f_StdPeriph_Driver
 * @{
 */

/** @defgroup DDIC
 * @brief DDIC driver modules
 * @{
 */

/** @defgroup DDIC_Functions
 * @{
 */

#if defined(SC95F8x1x) || defined(SC95F7x1x) || defined(SC95F8x3x) || defined(SC95F7x3x) || defined (SC95F8x6x) || defined (SC95F7x6x)\
		|| defined (SC95F8x1xB) || defined (SC95F7x1xB) || defined (SC95R751) || defined (SC95F7610B) || defined (SC95R602)  || defined (SC95R605)

#if defined(SC95F8x1x) || defined(SC95F7x1x)
uint8_t xdata LCDRAM[30] _at_ 0x1000;
#elif defined (SC95F8x3x) || defined(SC95F7x3x) || defined (SC95F8x6x) || defined (SC95F7x6x)  || defined (SC95F8x1xB) || defined (SC95F7x1xB)\
			|| defined (SC95R751)	|| defined (SC95F7610B) || defined (SC95R602) || defined (SC95R605)
uint8_t xdata LCDRAM[30] _at_ 0x2000;
#endif

/** @defgroup DDIC_Group1 Initialization and Configuration functions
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
 * @brief  DeInitializes the DDIC peripheral
 * @retval None
 */
void DDIC_DeInit(void)
{
  DDRCON = 0X00;
  P0VO = 0X00;
  P1VO = 0X00;
  P2VO = 0X00;
  P3VO = 0X00;
  OTCON &= 0XF0;
}

/**
 * @brief  Initializes the peripheral DDIC register according to the parameters.
 * @param  DDIC_DutyCycle_TypeDef[in]: Set DDIC duty cycle configuration.
 *                     - DDIC_DUTYCYCLE_D8:1/8 duty cycle
 *                     - DDIC_DUTYCYCLE_D6:1/6 duty cycle
 *                     - DDIC_DUTYCYCLE_D5:1/5 duty cycle
 *                     - DDIC_DUTYCYCLE_D4:1/4 duty cycle
 * @param  P1OutputPin[in]: Set pin P1 as the LCD voltage output port.
 * @param  P2OutputPin[in]: Set pin P2 as the LCD voltage output port.
 * @param  P3OutputPin[in]: Set pin P3 as the LCD voltage output port.When the model is SC92L853x or SC92L753x, it actually corresponds to setting the P5 port.
 * @retval None
 */
void DDIC_Init(DDIC_DutyCycle_TypeDef DDIC_DutyCylce, uint8_t P0OutputPin, uint8_t P1OutputPin,
               uint8_t P2OutputPin, uint8_t P3OutputPin)
{
  DDRCON = DDRCON & 0XCF | DDIC_DutyCylce;
  P0VO = P0OutputPin;
  P1VO = P1OutputPin;
  P2VO = P2OutputPin;
  P3VO = P3OutputPin;
}

/**
 * @brief  Set DDIC to LED driving mode.
 * @param  None
 * @retval None
 */
void DDIC_LEDConfig(void)
{
  DDRCON |= 0X40;
}

/**
 * @brief  Initializes the peripheral DDIC register according to the parameters.
 * @param  LCDVoltage[in]: LCD voltage regulation.
 * @param  DDIC_ResSel[in]:Set pin P1 as the LCD voltage output port.
 *                     - DDIC_ResSel_100K:Set the internal voltage divider resistor to 100k.
 *                     - DDIC_ResSel_200K:Set the internal voltage divider resistor to 200k.
 *                     - DDIC_ResSel_400K:Set the internal voltage divider resistor to 400k.
 *                     - DDIC_ResSel_800K:Set the internal voltage divider resistor to 800k.
 * @param  DDIC_BiasVoltage[in]:Set the LCD display driver bias voltage.
 *                     - DDIC_BIAS_D3:The LCD bias voltage is 1/3.
 *                     - DDIC_BIAS_D4:The LCD bias voltage is 1/4.
 * @retval None
 */
void DDIC_LCDConfig(uint8_t LCDVoltage, DDIC_ResSel_Typedef DDIC_ResSel,
                    DDIC_BiasVoltage_Typedef DDIC_BiasVoltage)
{
  DDRCON = DDRCON & 0XB0 | LCDVoltage;
  OTCON = OTCON & 0XF2 | DDIC_ResSel | DDIC_BiasVoltage;
}

/**
 * @brief  Select DDIC display driver mode.
 * @param  DDIC_DMOD_TypeDef[in]: Select Display Mode.
 *                     - DMOD_LCD:Select Normal mode.
 *                     - DMOD_LED:Select LED forward and reverse drive mode.
 * @retval None
 */
void DDIC_DMOD_Selcet(DDIC_DMOD_TypeDef DDIC_DMOD)
{
  if (DDIC_DMOD == DMOD_LED)
  {
    DDRCON |= 0X40;
  }
  else
  {
    DDRCON &= 0XBF;
  }
}

/**
 * @brief  Selection of segment and common multiplexing pins for LED at 1/4 duty cycle.
 * @param  DDIC_OutputPin_TypeDef[in]: Select segment and common multiplexing pins.
 *                     - SEG0_27COM4_7:S0-S27 are segments, C4-C7 are common.
 *                     - SEG4_27COM0_3:S4-S27 are segments, C0-C3 are common.
 * @retval None
 */
void DDIC_OutputPinOfDutycycleD4(DDIC_OutputPin_TypeDef DDIC_OutputPin)
{
  if (DDIC_OutputPin == SEG4_27COM0_3)
  {
    OTCON |= 0X02;
  }
  else
  {
    OTCON &= 0Xfd;
  }
}

/**
 * @brief  Enable or disable DDIC peripheral.
 * @param  FunctionalState[in]: new state of the DDIC peripheral.
 *                  - DISABLE:Function disable
 *                  - ENABLE:Function enable  
 * @retval None
 */
void DDIC_Cmd(FunctionalState NewState)
{
  if (NewState == DISABLE)
  {
    DDRCON &= 0X7F;
  }
  else
  {
    DDRCON |= 0x80;
  }
}

/**
 * @brief  Selection of segment and common multiplexing pins for LED at 1/4 duty cycle.
 * @param  [in]: Select segment pins.
 * SC95R751 
 *                     - selected range(DDIC_SEG0 - DDIC_SEG11, DDIC_SEG16 - DDIC_SEG19, DDIC_SEG26 - 27)
 * SC95F7610B
 *                     - selected range(DDIC_SEG0 - DDIC_SEG8, DDIC_SEG12 - DDIC_SEG14, DDIC_SEG26 - 27)
 * else
 *                     - DDIC_SEG0:select SEG0.
 *                     - DDIC_SEG1:select SEG1.
 *                     - DDIC_SEG2:select SEG2.
 *                     - DDIC_SEG3:select SEG3.
 *                     - DDIC_SEG4:select SEG4.
 *                     - DDIC_SEG5:select SEG5.
 *                     - DDIC_SEG6:select SEG6.
 *                     - DDIC_SEG7:select SEG7.
 *                     - DDIC_SEG8:select SEG8.
 *                     - DDIC_SEG9:select SEG9.
 *                     - DDIC_SEG10:select SEG10.
 *                     - DDIC_SEG11:select SEG11.
 *                     - DDIC_SEG12:select SEG12.
 *                     - DDIC_SEG13:select SEG13.
 *                     - DDIC_SEG14:select SEG14.
 *                     - DDIC_SEG15:select SEG15.
 *                     - DDIC_SEG16:select SEG16.
 *                     - DDIC_SEG17:select SEG17.
 *                     - DDIC_SEG18:select SEG18.
 *                     - DDIC_SEG19:select SEG19.
 *                     - DDIC_SEG20:select SEG20.
 *                     - DDIC_SEG21:select SEG21.
 *                     - DDIC_SEG22:select SEG22.
 *                     - DDIC_SEG23:select SEG23.
 *                     - DDIC_SEG24:select SEG24.
 *                     - DDIC_SEG25:select SEG25.
 *                     - DDIC_SEG26:select SEG26.
 *                     - DDIC_SEG27:select SEG27.
 * @param  DDIC_Control_COM_TypeDef[in]: Select common pins.
 * @param  DDIC_Control_Status[in]: The status of the control bit corresponding to DDIC.
 *                     - DDIC_Control_ON:Enable.
 *                     - DDIC_Control_OFF:Disable.
 * @retval None
 */
void DDIC_Control(DDIC_Control_SEG_TypeDef DDIC_Seg, DDIC_Control_COM_TypeDef DDIC_Com,
                  DDIC_Control_Status DDIC_Contr)
{
  if (DDIC_Contr)
  {
    LCDRAM[DDIC_Seg] |= DDIC_Com;
  }
  else
  {
    LCDRAM[DDIC_Seg] &= (~DDIC_Com);
  }
}

#endif
/**
 * @}
 */
/* End of DDIC_Group1.	*/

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
