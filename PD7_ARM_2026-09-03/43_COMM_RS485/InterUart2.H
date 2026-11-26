#ifndef __INTERUART2_H
#define __INTERUART2_H

#include "InterUart.H"
#include "stm32f4xx_conf.h"
#include "ExternPrototype.h"
#include "TimeBase.h"


void InUart3_Configuration(void);
void WriteChargPara(u16 ParaCMD, u16 ParaData);
void InUart2DataProcess(void);

#endif
