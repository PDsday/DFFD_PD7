#ifndef _BOOT_UPGRADER_H
#define __BOOT_UPGRADER_H

#include "stm32f4xx.h"
#include "stm32f4xx_flash.h"
#include "ModBusTcp.h"

#define APP_UPGRADER_Flag 0x5A5A            //升级标志
#define APP_UPGRADER_FLAG_ADDRESS 0x0800C000    //升级标志所在FLash地址
#define APP_VERSION_MESSAGE (APP_UPGRADER_FLAG_ADDRESS + 0x20)
#define APP_DATE_MESSAGE (APP_UPGRADER_FLAG_ADDRESS + 0x40)
#define APP_COMPILER_TIME (APP_UPGRADER_FLAG_ADDRESS + 0x60)
#define INFLASH_ADDR_BOOTLOAD 0x08000000    //Boot地址

void Fuction_11_Analysis(void);

#endif



