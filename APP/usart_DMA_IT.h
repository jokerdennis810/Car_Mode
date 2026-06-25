#ifndef usart_DMA_IT_H
#define usart_DMA_IT_H

#include "main.h"


//**全局变量**********
#define Buff_Size 200
extern unsigned char RX_USART[Buff_Size];
extern unsigned char TX_USART[Buff_Size];


//**********全局变量**



void usart_DMA_IT_Init(void);


void UART1_IRQHandler(void);




#endif

