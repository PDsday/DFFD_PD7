#include "boot_upgrader.h"

extern void (*TEST_HARDFAULT_Ptr)(void);
extern bool IS_HARDFAULT_HANDLER;

// extern unsigned int stacked_r0;  // 压栈的 r0
// extern unsigned int stacked_r1;  // 压栈的 r1
// extern unsigned int stacked_r2;  // 压栈的 r2
// extern unsigned int stacked_r3;  // 压栈的 r3
// extern unsigned int stacked_r12; // 压栈的 r12
extern unsigned int stacked_lr;  // 压栈的 lr
extern unsigned int stacked_pc;  // 压栈的 pc
extern unsigned int stacked_psr; // 压栈的 psr

extern unsigned char NVIC_MFSR_Value;
extern unsigned char NVIC_BFSR_Value;
extern unsigned short NVIC_UFSR_Value;
extern unsigned int NVIC_FASR_Value;

/*******************PD7-App固件信息，用于刷机上位机识别bin文件，限制刷机****************************/
const char Hardware_Ver[] __attribute__((at(0x8026120 + 0x20))) = "PD7_App: 1.0.0";
const char Compiler_Date[] __attribute__((at(0x8026120 + 0x40))) = "Date:"__DATE__;
const char Compiler_Time[] __attribute__((at(0x8026120 + 0x60))) = "Time:"__TIME__;
/***************************************************************/

extern unsigned char IP_Addr[4]; // 本机IP地址
extern u8 EraseFlash_IAP(u32 StartAddr, u8 FlashNum);

extern bool ENPO;

// 从APP程序跳转Boot程序
static void Jump_bootloader()
{
    unsigned short IP_H = (unsigned short)IP_Addr[0] * 256 + (unsigned short)IP_Addr[1];
    unsigned short IP_L = (unsigned short)IP_Addr[2] * 256 + (unsigned short)IP_Addr[3];
    unsigned short Upate_Flag[4] = {APP_UPGRADER_Flag, APP_UPGRADER_Flag, IP_H, IP_L};

    CPU_CRITICAL_ENTER();                                           // 关中断
    EraseFlash_IAP((u32)APP_UPGRADER_FLAG_ADDRESS, 1);              // 擦除刷机标志所在扇区
    WriteHalfWordToFlash(APP_UPGRADER_FLAG_ADDRESS, Upate_Flag, 4); // 写入扇区（写入刷机标志位）
                                                                    // WriteOptionByteDataToFlash(, u8* pWrData, u32 Len)
                                                                    // 写入APP设定的IP地址，Boot初始化IP时采用此地址
                                                                    // 软复位

    if (((*(uint32_t *)INFLASH_ADDR_BOOTLOAD) & 0x2FFE0000) == 0x20000000) // 检查栈顶地址是否合法,查看参考手册内存章节的SRAM小节
    {
        __set_FAULTMASK(1);
        NVIC_SystemReset();
    }
}

// 以太网入口
// 自定义 以太网ModBus解析 0x11功能码(仿0x10功能码)，用于进入以太网刷机
void Fuction_11_Analysis(void)
{
    unsigned char i = 0;
    u16 cmd = TcpModbusRcv[13] * 256 + TcpModbusRcv[14];
    switch (cmd)
    {
    case 0x0001: // 上位机访问当前ARM的状态，回复0x0001,告知上位机当前处于APP程序
        // 封装回复帧（数据原样回复，上位机只判断 是否符合ModBus协议格式，以及处理字是否为 0x0001）
        TcpModbusSnd[0] = TcpModbusRcv[0];
        TcpModbusSnd[1] = TcpModbusRcv[1];
        TcpModbusSnd[2] = 0x00;
        TcpModbusSnd[3] = 0x00;
        TcpModbusSnd[4] = 0x00;
        TcpModbusSnd[5] = 0x06;
        TcpModbusSnd[6] = TcpModbusRcv[6];
        TcpModbusSnd[7] = 0x11;
        TcpModbusSnd[8] = TcpModbusRcv[8];
        TcpModbusSnd[9] = TcpModbusRcv[9];
        if (IS_HARDFAULT_HANDLER == false)
        {
            TcpModbusSnd[10] = TcpModbusRcv[10];
            TcpModbusSnd[11] = TcpModbusRcv[11];
        }
        else
        {
            // 返回0x0002代表进入了硬件中断
            TcpModbusSnd[10] = 0x00;
            TcpModbusSnd[11] = 0x02;
        }
        lenTCP = 12;

        break;
    case 0xaa55: // 上位机通知ARM跳转Boot，不做回复
        /* code */
		if (ENPO == 0)		//2026-01-07 enpo限位才允许以太网升级，避免升级握手阶段与DSP通讯故障，DSP自主收桨 
		{
			Jump_bootloader();
		}
        break;
    case 0x0002:

        // APP中的硬件中断测试，测试完成删除
        if (IS_HARDFAULT_HANDLER == false) // 主动进入硬件中断
        {
            // 1、例子1 空指针引发的硬件中断
            //  TEST_HARDFAULT_Ptr();

            // 2、栈区溢出引发的硬件中断（爆栈），堆区爆炸类似
            //int data[3], i;
            //for (i = 0; i < 1000000000; i++)
            //{
            //    data[i] = 1;
            //}
        }
        else	//已触发硬件中断，返回硬件中断前捕获的堆栈信息
        {
            // 封装回复帧 处于硬件中断回复0xFF,并携带指针数据
            TcpModbusSnd[0] = TcpModbusRcv[0];
            TcpModbusSnd[1] = TcpModbusRcv[1];
            TcpModbusSnd[2] = 0x00;
            TcpModbusSnd[3] = 0x00;
            TcpModbusSnd[4] = 0x00;
            TcpModbusSnd[5] = 0x06;
            TcpModbusSnd[6] = TcpModbusRcv[6];
            TcpModbusSnd[7] = 0x11;
            TcpModbusSnd[8] = TcpModbusRcv[8];
            TcpModbusSnd[9] = TcpModbusRcv[9];
            TcpModbusSnd[10] = 0x00;
            TcpModbusSnd[11] = 0xFF;

            // 携带数据
            {
                // 回复lr寄存器数值
                TcpModbusSnd[12] = (u8)((stacked_lr & 0xFF000000) >> 24);
                TcpModbusSnd[13] = (u8)((stacked_lr & 0x00FF0000) >> 16);
                TcpModbusSnd[14] = (u8)((stacked_lr & 0x0000FF00) >> 8);
                TcpModbusSnd[15] = (u8)((stacked_lr & 0x000000FF));

                // 回复pc寄存器数值
                TcpModbusSnd[16] = (u8)((stacked_pc & 0xFF000000) >> 24);
                TcpModbusSnd[17] = (u8)((stacked_pc & 0x00FF0000) >> 16);
                TcpModbusSnd[18] = (u8)((stacked_pc & 0x0000FF00) >> 8);
                TcpModbusSnd[19] = (u8)((stacked_pc & 0x000000FF));

                // NVIC寄存器参数
                TcpModbusSnd[21] = (u8)((NVIC_MFSR_Value & 0xFF));

				TcpModbusSnd[20] = (u8)((NVIC_BFSR_Value & 0xFF));	
							
                TcpModbusSnd[22] = (u8)((NVIC_UFSR_Value & 0xFF00) >> 8);
                TcpModbusSnd[23] = (u8)((NVIC_UFSR_Value & 0x00FF) >> 0);

                TcpModbusSnd[24] = (u8)((NVIC_FASR_Value & 0xFF000000) >> 24);
                TcpModbusSnd[25] = (u8)((NVIC_FASR_Value & 0x00FF0000) >> 16);
                TcpModbusSnd[26] = (u8)((NVIC_FASR_Value & 0x0000FF00) >> 8);
                TcpModbusSnd[27] = (u8)((NVIC_FASR_Value & 0x000000FF));
                
            }
            // 携带数据
            lenTCP = 28;
        }

        break;
    case 0x0003:    //复位主ARM
        __set_FAULTMASK(1);
        NVIC_SystemReset();
        break;
    case 0x0004:    //获取Boot版本
        
        
		TcpModbusSnd[0] = TcpModbusRcv[0];
        TcpModbusSnd[1] = TcpModbusRcv[1];
        TcpModbusSnd[2] = 0x00;
        TcpModbusSnd[3] = 0x00;
        TcpModbusSnd[4] = 0x00;
        TcpModbusSnd[5] = 0x06;
        TcpModbusSnd[6] = TcpModbusRcv[6];
        TcpModbusSnd[7] = 0x11;
        TcpModbusSnd[8] = TcpModbusRcv[8];
        TcpModbusSnd[9] = TcpModbusRcv[9];
        TcpModbusSnd[10] = 0x00;
        TcpModbusSnd[11] = 0xFF;
		
		for(i=0;i<15;i++)
		{
			TcpModbusSnd[12+i] =  *(__IO uint16_t*)(0x08004020 + i);
		}
		
		 lenTCP = 27;
        break;
    default:
        /* code */ // 不认识的处理字,不做任何操作
        break;
    }
}
