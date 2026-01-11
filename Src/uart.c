/*
 * uart.c
 *
 *  Created on: Nov 12, 2025
 *      Author: voine
 */


#include "uart.h"


void UART_Init(UART_Handle_Config_Type *pHandle)
{
    USART_TypeDef *USARTx = pHandle->Instance;

    // 1. DISABLE USART first to allow register writing
    USARTx->CR1 &= ~USART_CR1_UE;

    // 2. Set Baud Rate (0x683 for 9600 @ 16MHz)
    USARTx->BRR = pHandle->BaseConfig.BaudRate;

    // 3. Clear and Set CR1 bits
    // We clear RE, TE, M, PCE, and PS
    USARTx->CR1 &= ~(USART_CR1_M | USART_CR1_RE | USART_CR1_TE | USART_CR1_PCE);

    // Enable Receiver
    USARTx->CR1 |= USART_CR1_RE;

    // Set Word Length
    if(pHandle->BaseConfig.WordLength == USART_WORD_9B){
        USARTx->CR1 |= USART_CR1_M;
    }

    // 4. Configure CR2: Stop Bits
    USARTx->CR2 &= ~USART_CR2_STOP;
    if(pHandle->BaseConfig.StopBitNr == USART_STOP_BITS_2){
        USARTx->CR2 |= (0x2 << USART_CR2_STOP_Pos);
    }

    // 5. FINAL STEP: Enable USART (UE)
    USARTx->CR1 |= USART_CR1_UE;
}

uint16_t UART_Read_Distance(USART_TypeDef *USARTx)
{
    uint8_t rx_buf[4];
    uint8_t checksum;
    uint16_t distance = 0;

    // 1. Synchronize: Wait for the header byte (0xFF)
    // We poll until we see the start of a packet.
    while (!(USARTx->SR & USART_SR_RXNE));
    if (USARTx->DR != 0xFF) return 0xFFFF; // Not the start of a frame

    rx_buf[0] = 0xFF;

    // 2. Read the next 3 bytes (H_DATA, L_DATA, SUM)
    for (int i = 1; i < 4; i++) {
        while (!(USARTx->SR & USART_SR_RXNE)); // Wait for byte
        rx_buf[i] = (uint8_t)(USARTx->DR & 0xFF);
    }

    // 3. Verify Checksum
    // Checksum = (Header + High + Low) & 0x00FF
    checksum = (rx_buf[0] + rx_buf[1] + rx_buf[2]) & 0xFF;

    if (checksum == rx_buf[3]) {
        // 4. Calculate distance: (H_DATA << 8) | L_DATA
        // Typecasting to uint16_t ensures the shift doesn't overflow 8 bits
        distance = ((uint16_t)rx_buf[1] << 8) | rx_buf[2];
        return distance;
    }

    return 0xFFFF; // Error: Checksum mismatch
}

