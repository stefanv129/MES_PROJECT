/*
 * gpio.c
 *
 *  Created on: Nov 12, 2025
 *      Author: voine
 */

#include "gpio.h"



void GPIO_Init(GPIO_TypeDef *GPIOx, GPIO_Config_Type *pGPIO_Config)
{

	uint8_t position = pGPIO_Config->GPIO_Pin_Number;

	uint32_t mode_mask = 0x3U << (position * 2);
	GPIOx->MODER &= ~mode_mask; // CLEAR existing bits
	GPIOx->MODER |= (pGPIO_Config->GPIO_Mode << (position * 2));

	if(pGPIO_Config->GPIO_Mode == GPIO_MODE_INPUT && pGPIO_Config->GPIO_IT_Trigger != GPIO_IT_TRIGGER_NONE)
	{
		RCC->APB2ENR |= RCC_APB2ENR_SYSCFGEN;
		(void)RCC->APB2ENR;

		uint8_t exti_reg_index = position / 4;
		uint8_t exti_bit_offset = (position % 4) * 4;
		uint8_t port_code = ((uint32_t)GPIOx - (uint32_t)GPIOA_BASE) / 0x0400;

		SYSCFG->EXTICR[exti_reg_index] &= ~(0xF << exti_bit_offset);
		SYSCFG->EXTICR[exti_reg_index] |=  (port_code << exti_bit_offset);



		if(pGPIO_Config->GPIO_IT_Trigger == GPIO_IT_TRIGGER_RT)
		{
			EXTI->FTSR &= ~(1 << position);
			EXTI->RTSR |= (1 << position);
		}
		else if(pGPIO_Config->GPIO_IT_Trigger == GPIO_IT_TRIGGER_FT)
		{
			EXTI->RTSR &= ~(1 << position);
			EXTI->FTSR |= (1 << position);
		}
		else if(pGPIO_Config->GPIO_IT_Trigger == GPIO_IT_TRIGGER_RT_FT)
		{
			EXTI->FTSR |= (1 << position);
			EXTI->RTSR |= (1 << position);
		}
		EXTI->IMR |= (1 << position);
		//EXTI->PR |= (1 << position);//didnt happen?
	}

	uint32_t otype_mask = 0x1U << position;
	GPIOx->OTYPER &= ~otype_mask; // CLEAR existing bit
	GPIOx->OTYPER |= (pGPIO_Config->GPIO_Output_Type << position);

	uint32_t speed_mask = 0x3U << (position * 2);
	GPIOx->OSPEEDR &= ~speed_mask; // CLEAR existing bits
	GPIOx->OSPEEDR |= (pGPIO_Config->GPIO_Output_Speed << (position * 2));

	uint32_t pupd_mask = 0x3U << (position * 2);
	GPIOx->PUPDR &= ~pupd_mask; // CLEAR existing bits
	GPIOx->PUPDR |= (pGPIO_Config->GPIO_PUPDR << (position * 2));

	if(pGPIO_Config->GPIO_Mode == GPIO_MODE_AF){
        uint32_t af_mask = 0xFUL << ((position % 8) * 4);

		if(position <= 7){
            GPIOx->AFR[0] &= ~af_mask; // CLEAR 4 bits
			GPIOx->AFR[0] |= (pGPIO_Config->GPIO_AF << ((position % 8) * 4));
		}
		else // position 8-15
		{
            GPIOx->AFR[1] &= ~af_mask; // CLEAR 4 bits
			GPIOx->AFR[1] |= (pGPIO_Config->GPIO_AF << ((position - 8) * 4));
		}
	}
}

void GPIO_Write_Pin(GPIO_TypeDef *GPIOx, uint8_t PinNumber, uint8_t State)
{
	if(State)
	{
		GPIOx->ODR |= (1 << PinNumber);
	}
	else
	{
		GPIOx->ODR &= ~(1 << PinNumber);
	}
}

void GPIO_Toggle_Pin(GPIO_TypeDef *GPIOx, uint8_t PinNumber)
{
	GPIOx->ODR ^= (1 << PinNumber);
}

uint8_t GPIO_Read_Pin(GPIO_TypeDef *GPIOx, uint8_t PinNumber)
{
    uint8_t bit_value;

    // Mask the IDR register with the pin position
    if ((GPIOx->IDR & (1 << PinNumber))) {
        bit_value = 1; // Pin is HIGH
    } else {
        bit_value = 0; // Pin is LOW
    }

    return bit_value;
}




