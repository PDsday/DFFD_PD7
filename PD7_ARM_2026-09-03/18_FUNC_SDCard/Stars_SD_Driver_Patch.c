#include "stm32f4xx.h"
#include   "sdio_sdcard.h"
#include "ExternPrototype.h"
/*用于sdio初始化的结构体*/
//SDIO_InitTypeDef SDIO_InitStructure;
extern SDIO_CmdInitTypeDef SDIO_CmdInitStructure;
extern SDIO_DataInitTypeDef SDIO_DataInitStructure;

unsigned int read_card_status = 0;


unsigned int Read_Error_times = 0;

unsigned int card_status[10] = {0};
unsigned int SDIO_status[10] = {0};
unsigned int  SDIO_DCTRL[10] = {0};
void Get_SD_Status(unsigned char i)
{
    u32 status;
    unsigned int time_out = 0;


    // 获取一次SDCard的状态

    SDIO_ClearFlag(SDIO_STATIC_FLAGS);

    SDIO_CmdInitStructure.SDIO_Argument = (unsigned int)(SDCardInfo.RCA << 16); // 发送ACMD6,短响应,参数:10,4位;00,1位.
    SDIO_CmdInitStructure.SDIO_CmdIndex = SD_CMD_SEND_STATUS;
    SDIO_CmdInitStructure.SDIO_Response = SDIO_Response_Short;
    SDIO_CmdInitStructure.SDIO_Wait = SDIO_Wait_No;
    SDIO_CmdInitStructure.SDIO_CPSM = SDIO_CPSM_Enable;
    SDIO_SendCommand(&SDIO_CmdInitStructure);

    time_out = 0xFFFF;
    while (time_out)
    {
        time_out--;
        status = SDIO->STA;
        if (status & ((1 << 0) | (1 << 2) | (1 << 6)))
            break; // CRC错误/命令响应超时/已经收到响应(CRC校验成功)
    }

    SDIO_ClearFlag(SDIO_STATIC_FLAGS);

    card_status[i] = SDIO->RESP1;
}

void update_sdio_status(unsigned char i)
{
	SDIO_DCTRL[i] = SDIO->DCTRL;
    SDIO_status[i] = SDIO->STA;
	SDIO_ClearFlag(SDIO_STATIC_FLAGS);
}

//void update_to_desktop()
//{
//	ReadPara(ARM_RESERVE_PARA_833) = card_status[1]>>16;
//	ReadPara(ARM_RESERVE_PARA_834) = card_status[1];
//	ReadPara(ARM_RESERVE_PARA_835) = card_status[2]>>16;
//	ReadPara(ARM_RESERVE_PARA_836) = card_status[2];
//	ReadPara(ARM_RESERVE_PARA_837) = card_status[3]>>16;
//	ReadPara(ARM_RESERVE_PARA_838) = card_status[3];
//	ReadPara(ARM_RESERVE_PARA_839) = card_status[4]>>16;
//	ReadPara(ARM_RESERVE_PARA_840) = card_status[4];
//	
//	ReadPara(ARM_RESERVE_PARA_833) = SDIO_DCTRL[1]>>16;
//	ReadPara(ARM_RESERVE_PARA_834) = SDIO_DCTRL[1];
//	
//	ReadPara(ARM_RESERVE_PARA_835) = SDIO_DCTRL[2]>>16;
//	ReadPara(ARM_RESERVE_PARA_836) = SDIO_DCTRL[2];
//	
//	ReadPara(ARM_RESERVE_PARA_837) = SDIO_DCTRL[3]>>16;
//	ReadPara(ARM_RESERVE_PARA_838) = SDIO_DCTRL[3];
//	
//	ReadPara(ARM_RESERVE_PARA_839) = SDIO_DCTRL[4]>>16;
//	ReadPara(ARM_RESERVE_PARA_840) = SDIO_DCTRL[4];
//}


// 返回0有效，CMD13用于获取Card状态，仅在Card空闲有效
unsigned char SD_SEND_CMD13()
{
    u32 status;
    unsigned int time_out = 0;
    unsigned int card_status = 0;

    SDIO_ClearFlag(SDIO_STATIC_FLAGS);

    SDIO_CmdInitStructure.SDIO_Argument = (unsigned int)(SDCardInfo.RCA << 16); // 发送ACMD6,短响应,参数:10,4位;00,1位.
    SDIO_CmdInitStructure.SDIO_CmdIndex = SD_CMD_SEND_STATUS;
    SDIO_CmdInitStructure.SDIO_Response = SDIO_Response_Short;
    SDIO_CmdInitStructure.SDIO_Wait = SDIO_Wait_No;
    SDIO_CmdInitStructure.SDIO_CPSM = SDIO_CPSM_Enable;
    SDIO_SendCommand(&SDIO_CmdInitStructure);

    time_out = 0xFFFF;
    while (time_out)
    {
        time_out--;
        status = SDIO->STA;
        if (status & ((1 << 0) | (1 << 2) | (1 << 6)))
            break; // CRC错误/命令响应超时/已经收到响应(CRC校验成功)
    }

    // R1b响应同R1，区别在于Card处于忙状态

    if (SDIO_GetFlagStatus(SDIO_FLAG_CTIMEOUT) != RESET) // 响应超时
    {
        return SD_CMD_RSP_TIMEOUT;
    }

    // CSD的回应包含CSD和CRC7
    if (SDIO_GetFlagStatus(SDIO_FLAG_CCRCFAIL) != RESET) // CRC错误
    {
        return SD_CMD_CRC_FAIL;
    }

    if (SDIO->RESPCMD != SD_CMD_SEND_STATUS)
    {
        return SD_ILLEGAL_CMD; // 命令不匹配
    }

    SDIO_ClearFlag(SDIO_STATIC_FLAGS);

    // 判断Card状态
    card_status = SDIO->RESP1;
	read_card_status = card_status;
    // 19位后全为Card错误位，确认无错误
    if ((card_status & 0xFFF80000) != 0)
    {
        // Card有错误状态
        return SD_ERROR; // 返回一个SD卡标准错误
    }

    return SD_OK; // 携带card状态
}


// 设置操作块大小CMD16，默认设置512字节，手动设置作为保险手段，返回R1响应
unsigned char SD_SEND_CMD16()
{
    u32 status;
    unsigned int time_out = 0;
    unsigned int card_status = 0;

    SDIO_ClearFlag(SDIO_STATIC_FLAGS);
    SDIO_CmdInitStructure.SDIO_Argument = 512; // 发送CMD16,短响应,参数:10,4位;00,1位.
    SDIO_CmdInitStructure.SDIO_CmdIndex = SD_CMD_SET_BLOCKLEN;
    SDIO_CmdInitStructure.SDIO_Response = SDIO_Response_Short;
    SDIO_CmdInitStructure.SDIO_Wait = SDIO_Wait_No;
    SDIO_CmdInitStructure.SDIO_CPSM = SDIO_CPSM_Enable;
    SDIO_SendCommand(&SDIO_CmdInitStructure);

    time_out = 0xFFFF;
    while (time_out)
    {
        time_out--;
        status = SDIO->STA;
        if (status & ((1 << 0) | (1 << 2) | (1 << 6)))
            break; // CRC错误/命令响应超时/已经收到响应(CRC校验成功)
    }

    if (SDIO_GetFlagStatus(SDIO_FLAG_CTIMEOUT) != RESET) // 响应超时
    {
        return SD_CMD_RSP_TIMEOUT;
    }

    // CSD的回应包含CSD和CRC7
    if (SDIO_GetFlagStatus(SDIO_FLAG_CCRCFAIL) != RESET) // CRC错误
    {
        return SD_CMD_CRC_FAIL;
    }

    if (SDIO->RESPCMD != SD_CMD_SET_BLOCKLEN)
    {
        return SD_ILLEGAL_CMD; // 命令不匹配
    }

    SDIO_ClearFlag(SDIO_STATIC_FLAGS);

    // 判断Card状态
    card_status = SDIO->RESP1;
	read_card_status = card_status;
    // 19位后全为Card错误位，确认无错误
    if ((card_status & 0xFFF80000) != 0)
    {
        // Card有错误状态
        return SD_ERROR; // 返回一个SD卡标准错误
    }

    return SD_OK; // 携带card状态
}

// 返回0有效，设置读取一块区域的数据
unsigned int SD_SEND_CMD17(unsigned int addr)
{
    u32 status;
    unsigned int time_out = 0;
    unsigned int card_status = 0;

    SDIO_ClearFlag(SDIO_STATIC_FLAGS);
    SDIO_CmdInitStructure.SDIO_Argument = addr; // 发送CMD17,短响应,参数:10,4位;00,1位.
    SDIO_CmdInitStructure.SDIO_CmdIndex = SD_CMD_READ_SINGLE_BLOCK;
    SDIO_CmdInitStructure.SDIO_Response = SDIO_Response_Short;
    SDIO_CmdInitStructure.SDIO_Wait = SDIO_Wait_No;
    SDIO_CmdInitStructure.SDIO_CPSM = SDIO_CPSM_Enable;

    SDIO_SendCommand(&SDIO_CmdInitStructure);

    time_out = 0xFFFF;
    while (time_out)
    {
        time_out--;
        status = SDIO->STA;
        if (status & ((1 << 0) | (1 << 2) | (1 << 6)))
            break; // CRC错误/命令响应超时/已经收到响应(CRC校验成功)
    }

    if (SDIO_GetFlagStatus(SDIO_FLAG_CTIMEOUT) != RESET) // 响应超时
    {
        return SD_CMD_RSP_TIMEOUT;
    }

    // CSD的回应包含CSD和CRC7
    if (SDIO_GetFlagStatus(SDIO_FLAG_CCRCFAIL) != RESET) // CRC错误
    {
        return SD_CMD_CRC_FAIL;
    }

    if (SDIO->RESPCMD != SD_CMD_READ_SINGLE_BLOCK)
    {
        return SD_ILLEGAL_CMD; // 命令不匹配
    }

    SDIO_ClearFlag(SDIO_STATIC_FLAGS);

    // 判断Card状态
    card_status = SDIO->RESP1;
    read_card_status = card_status;

    // 19位后全为Card错误位，确认无错误
    if ((card_status & 0xFFF80000) != 0)
    {
        // Card有错误状态
        return SD_ERROR; // 返回一个SD卡标准错误
    }

    return SD_OK; // 携带card状态
}

// 返回1正常 读写流通过DMA实现,调用后直接启动DMA
unsigned char SDIO_DMA_Config(u32 *mbuf, u32 bufsize, u32 dir)
{
    unsigned short Deintwait = 0xffff;

    DMA_InitTypeDef DMA_InitStructure;

    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_DMA2, ENABLE); // 使能GPIOC,GPIOD DMA2时钟
	//DMA_StructInit(&DMA_InitStructure);
	//DMA_Init(DMA2_Stream3, &DMA_InitStructure);
    while (DMA_GetCmdStatus(DMA2_Stream3) != DISABLE)
    {
        Deintwait--;

        if (Deintwait == 0)
        {
            return 0; // DMA无法就绪
        }
    }

    DMA_DeInit(DMA2_Stream3);

    DMA_InitStructure.DMA_Channel = DMA_Channel_4;                          // 通道选择
    DMA_InitStructure.DMA_PeripheralBaseAddr = (u32)&SDIO->FIFO;            // DMA外设地址
    DMA_InitStructure.DMA_Memory0BaseAddr = (u32)mbuf;                      // DMA 存储器0地址
    DMA_InitStructure.DMA_DIR = dir;                                        // 存储器到外设模式
    DMA_InitStructure.DMA_BufferSize = 0;                                   // 数据传输量
    DMA_InitStructure.DMA_PeripheralInc = DMA_PeripheralInc_Disable;        // 外设非增量模式
    DMA_InitStructure.DMA_MemoryInc = DMA_MemoryInc_Enable;                 // 存储器增量模式
    DMA_InitStructure.DMA_PeripheralDataSize = DMA_PeripheralDataSize_Word; // 外设数据长度:32位
    DMA_InitStructure.DMA_MemoryDataSize = DMA_MemoryDataSize_Word;         // 存储器数据长度:32位
    DMA_InitStructure.DMA_Mode = DMA_Mode_Normal;                           // 使用普通模式
    DMA_InitStructure.DMA_Priority = DMA_Priority_VeryHigh;                 // 最高优先级
    DMA_InitStructure.DMA_FIFOMode = DMA_FIFOMode_Enable;                   // FIFO使能
    DMA_InitStructure.DMA_FIFOThreshold = DMA_FIFOThreshold_Full;           // 全FIFO
    DMA_InitStructure.DMA_MemoryBurst = DMA_MemoryBurst_INC4;               // 外设突发4次传输
    DMA_InitStructure.DMA_PeripheralBurst = DMA_PeripheralBurst_INC4;       // 存储器突发4次传输
    DMA_Init(DMA2_Stream3, &DMA_InitStructure);                             // 初始化DMA Stream

    DMA_FlowControllerConfig(DMA2_Stream3, DMA_FlowCtrl_Peripheral); // 外设流控制

    SDIO_DMACmd(ENABLE);
    DMA_Cmd(DMA2_Stream3, ENABLE); // 开启DMA传输

    return 1;
}

// 重写的SD卡读取函数
unsigned char New_SD_ReadBlock(u8 *buf, unsigned int addr, u16 blksize)
{

    unsigned int status = 0;
	unsigned int timeout = 0x000FFFFF;
    // 固定为标准2.0卡，卡容量1GB
    SDIO->DCTRL = 0; // 数据控制寄存器清零，关闭DMA，未启用SDIO中断

    // 先读取一遍SD卡的状态
    if (SD_SEND_CMD13() == 0)
    {
        // 此时Card Status应当处于 Trans status，对应Card Status寄存器的 【12：9】bit为 0100b,同时第8为 Ready for Data置位（总线缓冲区空）
        if (read_card_status == 0x00000900)
        {

            // 发送CMD16，设置Block size 512(实际上默认也是512字节)
            if (SD_SEND_CMD16() == 0)
            {
                // ARM状态设置位IDLE
                SDIO_DataInitStructure.SDIO_DataBlockSize = SDIO_DataBlockSize_512b; // 清除DPSM状态机配置
                SDIO_DataInitStructure.SDIO_DataLength = blksize;
                SDIO_DataInitStructure.SDIO_DataTimeOut = 0xFFFFFFFF;
                SDIO_DataInitStructure.SDIO_DPSM = SDIO_DPSM_Enable;
                SDIO_DataInitStructure.SDIO_TransferDir = SDIO_TransferDir_ToSDIO;
                SDIO_DataInitStructure.SDIO_TransferMode = SDIO_TransferMode_Block;
                SDIO_DataConfig(&SDIO_DataInitStructure);
                // 发送CMD17，读取一块区域数据
                if (SD_SEND_CMD17(addr) == 0)
                {
                    SDIO->DCTRL |= 1 << 3;                                        // SDIO DMA使能
                    SDIO_ClearFlag((u32)0x000007FF);                              // 清除SDIO标志位，避免影响判断
                    SDIO_DMA_Config((u32 *)buf, 512, DMA_DIR_PeripheralToMemory); // DMA未开启中断

                    while (((DMA2->LISR & (1 << 27)) == RESET) && (timeout>0)) // 判断ARM硬件传输完成标注
                    {
						timeout--;
                        status = SDIO->STA; // 判断SDIO 状态寄存器
                        if (status & ((1 << 0) | (1 << 2) |(1<< 3)))
						{
							timeout = 0;
							break; // CRC错误/命令响应超时/数据超时(CRC校验成功)
						}
						//else if(status & (( 1 << 8)|(1<<10)|))
                            
                    }

                    SDIO_ClearFlag((u32)0x000007FF); // 清除SDIO标志位，避免影响判断
                    return 0;
                }
            }
        }
    }
    return 1;
}

