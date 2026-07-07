/**
 ******************************************************************************
 * @file    sc95f_pwm.c
 * @author  SOC AE Team
 * @version V1.1.0
 * @date    2026-2-28
 * @brief   PWM function module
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
#include "sc95f_pwm.h"
//PWM2/3/4 shares registers with TIM2/3/4.
#include "sc95f_timer2.h"
#include "sc95f_timer3.h"
#include "sc95f_timer4.h"
/** @addtogroup sc95f_StdPeriph_Driver
 * @{
 */
 
/** @defgroup PWM
 * @brief PWM driver modules
 * @{
 */

/** @defgroup PWM_Functions
 * @{
 */
#if defined(SC95F8x1x) || defined(SC95F7x1x)
///PWM Duty Cycle Adjustment Register
uint16_t xdata PWMREG[8] _at_ 0x1040;             
///PWM Duty Cycle Adjustment Register Buffer Array
uint16_t pwm_tmpreg[8] = {0, 0, 0, 0, 0, 0, 0, 0}; 

/** @defgroup PWM_Group1 Initialization and Configuration functions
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
 * @brief  DeInitializes the PWM peripheral
 * @param  None
 * @retval None
 */
void PWM_DeInit(void)
{
  static uint8_t i;
  PWMCON = 0X00;
  PWMCFG = 0;
  PWMCON = 0;
  PWMFLT = 0X00;
  PWMDFR = 0X00;
  IE1 &= 0XFD;
  IP1 &= 0XFD;

  for(i = 0; i < 8; i++)
  {
    PWMREG[i] = 0;
  }
}

/**
 * @brief  Initialize the PWM peripheral registers.
 * @param  PWM_PresSel[in]:Prescaler Selection.
 *          - PWM_PRESSEL_FHRC_D1:PWM prescaler set to Fhrc/1
 *          - PWM_PRESSEL_FHRC_D2:PWM prescaler set to Fhrc/2.
 *          - PWM_PRESSEL_FHRC_D4:PWM prescaler set to Fhrc/4.
 *          - PWM_PRESSEL_FHRC_D8:PWM prescaler set to Fhrc/8.
 * @param  PWM_Period:PWM Period Configuration.
 * @retval None
 */ 
void PWM_Init(PWM_PresSel_TypeDef PWM_PresSel, uint16_t PWM_Period)
{
  PWM_Period -= 1;
  /* Prescaler */
  PWMCFG = (PWMCFG & 0XCF) | PWM_PresSel;
  /* Top 4 bits of the period */	
  PWMCFG = (PWMCFG & 0XF0) | (uint8_t)(PWM_Period / 256);
  /* Bottom 8 bits of the period */	
  PWMCON = (uint8_t)(PWM_Period & 0X00FF);  
}

/**
 * @brief  PWM Output Enable/Disable Configuration Function
 * @param  PWM_OutputPin[in]:where x can be to select the PWMx peripheral.
 * SC95F8x1x,SC95F7x1x
 *          - PWM40:Select PWM40
 *          - PWM41:Select PWM41
 *          - PWM42:Select PWM42
 *          - PWM43:Select PWM43
 *          - PWM50:Select PWM50
 *          - PWM51:Select PWM51
 *          - PWM52:Select PWM52
 *          - PWM53:Select PWM53
 * @param  PWM_OutputState[in]:PWM Output Status Configuration.
 *          - PWM_OUTPUTSTATE_DISABLE:The pin is used as a GPIO.
 *          - PWM_OUTPUTSTATE_ENABLE:The pin is used as a PWM.
 * @retval None
 */
void PWM_OutputStateConfig(uint8_t PWM_OutputPin, PWM_OutputState_TypeDef PWM_OutputState)
{
  uint8_t i;

  for(i = 0; i < 8; i++)
  {
    if(PWM_OutputPin & (0x01 << i))
    {
      if(PWM_OutputState == PWM_OUTPUTSTATE_DISABLE)
      {
        pwm_tmpreg[i] &= 0X7FFF;
      }
      else
      {
        pwm_tmpreg[i] |= 0X8000;
      }

      PWMREG[i] = pwm_tmpreg[i];
    }
  }
}

/**
 * @brief  PWMx Positive/Negative Output Configuration Function.
 * @param  PWM_OutputPin[in]:where x can be to select the PWMx peripheral.
 * SC95F8x1x,SC95F7x1x
 *          - PWM40:Select PWM40
 *          - PWM41:Select PWM41
 *          - PWM42:Select PWM42
 *          - PWM43:Select PWM43
 *          - PWM50:Select PWM50
 *          - PWM51:Select PWM51
 *          - PWM52:Select PWM52
 *          - PWM53:Select PWM53
 * @param  PWM_Polarity[in]:Configure PWM Output Status.
 *          - PWM_POLARITY_NON_INVERT:PWM Output Does Not Invert.
 *          - PWM_POLARITY_INVERT:PWM Output Inverts.
 * @retval None
 */ 
void PWM_PolarityConfig(uint8_t PWM_OutputPin, PWM_Polarity_TypeDef PWM_Polarity)
{
  uint8_t i;

  for(i = 0; i < 8; i++)
  {
    if(PWM_OutputPin & (0x01 << i))
    {
      if(PWM_Polarity == PWM_POLARITY_NON_INVERT)
      {
        pwm_tmpreg[i] &= 0XBFFF;
      }
      else
      {
        pwm_tmpreg[i] |= 0X4000;
      }

      PWMREG[i] = pwm_tmpreg[i];
    }
  }
}

/**
 * @brief  PWMx Independent Operation Mode Configuration Function.
 * @param  PWM_OutputPin[in]:where x can be to select the PWMx peripheral.
 * SC95F8x1x,SC95F7x1x
 *          - PWM40:Select PWM40
 *          - PWM41:Select PWM41
 *          - PWM42:Select PWM42
 *          - PWM43:Select PWM43
 *          - PWM50:Select PWM50
 *          - PWM51:Select PWM51
 *          - PWM52:Select PWM52
 *          - PWM53:Select PWM53
 * @param  PWM_DutyCycle[in]:PWM Duty Cycle Configuration.
 * @retval None
 */ 
void PWM_IndependentModeConfig(PWM_OutputPin_TypeDef PWM_OutputPin, uint16_t PWM_DutyCycle)
{
  uint8_t i;

  for(i = 0; i < 8; i++)
  {
    if(PWM_OutputPin & (0x01 << i))
    {
      pwm_tmpreg[i] = pwm_tmpreg[i] & 0XF000 | PWM_DutyCycle;
      PWMREG[i] = pwm_tmpreg[i];
    }
  }
}
/**
 * @brief  PWMxPWMy Complementary Operation Mode Configuration Function.
 * @param  PWM_ComplementaryOutputPin[in]:PWMxPWMy Complementary Channel Selection.
 *          - PWM40PWM41:PWMxPWMy Complementary Channel Selection:PWM40、PWM41
 *          - PWM42PWM43:PWMxPWMy Complementary Channel Selection:PWM42、PWM43
 *          - PWM50PWM51:PWMxPWMy Complementary Channel Selection:PWM50、PWM51
 *          - PWM52PWM53:PWMxPWMy Complementary Channel Selection:PWM52、PWM53
 * @param  PWM_DutyCycle[in]: PWM Duty Cycle Configuration.
 * @retval None
 */
void PWM_ComplementaryModeConfig(PWM_ComplementaryOutputPin_TypeDef PWM_ComplementaryOutputPin,
                                 uint16_t PWM_DutyCycle)
{
  PWMCON = 0X08;


  switch(PWM_ComplementaryOutputPin)
  {
    case PWM40PWM41:
      PWMREG[PWM40PWM41] = (PWMREG[PWM40PWM41] & 0XC000) | PWM_DutyCycle;
      break;

    case PWM42PWM43:
      PWMREG[PWM42PWM43] = (PWMREG[PWM42PWM43] & 0XC000) | PWM_DutyCycle;
      break;

    case PWM50PWM51:
      PWMREG[PWM50PWM51] = (PWMREG[PWM50PWM51] & 0XC000) | PWM_DutyCycle;
      break;

    case PWM52PWM53:
      PWMREG[PWM52PWM53] = (PWMREG[PWM52PWM53] & 0XC000) | PWM_DutyCycle;
      break;

    default:
      break;
  }
}

/**
 * @brief  Complementary PWM Dead-Time Configuration Function in PWM Operation Mode.
 * @param  PWM_RisingDeadTime[in]:PWM_RisingDeadTime:PWM Dead-Time Rise Time Configuration 00-FF.
 * @param  PWM_RisingDeadTime[in]: PWM_FallingDeadTime:PWM Dead-Time Fall Time Configuration 00-FF.
 * @retval None
 */ 
void PWM_DeadTimeConfig(uint8_t PWM_RisingDeadTime, uint8_t PWM_FallingDeadTime)
{
  PWMDFR = (PWM_RisingDeadTime | (PWM_FallingDeadTime << 4));
}

/**
 * @brief  Enables or disables the specified PWM peripheral.
 * @param  NewState[in]:new state of the PWMx peripheral.
 *                  - DISABLE:Function disable
 *                  - ENABLE:Function enable
 * @retval None
 */ 
void PWM_Cmd(FunctionalState NewState)
{
  if(NewState != DISABLE)
  {
    PWMCFG |= 0X80;
  }
  else
  {
    PWMCFG &= 0X7F;
  }
}

/**
 * @brief  Enables or disables the specified PWM interrupts.
 * @param  NewState[in]:new state of the PWM interrupts.
 *          - DISABLE:Function disable
 *          - ENABLE:Function enable
 * @param  Priority[in]: Interrupt Priority Selection.
 *          - LOW:LOW
 *          - HIGH:HIGH
 * @retval None
 */
void PWM_ITConfig(FunctionalState NewState, PriorityStatus Priority)
{
  if(NewState != DISABLE)
  {
    IE1 |= 0X02;
  }
  else
  {
    IE1 &= 0XFD;
  }

  if(Priority == LOW)
  {
    IP1 &= ~0X02;
  }
  else
  {
    IP1 |= 0X02;
  }
}

/**
 * @brief  Checks whether the specified PWM flag is set or not.
 * @param  None
 * @retval PWM Interrupt Flag Status.
 *              - RESET
 *              - SET
 */
FlagStatus PWM_GetFlagStatus(void)
{
  return (bool)(PWMCFG & 0X40);
}

/**
 * @brief  Clear PWM Interrupt Flag Status.
 * @param  None
 * @retval None
 */
void PWM_ClearFlag(void)
{
  PWMCFG &= 0XBF;
}

/**
 * @brief  Obtain the Status of PWM Fault Detection Flag.
 * @param  None
 * @retval PWM Fault Detection Flag Status.
 *              - RESET
 *              - SET
 */
FlagStatus PWM_GetFaultDetectionFlagStatus(void)
{
  return (bool)(PWMFLT & 0X40);
}

/**
 * @brief  Clear the Status of PWM0 Fault Detection Flag.   
 * @Note   In the latching mode, this flag can be software-cleared.
 * @param  None
 * @retval None
 */ 
void PWM_ClearFaultDetectionFlag(void)
{
  PWMFLT &= 0XBF;
}

/**
 * @brief  Enable/Disable PWM0 Fault Detection Feature
 * @param  NewState[in]: Select Enable/Disable for Interrupt
 *          - DISABLE
 *          - ENABLE
 * @retval None
 */ 
void PWM_FaultDetectionConfig(FunctionalState NewState)
{
  if(NewState != DISABLE)
  {
    PWMFLT |= 0X80;
  }
  else
  {
    PWMFLT &= 0X7F;
  }
}

/**
 * @brief  Set PWM Fault Detection Mode
 * @param  FaultDetectionMode[in]: Fault Detection Function Mode Setting: Immediate Mode/Latching Mode
 *          - PWM_Latch_Mode:PWM Fault Detection Mode: Latch Mode
 *          - PWM_Immediate_Mode:PWM Fault Detection Mode: Immediate Mode
 * @param  FaultDetectionVoltageSelect[in]: Fault Detection Level Selection
 *          - PWM_FaultDetectionVoltage_Low:PWM Fault Detection Low-Level Selection
 *          - PWM_FaultDetectionVoltage_high:PWM Fault Detection High-Level Selection
 * @param  FaultDetectionWaveFilteringTime[in]: Fault Detection Input Signal Filtering Time Selection
 *          - PWM_WaveFilteringTime_0us:PWM Fault Detection Input Signal Filtering Time:0us
 *          - PWM_WaveFilteringTime_1us:PWM Fault Detection Input Signal Filtering Time:1us
 *          - PWM_WaveFilteringTime_4us:PWM Fault Detection Input Signal Filtering Time:4us
 *          - PWM_WaveFilteringTime_16us:PWM Fault Detection Input Signal Filtering Time:16us
 * @retval None
 */ 
void PWM_FaultDetectionModeConfig(PWM_FaultDetectionMode_TypeDef FaultDetectionMode,
                                  PWM_FaultDetectionVoltageSelect_TypeDef FaultDetectionVoltageSelect,
                                  PWM_FaultDetectionWaveFilteringTime_TypeDef FaultDetectionWaveFilteringTime)
{
  PWMFLT = (PWMFLT & 0XC0) | FaultDetectionMode | FaultDetectionVoltageSelect |
           FaultDetectionWaveFilteringTime;
}

/**
 * @brief  Select PWM Alignment Mode
 * @param  PWM_Aligned_Mode[in]:Select Alignment Mode
 *          - PWM_Edge_Aligned_Mode:PWM Edge-Aligned Mode
 *          - PWM_Center_Alignment_Mode:PWM Center-Aligned Mode
 * @retval None
 */ 
void PWM_Aligned_Mode_Select(PWM_Aligned_Mode_TypeDef PWM_Aligned_Mode)
{
  if(PWM_Aligned_Mode == PWM_Edge_Aligned_Mode)
  {
    PWMCON &= 0XFB;
  }
  else if(PWM_Aligned_Mode == PWM_Center_Alignment_Mode)
  {
    PWMCON |= 0X04;
  }
}

/**
 * @brief  Adjust PWM Independent Mode Duty Cycle
 * @param  PWM_OutputPin[in]:where x can be to select the PWMx peripheral.
 * SC95F8x1x,SC95F7x1x
 *          - PWM40:Select PWM40
 *          - PWM41:Select PWM41
 *          - PWM42:Select PWM42
 *          - PWM43:Select PWM43
 *          - PWM50:Select PWM50
 *          - PWM51:Select PWM51
 *          - PWM52:Select PWM52
 *          - PWM53:Select PWM53
 * @param  Change_Direction[in]:PWM Direction Modification
 *          - PWM_DutyChange_Up:Increase PWM Duty Cycle
 *          - PWM_DutyChange_Dowm:Decrease PWM Duty Cycle
 * @param  DutyIncremental[in]: Modification Increment
 * @retval Return to Successful Modification Status Bit
 *          - ERROR
 *          - SUCCESS
 */
ErrorStatus PWM_IndependentMode_DutyChange(PWM_OutputPin_TypeDef PWM_OutputPin,
    PWM_DutyChange_TypeDef Change_Direction, uint16_t DutyIncremental)
{
  uint8_t i;
  uint8_t tmpRegValue;

  for(i = 0; i < 8; i++)
  {
    if(PWM_OutputPin & (0x01 << i))
    {
      tmpRegValue = pwm_tmpreg[i] & 0X0FFF;
      if(Change_Direction == PWM_DutyChange_Up)
      {
		/* Duty Cycle Increase */
        tmpRegValue += DutyIncremental;			
      }
      else
      { 
		/* Duty Cycle Decrease */
        tmpRegValue -= DutyIncremental;				
      }

      /* PWM Duty Cycle Exceeds 12-bit */
      if(pwm_tmpreg[0] >> 12)
        return ERROR;

	  /* Duty Cycle Register Assignment */
      PWMREG[i] = (pwm_tmpreg[i] & 0xF000) | tmpRegValue;
    }
  }
  return SUCCESS;
}

/**
 * @brief  PWM Complementary Mode Duty Cycle Modification
 * @param  PWM_ComplementaryOutputPin[in]:PWMxPWMy Complementary Channel Selection.
 * SC95F8x1x,SC95F7x1x
 *          - PWM40PWM41:PWMxPWMy Complementary Channel Selection:PWM40、PWM41
 *          - PWM42PWM43:PWMxPWMy Complementary Channel Selection:PWM42、PWM43
 *          - PWM50PWM51:PWMxPWMy Complementary Channel Selection:PWM50、PWM51
 *          - PWM52PWM53:PWMxPWMy Complementary Channel Selection:PWM52、PWM53
 * @param  Change_Direction[in]:PWM Direction Modification
 *          - PWM_DutyChange_Up:Increase PWM Duty Cycle
 *          - PWM_DutyChange_Dowm:Decrease PWM Duty Cycle
 * @param  DutyIncremental[in]: Modification Increment
 * @retval Return to Successful Modification Status Bit
 *          - ERROR
 *          - SUCCESS
 */
ErrorStatus PWM_ComplementaryMode_DutyChange(PWM_ComplementaryOutputPin_TypeDef PWM_ComplementaryOutputPin,
    PWM_DutyChange_TypeDef Change_Direction, uint16_t DutyIncremental)
{
  uint8_t i;
  uint8_t tmpRegValue;
  uint16_t tmpPolarity = PWMCON + ((PWMCFG & 0x0F) << 8);

  for(i = 0; i < 8; i = 1 + 2)
  {
    if(PWM_ComplementaryOutputPin & (0x01 << i))
    {
      tmpRegValue = pwm_tmpreg[i] & 0X0FFF;
      if(Change_Direction == PWM_DutyChange_Up)
      {
		/* Duty Cycle Increase */
        tmpRegValue += DutyIncremental;	
      }
      else
      {
		/* Duty Cycle Decrease */
        tmpRegValue -= DutyIncremental;	
      }

      /* PWM Duty Cycle Exceeds 12-bit Limit */
      if(pwm_tmpreg[0] > tmpPolarity)
        return ERROR;

	  /* Duty Cycle Register Assignment */
      PWMREG[i] = (pwm_tmpreg[i] & 0xF000) | tmpRegValue;
    }
  }
  return SUCCESS;
}
#endif

#if defined(SC95F8x2x) || defined(SC95F7x2x) || defined(SC95FS52x)
unsigned int xdata PDT[8] _at_ 0x1040;

/**
 * @brief  DeInitializes the PWM peripheral 
 * @param  None
 * @retval None
 */
void PWM_DeInit(void)
{
  PWMCFG = 0X00;
  PWMCON0 = 0X00;
  PWMCON1 = 0X00;
  PWMPDL = 0X00;
  PWMPDH = 0X00;
  PWMFLT = 0X00;
  PWMDFR = 0X00;

  IE1 &= ~0X02;
  IP1 &= ~0X02;
}

/**
 * @brief  Initialize the PWM peripheral registers.
 * @param  PWM_PresSel[in]:Prescaler Selection.
 *          - PWM_PRESSEL_FHRC_D1:Select PWM prescaler set to Fhrc/1
 *          - PWM_PRESSEL_FHRC_D2:Select PWM prescaler set to Fhrc/2.
 *          - PWM_PRESSEL_FHRC_D4:Select PWM prescaler set to Fhrc/4.
 *          - PWM_PRESSEL_FHRC_D8:Select PWM prescaler set to Fhrc/8.
 * @param  PWM_Period:PWM Period Configuration.
 * @retval None
 */ 
void PWM_Init(PWM_PresSel_TypeDef PWM_PresSel, uint16_t PWM_Period)
{
  PWM_Period -= 1;
  PWMCON0 &= 0XCF;
  /* Prescaler */
  PWMCON0 |= PWM_PresSel;
  /* Bottom 8 bits of the period */
  PWMPDL = PWM_Period;       
  /* Top 8 bits of the period */	
  PWMPDH = PWM_Period / 256; 
}

/**
 * @brief  PWM Output Enable/Disable Configuration Function
 * @param  PWM_OutputPin[in]:where x can be to select the PWMx peripheral.
 * SC95F8x2x,SC95F7x2x,SC95FS52x
 *          - PWM0:Select PWM0
 *          - PWM1:Select PWM1
 *          - PWM2:Select PWM2
 *          - PWM3:Select PWM3
 *          - PWM4:Select PWM4
 *          - PWM5:Select PWM5
 *          - PWM6:Select PWM6
 *          - PWM7:Select PWM7
 * @param  PWM_OutputState[in]:PWM Output Status Configuration.
 *          - PWM_OUTPUTSTATE_DISABLE:The pin is used as a GPIO.
 *          - PWM_OUTPUTSTATE_ENABLE:The pin is used as a PWM.
 * @retval None
 */
void PWM_OutputStateConfig(uint8_t PWM_OutputPin, PWM_OutputState_TypeDef PWM_OutputState)
{
  if(PWM_OutputState == PWM_OUTPUTSTATE_ENABLE)
  {
    PWMCON1 |= PWM_OutputPin;
  }
  else
  {
    PWMCON1 &= (~PWM_OutputPin);
  }
}

/**
 * @brief  PWMx Positive/Negative Output Configuration Function.
 * @param  PWM_OutputPin[in]:where x can be to select the PWMx peripheral.
 * SC95F8x2x,SC95F7x2x,SC95FS52x
 *          - PWM0:Select PWM40
 *          - PWM1:Select PWM1
 *          - PWM2:Select PWM2
 *          - PWM3:Select PWM3
 *          - PWM4:Select PWM4
 *          - PWM5:Select PWM5
 *          - PWM6:Select PWM6
 *          - PWM7:Select PWM7
 * @param  PWM_Polarity[in]:Configure PWM Output Status.
 *          - PWM_POLARITY_NON_INVERT:PWM Output Does Not Invert.
 *          - PWM_POLARITY_INVERT:PWM Output Inverts.
 * @retval None
 */
void PWM_PolarityConfig(uint8_t PWM_OutputPin, PWM_Polarity_TypeDef PWM_Polarity)
{
  if(PWM_Polarity == PWM_POLARITY_INVERT)
  {
    PWMCFG |= PWM_OutputPin;
  }
  else
  {
    PWMCFG &= (~PWM_OutputPin);
  }
}

/**
 * @brief  PWMx Independent Operation Mode Configuration Function.
 * @param  PWM_OutputPin[in]:where x can be to select the PWMx peripheral.
 * SC95F8x2x,SC95F7x2x,SC95FS52x
 *          - PWM0:Select PWM40
 *          - PWM1:Select PWM1
 *          - PWM2:Select PWM2
 *          - PWM3:Select PWM3
 *          - PWM4:Select PWM4
 *          - PWM5:Select PWM5
 *          - PWM6:Select PWM6
 *          - PWM7:Select PWM7
 * @param  PWM_DutyCycle[in]:PWM Duty Cycle Configuration.
 * @retval None
 */
void PWM_IndependentModeConfig(PWM_OutputPin_TypeDef PWM_OutputPin, uint16_t PWM_DutyCycle)
{
  /* Set PWM to Independent Mode */  
  PWMCON0 &= 0XFD; 
  /* Set Duty Cycle */
  switch(PWM_OutputPin) 
  {
    case PWM0:
      PDT[0] = PWM_DutyCycle;
      break;

    case PWM1:
      PDT[1] = PWM_DutyCycle;
      break;

    case PWM2:
      PDT[2] = PWM_DutyCycle;
      break;

    case PWM3:
      PDT[3] = PWM_DutyCycle;
      break;

    case PWM4:
      PDT[4] = PWM_DutyCycle;
      break;

    case PWM5:
      PDT[5] = PWM_DutyCycle;
      break;

    case PWM6:
      PDT[6] = PWM_DutyCycle;
      break;

    case PWM7:
      PDT[7] = PWM_DutyCycle;
      break;

    default:
      break;
  }
}

/**
 * @brief  PWMxPWMy Complementary Operation Mode Configuration Function.
 * @param  PWM_ComplementaryOutputPin[in]:PWMxPWMy Complementary Channel Selection.
 * SC95F8x2x,SC95F7x2x,SC95FS52x
 *          - PWM0PWM1:PWMxPWMy Complementary Channel Selection:PWM0、PWM1
 *          - PWM2PWM3:PWMxPWMy Complementary Channel Selection:PWM2、PWM3
 *          - PWM4PWM5:PWMxPWMy Complementary Channel Selection:PWM5、PWM5
 *          - PWM6PWM7:PWMxPWMy Complementary Channel Selection:PWM6、PWM7
 * @param  PWM_DutyCycle[in]: PWM Duty Cycle Configuration.
 * @retval None
 */
void PWM_ComplementaryModeConfig(PWM_ComplementaryOutputPin_TypeDef PWM_ComplementaryOutputPin,
                                 uint16_t PWM_DutyCycle)
{
  /* Set PWM to Complementary Mode */
  PWMCON0 |= 0X02;

  switch(PWM_ComplementaryOutputPin)
  {
    case PWM0PWM1:
      PDT[0] = PWM_DutyCycle;
      break;

    case PWM2PWM3:
      PDT[2] = PWM_DutyCycle;
      break;

    case PWM4PWM5:
      PDT[4] = PWM_DutyCycle;
      break;

    case PWM6PWM7:
      PDT[6] = PWM_DutyCycle;
      break;

    default:
      break;
  }
}

/**
 * @brief  Complementary PWM Dead-Time Configuration Function in PWM Operation Mode.
 * @param  PWM_RisingDeadTime[in]:PWM_RisingDeadTime:PWM Dead-Time Rise Time Configuration 00-FF.
 * @param  PWM_RisingDeadTime[in]: PWM_FallingDeadTime:PWM Dead-Time Fall Time Configuration 00-FF.
 * @retval None
 */ 
void PWM_DeadTimeConfig(uint8_t PWM_RisingDeadTime, uint8_t PWM_fallingDeadTime)
{
  PWMDFR = (PWM_RisingDeadTime | (PWM_fallingDeadTime << 4));
}

/**
 * @brief  Enables or disables the specified PWM peripheral.
 * @param  NewState[in]:new state of the PWMx peripheral.
 *                  - DISABLE:Function disable
 *                  - ENABLE:Function enable
 * @retval None
 */
void PWM_Cmd(FunctionalState NewState)
{
  if(NewState != DISABLE)
  {
    PWMCON0 |= 0X80;
  }
  else
  {
    PWMCON0 &= ~0X80;
  }
}

/**
 * @brief  Enables or disables the specified PWM interrupts.
 * @param  NewState[in]:new state of the PWM interrupts.
 *          - DISABLE:Function disable
 *          - ENABLE:Function enable
 * @param  Priority[in]: Interrupt Priority Selection.
 *          - LOW:LOW
 *          - HIGH:HIGH
 * @retval None
 */
void PWM_ITConfig(FunctionalState NewState, PriorityStatus Priority)
{
  if(NewState != DISABLE)
  {
    IE1 |= 0X02;
  }
  else
  {
    IE1 &= 0XFD;
  }

  if(Priority == LOW)
  {
    IP1 &= 0XFD;
  }
  else
  {
    IP1 |= 0X02;
  }
}

/**
 * @brief  Checks whether the specified PWM flag is set or not.
 * @param  None
 * @retval PWM Interrupt Flag Status.
 *              - RESET
 *              - SET
 */
FlagStatus PWM_GetFlagStatus(void)
{
  return (bool)(PWMCON0 & 0X40);
}

/**
 * @brief  Clear PWM Interrupt Flag Status.
 * @param  None
 * @retval None
 */
void PWM_ClearFlag(void)
{
  PWMCON0 &= 0XBF;
}

/**
 * @brief  Select PWM Alignment Mode
 * @param  PWM_Aligned_Mode[in]:Select Alignment Mode
 *          - PWM_Edge_Aligned_Mode:PWM Edge-Aligned Mode
 *          - PWM_Center_Alignment_Mode:PWM Center-Aligned Mode
 * @retval None
 */ 
void PWM_Aligned_Mode_Select(PWM_Aligned_Mode_TypeDef PWM_Aligned_Mode)
{
  if(PWM_Aligned_Mode == PWM_Edge_Aligned_Mode)
  {
    PWMCON0 &= 0XFE;
  }
  else if(PWM_Aligned_Mode == PWM_Center_Alignment_Mode)
  {
    PWMCON0 |= 0X01;
  }
}

/**
 * @brief  Obtain the Status of PWM Fault Detection Flag.
 * @param  None
 * @retval PWM Fault Detection Flag Status.
 *              - RESET
 *              - SET
 */
FlagStatus PWM_GetFaultDetectionFlagStatus(void)
{
  return (bool)(PWMFLT & 0X40);
}

/**
 * @brief  Clear the Status of PWM0 Fault Detection Flag.   
 * @Note   In the latching mode, this flag can be software-cleared.
 * @param  None
 * @retval None
 */
void PWM_ClearFaultDetectionFlag(void)
{
  PWMFLT &= 0XBF;
}

/**
 * @brief  Enable/Disable PWM0 Fault Detection Feature
 * @param  NewState[in]: Select Enable/Disable for Interrupt
 *          - DISABLE
 *          - ENABLE
 * @retval None
 */ 
void PWM_FaultDetectionConfig(FunctionalState NewState)
{
  if(NewState != DISABLE)
  {
    PWMFLT |= 0X80;
  }
  else
  {
    PWMFLT &= 0X7F;
  }
}

/**
 * @brief  Set PWM Fault Detection Mode
 * @param  FaultDetectionMode[in]: Fault Detection Function Mode Setting: Immediate Mode/Latching Mode
 *          - PWM_Latch_Mode:PWM Fault Detection Mode: Latch Mode
 *          - PWM_Immediate_Mode:PWM Fault Detection Mode: Immediate Mode
 * @param  FaultDetectionVoltageSelect[in]: Fault Detection Level Selection
 *          - PWM_FaultDetectionVoltage_Low:PWM Fault Detection Low-Level Selection
 *          - PWM_FaultDetectionVoltage_high:PWM Fault Detection High-Level Selection
 * @param  FaultDetectionWaveFilteringTime[in]: Fault Detection Input Signal Filtering Time Selection
 *          - PWM_WaveFilteringTime_0us:PWM Fault Detection Input Signal Filtering Time:0us
 *          - PWM_WaveFilteringTime_1us:PWM Fault Detection Input Signal Filtering Time:1us
 *          - PWM_WaveFilteringTime_4us:PWM Fault Detection Input Signal Filtering Time:4us
 *          - PWM_WaveFilteringTime_16us:PWM Fault Detection Input Signal Filtering Time:16us
 * @retval None
 */
void PWM_FaultDetectionModeConfig(PWM_FaultDetectionMode_TypeDef FaultDetectionMode,
                                  PWM_FaultDetectionVoltageSelect_TypeDef FaultDetectionVoltageSelect,
                                  PWM_FaultDetectionWaveFilteringTime_TypeDef FaultDetectionWaveFilteringTime)
{
  PWMFLT = (PWMFLT & 0XC0) | FaultDetectionMode | FaultDetectionVoltageSelect |
           FaultDetectionWaveFilteringTime;
}

/**
 * @brief  Adjust PWM Independent Mode Duty Cycle
 * @param  PWM_OutputPin[in]:where x can be to select the PWMx peripheral.
 * SC95F8x2x,SC95F7x2x,SC95FS52x
 *          - PWM0:Select PWM40
 *          - PWM1:Select PWM1
 *          - PWM2:Select PWM2
 *          - PWM3:Select PWM3
 *          - PWM4:Select PWM4
 *          - PWM5:Select PWM5
 *          - PWM6:Select PWM6
 *          - PWM7:Select PWM7
 * @param  Change_Direction[in]:PWM Direction Modification
 *          - PWM_DutyChange_Up:Increase PWM Duty Cycle
 *          - PWM_DutyChange_Dowm:Decrease PWM Duty Cycle
 * @param  DutyIncremental[in]: Modification Increment
 * @retval Return to Successful Modification Status Bit
 *          - ERROR
 *          - SUCCESS
 */
ErrorStatus PWM_IndependentMode_DutyChange(PWM_OutputPin_TypeDef PWM_OutputPin,
    PWM_DutyChange_TypeDef Change_Direction, uint16_t DutyIncremental)
{
  uint8_t i;
  uint8_t tmpRegValue;

  for(i = 0; i < 8; i++)
  {
    if(PWM_OutputPin & (0x01 << i))
    {
	  /* Place the current duty cycle register into a temporary variable */
      tmpRegValue = PDT[i];		
      if(Change_Direction == PWM_DutyChange_Up)
      {
		/* Duty Cycle Increase */
        tmpRegValue += DutyIncremental;			

        /* Counter experienced an upward overflow */
        if(tmpRegValue < PDT[i])
          return ERROR;
      }
      else
      {
		/* Duty Cycle Decrease */
        tmpRegValue -= DutyIncremental;	

        /* Counter experienced a downward overflow */
        if(tmpRegValue < PDT[i])
          return ERROR;
      }
	  /* Assign a value to the Duty Cycle Register */
      PDT[i] = tmpRegValue;		
    }
  }
  return SUCCESS;
}

/**
 * @brief  PWM Complementary Mode Duty Cycle Modification
 * @param  PWM_ComplementaryOutputPin[in]:PWMxPWMy Complementary Channel Selection.
 * SC95F8x2x,SC95F7x2x,SC95FS52x
 *          - PWM0PWM1:PWMxPWMy Complementary Channel Selection:PWM0、PWM1
 *          - PWM2PWM3:PWMxPWMy Complementary Channel Selection:PWM2、PWM3
 *          - PWM4PWM5:PWMxPWMy Complementary Channel Selection:PWM4、PWM5
 *          - PWM6PWM7:PWMxPWMy Complementary Channel Selection:PWM6、PWM7
 * @param  Change_Direction[in]:PWM Direction Modification
 *          - PWM_DutyChange_Up:Increase PWM Duty Cycle
 *          - PWM_DutyChange_Dowm:Decrease PWM Duty Cycle
 * @param  DutyIncremental[in]: Modification Increment
 * @retval Return to Successful Modification Status Bit
 *          - ERROR
 *          - SUCCESS
 */
ErrorStatus PWM_ComplementaryMode_DutyChange(PWM_ComplementaryOutputPin_TypeDef PWM_ComplementaryOutputPin,
    PWM_DutyChange_TypeDef Change_Direction, uint16_t DutyIncremental)
{
  uint8_t tmpRegValue;
  uint16_t tmpPolarity = PWMPDL + (PWMPDH << 8);

  /* Place the current duty cycle register into a temporary variable */
  tmpRegValue = PDT[PWM_ComplementaryOutputPin * 2];		
  if(Change_Direction == PWM_DutyChange_Up)
  {
	/* Duty Cycle Increase */
    tmpRegValue += DutyIncremental;	
  }
  else
  {
	/* Duty Cycle Decrease */
    tmpRegValue -= DutyIncremental;		
  }

  /* Counter experienced an upward overflow */
  if(tmpRegValue > tmpPolarity)
    return ERROR;
  /* Assign a value to the Duty Cycle Register */
  PDT[PWM_ComplementaryOutputPin] = tmpRegValue;
  return SUCCESS;
}

#endif

#if defined(SC95FWxx)
////PWM Duty Cycle Adjustment Register
uint8_t xdata PWMREG[80] _at_ 0x1000; 
/**
 * @brief  DeInitializes the PWM peripheral
 * @param  None
 * @retval None
 */
void PWM_DeInit(void)
{
  static uint8_t i;
  PWMCON0 = 0X00;
  PWMCON0 = 0X00;
  PWMCFG1 = 0X00;
  PWMCON1 = 0X00;
  IE1 &= 0XFD;
  IP1 &= 0XFD;

  for(i = 0; i < 80; i++)
  {
    PWMREG[i] = 0;
  }
}


/**
 * @brief  Initialize the PWM peripheral registers.
 * @param  PWM_PresSel[in]:Prescaler Selection.
 *          - PWM0_PRESSEL_FHRC_D1:PWM0 prescaler set to Fhrc/1
 *          - PWM0_PRESSEL_FHRC_D2:PWM0 prescaler set to Fhrc/2
 *          - PWM0_PRESSEL_FHRC_D4:PWM0 prescaler set to Fhrc/4
 *          - PWM0_PRESSEL_FHRC_D8:PWM0 prescaler set to Fhrc/8
 *          - PWM1_PRESSEL_FHRC_D1:PWM1 prescaler set to Fhrc/1
 *          - PWM1_PRESSEL_FHRC_D2:PWM1 prescaler set to Fhrc/2
 *          - PWM1_PRESSEL_FHRC_D4:PWM1 prescaler set to Fhrc/4
 *          - PWM1_PRESSEL_FHRC_D8:PWM1 prescaler set to Fhrc/8
 * @param  PWM_Period:PWM Period Configuration.
 * @retval None
 */ 
void PWM_Init(PWM_PresSel_TypeDef PWM_PresSel, uint16_t PWM_Period)
{
  if((PWM_PresSel & 0X0F) == PWM0_Type)
  {
    PWM_Period -= 1;
	/* Prescaler */
    PWMCFG0 = (PWMCON0 & 0XCF) | (PWM_PresSel & 0XF0); 
	/* Top 4 bits of the period */	
    PWMCFG0 = (PWMCON0 & 0XF0) | (uint8_t)(PWM_Period / 256); 
	/* Bottom 8 bits of the period */	
    PWMCON0 = (uint8_t)(PWM_Period & 0X00FF);             
  }
  else if((PWM_PresSel & 0X0F) == PWM1_Type)
  {
    PWM_Period -= 1;
	/* Prescaler */
    PWMCFG1 = (PWMCFG1 & 0XCF) | (PWM_PresSel & 0XF0);  
	/* Top 4 bits of the period */	
    PWMCFG1 = (PWMCFG1 & 0XF0) | (uint8_t)(PWM_Period / 256); 
	/* Bottom 8 bits of the period */  
    PWMCON1 = (uint8_t)PWM_Period;                            
  }
}

/**
 * @brief  Select PWM Alignment Mode
 * @param  PWM_Aligned_Mode[in]:Select Alignment Mode
 *          - PWM0_Edge_Aligned_Mode:PWM0 Edge-Aligned Mode
 *          - PWM0_Center_Alignment_Mode:PWM0 Center-Aligned Mode
 *          - PWM1_Edge_Aligned_Mode:PWM1 Edge-Aligned Mode
 *          - PWM1_Center_Alignment_Mode:PWM1 Center-Aligned Mode
 * @retval None
 */ 
void PWM_Aligned_Mode_Select(PWM_Aligned_Mode_TypeDef PWM_Aligned_Mode)
{

  /* Configure PWM0 Alignment Mode Selection */
  if(PWM_Aligned_Mode == PWM0_Edge_Aligned_Mode)
  {
    PWMMOD &= 0XFE;
  }
  else if(PWM_Aligned_Mode == PWM0_Center_Alignment_Mode)
  {
    PWMMOD |= 0X01;
  }
  /* Configure PWM1 Alignment Mode Selection */
  else if(PWM_Aligned_Mode == PWM1_Edge_Aligned_Mode)
  {
    PWMMOD &= 0XFB;
  }
  else if(PWM_Aligned_Mode == PWM1_Center_Alignment_Mode)
  {
    PWMMOD |= 0X04;
  }
}

/**
 * @brief  PWM Output Enable/Disable Configuration Function
 * @param  PWM_OutputPin[in]:where x can be to select the PWMx peripheral.
 * SC95FWxx:
 *          - PWM00:Select PWM00
 *          - PWM01:Select PWM01
 *          - PWM02:Select PWM02
 *          - PWM03:Select PWM03
 *          - PWM04:Select PWM04
 *          - PWM05:Select PWM05
 *          - PWM06:Select PWM06
 *          - PWM07:Select PWM07
 *          - PWM20:Select PWM20
 *          - PWM21:Select PWM21
 *          - PWM22:Select PWM22
 *          - PWM23:Select PWM23
 *          - PWM24:Select PWM24
 *          - PWM25:Select PWM25
 *          - PWM26:Select PWM26
 *          - PWM27:Select PWM27
 *          - PWM30:Select PWM30
 *          - PWM31:Select PWM31
 *          - PWM32:Select PWM32
 *          - PWM33:Select PWM33
 *          - PWM34:Select PWM34
 *          - PWM35:Select PWM35
 *          - PWM36:Select PWM36
 *          - PWM37:Select PWM37
 *          - PWM40:Select PWM40
 *          - PWM41:Select PWM41
 *          - PWM42:Select PWM42
 *          - PWM43:Select PWM43
 *          - PWM50:Select PWM50
 *          - PWM51:Select PWM51
 *          - PWM52:Select PWM52
 *          - PWM53:Select PWM53
 * @param  PWM_OutputState[in]:PWM Output Status Configuration.
 *          - PWM_OUTPUTSTATE_DISABLE:The pin is used as a GPIO.
 *          - PWM_OUTPUTSTATE_ENABLE:The pin is used as a PWM.
 * @retval None
 */
void PWM_OutputStateConfig(uint8_t PWM_OutputPin,
                           PWM_OutputState_TypeDef PWM_OutputState)
{
  if(PWM_OutputState == ENABLE)
  {
    PWMREG[PWM_OutputPin] |= 0x80;
  }
  else
  {
    PWMREG[PWM_OutputPin] &= 0x7F;
  }
}

/**
 * @brief  PWMx Positive/Negative Output Configuration Function.
 * @param  PWM_OutputPin[in]:where x can be to select the PWMx peripheral.
 * SC95FWxx:
 *          - PWM00:Select PWM00
 *          - PWM01:Select PWM01
 *          - PWM02:Select PWM02
 *          - PWM03:Select PWM03
 *          - PWM04:Select PWM04
 *          - PWM05:Select PWM05
 *          - PWM06:Select PWM06
 *          - PWM07:Select PWM07
 *          - PWM20:Select PWM20
 *          - PWM21:Select PWM21
 *          - PWM22:Select PWM22
 *          - PWM23:Select PWM23
 *          - PWM24:Select PWM24
 *          - PWM25:Select PWM25
 *          - PWM26:Select PWM26
 *          - PWM27:Select PWM27
 *          - PWM30:Select PWM30
 *          - PWM31:Select PWM31
 *          - PWM32:Select PWM32
 *          - PWM33:Select PWM33
 *          - PWM34:Select PWM34
 *          - PWM35:Select PWM35
 *          - PWM36:Select PWM36
 *          - PWM37:Select PWM37
 *          - PWM40:Select PWM40
 *          - PWM41:Select PWM41
 *          - PWM42:Select PWM42
 *          - PWM43:Select PWM43
 *          - PWM50:Select PWM50
 *          - PWM51:Select PWM51
 *          - PWM52:Select PWM52
 *          - PWM53:Select PWM53
 * @param  PWM_Polarity[in]:Configure PWM Output Status.
 *          - PWM_POLARITY_NON_INVERT:PWM Output Does Not Invert.
 *          - PWM_POLARITY_INVERT:PWM Output Inverts.
 * @retval None
 */
void PWM_PolarityConfig(uint8_t PWM_OutputPin,
                        PWM_Polarity_TypeDef PWM_Polarity)
{
  if(PWM_Polarity == PWM_POLARITY_INVERT)
  {
    PWMREG[PWM_OutputPin] |= 0x40;
  }
  else
  {
    PWMREG[PWM_OutputPin] &= 0xBF;
  }
}

/**
 * @brief  PWMx Independent Operation Mode Configuration Function.
 * @param  PWM_OutputPin[in]:where x can be to select the PWMx peripheral.
 * SC95FWxx:
 *          - PWM00:Select PWM00
 *          - PWM01:Select PWM01
 *          - PWM02:Select PWM02
 *          - PWM03:Select PWM03
 *          - PWM04:Select PWM04
 *          - PWM05:Select PWM05
 *          - PWM06:Select PWM06
 *          - PWM07:Select PWM07
 *          - PWM20:Select PWM20
 *          - PWM21:Select PWM21
 *          - PWM22:Select PWM22
 *          - PWM23:Select PWM23
 *          - PWM24:Select PWM24
 *          - PWM25:Select PWM25
 *          - PWM26:Select PWM26
 *          - PWM27:Select PWM27
 *          - PWM30:Select PWM30
 *          - PWM31:Select PWM31
 *          - PWM32:Select PWM32
 *          - PWM33:Select PWM33
 *          - PWM34:Select PWM34
 *          - PWM35:Select PWM35
 *          - PWM36:Select PWM36
 *          - PWM37:Select PWM37
 *          - PWM40:Select PWM40
 *          - PWM41:Select PWM41
 *          - PWM42:Select PWM42
 *          - PWM43:Select PWM43
 *          - PWM50:Select PWM50
 *          - PWM51:Select PWM51
 *          - PWM52:Select PWM52
 *          - PWM53:Select PWM53
 * @param  PWM_DutyCycle[in]:PWM Duty Cycle Configuration.
 * @retval None
 */
void PWM_IndependentModeConfig(PWM_OutputPin_TypeDef PWM_OutputPin, uint16_t PWM_DutyCycle)
{
  PWMREG[PWM_OutputPin + 1] = PWM_DutyCycle;
  PWMREG[PWM_OutputPin] = (PWMREG[PWM_OutputPin] & 0xF0) | (PWM_DutyCycle / 256);
}

/**
 * @brief  PWMxPWMy Complementary Operation Mode Configuration Function.
 * @param  PWM_ComplementaryOutputPin[in]:PWMxPWMy Complementary Channel Selection.
 * SC95FWxx:
 *          - PWM40PWM41:PWMxPWMy Complementary Channel Selection:PWM40、PWM41
 *          - PWM42PWM43:PWMxPWMy Complementary Channel Selection:PWM42、PWM43
 *          - PWM50PWM51:PWMxPWMy Complementary Channel Selection:PWM50、PWM51
 *          - PWM52PWM53:PWMxPWMy Complementary Channel Selection:PWM52、PWM53
 * @param  PWM_DutyCycle[in]: PWM Duty Cycle Configuration.
 * @retval None
 */
void PWM_ComplementaryModeConfig(PWM_ComplementaryOutputPin_TypeDef PWM_ComplementaryOutputPin,
                                 uint16_t PWM_DutyCycle)
{
  PWMMOD |= 0X08;
  PWMREG[PWM40 + PWM_ComplementaryOutputPin * 4 + 1] = PWM_DutyCycle;
  PWMREG[PWM40 + PWM_ComplementaryOutputPin * 4] = (PWMREG[PWM40 + PWM_ComplementaryOutputPin * 2] & 0xF0) | (PWM_DutyCycle / 256);
}

/**
 * @brief  Complementary PWM Dead-Time Configuration Function in PWM Operation Mode.
 * @param  PWM_RisingDeadTime[in]:PWM_RisingDeadTime:PWM Dead-Time Rise Time Configuration 00-FF.
 * @param  PWM_RisingDeadTime[in]: PWM_FallingDeadTime:PWM Dead-Time Fall Time Configuration 00-FF.
 * @retval None
 */ 
void PWM_DeadTimeConfig(uint8_t PWM_RisingDeadTime, uint8_t PWM_FallingDeadTime)
{
  PWMDFR1 = (PWM_RisingDeadTime | (PWM_FallingDeadTime << 4));
}

/**
 * @brief  Complementary PWM Dead-Time Configuration Function in PWM Operation Mode. - Extended Version
 * @param  PWM_Type[in]:PWM Source Selection
 *          - PWM1_Type:Operate PWM1
 * @param  PWM_RisingDeadTime[in]:PWM_RisingDeadTime:PWM Dead-Time Rise Time Configuration 00-FF.
 * @param  PWM_RisingDeadTime[in]: PWM_FallingDeadTime:PWM Dead-Time Fall Time Configuration 00-FF.
 * @retval None
 */ 
void PWM_DeadTimeConfigEX(PWM_Type_TypeDef PWM_Type, uint8_t PWM_RisingDeadTime, uint8_t PWM_FallingDeadTime)
{
  if(PWM_Type == PWM1_Type)
  {
    PWMDFR1 = (PWM_RisingDeadTime | (PWM_FallingDeadTime << 4));
  }
}

/**
 * @brief  PWM Function Enable/Disable Function - Extended Version
 * @param  PWM_Type[in]:PWM Source Selection
 *          - PWM0_Type:Operate PWM0
 *          - PWM1_Type:Operate PWM1
 * @param  NewState[in]: Function Enable/Disable Selection
 *          - DISABLE:Function disable
 *          - ENABLE:Function enable 
 * @retval None
 */ 
void PWM_CmdEX(PWM_Type_TypeDef PWM_Type,
               FunctionalState NewState)
{
  if(PWM_Type == PWM0_Type)
  {
    if(NewState != DISABLE)
    {
      PWMCFG0 |= 0X80;
    }
    else
    {
      PWMCFG0 &= 0X7F;
    }
  }
  else if(PWM_Type == PWM1_Type)
  {
    if(NewState != DISABLE)
    {
      PWMCFG1 |= 0X80;
    }
    else
    {
      PWMCFG1 &= 0X7F;
    }
  }
}

/**
 * @brief  Enables or disables the specified PWM interrupts.
 * @param  NewState[in]:new state of the PWM interrupts.
 *          - DISABLE:Function disable
 *          - ENABLE:Function enable
 * @param  Priority[in]: Interrupt Priority Selection.
 *          - LOW:LOW
 *          - HIGH:HIGH
 * @retval None
 */
void PWM_ITConfig(FunctionalState NewState,
                  PriorityStatus Priority)
{
  if(NewState != DISABLE)
  {
    IE1 |= 0X02;
  }
  else
  {
    IE1 &= 0XFD;
  }

  if(Priority == LOW)
  {
    IP1 &= ~0X02;
  }
  else
  {
    IP1 |= 0X02;
  }
}

/**
 * @brief  Checks whether the specified PWM flag is set or not - Extended Version
 * @param  PWM_Type[in]:PWM Source Selection
 *          - PWM0_Type:Operate PWM0
 *          - PWM1_Type:Operate PWM1
 * @retval PWM Interrupt Flag Status.
 *          - RESET
 *          - SET
 */
FlagStatus PWM_GetFlagStatusEX(PWM_Type_TypeDef 
								PWM_Type)
{
  if(PWM_Type == PWM0_Type)
  {
    return (bool)(PWMCFG0 & 0X40);
  }
  else if(PWM_Type == PWM1_Type)
  {
    return (bool)(PWMCFG1 & 0X40);
  }
  return 0;
}

/**
 * @brief  Clear PWM Interrupt Flag Status - Extended Version
 * @param  PWM_Type[in]:PWM Source Selection
 *          - PWM0_Type:Operate PWM0
 *          - PWM1_Type:Operate PWM1
 * @retval None
 */
void PWM_ClearFlagEX(PWM_Type_TypeDef PWM_Type)
{
  if(PWM_Type == PWM0_Type)
  {
    PWMCFG0 &= 0XBF;
  }
  else if(PWM_Type == PWM1_Type)
  {
    PWMCFG1 &= 0XBF;
  }
}

/**
 * @brief  PWMx Independent Operation Mode Configuration Function - Extended Version
 * @param  PWM_OutputPin[in]:where x can be to select the PWMx peripheral.
 * SC95FWxx:
 *          - PWM00:Select PWM00
 *          - PWM01:Select PWM01
 *          - PWM02:Select PWM02
 *          - PWM03:Select PWM03
 *          - PWM04:Select PWM04
 *          - PWM05:Select PWM05
 *          - PWM06:Select PWM06
 *          - PWM07:Select PWM07
 *          - PWM20:Select PWM20
 *          - PWM21:Select PWM21
 *          - PWM22:Select PWM22
 *          - PWM23:Select PWM23
 *          - PWM24:Select PWM24
 *          - PWM25:Select PWM25
 *          - PWM26:Select PWM26
 *          - PWM27:Select PWM27
 *          - PWM30:Select PWM30
 *          - PWM31:Select PWM31
 *          - PWM32:Select PWM32
 *          - PWM33:Select PWM33
 *          - PWM34:Select PWM34
 *          - PWM35:Select PWM35
 *          - PWM36:Select PWM36
 *          - PWM37:Select PWM37
 *          - PWM40:Select PWM40
 *          - PWM41:Select PWM41
 *          - PWM42:Select PWM42
 *          - PWM43:Select PWM43
 *          - PWM50:Select PWM50
 *          - PWM51:Select PWM51
 *          - PWM52:Select PWM52
 *          - PWM53:Select PWM53
 * @param  PWM_DutyCycle[in]:PWM Duty Cycle Configuration.
 * @param  PWM_OutputState[in]:PWM Output Status Configuration.
 *          - PWM_OUTPUTSTATE_DISABLE:The pin is used as a GPIO.
 *          - PWM_OUTPUTSTATE_ENABLE:The pin is used as a PWM.
 * @retval None
 */ 
void PWM_IndependentModeConfigEX(PWM_OutputPin_TypeDef PWM_OutputPin,
                                 uint16_t PWM_DutyCycle,
                                 PWM_OutputState_TypeDef PWM_OutputState)
{
  if(PWM_OutputState == ENABLE)
  {
	/* If it belongs to PWM1, switch to independent mode */
    if(PWM_OutputPin >= PWM40)  
    {
      PWMMOD &= 0XF7;
    }

    PWMREG[PWM_OutputPin + 1] = PWM_DutyCycle;
    PWMREG[PWM_OutputPin] = (PWMREG[PWM_OutputPin] & 0xF0) | (PWM_DutyCycle / 256) | 0x80;
  }
  else
  {
    PWMREG[PWM_OutputPin] &= 0x7F;
  }
}

/**
 * @brief  PWMxPWMy Complementary Operation Mode Configuration Function - Extended Version
 * @param  PWM_ComplementaryOutputPin[in]:PWMxPWMy Complementary Channel Selection.
 * SC95FWxx:
 *          - PWM40PWM41:PWMxPWMy Complementary Channel Selection:PWM40、PWM41
 *          - PWM42PWM43:PWMxPWMy Complementary Channel Selection:PWM42、PWM43
 *          - PWM50PWM51:PWMxPWMy Complementary Channel Selection:PWM50、PWM51
 *          - PWM52PWM53:PWMxPWMy Complementary Channel Selection:PWM52、PWM53
 * @param  PWM_DutyCycle[in]: PWM Duty Cycle Configuration.
 * @param  PWM_OutputState[in]:PWM Output Status Configuration.
 *          - PWM_OUTPUTSTATE_DISABLE:The pin is used as a GPIO.
 *          - PWM_OUTPUTSTATE_ENABLE:The pin is used as a PWM.
 * @retval None
 */
void PWM_ComplementaryModeConfigEX(PWM_ComplementaryOutputPin_TypeDef PWM_ComplementaryOutputPin,
                                   uint16_t PWM_DutyCycle,
                                   PWM_OutputState_TypeDef PWM_OutputState)
{
  if(PWM_OutputState == ENABLE)
  {
    PWMMOD |= 0X08;
    PWMREG[PWM40 + PWM_ComplementaryOutputPin * 4] = (PWMREG[PWM40 + PWM_ComplementaryOutputPin * 4] & 0xF0) | (0x80 | (PWM_DutyCycle / 256));
    PWMREG[PWM40 + PWM_ComplementaryOutputPin * 4 + 1] = PWM_DutyCycle;
    PWMREG[PWM40 + PWM_ComplementaryOutputPin * 4 + 2] |= 0x80;
  }
  else
  {
    PWMREG[PWM40 + PWM_ComplementaryOutputPin * 4] &= 0x7F;
    PWMREG[PWM40 + PWM_ComplementaryOutputPin * 4 + 2] &= 0x7F;
  }
}

/**
 * @brief  Obtain the Status of PWM Fault Detection Flag - Extended Version
 * @param  PWM_Type[in]:PWM Source Selection
 *          - PWM0_Type:Operate PWM0
 *          - PWM1_Type:Operate PWM1
 * @retval PWM Fault Detection Flag Status.
 *              - RESET
 *              - SET
 */
FlagStatus PWM_GetFaultDetectionFlagStatusEX(PWM_Type_TypeDef PWM_Type)
{
  if(PWM_Type == PWM1_Type)
  {
    return (bool)(PWMFLT1 & 0X40);
  }

  return RESET;
}

/**
 * @brief  Clear the Status of PWM Fault Detection Flag - Extended Version   
 * @Note   In the latching mode, this flag can be software-cleared.
 * @param  PWM_Type[in]:PWM Source Selection
 *          - PWM0_Type:Operate PWM0
 *          - PWM1_Type:Operate PWM1
 * @retval None
 */
void PWM_ClearFaultDetectionFlagEX(PWM_Type_TypeDef PWM_Type)
{
  if(PWM_Type == PWM1_Type)
  {
    PWMFLT1 &= 0XBF;
  }
}

/**
 * @brief  Enable/Disable PWM Fault Detection Feature - Extended Version 
 * @param  PWM_Type[in]:PWM Source Selection
 *          - PWM0_Type:Operate PWM0
 *          - PWM1_Type:Operate PWM1
 * @param  NewState[in]: Select Enable/Disable for Interrupt
 *          - DISABLE
 *          - ENABLE
 * @retval None
 */
void PWM_FaultDetectionConfigEX(PWM_Type_TypeDef PWM_Type, FunctionalState NewState)
{
  if(PWM_Type == PWM1_Type)
  {
    if(NewState != DISABLE)
    {
      PWMFLT1 |= 0X80;
    }
    else
    {
      PWMFLT1 &= 0X7F;
    }
  }
}

/**
 * @brief  Set PWM Fault Detection Mode - Extended Version 
 * @param  PWM_Type[in]:PWM Source Selection
 *          - PWM0_Type:Operate PWM0
 *          - PWM1_Type:Operate PWM1
 * @param  FaultDetectionMode[in]: Fault Detection Function Mode Setting: Immediate Mode/Latching Mode
 *          - PWM1_Latch_Mode:PWM1 Fault Detection Mode: Latch Mode
 *          - PWM1_Immediate_Mode:PWM1 Fault Detection Mode: Immediate Mode
 * @param  FaultDetectionVoltageSelect[in]: Fault Detection Level Selection
 *          - PWM1_FaultDetectionVoltage_Low:PWM1 Fault Detection Low-Level Selection
 *          - PWM1_FaultDetectionVoltage_high:PWM1 Fault Detection High-Level Selection
 * @param  FaultDetectionWaveFilteringTime[in]: Fault Detection Input Signal Filtering Time Selection
 *          - PWM1_WaveFilteringTime_0us:PWM1 Fault Detection Input Signal Filtering Time:0us
 *          - PWM1_WaveFilteringTime_1us:PWM1 Fault Detection Input Signal Filtering Time:1us
 *          - PWM1_WaveFilteringTime_4us:PWM1 Fault Detection Input Signal Filtering Time:4us
 *          - PWM1_WaveFilteringTime_16us:PWM1 Fault Detection Input Signal Filtering Time:16us
 * @retval None
 */ 
void PWM_FaultDetectionModeConfigEX(PWM_Type_TypeDef PWM_Type,
                                    PWM_FaultDetectionMode_TypeDef FaultDetectionMode,
                                    PWM_FaultDetectionVoltageSelect_TypeDef FaultDetectionVoltageSelect,
                                    PWM_FaultDetectionWaveFilteringTime_TypeDef FaultDetectionWaveFilteringTime)
{
  if(PWM_Type == PWM1_Type)
  {
    PWMFLT1 = (PWMFLT1 & 0XC0) | FaultDetectionMode | FaultDetectionVoltageSelect |
              FaultDetectionWaveFilteringTime;
  }
}

/**
 * @brief  Adjust PWM Independent Mode Duty Cycle
 * @param  PWM_OutputPin[in]:where x can be to select the PWMx peripheral.
 * SC95FWxx:
 *          - PWM00:Select PWM00
 *          - PWM01:Select PWM01
 *          - PWM02:Select PWM02
 *          - PWM03:Select PWM03
 *          - PWM04:Select PWM04
 *          - PWM05:Select PWM05
 *          - PWM06:Select PWM06
 *          - PWM07:Select PWM07
 *          - PWM20:Select PWM20
 *          - PWM21:Select PWM21
 *          - PWM22:Select PWM22
 *          - PWM23:Select PWM23
 *          - PWM24:Select PWM24
 *          - PWM25:Select PWM25
 *          - PWM26:Select PWM26
 *          - PWM27:Select PWM27
 *          - PWM30:Select PWM30
 *          - PWM31:Select PWM31
 *          - PWM32:Select PWM32
 *          - PWM33:Select PWM33
 *          - PWM34:Select PWM34
 *          - PWM35:Select PWM35
 *          - PWM36:Select PWM36
 *          - PWM37:Select PWM37
 *          - PWM40:Select PWM40
 *          - PWM41:Select PWM41
 *          - PWM42:Select PWM42
 *          - PWM43:Select PWM43
 *          - PWM50:Select PWM50
 *          - PWM51:Select PWM51
 *          - PWM52:Select PWM52
 *          - PWM53:Select PWM53
 * @param  Change_Direction[in]:PWM Direction Modification
 *          - PWM_DutyChange_Up:Increase PWM Duty Cycle
 *          - PWM_DutyChange_Dowm:Decrease PWM Duty Cycle
 * @param  DutyIncremental[in]: Modification Increment
 * @retval Return to Successful Modification Status Bit
 *          - ERROR
 *          - SUCCESS
 */
ErrorStatus PWM_IndependentMode_DutyChange(PWM_OutputPin_TypeDef PWM_OutputPin,
    PWM_DutyChange_TypeDef Change_Direction, uint16_t DutyIncremental)
{
  uint8_t tmpRegValue;
  uint16_t tmpPolarity;
  if(PWM_OutputPin < PWM40)
  {
    tmpPolarity = PWMCON0 + ((PWMCFG0 & 0x0F) << 8);
  }
  else
  {
    tmpPolarity = PWMCON1 + ((PWMCFG1 & 0x0F) << 8);
  }
  /* Place the current duty cycle register into a temporary variable */
  tmpRegValue = ((PWMREG[PWM_OutputPin] << 8) | PWMREG[PWM_OutputPin + 1]);	
  if(Change_Direction == PWM_DutyChange_Up)
  {
	/* Duty Cycle Increase */
    tmpRegValue += DutyIncremental;				
  }
  else
  {
	/* Duty Cycle Decrease */
    tmpRegValue -= DutyIncremental;	
  }
  /* The counter has experienced an upward overflow */
  if(tmpRegValue > tmpPolarity)
    return ERROR;
  PWMREG[PWM_OutputPin + 1] = tmpRegValue;
  PWMREG[PWM_OutputPin] = (PWMREG[PWM_OutputPin] & 0xF0) | (tmpRegValue / 256);
  return SUCCESS;
}

/**
 * @brief  PWM Complementary Mode Duty Cycle Modification
 * @param  PWM_ComplementaryOutputPin[in]:PWMxPWMy Complementary Channel Selection.
 * SC95FWxx:
 *          - PWM40PWM41:PWMxPWMy Complementary Channel Selection:PWM40、PWM41
 *          - PWM42PWM43:PWMxPWMy Complementary Channel Selection:PWM42、PWM43
 *          - PWM50PWM51:PWMxPWMy Complementary Channel Selection:PWM50、PWM51
 *          - PWM52PWM53:PWMxPWMy Complementary Channel Selection:PWM52、PWM53
 * @param  Change_Direction[in]:PWM Direction Modification
 *          - PWM_DutyChange_Up:Increase PWM Duty Cycle
 *          - PWM_DutyChange_Dowm:Decrease PWM Duty Cycle
 * @param  DutyIncremental[in]: Modification Increment
 * @retval Return to Successful Modification Status Bit
 *          - ERROR
 *          - SUCCESS
 */
ErrorStatus PWM_ComplementaryMode_DutyChange(PWM_ComplementaryOutputPin_TypeDef PWM_ComplementaryOutputPin,
    PWM_DutyChange_TypeDef Change_Direction, uint16_t DutyIncremental)
{
  uint8_t tmpRegValue;
  uint16_t tmpPolarity = PWMCON1 + ((PWMCFG1 & 0x0F) << 8);
	/* Put the current duty cycle register into a temporary variable */
  tmpRegValue = ((PWMREG[PWM40 + PWM_ComplementaryOutputPin * 4] << 8) | PWMREG[PWM40 + PWM_ComplementaryOutputPin * 4 + 1]);			

  if(Change_Direction == PWM_DutyChange_Up)
  {
	/* Duty Cycle Increase */
    tmpRegValue += DutyIncremental;	
  }
  else
  {
	/* Duty Cycle Decrease */
    tmpRegValue -= DutyIncremental;			
  }
  /* The counter has experienced an upward overflow */
  if(tmpRegValue > tmpPolarity)
    return ERROR;
  /* Assign a value to the duty cycle register */
  PWMREG[PWM_ComplementaryOutputPin] = tmpRegValue;		
  return SUCCESS;
}

#endif

#if defined(SC95F8x3x) || defined(SC95F7x3x) || defined (SC95F8x6x) || defined (SC95F7x6x)  || defined (SC95F8x1xB) || defined (SC95F7x1xB)\
		|| defined (SC95R751) || defined (SC95F7610B) || defined (SC95F7619B) || defined (SC95R602)  || defined (SC95R605)\
    || defined (SC95F8x7x) || defined (SC95F7x7x)|| defined(SC95R503) || defined	(SC95R506) 

#if !defined(SC95F8x7x) && !defined (SC95F7x7x)&& !defined(SC95R503) && !defined (SC95R506) 
    ///PWM Duty Cycle Adjustment Register
    uint16_t xdata PWMREG[14] _at_ 0x2034; 
#else
	///PWM Duty Cycle Adjustment Register
    uint16_t xdata PWMREG[14] _at_ 0x1034; 
#endif
/**
 * @brief  DeInitializes the PWM peripheral
 * @param  None
 * @retval None
 */
void PWM_DeInit(void)
{
  uint8_t i;
  PWMCON0 = 0X00;
  PWMCFG = 0X00;
  PWMCON1 = 0X00;
  PWMPDL = 0x00;
  PWMPDH = 0x00;
  IE1 &= 0XFD;
  IP1 &= 0XFD;

  for(i = 0; i < 8; i++)
  {
    *(&PWMREG[6] + i) = 0;
  }
}

/**
 * @brief  DeInitializes the PWM peripheral - Extended Version 
 * @param  PWM_Type[in]:PWM Source Selection
 *          - PWM0_Type:Operate PWM0
 *          - PWM2_Type:Operate PWM2
 *          - PWM3_Type:Operate PWM3
 *          - PWM4_Type:Operate PWM4
 * @retval None
 */
void PWM_DeInitEX(PWM_Type_TypeDef PWM_Type)
{
  /* Reset PWM0-related registers to their reserved values */
  if(PWM_Type == PWM0_Type)
  {
    uint8_t i;

    /* Clear PWM0-related registers to zero */
    PWMCON0 = 0X00;
    PWMCFG = 0X00;
    PWMCON1 = 0X00;
    PWMPDL = 0x00;
    PWMPDH = 0x00;
    IE1 &= 0XFD;
    IP1 &= 0XFD;

    /* Duty Cycle Register */
    for(i = 0; i < 8; i++)
    {
      *(&PWMREG[6] + i) = 0;
    }
  }
  /* Reset PWM2/3/4-related registers to their reserved values */
  else 
  {
    TXINX = PWM_Type;
    TXCON &= ~0x04;
    TXMOD &= ~0x3C;

    switch(PWM_Type)
    {
			#if !defined(SC95R751)
						case PWM2_Type:
							ET2 = 0;
							IP &= ~0x20;
							(uint32_t)PWMREG[0] = 0;
							break;
			#endif
						case PWM3_Type:
							IE1 &= ~0x40;
							IP1 &= ~0x40;
							(uint32_t)PWMREG[2] = 0;
							break;
			#if !defined(SC95F7610B) && !defined(SC95F7619B) && !defined(SC95R751)
						case PWM4_Type:
							IE1 &= ~0x80;
							IP1 &= ~0x80;
							(uint32_t)PWMREG[4] = 0;
							break;
			#endif
      default:
        break;
    }
  }
}

/**
 * @brief  Initialize the PWM peripheral registers.
 * @param  PWM_PresSel[in]:Prescaler Selection.
 * SC95F8x7x,SC95F7x7x,SC95R503,SC95R506
 *          - PWM0_PRESSEL_FOSC_D1:Select PWM prescaler set to Fosc/1
 *          - PWM0_PRESSEL_FOSC_D2:Select PWM prescaler set to Fosc/2.
 *          - PWM0_PRESSEL_FOSC_D4:Select PWM prescaler set to Fosc/4.
 *          - PWM0_PRESSEL_FOSC_D8:Select PWM prescaler set to Fosc/8.
 *          - PWM2_PRESSEL_FSYS_D1:Select PWM2 prescaler set to Fsys/1
 *          - PWM3_PRESSEL_FSYS_D1:Select PWM3 prescaler set to Fsys/1
 *          - PWM4_PRESSEL_FSYS_D1:Select PWM4 prescaler set to Fsys/1
 * SC95F8x3x,SC95F7x3x,SC95F8x6x,SC95F7x6x,SC95F8x1xB,SC95F7x1xB,SC95R602,SC95R605,SC95F8x7x,SC95F7x7x,SC95R503,SC95R506
 *          - PWM0_PRESSEL_FHRC_D1:Select PWM prescaler set to Fhrc/1
 *          - PWM0_PRESSEL_FHRC_D2:Select PWM prescaler set to Fhrc/2.
 *          - PWM0_PRESSEL_FHRC_D4:Select PWM prescaler set to Fhrc/4.
 *          - PWM0_PRESSEL_FHRC_D8:Select PWM prescaler set to Fhrc/8.
 *          - PWM2_PRESSEL_FHRC_D1:Select PWM prescaler set to Fhrc/1
 *          - PWM3_PRESSEL_FHRC_D1:Select PWM prescaler set to Fhrc/1
 *          - PWM4_PRESSEL_FHRC_D1:Select PWM prescaler set to Fhrc/1
 * @param  PWM_Period:PWM Period Configuration.
 * @retval None
 */
void PWM_Init(PWM_PresSel_TypeDef PWM_PresSel, uint16_t PWM_Period)
{
  if((PWM_PresSel & 0X0F) == PWM0_Type)
  {
    PWM_Period -= 1;
	/* Prescaler */
    PWMCON0 = (PWMCON0 & 0XCF) | (PWM_PresSel & 0XF0);
	/* Top 8 bits of the period */
    PWMPDH = (uint8_t)(PWM_Period >> 8); 
	/* Bottom 8 bits of the period */
    PWMPDL = (uint8_t)(PWM_Period & 0X00FF);
  }
  else
  {
	/* Point the control register pointer to the corresponding PWM source */
    TXINX = (PWM_PresSel & 0X0F);
	/* PWM2 has a unique divider; no need to set it */
    PWM_PresSel = DISABLE;							
	/* Top 8 bits of the period */
    RCAPXH = (uint8_t)(PWM_Period >> 8);
	/* Bottom 8 bits of the period */
    RCAPXL = (uint8_t)(PWM_Period & 0X00FF);
  }
}

/**
 * @brief  Select PWM Alignment Mode
 * @param  PWM_Aligned_Mode[in]:Select Alignment Mode
 *          - PWM0_Edge_Aligned_Mode:PWM0 Edge-Aligned Mode
 *          - PWM0_Center_Alignment_Mode:PWM0 Center-Aligned Mode
 * @retval None
 */
void PWM_Aligned_Mode_Select(PWM_Aligned_Mode_TypeDef PWM_Aligned_Mode)
{

  /* Configure PWM0 to select alignment mode */
  if(PWM_Aligned_Mode == PWM0_Edge_Aligned_Mode)
  {
    PWMCON0 &= 0XFE;
  }
  else if(PWM_Aligned_Mode == PWM0_Center_Alignment_Mode)
  {
    PWMCON0 |= 0X01;
  }
}

/**
 * @brief  PWM Output Enable/Disable Configuration Function
 * @param  PWM_OutputPin[in]:where x can be to select the PWMx peripheral.
 *          - PWM00:Select PWM00
 *          - PWM01:Select PWM01
 *          - PWM02:Select PWM02
 *          - PWM03:Select PWM03
 *          - PWM04:Select PWM04
 *          - PWM05:Select PWM05
 *          - PWM06:Select PWM06
 *          - PWM07:Select PWM07
 *          - PWM20:Select PWM20
 *          - PWM21:Select PWM21
 *          - PWM30:Select PWM30
 *          - PWM31:Select PWM31
 *          - PWM40:Select PWM40
 *          - PWM41:Select PWM41
 * @param  PWM_OutputState[in]:PWM Output Status Configuration.
 *          - PWM_OUTPUTSTATE_DISABLE:The pin is used as a GPIO.
 *          - PWM_OUTPUTSTATE_ENABLE:The pin is used as a PWM.
 * @retval None
 */
void PWM_OutputStateConfig(PWM_OutputPin_TypeDef PWM_OutputPin,
                           PWM_OutputState_TypeDef PWM_OutputState)
{
  unsigned char Reg_Data;
  if((PWM_OutputPin & 0xF0) == 0x00)
  {
    if(PWM_OutputState == PWM_OUTPUTSTATE_ENABLE)
    {
      PWMCON1 |= 1 << (PWM_OutputPin & 0x0F);
    }
    else
    {
      PWMCON1 &= ~(1 << (PWM_OutputPin & 0x0F));
    }
  }
  else
  {
    TXINX = (PWM_OutputPin & 0xF0) >> 4;

    if(PWM_OutputPin & 0x01)
    {
      Reg_Data = 0x20;
    }
    else
    {
      Reg_Data = 0x10;
    }

    if(PWM_OutputState == PWM_OUTPUTSTATE_ENABLE)
    {
      TXMOD |= Reg_Data;
    }
    else
    {
      TXMOD &= ~Reg_Data;
    }
  }
}

/**
 * @brief  PWMx Positive/Negative Output Configuration Function.
 * @param  PWM_OutputPin[in]:where x can be to select the PWMx peripheral.
 * @param  PWM_OutputPin[in]:where x can be to select the PWMx peripheral.
 *          - PWM00:Select PWM00
 *          - PWM01:Select PWM01
 *          - PWM02:Select PWM02
 *          - PWM03:Select PWM03
 *          - PWM04:Select PWM04
 *          - PWM05:Select PWM05
 *          - PWM06:Select PWM06
 *          - PWM07:Select PWM07
 *          - PWM20:Select PWM20
 *          - PWM21:Select PWM21
 *          - PWM30:Select PWM30
 *          - PWM31:Select PWM31
 *          - PWM40:Select PWM40
 *          - PWM41:Select PWM41
 * @param  PWM_Polarity[in]:Configure PWM Output Status.
 *          - PWM_POLARITY_NON_INVERT:PWM Output Does Not Invert.
 *          - PWM_POLARITY_INVERT:PWM Output Inverts.
 * @retval None
 */
void PWM_PolarityConfig(PWM_OutputPin_TypeDef PWM_OutputPin,
                        PWM_Polarity_TypeDef PWM_Polarity)
{
  unsigned char Reg_Data;
  if((PWM_OutputPin & 0xF0) == 0x00)
  {
    if(PWM_Polarity == PWM_POLARITY_INVERT)
    {
      PWMCFG |= 1 << (PWM_OutputPin & 0x0F);
    }
    else
    {
      PWMCFG &= ~(1 << (PWM_OutputPin & 0x0F));
    }
  }
  else
  {
    TXINX = (PWM_OutputPin & 0xF0) >> 4;

    if(PWM_OutputPin & 0x01)
    {
      Reg_Data = 0x08;
    }
    else
    {
      Reg_Data = 0x04;
    }

    if(PWM_Polarity == PWM_POLARITY_INVERT)
    {
      TXMOD |= Reg_Data;
    }
    else
    {
      TXMOD &= ~Reg_Data;
    }
  }
}

/**
 * @brief  PWMx Independent Operation Mode Configuration Function.
 * @param  PWM_OutputPin[in]:where x can be to select the PWMx peripheral.
 * @param  PWM_OutputPin[in]:where x can be to select the PWMx peripheral.
 *          - PWM00:Select PWM00
 *          - PWM01:Select PWM01
 *          - PWM02:Select PWM02
 *          - PWM03:Select PWM03
 *          - PWM04:Select PWM04
 *          - PWM05:Select PWM05
 *          - PWM06:Select PWM06
 *          - PWM07:Select PWM07
 *          - PWM20:Select PWM20
 *          - PWM21:Select PWM21
 *          - PWM30:Select PWM30
 *          - PWM31:Select PWM31
 *          - PWM40:Select PWM40
 *          - PWM41:Select PWM41
 * @param  PWM_DutyCycle[in]:PWM Duty Cycle Configuration.
 * @retval None
 */ 
void PWM_IndependentModeConfig(PWM_OutputPin_TypeDef PWM_OutputPin, uint16_t PWM_DutyCycle)
{
  if((PWM_OutputPin & 0xF0) == 0x00)
  {
    PWMCON0 &= ~0x02;
	/* Configure as complementary mode */
    PWMREG[6 + PWM_OutputPin] = PWM_DutyCycle;
  }
  else
  {
    PWMREG[PWM_OutputPin & 0x0F] = PWM_DutyCycle;
  }
}

/**
 * @brief  PWMxPWMy Complementary Operation Mode Configuration Function.
 * @param  PWM_ComplementaryOutputPin[in]:PWMxPWMy Complementary Channel Selection.
 *          - PWM00PWM01:PWMxPWMy Complementary Channel Selection:PWM00、PWM01
 *          - PWM02PWM03:PWMxPWMy Complementary Channel Selection:PWM02、PWM03
 *          - PWM04PWM05:PWMxPWMy Complementary Channel Selection:PWM04、PWM05
 *          - PWM06PWM07:PWMxPWMy Complementary Channel Selection:PWM06、PWM07
 * @param  PWM_DutyCycle[in]: PWM Duty Cycle Configuration.
 * @retval None
 */
void PWM_ComplementaryModeConfig(PWM_ComplementaryOutputPin_TypeDef PWM_ComplementaryOutputPin,
                                 uint16_t PWM_DutyCycle)
{
  PWMCON0 |= 0x02;	
  /* Configure as independent mode */
  PWMREG[6 + PWM_ComplementaryOutputPin] = PWM_DutyCycle;
}

/**
 * @brief  Complementary PWM Dead-Time Configuration Function in PWM Operation Mode.
 * @param  PWM_RisingDeadTime[in]:PWM_RisingDeadTime:PWM Dead-Time Rise Time Configuration 00-FF.
 * @param  PWM_RisingDeadTime[in]: PWM_FallingDeadTime:PWM Dead-Time Fall Time Configuration 00-FF.
 * @retval None
 */ 
void PWM_DeadTimeConfig(uint8_t PWM_RisingDeadTime, uint8_t PWM_FallingDeadTime)
{
  PWMDFR = (PWM_RisingDeadTime | (PWM_FallingDeadTime << 4));
}

/**
 * @brief  Complementary PWM Dead-Time Configuration Function in PWM Operation Mode. - Extended Version
 * @param  PWM_Type[in]:PWM Source Selection
 *          - PWM0_Type:Operate PWM0
 * @param  PWM_RisingDeadTime[in]:PWM_RisingDeadTime:PWM Dead-Time Rise Time Configuration 00-FF.
 * @param  PWM_RisingDeadTime[in]: PWM_FallingDeadTime:PWM Dead-Time Fall Time Configuration 00-FF.
 * @retval None
 */
void PWM_DeadTimeConfigEX(PWM_Type_TypeDef PWM_Type, uint8_t PWM_RisingDeadTime, uint8_t PWM_FallingDeadTime)
{
  if(PWM_Type == PWM0_Type)
  {
    PWMDFR = (PWM_RisingDeadTime | (PWM_FallingDeadTime << 4));
  }
}

/**
 * @brief  Enables or disables the specified PWM peripheral.
 * @param  NewState[in]:new state of the PWMx peripheral.
 *                  - DISABLE:Function disable
 *                  - ENABLE:Function enable
 * @retval None
 */
void PWM_Cmd(FunctionalState NewState)
{
  if(NewState != DISABLE)
  {
    PWMCON0 |= 0X80;
  }
  else
  {
    PWMCON0 &= 0X7F;
  }
}

/**
 * @brief  PWM Function Enable/Disable Function - Extended Version
 * @param  PWM_Type[in]:PWM Source Selection
 *          - PWM0_Type:Operate PWM0
 *          - PWM2_Type:Operate PWM2
 *          - PWM3_Type:Operate PWM3
 *          - PWM4_Type:Operate PWM4
 * @param  NewState[in]: Function Enable/Disable Selection
 *          - DISABLE:Function disable
 *          - ENABLE:Function enable 
 * @retval None
 */ 
void PWM_CmdEX(PWM_Type_TypeDef PWM_Type,
               FunctionalState NewState)
{
  if(PWM_Type == PWM0_Type)
  {
    if(NewState != DISABLE)
    {
      PWMCON0 |= 0X80;
    }
    else
    {
      PWMCON0 &= 0X7F;
    }
  }
  else
  {
    TXINX = PWM_Type;
    if(NewState != DISABLE)
    {
      TXCON |= 0X04;
    }
    else
    {
      TXCON &= ~0X04;
    }
  }
}

/**
 * @brief  Enables or disables the specified PWM interrupts.
 * @param  NewState[in]:new state of the PWM interrupts.
 *          - DISABLE:Function disable
 *          - ENABLE:Function enable
 * @param  Priority[in]: Interrupt Priority Selection.
 *          - LOW:LOW
 *          - HIGH:HIGH
 * @retval None
 */
void PWM_ITConfig(FunctionalState NewState,
                  PriorityStatus Priority)
{
  if(NewState != DISABLE)
  {
    IE1 |= 0X02;
  }
  else
  {
    IE1 &= 0XFD;
  }

  if(Priority == LOW)
  {
    IP1 &= ~0X02;
  }
  else
  {
    IP1 |= 0X02;
  }
}

/**
 * @brief  Enables or disables the specified PWM interrupts - Extended Version
 * @param  PWM_Type[in]:PWM Source Selection
 *          - PWM0_Type:Operate PWM0
 *          - PWM2_Type:Operate PWM2
 *          - PWM3_Type:Operate PWM3
 *          - PWM4_Type:Operate PWM4
 * @param  NewState[in]:new state of the PWM interrupts.
 *          - DISABLE:Function disable
 *          - ENABLE:Function enable
 * @param  Priority[in]: Interrupt Priority Selection.
 *          - LOW:LOW
 *          - HIGH:HIGH
 * @retval None
 */
void PWM_ITConfigEX(PWM_Type_TypeDef PWM_Type, FunctionalState NewState, PriorityStatus Priority)
{
  switch(PWM_Type)
  {
    case PWM0_Type:
      PWM_ITConfig(NewState, Priority);
      break;
		#if !defined(SC95R751)
				case PWM2_Type:
				{
					if(NewState == DISABLE)
						ET2 = 0;
					else
						ET2 = 1;

					if(Priority == LOW)
						IPT2 = 0;
					else
						IPT2 = 1;
				}
				break;
		#endif
				case PWM3_Type:
				{
					if(NewState == DISABLE)
						IE1 &= 0XBF;
					else
						IE1 |= 0X40;

					if(Priority == LOW)
						IP1 &= 0XBF;
					else
						IP1 |= 0X40;
				}
				break;
		#if !defined(SC95F7610B)  && !defined(SC95F7619B) && !defined(SC95R751)
				case PWM4_Type:
				{
					if(NewState == DISABLE)
						IE1 &= 0X7F;
					else
						IE1 |= 0X80;

					if(Priority == LOW)
						IP1 &= 0X7F;
					else
						IP1 |= 0X80;
				}
				break;
		#endif
    default:
      break;
  }
}

/**
 * @brief  PWMx Independent Operation Mode Configuration Function - Extended Version
 * @param  PWM_OutputPin[in]:where x can be to select the PWMx peripheral.
 *          - PWM00:Select PWM00
 *          - PWM01:Select PWM01
 *          - PWM02:Select PWM02
 *          - PWM03:Select PWM03
 *          - PWM04:Select PWM04
 *          - PWM05:Select PWM05
 *          - PWM06:Select PWM06
 *          - PWM07:Select PWM07
 *          - PWM20:Select PWM20
 *          - PWM21:Select PWM21
 *          - PWM30:Select PWM30
 *          - PWM31:Select PWM31
 *          - PWM40:Select PWM40
 *          - PWM41:Select PWM41
 * @param  PWM_DutyCycle[in]:PWM Duty Cycle Configuration.
 * @param  PWM_OutputState[in]:PWM Output Status Configuration.
 *          - PWM_OUTPUTSTATE_DISABLE:The pin is used as a GPIO.
 *          - PWM_OUTPUTSTATE_ENABLE:The pin is used as a PWM.
 * @retval None
 */ 
void PWM_IndependentModeConfigEX(PWM_OutputPin_TypeDef PWM_ComplementaryOutputPin,
                                 uint16_t PWM_DutyCycle,
                                 PWM_OutputState_TypeDef PWM_OutputState)
{
  /* Configure the duty cycle */
  PWM_IndependentModeConfig(PWM_ComplementaryOutputPin, PWM_DutyCycle);
  /* IO Multiplexing PWM Configuration Function */
  PWM_OutputStateConfig(PWM_ComplementaryOutputPin, PWM_OutputState);
  if(PWM_OutputState == ENABLE)
  {
	/* Enable PWM */  
    PWM_CmdEX(PWM_ComplementaryOutputPin >> 4, ENABLE);
  }
}

/**
 * @brief  PWMxPWMy Complementary Operation Mode Configuration Function - Extended Version
 * @param  PWM_ComplementaryOutputPin[in]:PWMxPWMy Complementary Channel Selection.
 *          - PWM00PWM01:PWMxPWMy Complementary Channel Selection:PWM00、PWM01
 *          - PWM02PWM03:PWMxPWMy Complementary Channel Selection:PWM02、PWM03
 *          - PWM04PWM05:PWMxPWMy Complementary Channel Selection:PWM04、PWM05
 *          - PWM06PWM07:PWMxPWMy Complementary Channel Selection:PWM06、PWM07
 * @param  PWM_DutyCycle[in]: PWM Duty Cycle Configuration.
 * @param  PWM_OutputState[in]:PWM Output Status Configuration.
 *          - PWM_OUTPUTSTATE_DISABLE:The pin is used as a GPIO.
 *          - PWM_OUTPUTSTATE_ENABLE:The pin is used as a PWM.
 * @retval None
 */
void PWM_ComplementaryModeConfigEX(PWM_ComplementaryOutputPin_TypeDef PWM_OutputPin,
                                   uint16_t PWM_DutyCycle,
                                   PWM_OutputState_TypeDef PWM_OutputState)
{
  /* Configure the duty cycle */	
  PWM_ComplementaryModeConfig(PWM_OutputPin, PWM_DutyCycle);
  /* IO Multiplexing PWM Configuration Function */
  PWM_OutputStateConfig(PWM_OutputPin, PWM_OutputState);
  /* IO Multiplexing PWM Configuration Function */	
  PWM_OutputStateConfig(PWM_OutputPin + 1, PWM_OutputState); 
  if(PWM_OutputState == ENABLE)
  {
	/* Enable PWM */
    PWM_CmdEX(PWM_OutputPin >> 4, ENABLE); 
  }
}

/**
 * @brief  Checks whether the specified PWM flag is set or not.
 * @param  None
 * @retval PWM Interrupt Flag Status.
 *              - RESET
 *              - SET
 */
FlagStatus PWM_GetFlagStatus(void)
{
  return (bool)(PWMCON0 & 0X40);
}
/**
 * @brief  Clear PWM Interrupt Flag Status.
 * @param  None
 * @retval None
 */
void PWM_ClearFlag(void)
{
  PWMCON0 &= 0XBF;
}
/**
 * @brief  Checks whether the specified PWM flag is set or not - Extended Version
 * @param  PWM_Type[in]:PWM Source Selection
 *          - PWM0_Type:Operate PWM0
 *          - PWM2_Type:Operate PWM2
 *          - PWM3_Type:Operate PWM3
 *          - PWM4_Type:Operate PWM4
 * @retval PWM Interrupt Flag Status.
 *          - RESET
 *          - SET
 */
FlagStatus PWM_GetFlagStatusEX(PWM_Type_TypeDef PWM_Type)
{
  if((PWM_Type == PWM0_Type))
  {
    return (bool)(PWMCON0 & 0X40);
  }
	#if defined (SC95R751)
		else if(PWM_Type == PWM3_Type)
		{
			TXINX = PWM_Type;
			return (bool)(TXCON & 0x80);
		}
	#elif defined (SC95F7610B) || defined (SC95F7619B)
		else if((PWM_Type == PWM2_Type) || (PWM_Type == PWM3_Type))
		{
			TXINX = PWM_Type;
			return (bool)(TXCON & 0x80);
		}
	#else
		else if((PWM_Type == PWM2_Type) || (PWM_Type == PWM3_Type) || (PWM_Type == PWM0_Type))
		{
			TXINX = PWM_Type;
			return (bool)(TXCON & 0x80);
		}
	#endif

  return RESET;
}

/**
 * @brief  Clear PWM Interrupt Flag Status - Extended Version
 * @param  PWM_Type[in]:PWM Source Selection
 *          - PWM0_Type:Operate PWM0
 *          - PWM2_Type:Operate PWM2
 *          - PWM3_Type:Operate PWM3
 *          - PWM4_Type:Operate PWM4
 * @retval None
 */
void PWM_ClearFlagEX(PWM_Type_TypeDef PWM_Type)
{
  if((PWM_Type == PWM0_Type))
  {
    PWMCON0 &= ~0X40;
  }

	#if  defined (SC95R751)
		else if(PWM_Type == PWM3_Type)
		{
			TXINX = PWM_Type;
			TXCON &= ~0x80;
		}
	#elif defined (SC95F7610B) || defined (SC95F7619B)
		else if((PWM_Type == PWM2_Type) || (PWM_Type == PWM3_Type))
		{
			TXINX = PWM_Type;
			TXCON &= ~0x80;
		}
	#else
		else if((PWM_Type == PWM2_Type) || (PWM_Type == PWM3_Type) || (PWM_Type == PWM0_Type))
		{
			TXINX = PWM_Type;
			TXCON &= ~0x80;
		}
	#endif
}

#if !defined (SC95F7610B) && !defined (SC95F7619B)
/**
 * @brief  Obtain the Status of PWM Fault Detection Flag - Extended Version
 * @param  PWM_Type[in]:PWM Source Selection
 *          - PWM0_Type:Operate PWM0
 * @retval PWM Fault Detection Flag Status.
 *              - RESET
 *              - SET
 */
FlagStatus PWM_GetFaultDetectionFlagStatusEX(PWM_Type_TypeDef PWM_Type)
{
  if(PWM_Type == PWM0_Type)
  {
    return (bool)(PWMFLT & 0X40);
  }
  return RESET;
}

/**
 * @brief  Obtain the Status of PWM Fault Detection Flag.
 * @param  None
 * @retval PWM Fault Detection Flag Status.
 *              - RESET
 *              - SET
 */
FlagStatus PWM_GetFaultDetectionFlagStatus(void)
{
  return (bool)(PWMFLT & 0X40);
}

/**
 * @brief  Clear the Status of PWM0 Fault Detection Flag.   
 * @Note   In the latching mode, this flag can be software-cleared.
 * @param  None
 * @retval None
 */ 
void PWM_ClearFaultDetectionFlag(void)
{
  PWMFLT &= 0XBF;
}

/**
 * @brief  Clear the Status of PWM Fault Detection Flag - Extended Version   
 * @Note   In the latching mode, this flag can be software-cleared.
 * @param  PWM_Type[in]:PWM Source Selection
 *          - PWM0_Type:Operate PWM0
 * @retval None
 */
void PWM_ClearFaultDetectionFlagEX(PWM_Type_TypeDef PWM_Type)
{
  if(PWM_Type == PWM0_Type)
  {
    PWMFLT &= 0XBF;
  }
}

/**
 * @brief  Enable/Disable PWM0 Fault Detection Feature
 * @param  NewState[in]: Select Enable/Disable for Interrupt
 *          - DISABLE
 *          - ENABLE
 * @retval None
 */ 
void PWM_FaultDetectionConfig(FunctionalState NewState)
{
  if(NewState != DISABLE)
  {
    PWMFLT |= 0X80;
  }
  else
  {
    PWMFLT &= 0X7F;
  }
}

/**
 * @brief  Enable/Disable PWM Fault Detection Feature - Extended Version 
 * @param  PWM_Type[in]:PWM Source Selection
 *          - PWM0_Type:Operate PWM0
 * @param  NewState[in]: Select Enable/Disable for Interrupt
 *          - DISABLE
 *          - ENABLE
 * @retval None
 */
void PWM_FaultDetectionConfigEX(PWM_Type_TypeDef PWM_Type, FunctionalState NewState)
{
  if(PWM_Type == PWM0_Type)
  {
    if(NewState != DISABLE)
    {
      PWMFLT |= 0X80;
    }
    else
    {
      PWMFLT &= 0X7F;
    }
  }
}

/**
 * @brief  Set PWM Fault Detection Mode
 * @param  FaultDetectionMode[in]: Fault Detection Function Mode Setting: Immediate Mode/Latching Mode
 * SC95F8x1x,SC95F7x1x,SC95F8x2x,SC95F7x2x,SC95FS52x
 *          - PWM_Latch_Mode:PWM Fault Detection Mode: Latch Mode
 *          - PWM_Immediate_Mode:PWM Fault Detection Mode: Immediate Mode
 * SC95FWxx
 *          - PWM1_Latch_Mode:PWM1 Fault Detection Mode: Latch Mode
 *          - PWM1_Immediate_Mode:PWM1 Fault Detection Mode: Immediate Mode
 * SC95F8x3x,SC95F7x3x,SC95F8x6x,SC95F7x6x,SC95F8x1xB,SC95F7x1xB,SC95R602,SC95R605,SC95F8x7x,SC95F7x7x,SC95R503,SC95R506
 *          - PWM0_Latch_Mode:PWM0 Fault Detection Mode: Latch Mode
 *          - PWM0_Immediate_Mode:PWM0 Fault Detection Mode: Immediate Mode
 * @param  FaultDetectionVoltageSelect[in]: Fault Detection Level Selection
 * SC95F8x1x,SC95F7x1x,SC95F8x2x,SC95F7x2x,SC95FS52x
 *          - PWM_FaultDetectionVoltage_Low:PWM Fault Detection Low-Level Selection
 *          - PWM_FaultDetectionVoltage_high:PWM Fault Detection High-Level Selection
 * SC95F8x3x,SC95F7x3x,SC95F8x6x,SC95F7x6x,SC95F8x1xB,SC95F7x1xB,SC95R602,SC95R605,SC95F8x7x,SC95F7x7x,SC95R503,SC95R506
 *          - PWM0_FaultDetectionVoltage_Low
 *          - PWM0_FaultDetectionVoltage_high
 * SC95FWxx
 *          - PWM1_FaultDetectionVoltage_Low:PWM1 Fault Detection Low-Level Selection
 *          - PWM1_FaultDetectionVoltage_highPWM1 Fault Detection High-Level Selection
 * @param  FaultDetectionWaveFilteringTime[in]: Fault Detection Input Signal Filtering Time Selection
 * SC95F8x1x,SC95F7x1x,SC95F8x2x,SC95F7x2x,SC95FS52x
 *          - PWM_WaveFilteringTime_0us:PWM Fault Detection Input Signal Filtering Time:0us
 *          - PWM_WaveFilteringTime_1us:PWM Fault Detection Input Signal Filtering Time:1us
 *          - PWM_WaveFilteringTime_4us:PWM Fault Detection Input Signal Filtering Time:4us
 *          - PWM_WaveFilteringTime_16us:PWM Fault Detection Input Signal Filtering Time:16us
 * SC95FWxx
 *          - PWM1_WaveFilteringTime_0us:PWM1 Fault Detection Input Signal Filtering Time:0us
 *          - PWM1_WaveFilteringTime_1us:PWM1 Fault Detection Input Signal Filtering Time:1us
 *          - PWM1_WaveFilteringTime_4us:PWM1 Fault Detection Input Signal Filtering Time:4us
 *          - PWM1_WaveFilteringTime_16us:PWM1 Fault Detection Input Signal Filtering Time:16us
 * SC95F8x3x,SC95F7x3x,SC95F8x6x,SC95F7x6x,SC95F8x1xB,SC95F7x1xB,SC95R602,SC95R605,SC95F8x7x,SC95F7x7x,SC95R503,SC95R506
 *          - PWM0_WaveFilteringTime_0us:PWM0 Fault Detection Input Signal Filtering Time:0us
 *          - PWM0_WaveFilteringTime_1us:PWM0 Fault Detection Input Signal Filtering Time:1us
 *          - PWM0_WaveFilteringTime_4us:PWM0 Fault Detection Input Signal Filtering Time:4us
 *          - PWM0_WaveFilteringTime_16us:PWM0 Fault Detection Input Signal Filtering Time:16us
 * @retval None
 */
void PWM_FaultDetectionModeConfig(PWM_FaultDetectionMode_TypeDef FaultDetectionMode,
                                  PWM_FaultDetectionVoltageSelect_TypeDef FaultDetectionVoltageSelect,
                                  PWM_FaultDetectionWaveFilteringTime_TypeDef FaultDetectionWaveFilteringTime)
{
  PWMFLT = (PWMFLT & 0XC0) | FaultDetectionMode | FaultDetectionVoltageSelect |
           FaultDetectionWaveFilteringTime;
}

/**
 * @brief  Set PWM Fault Detection Mode - Extended Version 
 * @param  PWM_Type[in]:PWM Source Selection
 *          - PWM0_Type:Operate PWM0
 * @param  FaultDetectionMode[in]: Fault Detection Function Mode Setting: Immediate Mode/Latching Mode
 * SC95F8x1x,SC95F7x1x,SC95F8x2x,SC95F7x2x,SC95FS52x
 *          - PWM_Latch_Mode:PWM Fault Detection Mode: Latch Mode
 *          - PWM_Immediate_Mode:PWM Fault Detection Mode: Immediate Mode
 * SC95FWxx
 *          - PWM1_Latch_Mode:PWM1 Fault Detection Mode: Latch Mode
 *          - PWM1_Immediate_Mode:PWM1 Fault Detection Mode: Immediate Mode
 * SC95F8x3x,SC95F7x3x,SC95F8x6x,SC95F7x6x,SC95F8x1xB,SC95F7x1xB,SC95R602,SC95R605,SC95F8x7x,SC95F7x7x,SC95R503,SC95R506
 *          - PWM0_Latch_Mode:PWM0 Fault Detection Mode: Latch Mode
 *          - PWM0_Immediate_Mode:PWM0 Fault Detection Mode: Immediate Mode
 * @param  FaultDetectionVoltageSelect[in]: Fault Detection Level Selection
 * SC95F8x1x,SC95F7x1x,SC95F8x2x,SC95F7x2x,SC95FS52x
 *          - PWM_FaultDetectionVoltage_Low:PWM Fault Detection Low-Level Selection
 *          - PWM_FaultDetectionVoltage_high:PWM Fault Detection High-Level Selection
 * SC95F8x3x,SC95F7x3x,SC95F8x6x,SC95F7x6x,SC95F8x1xB,SC95F7x1xB,SC95R602,SC95R605,SC95F8x7x,SC95F7x7x,SC95R503,SC95R506
 *          - PWM0_FaultDetectionVoltage_Low
 *          - PWM0_FaultDetectionVoltage_high
 * SC95FWxx
 *          - PWM1_FaultDetectionVoltage_Low:PWM1 Fault Detection Low-Level Selection
 *          - PWM1_FaultDetectionVoltage_highPWM1 Fault Detection High-Level Selection
 * @param  FaultDetectionWaveFilteringTime[in]: Fault Detection Input Signal Filtering Time Selection
 * SC95F8x1x,SC95F7x1x,SC95F8x2x,SC95F7x2x,SC95FS52x
 *          - PWM_WaveFilteringTime_0us:PWM Fault Detection Input Signal Filtering Time:0us
 *          - PWM_WaveFilteringTime_1us:PWM Fault Detection Input Signal Filtering Time:1us
 *          - PWM_WaveFilteringTime_4us:PWM Fault Detection Input Signal Filtering Time:4us
 *          - PWM_WaveFilteringTime_16us:PWM Fault Detection Input Signal Filtering Time:16us
 * SC95FWxx
 *          - PWM1_WaveFilteringTime_0us:PWM1 Fault Detection Input Signal Filtering Time:0us
 *          - PWM1_WaveFilteringTime_1us:PWM1 Fault Detection Input Signal Filtering Time:1us
 *          - PWM1_WaveFilteringTime_4us:PWM1 Fault Detection Input Signal Filtering Time:4us
 *          - PWM1_WaveFilteringTime_16us:PWM1 Fault Detection Input Signal Filtering Time:16us
 * SC95F8x3x,SC95F7x3x,SC95F8x6x,SC95F7x6x,SC95F8x1xB,SC95F7x1xB,SC95R602,SC95R605,SC95F8x7x,SC95F7x7x,SC95R503,SC95R506
 *          - PWM0_WaveFilteringTime_0us:PWM0 Fault Detection Input Signal Filtering Time:0us
 *          - PWM0_WaveFilteringTime_1us:PWM0 Fault Detection Input Signal Filtering Time:1us
 *          - PWM0_WaveFilteringTime_4us:PWM0 Fault Detection Input Signal Filtering Time:4us
 *          - PWM0_WaveFilteringTime_16us:PWM0 Fault Detection Input Signal Filtering Time:16us
 * @retval None
 */ 
void PWM_FaultDetectionModeConfigEX(PWM_Type_TypeDef PWM_Type,
                                    PWM_FaultDetectionMode_TypeDef FaultDetectionMode,
                                    PWM_FaultDetectionVoltageSelect_TypeDef FaultDetectionVoltageSelect,
                                    PWM_FaultDetectionWaveFilteringTime_TypeDef FaultDetectionWaveFilteringTime)
{
  if(PWM_Type == PWM0_Type)
  {
    PWMFLT = (PWMFLT & 0XC0) | FaultDetectionMode | FaultDetectionVoltageSelect |
             FaultDetectionWaveFilteringTime;
  }
}
#endif

/**
 * @brief  Adjust PWM Independent Mode Duty Cycle
 * @param  PWM_OutputPin[in]:where x can be to select the PWMx peripheral.
 * SC95F8x1x,SC95F7x1x
 *          - PWM40:Select PWM40
 *          - PWM41:Select PWM41
 *          - PWM42:Select PWM42
 *          - PWM43:Select PWM43
 *          - PWM50:Select PWM50
 *          - PWM51:Select PWM51
 *          - PWM52:Select PWM52
 *          - PWM53:Select PWM53
 * SC95F8x2x,SC95F7x2x,SC95FS52x
 *          - PWM0:Select PWM0
 *          - PWM1:Select PWM1
 *          - PWM2:Select PWM2
 *          - PWM3:Select PWM3
 *          - PWM4:Select PWM4
 *          - PWM5:Select PWM5
 *          - PWM6:Select PWM6
 *          - PWM7:Select PWM7
 * SC95FWxx:
 *          - PWM00:Select PWM00
 *          - PWM01:Select PWM01
 *          - PWM02:Select PWM02
 *          - PWM03:Select PWM03
 *          - PWM04:Select PWM04
 *          - PWM05:Select PWM05
 *          - PWM06:Select PWM06
 *          - PWM07:Select PWM07
 *          - PWM20:Select PWM20
 *          - PWM21:Select PWM21
 *          - PWM22:Select PWM22
 *          - PWM23:Select PWM23
 *          - PWM24:Select PWM24
 *          - PWM25:Select PWM25
 *          - PWM26:Select PWM26
 *          - PWM27:Select PWM27
 *          - PWM30:Select PWM30
 *          - PWM31:Select PWM31
 *          - PWM32:Select PWM32
 *          - PWM33:Select PWM33
 *          - PWM34:Select PWM34
 *          - PWM35:Select PWM35
 *          - PWM36:Select PWM36
 *          - PWM37:Select PWM37
 *          - PWM40:Select PWM40
 *          - PWM41:Select PWM41
 *          - PWM42:Select PWM42
 *          - PWM43:Select PWM43
 *          - PWM50:Select PWM50
 *          - PWM51:Select PWM51
 *          - PWM52:Select PWM52
 *          - PWM53:Select PWM53
 * SC95F8x3x,SC95F7x3x,SC95F8x6x,SC95F7x6x,SC95F8x1xB,SC95F7x1xB,SC95R602,SC95R605,SC95F8x7x,SC95F7x7x,SC95R503,SC95R506
 *          - PWM00:Select PWM00
 *          - PWM01:Select PWM01
 *          - PWM02:Select PWM02
 *          - PWM03:Select PWM03
 *          - PWM04:Select PWM04
 *          - PWM05:Select PWM05
 *          - PWM06:Select PWM06
 *          - PWM07:Select PWM07
 *          - PWM20:Select PWM20
 *          - PWM21:Select PWM21
 *          - PWM30:Select PWM30
 *          - PWM31:Select PWM31
 *          - PWM40:Select PWM40
 *          - PWM41:Select PWM41
 * @param  Change_Direction[in]:PWM Direction Modification
 *          - PWM_DutyChange_Up:Increase PWM Duty Cycle
 *          - PWM_DutyChange_Dowm:Decrease PWM Duty Cycle
 * @param  DutyIncremental[in]: Modification Increment
 * @retval Return to Successful Modification Status Bit
 *          - ERROR
 *          - SUCCESS
 */
ErrorStatus PWM_IndependentMode_DutyChange(PWM_OutputPin_TypeDef PWM_OutputPin,
    PWM_DutyChange_TypeDef Change_Direction, uint16_t DutyIncremental)
{
  uint16_t tmpRegValue;
  uint16_t tmpRegAdress;
  uint16_t tmpPolarity = PWMPDL + (PWMPDH << 8);

	/* PWM0's output channel */
	if((PWM_OutputPin & 0xF0) == 0x00)
	{
		PWMCON0 &= ~0x02; // Configure as complementary mode
		tmpRegAdress = PWMREG + 6 + PWM_OutputPin;
	}
	else    /* Address of the duty cycle register for PWM2/3/4 */
	{
		tmpRegAdress = PWMREG + (PWM_OutputPin & 0x0F);
	}

	tmpRegValue = *((uint16_t xdata*)tmpRegAdress);
	if(Change_Direction == PWM_DutyChange_Up)
	{
		/* Duty Cycle Increase */
		tmpRegValue += DutyIncremental;       
	}
	else
	{
		/* Duty Cycle Decrease */
		tmpRegValue -= DutyIncremental;            
	}
	/* The counter has overflowed */
	if(tmpRegValue > tmpPolarity)
		return ERROR;
	*((uint16_t xdata*)tmpRegAdress) = tmpRegValue;    // Assign value to the duty cycle register
	return SUCCESS;
	}


/**
 * @brief  PWM Complementary Mode Duty Cycle Modification
 * @param  PWM_ComplementaryOutputPin[in]:PWMxPWMy Complementary Channel Selection.
 * SC95F8x1x,SC95F7x1x
 *          - PWM40PWM41:PWMxPWMy Complementary Channel Selection:PWM40、PWM41
 *          - PWM42PWM43:PWMxPWMy Complementary Channel Selection:PWM42、PWM43
 *          - PWM50PWM51:PWMxPWMy Complementary Channel Selection:PWM50、PWM51
 *          - PWM52PWM53:PWMxPWMy Complementary Channel Selection:PWM52、PWM53
 * SC95F8x2x,SC95F7x2x,SC95FS52x
 *          - PWM0PWM1:PWMxPWMy Complementary Channel Selection:PWM0、PWM1
 *          - PWM2PWM3:PWMxPWMy Complementary Channel Selection:PWM2、PWM3
 *          - PWM4PWM5:PWMxPWMy Complementary Channel Selection:PWM5、PWM5
 *          - PWM6PWM7:PWMxPWMy Complementary Channel Selection:PWM6、PWM7
 * SC95F8x3x,SC95F7x3x,SC95F8x6x,SC95F7x6x,SC95F8x1xB,SC95F7x1xB,SC95R602,SC95R605,SC95F8x7x,SC95F7x7x,SC95R503,SC95R506
 *          - PWM00PWM01:PWMxPWMy Complementary Channel Selection:PWM00、PWM01
 *          - PWM02PWM03:PWMxPWMy Complementary Channel Selection:PWM02、PWM03
 *          - PWM04PWM05:PWMxPWMy Complementary Channel Selection:PWM04、PWM05
 *          - PWM06PWM07:PWMxPWMy Complementary Channel Selection:PWM06、PWM07
 * @param  Change_Direction[in]:PWM Direction Modification
 *          - PWM_DutyChange_Up:Increase PWM Duty Cycle
 *          - PWM_DutyChange_Dowm:Decrease PWM Duty Cycle
 * @param  DutyIncremental[in]: Modification Increment
 * @retval Return to Successful Modification Status Bit
 *          - ERROR
 *          - SUCCESS
 */
ErrorStatus PWM_ComplementaryMode_DutyChange(PWM_ComplementaryOutputPin_TypeDef PWM_ComplementaryOutputPin,
    PWM_DutyChange_TypeDef Change_Direction, uint16_t DutyIncremental)
{
  uint16_t tmpRegValue;
  uint16_t tmpRegAdress;
  uint16_t tmpPolarity = PWMPDL + (PWMPDH << 8);
  /* PWM0 Duty Cycle Register Address */
  if((PWM_ComplementaryOutputPin & 0xF0) == 0x00)
  {
    tmpRegAdress = PWMREG + 6 + PWM_ComplementaryOutputPin;
  }
  else	/* PWM2/3/4 Duty Cycle Register Addresses */
  {
    tmpRegAdress = PWMREG + (PWM_ComplementaryOutputPin & 0x0F);
  }

  tmpRegValue = *(uint16_t xdata*)tmpRegAdress;
  if(Change_Direction == PWM_DutyChange_Up)
  {
	/* Duty Cycle Increase */
    tmpRegValue += DutyIncremental;	
  }
  else
  {
	/* Duty Cycle Decrease */
    tmpRegValue -= DutyIncremental;			
  }
  /* The counter has overflowed */
  if(tmpRegValue > tmpPolarity)
    return ERROR;
  /* Duty Cycle Register Value Assignment */
  *((uint16_t xdata*)tmpRegAdress) = tmpRegValue;
  return SUCCESS;
}

#endif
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