#ifndef __STM32_SPI_H
#define __STM32_SPI_H

#include "stm32f4xx.h"
#include "stm32f4xx_spi.h"
#include "stm32f4xx_rcc.h"
#include "stm32f4xx_gpio.h"
#include "misc.h"

void spi1_init(void);
unsigned char SPI1_WriteRead(unsigned char mdata);

void EthInternet_Init(void);
void Write_SOCK_Data_Buffer(unsigned char s, unsigned char *dat_ptr, unsigned short size);
#endif


