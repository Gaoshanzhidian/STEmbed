#ifndef __USART_H
#define __USART_H

#include "common.h"

void usart1_Init_8_1_NoCheck_RT(uint32_t rate);
void usart_SendByte(USART_TypeDef* USARTx, uint8_t data);
void usart_SendString(USART_TypeDef* USARTx, char* str);

#endif