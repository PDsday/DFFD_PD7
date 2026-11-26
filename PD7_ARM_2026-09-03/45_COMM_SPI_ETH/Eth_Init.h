#ifndef __ETH_INIT_H
#define __ETH_INIT_H


#include "ModBusTcp.h"
#include "W5500.h"
#include "CH394Q.h"
#include "CH394Q_NET.h"
#include "CH394Q_SPI.h"
#include "stm32_spi.h"

void CH394Q_Handle(unsigned char *Recv_buff);
void My_CH394Q_SocketInterrupt(unsigned char *recv_buff);
#endif
