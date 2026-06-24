#include "tim.h"
#include "Encoder.h"

//函数功能：把TIM2初始化为编码器接口模式

/**************************************************************************
函数功能：单位时间读取编码器计数
入口参数：定时器
返回  值：速度值
**************************************************************************/
int Read_Encoder(uint8_t TIMX)
{
	// int Encoder_TIM;
	// switch(TIMX)
	// {
	// case 2:  Encoder_TIM= __HAL_TIM_GetCounter(&htim2);break;
	// case 3:  Encoder_TIM= __HAL_TIM_GetCounter(&htim3);break;
	// case 4:  Encoder_TIM= __HAL_TIM_GetCounter(&htim4);break;
	// case 5:  Encoder_TIM= __HAL_TIM_GetCounter(&htim5);break;
	// default: Encoder_TIM=0;
	// }
	// return Encoder_TIM;
}





