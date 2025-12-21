/*
 * timer.h
 *
 *  Created on: Nov 11, 2025
 *      Author: voine
 */

#ifndef TIMER_H_
#define TIMER_H_

#include "stm32f401xe.h"
#include "stm32f4xx.h"

#define DUTY_CYCLE_50	(500U)

#define TIM_CHANNEL_1	(1U)

#define TIM_CR1_UP_MODE	(0x00000000U)
#define TIM_CR1_DIV1    (0x00000000U)

#define TIM_OCMODE_PWM1 (TIM_CCMR1_OC1M_1 | TIM_CCMR1_OC1M_2)
#define TIM_CCER_POLARITY_HIGH	(0x00000000U)


#define TIM_DIR_UP              (0U)
#define TIM_DIR_DOWN            (1U)

#define TIM_OPM_DISABLE         (0U)
#define TIM_OPM_ENABLE          (1U)

#define TIM_URS_ANY_EVENT       (0U)
#define TIM_URS_ONLY_OVERFLOW   (1U)

#define TIM_INTERRUPT_DISABLE   (0U)
#define TIM_INTERRUPT_ENABLE    (1U)


typedef struct{
	uint32_t Prescaler;
	uint32_t Period;
	uint32_t CounterMode;
	uint32_t ClockDivision;
	uint32_t AutoReloadPreload;
}GP_TIM_Base_Config_Type;


typedef struct {
    uint32_t Channel;
	uint32_t OCMode;
	uint32_t Pulse;
	uint32_t OCPolarity;
	uint32_t OCFastMode;
} GP_TIM_OC_Config_Type;


typedef struct {
	TIM_TypeDef *Instance;
	GP_TIM_Base_Config_Type BaseConfig;
	GP_TIM_OC_Config_Type OCConfig;
} GP_TIM_Handle_Config_Type;


typedef struct {
    uint32_t Prescaler;         // Clock divider to set tick speed
    uint32_t AutoReloadValue;            // The ARR value (the countdown limit)
    uint32_t CounterDirection;       // Up/Down counting
    uint32_t OnePulseMode;      // Enable OPM to stop after 5 seconds
    uint32_t UpdateRequestSrc;  // Set URS to avoid "fake" interrupts
    uint32_t UpdateInterrupt;
} AD_TIM_Config_Type;

typedef struct{

	TIM_TypeDef *Instance;
	AD_TIM_Config_Type Config;
}AD_TIM_Handle_Config_Type;





void GP_TIM_Init(GP_TIM_Handle_Config_Type *pHandle);
void GP_TIM_Start_PWM(TIM_TypeDef *TIMx, uint32_t Channel);

void AD_TIM_Init(AD_TIM_Handle_Config_Type *pHandle);
void AD_TIM_Start_Timer(TIM_TypeDef *TIMx, uint32_t duration_ms);


//typedef struct
//{
//  __IO uint32_t CR1;         /*!< TIM control register 1,              Address offset: 0x00 */
//  __IO uint32_t CR2;         /*!< TIM control register 2,              Address offset: 0x04 */
//  __IO uint32_t SMCR;        /*!< TIM slave mode control register,     Address offset: 0x08 */
//  __IO uint32_t DIER;        /*!< TIM DMA/interrupt enable register,   Address offset: 0x0C */
//  __IO uint32_t SR;          /*!< TIM status register,                 Address offset: 0x10 */
//  __IO uint32_t EGR;         /*!< TIM event generation register,       Address offset: 0x14 */
//  __IO uint32_t CCMR1;       /*!< TIM capture/compare mode register 1, Address offset: 0x18 */
//  __IO uint32_t CCMR2;       /*!< TIM capture/compare mode register 2, Address offset: 0x1C */
//  __IO uint32_t CCER;        /*!< TIM capture/compare enable register, Address offset: 0x20 */
//  __IO uint32_t CNT;         /*!< TIM counter register,                Address offset: 0x24 */
//  __IO uint32_t PSC;         /*!< TIM prescaler,                       Address offset: 0x28 */
//  __IO uint32_t ARR;         /*!< TIM auto-reload register,            Address offset: 0x2C */
//  __IO uint32_t RCR;         /*!< TIM repetition counter register,     Address offset: 0x30 */
//  __IO uint32_t CCR1;        /*!< TIM capture/compare register 1,      Address offset: 0x34 */
//  __IO uint32_t CCR2;        /*!< TIM capture/compare register 2,      Address offset: 0x38 */
//  __IO uint32_t CCR3;        /*!< TIM capture/compare register 3,      Address offset: 0x3C */
//  __IO uint32_t CCR4;        /*!< TIM capture/compare register 4,      Address offset: 0x40 */
//  __IO uint32_t BDTR;        /*!< TIM break and dead-time register,    Address offset: 0x44 */
//  __IO uint32_t DCR;         /*!< TIM DMA control register,            Address offset: 0x48 */
//  __IO uint32_t DMAR;        /*!< TIM DMA address for full transfer,   Address offset: 0x4C */
//  __IO uint32_t OR;          /*!< TIM option register,                 Address offset: 0x50 */
//} TIM_TypeDef;

#endif /* TIMER_H_ */
