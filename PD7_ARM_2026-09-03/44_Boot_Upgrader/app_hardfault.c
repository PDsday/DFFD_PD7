#include "app_hardfault.h"
#include "stm32f4xx.h"
#include "W5500.h"
#include "stdbool.h"
#include "ModBusTcp.h"

bool IS_HARDFAULT_HANDLER = false;

void (*TEST_HARDFAULT_Ptr)(void); // 空指针

// 方案1：
// 修改启动文件，将此函数调用在进入HardFault之前，RTOS方案
/*
HardFault_Handler\
            PROC
            IMPORT  hard_fault_handler_c    ;函数声明
            MOVS r0, #4                     ;判断主栈指针还是进程栈指针
            MOV r1, LR
            TST r0, r1
            BEQ stacking_used_MSP           ;如果是主栈指针
            MRS R0, PSP                     ;否则是进程栈指针,把进程栈指针地址付给 R0
            B get_LR_and_branch             ;跳转到 HardFault 中断程序
stacking_used_MSP
            MRS R0, MSP                     ;把主栈指针地址赋给 R0
get_LR_and_branch
            MOV R1, LR

            BL hard_fault_handler_c
            ENDP
*/
#define NVIC_MFSR (u8 *)0xE000ED28 /* 存储错误寄存器地址 */
#define NVIC_BFSR (u8 *)0xE000ED29 /* 总线错误寄存器地址 */
#define NVIC_UFSR (u16 *)0xE000ED2A /* 用法错误寄存器地址 */
#define NVIC_FASR (u32 *)0xE000ED2C /* 硬件错误寄存器地址 */

//unsigned int stacked_r0;  // 压栈的 r0
//unsigned int stacked_r1;  // 压栈的 r1
//unsigned int stacked_r2;  // 压栈的 r2
//unsigned int stacked_r3;  // 压栈的 r3
//unsigned int stacked_r12; // 压栈的 r12

unsigned char NVIC_MFSR_Value = 0;
unsigned char NVIC_BFSR_Value = 0;
unsigned short NVIC_UFSR_Value = 0;
unsigned int NVIC_FASR_Value = 0;


unsigned int stacked_lr;  // 压栈的 lr
unsigned int stacked_pc;  // 压栈的 pc
unsigned int stacked_psr; // 压栈的 psr


void HardFault_Handler_C(unsigned int *hardfault_args, unsigned lr_value)
{
    //stacked_r0 = ((unsigned int)hardfault_args[0]);
    //stacked_r1 = ((unsigned int)hardfault_args[1]);
    //stacked_r2 = ((unsigned int)hardfault_args[2]);
    //stacked_r3 = ((unsigned int)hardfault_args[3]);
    //stacked_r12 = ((unsigned int)hardfault_args[4]);
    stacked_lr = ((unsigned int)hardfault_args[5]);
    stacked_pc = ((unsigned int)hardfault_args[6]);
    stacked_psr = ((unsigned int)hardfault_args[7]);

    NVIC_BFSR_Value = *(NVIC_BFSR);
    NVIC_MFSR_Value = *(NVIC_MFSR);
    NVIC_UFSR_Value = *(NVIC_UFSR);
    NVIC_FASR_Value = *(NVIC_FASR);

    IS_HARDFAULT_HANDLER = true;

		Ethernet_Init();
		ModBus_Function_Init();
    while (1)
    {
        W5500_Handle();
    }
}

// 方案2 设置硬件中断捕获NVIC寄存器，无系统方案
// 硬件中断
void HardFault_Handler(void)
{

    IS_HARDFAULT_HANDLER = true;

    while (1)
    {
    }
}


