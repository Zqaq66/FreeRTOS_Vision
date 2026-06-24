
#include "pid.h"

#include <math.h>
#include <stdlib.h>

#define Move_L (340.0f)
#define Move_W (360.0f)
#define Move_R (45.0f)

float Velocity_KP=0.99f,Velocity_KI=0.0424f,Velocity_KD=0;		//速度控制PID参数
Soft_CtrlTypeDef Ctrl_A={0},Ctrl_B={0},Ctrl_C={0},Ctrl_D={0};
Move_CalTypeDef Move_Mecanum={0};

/*void PI_Calculate(PID_CalTypeDef* pPID_x)
{
	if (pPID_x->Encoder > 800)return;
	pPID_x->Bias = pPID_x->Encoder - pPID_x->Target;	//计算偏差
	pPID_x->Output += Velocity_KP * (pPID_x->Bias - pPID_x->Last_bias)
		 + Velocity_KI * pPID_x->Bias
		 + Velocity_KD * (pPID_x->Bias - 2 * pPID_x->Last_bias + pPID_x->Prev_bias);	//增量式PID控制器
	if(pPID_x->Output>100)			pPID_x->Output=100;
	else if(pPID_x->Output<-100)	pPID_x->Output=-100;
	else if(abs(pPID_x->Output)<5)	pPID_x->Output=0;
	pPID_x->Prev_bias = pPID_x->Last_bias;
	pPID_x->Last_bias = pPID_x->Bias;		//保存上一次偏差
}*/
void Soft_Control(Soft_CtrlTypeDef* pPID_x)
{
	if (abs(pPID_x->Target - pPID_x->Output) < 20)pPID_x->Output = pPID_x->Target;
	else if (pPID_x->Target - pPID_x->Output > 0)pPID_x->Output += 20;
	else pPID_x->Output -= 20;

	if(pPID_x->Output>100)			pPID_x->Output=100;
	else if(pPID_x->Output<-100)	pPID_x->Output=-100;
	else if(abs(pPID_x->Output)<5)	pPID_x->Output=0;
}
void Macnamum_Calculate(Move_CalTypeDef* pMove)
{
	const float k1 = 1.0f,k2 = 1.0f,k3 = (Move_L + Move_W) / Move_R;
	float w0,w1,w2,w3,max_abs,scale;
	//计算原始比例
	/*w0 = k1 * pMove->vx - k2 * pMove->vy - k3 * pMove->wz;
	w1 = k1 * pMove->vx + k2 * pMove->vy + k3 * pMove->wz;
	w2 = k1 * pMove->vx - k2 * pMove->vy + k3 * pMove->wz;
	w3 = k1 * pMove->vx + k2 * pMove->vy - k3 * pMove->wz;*/
	w0 = k1 * pMove->vx + k2 * pMove->vy;
	w1 = k1 * pMove->vx - k2 * pMove->vy;
	w2 = k1 * pMove->vx - k2 * pMove->vy;
	w3 = k1 * pMove->vx + k2 * pMove->vy;
	//归一到-100~100
	max_abs = fabsf(w0);
	max_abs = fmaxf(max_abs,fabsf(w1));
	max_abs = fmaxf(max_abs,fabsf(w2));
	max_abs = fmaxf(max_abs,fabsf(w3));
	if (max_abs > 100.0f)
	{
		scale = 100.0f / max_abs;
		w0 = w0 * scale;
		w1 = w1 * scale;
		w2 = w2 * scale;
		w3 = w3 * scale;
	}
	pMove->wheel_Output[0] = (int)roundf(w1);
	pMove->wheel_Output[1] = (int)roundf(w0);
	pMove->wheel_Output[2] = (int)roundf(w2);
	pMove->wheel_Output[3] = (int)roundf(w3);
}
/*
int Incremental_PI_A(int Encoder,int Target)
{ 	
	static int Bias,Pwm,Last_bias,Prev_bias;
	Bias = Encoder - Target;	//计算偏差
	Pwm += Velocity_KP * (Bias - Last_bias)
		 + Velocity_KI * Bias
		 + Velocity_KD * (Bias - 2 * Last_bias + Prev_bias);	//增量式PID控制器
	if(Pwm>100)		Pwm=100;
	if(Pwm<-100)	Pwm=-100;
	Prev_bias = Last_bias;
	Last_bias = Bias;		//保存上一次偏差 
	return Pwm;				//增量输出
}

int Incremental_PI_B(int Encoder,int Target)
{ 	
	static int Bias,Pwm,Last_bias,Prev_bias;
	Bias = Encoder - Target;	//计算偏差
	Pwm += Velocity_KP * (Bias - Last_bias)
		 + Velocity_KI * Bias
		 + Velocity_KD * (Bias - 2 * Last_bias + Prev_bias);	//增量式PID控制器
	if(Pwm>100)		Pwm=100;
	if(Pwm<-100)	Pwm=-100;
	Prev_bias = Last_bias;
	Last_bias = Bias;		//保存上一次偏差 
	return Pwm;				//增量输出
}

int Incremental_PI_C(int Encoder,int Target)
{ 	
	static int Bias,Pwm,Last_bias,Prev_bias;
	Bias = Encoder - Target;	//计算偏差
	Pwm += Velocity_KP * (Bias - Last_bias)
		 + Velocity_KI * Bias
		 + Velocity_KD * (Bias - 2 * Last_bias + Prev_bias);	//增量式PID控制器
	if(Pwm>100)		Pwm=100;
	if(Pwm<-100)	Pwm=-100;
	Prev_bias = Last_bias;
	Last_bias = Bias;		//保存上一次偏差 
	return Pwm;				//增量输出
}

int Incremental_PI_D(int Encoder,int Target)
{ 	
	static int Bias,Pwm,Last_bias,Prev_bias;
	Bias = Encoder - Target;	//计算偏差
	Pwm += Velocity_KP * (Bias - Last_bias)
		 + Velocity_KI * Bias
		 + Velocity_KD * (Bias - 2 * Last_bias + Prev_bias);	//增量式PID控制器
	if(Pwm>100)		Pwm=100;
	if(Pwm<-100)	Pwm=-100;
	Prev_bias = Last_bias;
	Last_bias = Bias;		//保存上一次偏差 
	return Pwm;				//增量输出
}
*/