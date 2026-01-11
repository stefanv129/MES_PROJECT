/*
 * uart.h
 *
 *  Created on: Nov 12, 2025
 *      Author: voine
 */

#ifndef UART_H_
#define UART_H_

#include "stm32f401xe.h"
#include "stm32f4xx.h"

#define USART_RX_MODE		(0U)
#define USART_TX_MODE		(1U)
#define USART_TX_RX_MODE	(2U)

#define USART_IT_NONE		(0U)
#define USART_IT_RXNE		(1U)
#define USART_IT_TXE		(2U)
#define USART_IT_RXNE_TXE	(3U)

#define USART_BAUD_RATE_9600	(0x683)

#define USART_WORD_8B			(0U)
#define USART_WORD_9B			(1U)

#define USART_STOP_BITS_1		(0U)
#define USART_STOP_BITS_2		(1U)

#define USART_PARITY_BITS_0		(0U)

typedef struct
{
	uint32_t TransmissionMode;
	uint32_t Interrupts;
	uint32_t BaudRate;
	uint32_t WordLength;
	uint32_t StopBitNr;
	uint32_t ParityBits;

}UART_Config_Type;

typedef struct
{
	USART_TypeDef *Instance;
	UART_Config_Type BaseConfig;
}UART_Handle_Config_Type;

void UART_Init(UART_Handle_Config_Type *pHandle);
uint16_t UART_Read_Distance(USART_TypeDef *USARTx);

#endif /* UART_H_ */
