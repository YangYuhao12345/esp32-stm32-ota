#ifndef __USART_H
#define __USART_H

#include "stm32f10x.h"                  // Device header


void USART1_Init(void);
void USART1_SendChar(char ch);
void USART1_SendString(const char *str);
uint8_t USART1_GetCharTimeout(char *ch, uint32_t timeout);
void USART1_WaitTxComplete(void);
void USART1_SendHex32(uint32_t value);
void USART1_SendHex8(uint8_t data);
void USART1_FlushRx(void);

#endif
