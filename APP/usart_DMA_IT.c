#include "usart_DMA_IT.h"
#include "usart.h"
#include "dma.h"
#include "stm32f1xx_hal_dma.h"
#include "stm32f1xx_it.h"
#include <string.h>
#include <stdio.h>
#include "tim.h"
//#include "OLED.h"

unsigned char RX_Buff[Buff_Size];
unsigned char RX_USART[Buff_Size];
unsigned char TX_USART[Buff_Size];


//**外部引入句柄**********//在IT.c中可见
extern DMA_HandleTypeDef hdma_usart1_rx;
extern DMA_HandleTypeDef hdma_usart1_tx;
extern UART_HandleTypeDef huart1;
//**********外部引入句柄**



void usart_DMA_IT_Init(void)
{
	HAL_UARTEx_ReceiveToIdle_DMA(&huart1,(uint8_t*)RX_Buff,Buff_Size);//打开空闲中断
	 __HAL_DMA_DISABLE_IT(&hdma_usart1_rx, DMA_IT_TC);//关闭DMA中断
	 __HAL_DMA_DISABLE_IT(&hdma_usart1_rx, DMA_IT_HT);
	 __HAL_DMA_DISABLE_IT(&hdma_usart1_rx, DMA_IT_TE);

}


void USART1_IRQHandler(void)//串口中断总入口
{
	if (__HAL_UART_GET_FLAG(&huart1, UART_FLAG_IDLE)==SET)//等于HAL_UART_IdleCallback(UART_HandleTypeDef *huart)//但是Callback函数一般在HAL_UART_IRQHandler(&huart1);中被处理才可调用，会慢一点
  {
    __HAL_UART_CLEAR_IDLEFLAG(&huart1);
    HAL_UART_DMAStop(&huart1);

		memcpy(RX_USART,RX_Buff,Buff_Size);
    memset(RX_Buff,0,Buff_Size);
  
		//此处增加处理

		
//	HAL_UART_Transmit_DMA(&huart1,TX_USART,Buff_Size);
		//此处增加处理
		
		HAL_UARTEx_ReceiveToIdle_DMA(&huart1,(uint8_t*)RX_Buff,Buff_Size);//从新赋值DMA可运输字节数
	}

  
	//其他中断（如接收非空RXNE、发送完成TXE等）交给HAL库处理
  HAL_UART_IRQHandler(&huart1);
}



