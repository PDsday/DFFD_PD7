#include "stm32f4xx.h"
#include "stm32f4xx_conf.h"
#include "ParaProcess.h"
#include "ExternPrototype.h"

volatile FLASH_Status FLASHStatus;
u16* MotoroffsetAddr;
u16* MotoroffStartAddr;
u16* MotoroffEndAddr;
u16* MotoroffEraAddr;
u16 MotoroffNum = 0;
u16 Power = 0;

u16 FlashValifyErr = 0;
u16 *UserParaAdrr[2] = {0};
u16 *DeftParaAdrr[2] = {0};
u16 UserParaValifyData[2] = {0};
u16 DeftParaValifyData[2] = {0};

bool AngleCrcErr = 0;
bool AngleCrcErr_TidyFlag = 0;
bool AngleCrcErr_VloopRunFlag = 0;

extern u8 MotorPowerOffsetCRC[6];
extern u16 MotorPowerOffsetH;
extern u16 MotorPowerOffsetL;
extern u16 MotorPowerOffsetC;
extern u16 ErrRecordDataArray[GZM_InfoNum * GZM_Num];
extern union DEFECT_FLAGH DefectFlagInH;


#define ADDR_FLASH_SECTOR_0     ((u32)0x08000000) /* Base @ of Sector 0, 16 Kbytes */
#define ADDR_FLASH_SECTOR_1     ((u32)0x08004000) /* Base @ of Sector 1, 16 Kbytes */
#define ADDR_FLASH_SECTOR_2     ((u32)0x08008000) /* Base @ of Sector 2, 16 Kbytes */
#define ADDR_FLASH_SECTOR_3     ((u32)0x0800C000) /* Base @ of Sector 3, 16 Kbytes */
#define ADDR_FLASH_SECTOR_4     ((u32)0x08010000) /* Base @ of Sector 4, 64 Kbytes */
#define ADDR_FLASH_SECTOR_5     ((u32)0x08020000) /* Base @ of Sector 5, 128 Kbytes */
#define ADDR_FLASH_SECTOR_6     ((u32)0x08040000) /* Base @ of Sector 6, 128 Kbytes */
#define ADDR_FLASH_SECTOR_7     ((u32)0x08060000) /* Base @ of Sector 7, 128 Kbytes */
#define ADDR_FLASH_SECTOR_8     ((u32)0x08080000) /* Base @ of Sector 8, 128 Kbytes */
#define ADDR_FLASH_SECTOR_9     ((u32)0x080A0000) /* Base @ of Sector 9, 128 Kbytes */
#define ADDR_FLASH_SECTOR_10    ((u32)0x080C0000) /* Base @ of Sector 10, 128 Kbytes */
#define ADDR_FLASH_SECTOR_11    ((u32)0x080E0000) /* Base @ of Sector 11, 128 Kbytes */

void FlashInit(void)
{
    FLASH_SetLatency(FLASH_Latency_2);
}

u32 GetSector(u32 Address)
{
    u32 sector = 0;

    if((Address < ADDR_FLASH_SECTOR_1) && (Address >= ADDR_FLASH_SECTOR_0))
    {
        sector = FLASH_Sector_0;
    }
    else if((Address < ADDR_FLASH_SECTOR_2) && (Address >= ADDR_FLASH_SECTOR_1))
    {
        sector = FLASH_Sector_1;
    }
    else if((Address < ADDR_FLASH_SECTOR_3) && (Address >= ADDR_FLASH_SECTOR_2))
    {
        sector = FLASH_Sector_2;
    }
    else if((Address < ADDR_FLASH_SECTOR_4) && (Address >= ADDR_FLASH_SECTOR_3))
    {
        sector = FLASH_Sector_3;
    }
    else if((Address < ADDR_FLASH_SECTOR_5) && (Address >= ADDR_FLASH_SECTOR_4))
    {
        sector = FLASH_Sector_4;
    }
    else if((Address < ADDR_FLASH_SECTOR_6) && (Address >= ADDR_FLASH_SECTOR_5))
    {
        sector = FLASH_Sector_5;
    }
    else if((Address < ADDR_FLASH_SECTOR_7) && (Address >= ADDR_FLASH_SECTOR_6))
    {
        sector = FLASH_Sector_6;
    }
    else if((Address < ADDR_FLASH_SECTOR_8) && (Address >= ADDR_FLASH_SECTOR_7))
    {
        sector = FLASH_Sector_7;
    }
    else if((Address < ADDR_FLASH_SECTOR_9) && (Address >= ADDR_FLASH_SECTOR_8))
    {
        sector = FLASH_Sector_8;
    }
    else if((Address < ADDR_FLASH_SECTOR_10) && (Address >= ADDR_FLASH_SECTOR_9))
    {
        sector = FLASH_Sector_9;
    }
    else if((Address < ADDR_FLASH_SECTOR_11) && (Address >= ADDR_FLASH_SECTOR_10))
    {
        sector = FLASH_Sector_10;
    }
    else/*(Address < FLASH_END_ADDR) && (Address >= ADDR_FLASH_SECTOR_11))*/
    {
        sector = FLASH_Sector_11;
    }

    return sector;
}

/*******************************************************************************
* 函数名 : EraseFlash_IAP
* 描  述 : 擦除BootLoader 16K扇区
* 输  入 : u32 StartAddr: 32位待擦除页起始地址；
*          u8  FlashNum:  8位待擦除Flash页数
* 输  出 : 无
* 返  回 : 0：擦除失败；1：擦除成功
*******************************************************************************/
u8 EraseFlash_IAP(u32 StartAddr, u8 FlashNum)
{
    vu32 NbrOfPage = 0x00;
    u32 EraseCounter = 0x00;
    u32 Address = StartAddr;
    FLASHStatus = FLASH_COMPLETE;

    /* 解锁FLASH编写擦除控制器 */
    FLASH_Unlock();

    /* 定义需擦除的页数 */
    NbrOfPage = FlashNum;

    /* 清除所有FLASH待处理标志 */
    FLASH_ClearFlag(FLASH_FLAG_BSY | FLASH_FLAG_EOP | FLASH_FLAG_OPERR | FLASH_FLAG_PGAERR | FLASH_FLAG_PGPERR |FLASH_FLAG_PGSERR | FLASH_FLAG_WRPERR);	
    /* 擦除FLASH页 */
    for(EraseCounter = 0; (EraseCounter < NbrOfPage) && (FLASHStatus == FLASH_COMPLETE); EraseCounter++)
    {
		FLASHStatus = FLASH_EraseSector(GetSector(Address + ((u32)FLASH_PAGE_SIZE_16K * EraseCounter)),VoltageRange_3);
    }

    /* 锁定FLASH编写擦除控制器 */
    FLASH_Lock();
    return (1);
}

/*******************************************************************************
* 函数名 : WriteHalfWordToFlash
* 描  述 : 按半字即16位写FLASH
* 输  入 : u32 StartAddr: 32位写起始地址；
*          u16* pWrData: 16位待写入数据的起始指针
*          u32 Len: 32位写数据长度
* 输  出 : 无
* 返  回 : 0：擦除失败；1：擦除成功
*******************************************************************************/
void WriteHalfWordToFlash(u32 StartAddr, u16* pWrData, u32 Len)
{
    vu32 NbrOfPage = 0x00;
    u32 Address = StartAddr;
    u16 i;
    FLASHStatus = FLASH_COMPLETE;

    /* 解锁FLASH编写擦除控制器 */
    FLASH_Unlock();

    /* 清除所有FLASH待处理标志 */
    FLASH_ClearFlag(FLASH_FLAG_BSY | FLASH_FLAG_EOP | FLASH_FLAG_OPERR | FLASH_FLAG_PGAERR | FLASH_FLAG_PGPERR |FLASH_FLAG_PGSERR | FLASH_FLAG_WRPERR);	

    /* 设置FLASH写入首地址 */
    Address = StartAddr;

    for(i = 0; ((i < Len) && (FLASHStatus == FLASH_COMPLETE)); i++)
    {
        FLASHStatus = FLASH_ProgramHalfWord(Address, pWrData[i]);   // 写FLASH
        Address  += 2;
    }

    /* 锁定FLASH编写擦除控制器 */
    FLASH_Lock();
}

/*******************************************************************************
* 函数名 : WriteOptionByteDataToFlash
* 描  述 : 按字节即8位写FLASH
* 输  入 : u32 StartAddr: 32位写起始地址
*          u16* pWrData: 8位待写入数据的起始指针
*          u32 Len: 32位写数据长度
* 输  出 : 无
* 返  回 : 0：擦除失败；1：擦除成功
*******************************************************************************/
void WriteOptionByteDataToFlash(u32 StartAddr, u8* pWrData, u32 Len)
{
    vu32 NbrOfPage = 0x00;
    //u32 EraseCounter = 0x00;
    u32 Address = StartAddr;
    u16 i;
    FLASHStatus = FLASH_COMPLETE;

    /* 解锁FLASH编写擦除控制器 */
    FLASH_Unlock();

    FLASH_ClearFlag(FLASH_FLAG_BSY | FLASH_FLAG_EOP | FLASH_FLAG_OPERR | FLASH_FLAG_PGAERR | FLASH_FLAG_PGPERR |FLASH_FLAG_PGSERR | FLASH_FLAG_WRPERR);	

    /* 设置FLASH写入首地址 */
    Address = StartAddr;

    for(i = 0; ((i < Len) && (FLASHStatus == FLASH_COMPLETE)); i++)
    {
        FLASHStatus = FLASH_ProgramByte(Address, pWrData[i]);   // 写FLASH
        Address  += 1;
    }

    /* 锁定FLASH编写擦除控制器 */
    FLASH_Lock();
}
