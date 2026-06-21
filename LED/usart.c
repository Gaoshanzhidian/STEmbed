#include "usart.h"

// 发送一个字节
void usart_SendByte(USART_TypeDef* USARTx, uint8_t data)
{
    USART_SendData(USART1, data); // 将数据写入发送寄存器
    while (USART_GetFlagStatus(USARTx, USART_FLAG_TC) == RESET)
        ;
}

// 发送字符串
void usart_SendString(USART_TypeDef* USARTx, char* str)
{
    while (*str) {
        usart_SendByte(USARTx, *str++);
    }
}

void usart1_Init_8_1_NoCheck_RT(uint32_t rate)
{
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_USART1, ENABLE);
    USART_InitTypeDef USART_InitStructure = {rate,
                                             USART_WordLength_8b,
                                             USART_StopBits_1,
                                             USART_Parity_No,
                                             USART_Mode_Rx | USART_Mode_Tx,
                                             USART_HardwareFlowControl_None};
    USART_Init(USART1, &USART_InitStructure);
    USART_Cmd(USART1, ENABLE);
}
