#ifndef __PID_H
#define __PID_H
#include <stdint.h>

/*typedef struct
{
    int Encoder;
    int Target;
    int Output;
    int Bias;
    int Last_bias;
    int Prev_bias;
}PID_CalTypeDef;*/
typedef struct
{
    int Target;
    int Output;
}Soft_CtrlTypeDef;
typedef struct
{
    int8_t vx;
    int8_t vy;
    int8_t wz;
    int wheel_Output[4];
}Move_CalTypeDef;
extern Soft_CtrlTypeDef Ctrl_A,Ctrl_B,Ctrl_C,Ctrl_D;
extern Move_CalTypeDef Move_Mecanum;
extern float Velocity_KP,Velocity_KI,Velocity_KD;	//速度控制PID参数

void Soft_Control(Soft_CtrlTypeDef* pPID_x);
void Macnamum_Calculate(Move_CalTypeDef* pMove);

#endif
