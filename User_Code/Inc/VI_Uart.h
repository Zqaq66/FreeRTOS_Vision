#ifndef __UART4_H
#define __UART4_H

//9600bps,9bits,Even Parity,2Stop Bits

#include "stdio.h"
#include <string.h>

void VI_SendString(uint8_t *String);
void VI_ReceiveData(uint8_t *String);
//void UART4_Printf(char *format, ...);

#endif
