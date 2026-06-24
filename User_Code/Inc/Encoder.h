#ifndef __ENCODER_H
#define __ENCODER_H

#define ENCODER_TIM_PERIOD (uint16_t)(65535)   //不可大于65535 因为F103的定时器是16位的。

int Read_Encoder(uint8_t TIMX);

#endif
