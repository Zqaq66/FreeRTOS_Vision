#include "tim.h"                  // Device header
#include "gpio.h"
#include "Motor.h"
#include "pid.h"

extern short encoder1;
extern short encoder2;
extern short encoder3;
extern short encoder4;

#define Dead_Zone	(5)

void Set_Pwm(int motor_a,int motor_b,int motor_c,int motor_d)
{
	if(motor_a>Dead_Zone)
	{
		__HAL_TIM_SET_COMPARE(&htim1,TIM_CHANNEL_1,motor_a);
		HAL_GPIO_WritePin(AIN1_GPIO_Port,AIN1_Pin,GPIO_PIN_SET);
		HAL_GPIO_WritePin(AIN2_GPIO_Port,AIN2_Pin,GPIO_PIN_RESET);
	}else if (motor_a<-Dead_Zone)
	{
		__HAL_TIM_SET_COMPARE(&htim1,TIM_CHANNEL_1,-motor_a);
		HAL_GPIO_WritePin(AIN1_GPIO_Port,AIN1_Pin,GPIO_PIN_RESET);
		HAL_GPIO_WritePin(AIN2_GPIO_Port,AIN2_Pin,GPIO_PIN_SET);
	}else
	{
		__HAL_TIM_SET_COMPARE(&htim1,TIM_CHANNEL_1,0);
		HAL_GPIO_WritePin(AIN1_GPIO_Port,AIN1_Pin,GPIO_PIN_RESET);
		HAL_GPIO_WritePin(AIN2_GPIO_Port,AIN2_Pin,GPIO_PIN_RESET);
	}

	if(motor_b>Dead_Zone)
	{
		__HAL_TIM_SET_COMPARE(&htim1,TIM_CHANNEL_2,motor_b);
		HAL_GPIO_WritePin(BIN1_GPIO_Port,BIN1_Pin,GPIO_PIN_SET);
		HAL_GPIO_WritePin(BIN2_GPIO_Port,BIN2_Pin,GPIO_PIN_RESET);
	}else if (motor_b<-Dead_Zone)
	{
		__HAL_TIM_SET_COMPARE(&htim1,TIM_CHANNEL_2,-motor_b);
		HAL_GPIO_WritePin(BIN1_GPIO_Port,BIN1_Pin,GPIO_PIN_RESET);
		HAL_GPIO_WritePin(BIN2_GPIO_Port,BIN2_Pin,GPIO_PIN_SET);
	}else
	{
		__HAL_TIM_SET_COMPARE(&htim1,TIM_CHANNEL_2,0);
		HAL_GPIO_WritePin(BIN1_GPIO_Port,BIN1_Pin,GPIO_PIN_RESET);
		HAL_GPIO_WritePin(BIN2_GPIO_Port,BIN2_Pin,GPIO_PIN_RESET);
	}

	if(motor_c>Dead_Zone)
	{
		__HAL_TIM_SET_COMPARE(&htim1,TIM_CHANNEL_3,motor_c);
		HAL_GPIO_WritePin(CIN1_GPIO_Port,CIN1_Pin,GPIO_PIN_SET);
		HAL_GPIO_WritePin(CIN2_GPIO_Port,CIN2_Pin,GPIO_PIN_RESET);
	}else if (motor_c<-Dead_Zone)
	{
		__HAL_TIM_SET_COMPARE(&htim1,TIM_CHANNEL_3,-motor_c);
		HAL_GPIO_WritePin(CIN1_GPIO_Port,CIN1_Pin,GPIO_PIN_RESET);
		HAL_GPIO_WritePin(CIN2_GPIO_Port,CIN2_Pin,GPIO_PIN_SET);
	}else
	{
		__HAL_TIM_SET_COMPARE(&htim1,TIM_CHANNEL_3,0);
		HAL_GPIO_WritePin(CIN1_GPIO_Port,CIN1_Pin,GPIO_PIN_RESET);
		HAL_GPIO_WritePin(CIN2_GPIO_Port,CIN2_Pin,GPIO_PIN_RESET);
	}

	if(motor_d>Dead_Zone)
	{
		__HAL_TIM_SET_COMPARE(&htim1,TIM_CHANNEL_4,motor_d);
		HAL_GPIO_WritePin(DIN1_GPIO_Port,DIN1_Pin,GPIO_PIN_SET);
		HAL_GPIO_WritePin(DIN2_GPIO_Port,DIN2_Pin,GPIO_PIN_RESET);
	}else if (motor_d<-Dead_Zone)
	{
		__HAL_TIM_SET_COMPARE(&htim1,TIM_CHANNEL_4,-motor_d);
		HAL_GPIO_WritePin(DIN1_GPIO_Port,DIN1_Pin,GPIO_PIN_RESET);
		HAL_GPIO_WritePin(DIN2_GPIO_Port,DIN2_Pin,GPIO_PIN_SET);
	}else
	{
		__HAL_TIM_SET_COMPARE(&htim1,TIM_CHANNEL_4,0);
		HAL_GPIO_WritePin(DIN1_GPIO_Port,DIN1_Pin,GPIO_PIN_RESET);
		HAL_GPIO_WritePin(DIN2_GPIO_Port,DIN2_Pin,GPIO_PIN_RESET);
	}
}


//前进
void Advanced(void)
{
	Set_Pwm(100,100,100,100);
}
//慢速前进
void Slow_Advanced(void)
{
	Set_Pwm(50,50,50,50);
}
//后退
void Back(void)
{
	Set_Pwm(-100,-100,-100,-100);
}
//停止
void Stop(void)
{
	Set_Pwm(0,0,0,0);
}
//左自转
void Left(void)
{
	Set_Pwm(100,-100,-100,100);
}
//右自转
void Right(void)
{
	Set_Pwm(-100,100,100,-100);
}

void Right_Round(void)
{
	Set_Pwm(50,-50,50,-50);
}

void Left_Round(void)
{
	Set_Pwm(-50,50,-50,50);
}


