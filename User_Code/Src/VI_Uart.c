#include "usart.h"
#include "VI_Uart.h"
#include "stdarg.h"

//uint8_t Str_Buff[5]={0};

//发送字符串
void VI_SendString(uint8_t *String)
{
	HAL_UART_Transmit(&huart1, (uint8_t *)String, strlen(String), 10);
}
void VI_ReceiveData(uint8_t *String)
{
	HAL_UART_Receive_IT(&huart1, (uint8_t *)String, 5);
}
/*
void HAL_UART_TxCpltCallback(UART_HandleTypeDef *huart)
{
	if (huart == &huart1)
	{
		static uint8_t RxState = 0;		//定义表示当前状态机状态的静态变量
		static uint8_t pRxPacket = 0;	//定义表示当前接收数据位置的静态变量


			uint8_t RxData = USART_ReceiveData(UART4);
			/*当前状态为0，接收数据包包头*/
			/*if (RxState == 0)
			{

			}

	}
}*/

//int fputc(int ch,FILE *f)
//{
//	UART4_SendByte(ch);
//	return ch;
//}

//void UART4_Printf(char *format, ...)
//{
//	char String[100];
//	va_list arg;
//	va_start(arg,format);
//	vsprintf(String,format,arg);
//	va_end(arg);
//	UART4_SendString((uint8_t *)String);
//}

