/*
 * gpio.h
 *
 *  Created on: Nov 12, 2025
 *      Author: voine
 */

#ifndef GPIO_H_
#define GPIO_H_

#include "stm32f401xe.h"
#include "stm32f4xx.h"

#define GPIO_STATE_DISABLE	(0U)
#define GPIO_STATE_ENABLE	(1U)

#define GPIO_PIN_0	(0U)
#define GPIO_PIN_1	(1U)
#define GPIO_PIN_2	(2U)
#define GPIO_PIN_3  (3U)
#define GPIO_PIN_4  (4U)
#define GPIO_PIN_5  (5U)
#define GPIO_PIN_6  (6U)
#define GPIO_PIN_7  (7U)
#define GPIO_PIN_8  (8U)
#define GPIO_PIN_9  (9U)
#define GPIO_PIN_10  (10U)


#define GPIO_MODE_INPUT			(0U)
#define GPIO_MODE_OUTPUT		(1U)
#define GPIO_MODE_AF			(2U)

#define GPIO_IT_TRIGGER_NONE	(0U)
#define GPIO_IT_TRIGGER_RT		(1U)
#define GPIO_IT_TRIGGER_FT		(2U)
#define GPIO_IT_TRIGGER_RT_FT	(3U)

#define GPIO_OTYPE_PP			(0U)
#define GPIO_OTYPE_OD			(1U)

#define GPIO_OSPEED_LOW			(0U)
#define GPIO_OSPEED_MEDIUM		(1U)
#define GPIO_OSPEED_HIGH		(2U)
#define GPIO_OSPEED_VERY_HIGH	(3U)


#define GPIO_PUPDR_NONE			(0U)
#define GPIO_PUPDR_PU			(1U)
#define GPIO_PUPDR_PD			(2U)


#define GPIO_AF2  				(2U)
#define GPIO_AF7  				(7U)


typedef struct
{
	uint32_t GPIO_Pin_Number;
	uint32_t GPIO_Mode;
	uint32_t GPIO_IT_Trigger;
	uint32_t GPIO_Output_Type;
	uint32_t GPIO_Output_Speed;
	uint32_t GPIO_PUPDR;
	uint32_t GPIO_AF;
}GPIO_Config_Type;


void GPIO_Init(GPIO_TypeDef  *GPIOx, GPIO_Config_Type *pGPIO_Config);
void GPIO_Write_Pin(GPIO_TypeDef *GPIOx, uint8_t PinNumber, uint8_t State);
void GPIO_Toggle_Pin(GPIO_TypeDef *GPIOx, uint8_t PinNumber);
uint8_t GPIO_Read_Pin(GPIO_TypeDef *GPIOx, uint8_t PinNumber);

//typedef struct
//{
//  __IO uint32_t MODER;    /*!< GPIO port mode register,               Address offset: 0x00      */
//  __IO uint32_t OTYPER;   /*!< GPIO port output type register,        Address offset: 0x04      */
//  __IO uint32_t OSPEEDR;  /*!< GPIO port output speed register,       Address offset: 0x08      */
//  __IO uint32_t PUPDR;    /*!< GPIO port pull-up/pull-down register,  Address offset: 0x0C      */
//  __IO uint32_t IDR;      /*!< GPIO port input data register,         Address offset: 0x10      */
//  __IO uint32_t ODR;      /*!< GPIO port output data register,        Address offset: 0x14      */
//  __IO uint32_t BSRR;     /*!< GPIO port bit set/reset register,      Address offset: 0x18      */
//  __IO uint32_t LCKR;     /*!< GPIO port configuration lock register, Address offset: 0x1C      */
//  __IO uint32_t AFR[2];   /*!< GPIO alternate function registers,     Address offset: 0x20-0x24 */
//} GPIO_TypeDef;

#endif /* GPIO_H__H_ */
