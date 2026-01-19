/*
 * timer.c
 *
 *  Created on: Nov 11, 2025
 *      Author: voine
 */

#include "timer.h"

void GP_TIM_Init(GP_TIM_Handle_Config_Type *pHandle)
{

	TIM_TypeDef *TIMx = pHandle->Instance;

	TIMx->PSC = pHandle->BaseConfig.Prescaler;
	TIMx->ARR = pHandle->BaseConfig.Period;

	TIMx->CR1 &= ~(TIM_CR1_DIR | TIM_CR1_CMS | TIM_CR1_CKD_Msk | TIM_CR1_ARPE);

	TIMx->CR1 |= pHandle->BaseConfig.CounterMode;
	TIMx->CR1 |= pHandle->BaseConfig.ClockDivision;
	TIMx->CR1 |= pHandle->BaseConfig.AutoReloadPreload;


	if (pHandle->OCConfig.Channel == TIM_CHANNEL_1)
	{
		TIMx->CCMR1 &= ~(TIM_CCMR1_CC1S_Msk | TIM_CCMR1_OC1M_Msk);
		TIMx->CCMR1 |= pHandle->OCConfig.OCMode;
		TIMx->CCMR1 |= pHandle->OCConfig.OCFastMode;
		TIMx->CCR1 = pHandle->OCConfig.Pulse;
		TIMx->CCER &= ~TIM_CCER_CC1P;
		TIMx->CCER |= pHandle->OCConfig.OCPolarity;
	}
	TIMx->EGR |= TIM_EGR_UG;
	TIMx->SR &= ~TIM_SR_UIF;
}


void GP_TIM_Start_PWM(TIM_TypeDef *TIMx, uint32_t Channel)
{

	if (Channel == TIM_CHANNEL_1)
	{
		TIMx->CCER |= TIM_CCER_CC1E;
	}
	TIMx->CR1 |= TIM_CR1_CEN;
}


void AD_TIM_Init(AD_TIM_Handle_Config_Type *pHandle)
{
    TIM_TypeDef *TIMx = pHandle->Instance;

    TIMx->PSC = pHandle->Config.Prescaler;
    TIMx->ARR = pHandle->Config.AutoReloadValue;

    uint32_t temp_cr1 = TIMx->CR1;

    // Clear the bits we are about to set
    temp_cr1 &= ~(TIM_CR1_DIR | TIM_CR1_OPM | TIM_CR1_URS);

    // Apply configurations using ternary operators for conciseness
    temp_cr1 |= (pHandle->Config.CounterDirection == TIM_DIR_DOWN) ? TIM_CR1_DIR : 0;
    temp_cr1 |= (pHandle->Config.OnePulseMode == TIM_OPM_ENABLE) ? TIM_CR1_OPM : 0;
    temp_cr1 |= (pHandle->Config.UpdateRequestSrc == TIM_URS_ONLY_OVERFLOW) ? TIM_CR1_URS : 0;

    TIMx->CR1 = temp_cr1; // Single write to CR1

    if(pHandle->Config.UpdateInterrupt == TIM_INTERRUPT_ENABLE)
    {
        TIMx->DIER |= TIM_DIER_UIE;
    }
}



void AD_TIM_Start_Timer(TIM_TypeDef *TIMx, uint32_t duration_ms)
{
	TIMx->ARR = duration_ms;
	TIMx->CNT = duration_ms;

	TIMx->EGR |= TIM_EGR_UG;
	TIMx->CR1 |= TIM_CR1_CEN;
}



