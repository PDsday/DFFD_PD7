#include "stm32f4xx_conf.h"
#include "ExternPrototype.h"
#include "TimeBase.h"
#include "CL2351.h"
#include "IO.H"
#include "InterUart2.H"
#include "sdcard.h"
#include "w5500.h"
#include "adc_config.h"
#include "CabinetTemp.h"
#include "dac_config.h"
#include "sdio_sdcard.h"
#include "rtc.h"
#include "UserMainTask.h"
#include <stdarg.h>
#include <string.h>
#include <stdio.h>
#include "ModBusTcp.h"  
//#include "PitchSysFun.h"

extern void DSP_Programer(void);
extern void IIM42652_I2c_Bus_Init(void);
extern void MPU6050_I2c_Bus_Init(void);
extern void Programer(void);

u8  SendParaPackToDsp_Flag = 0;
u16 CANopen_EN = 0;

/*******************************************************************************
* 函数名 : RCC_Configuration 
* 描  述 : 配置不同的系统时钟
* 输  入 : 无
* 输  出 : 无
* 返  回 : 无
*******************************************************************************/
void RCC_Configuration(void)
{
    /* 允许GPIOx时钟 */
    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOA | RCC_AHB1Periph_GPIOB | RCC_AHB1Periph_GPIOC | RCC_AHB1Periph_GPIOD, ENABLE);
    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOE | RCC_AHB1Periph_GPIOF | RCC_AHB1Periph_GPIOG, ENABLE);
}

/*******************************************************************************
* 函数名 : NVIC_Configuration
* 描  述 : 配置中断向量表基地址
* 输  入 : 无
* 输  出 : 无
* 返  回 : 无
*******************************************************************************/
void NVIC_Configuration(void)
{
#ifdef  VECT_TAB_RAM
    /* Set the Vector Table base location at 0x20000000 */
    NVIC_SetVectorTable(NVIC_VectTab_RAM, 0x0);
#else  /* VECT_TAB_FLASH  */
    /* Set the Vector Table base location at 0x08000000 */
    NVIC_SetVectorTable(NVIC_VectTab_FLASH, 0x0);
#endif

    /* Configure the NVIC Preemption Priority Bits */
    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_1);		//1 bits for抢占优先级;3 bits for子优先级
}

void ReadDspStatus(void)
{
    static u16 cnt0 = 0;
    static u16 cnt1 = 0;

    while((cnt0 < 50) && (cnt1 < 50))
    {
        if(GPIO_ReadInputDataBit(GPIOD, GPIO_Pin_5) == 1)	//读PA.2口
        {
            cnt1 ++;
            cnt0 = 0;
        }
        else
        {
            cnt1 = 0;
            cnt0 ++;
        }
    }

    if(cnt0 >= 50)
    {
        SendParaPackToDsp_Flag = 0;		//ARM冷复位
    }
    else if(cnt1 >= 50)
    {
        SendParaPackToDsp_Flag = 1;		//ARM热复位
    }

    cnt0 = 0;
    cnt1 = 0;
}

void HwInit(void)
{
    RCC_Configuration();				//配置系统时钟
    NVIC_Configuration();				//配置优先级
	
 	PWR_PVDLevelConfig(PWR_PVDLevel_7);	
 	PWR_PVDCmd(ENABLE);
 	
 	{
 		u32 Delay = 0;
 		u32 PVDLevel_Cnt = 0;			//电压检测器计数器
 		
 		while (PVDLevel_Cnt < 2777)
 		{	
 			if ((PWR_GetFlagStatus(PWR_FLAG_PVDO) != RESET))
 			{
 				PVDLevel_Cnt = 0;
 			}
 			else
 			{
 				PVDLevel_Cnt ++;
 			}
 			
 			Delay = (long long)Delay * 20 * 22 / 8 / 13 / 19;
 		}
 	}
	
	GPIO_Configuration();				//GPIO口配置
	
	CL2351_GPIO_Configuration();
	
	{
		u32 Delay = 0;
		u32 j = 0;
		
		while ((READ_DSP_PROGRAMER == 0) && (j++ < 100002));		//TAG
		{		
			Delay = (long long)Delay * 20 * 26 / 1 / 27 / 11;
			
			if (j > 100000)		
			{
				Programer();
				while (1);
			}
		}
	}
	
// 	PWR3_Configuration();				//PWR3口配置
// 	
// 	{
// 		u32 Delay = 0;
// 		u32 PWR3_Cnt = 0;
// 		
// 		while (PWR3_Cnt < 277)
// 		{	
// 			if (READ_PWR3 == 0)
// 			{
// 				PWR3_Cnt = 0;
// 			}
// 			else
// 			{
// 				PWR3_Cnt ++;
// 			}
// 			
// 			Delay = (long long)Delay * 20 * 22 / 8 / 17 / 8;
// 		}
// 	}

    GPIO_Configuration1();
    ReadDspStatus();
    TIM3_Configuration();				
	//TIM4_Configuration(); 	//待改为PF.13				
    TIM5_Configuration();				
	TIM7_Configuration();				
    ExUart1_Configuration();			
    InUart_Configuration();				
    InUart3_Configuration();				
    //SSI_Configuration();				
    ADC_Configuration();	
	CabinetTempAdTable_Select();		//按芯片厂商(GD/ST)切换PT100分度表	
    SD_Card_Init();						
    //My_RTC_Init();	
	//PVD_Init();
}

void SwInit(void)
{
    ParaInit();							//内部参数初始化
	My_RTC_Init();
	//Sd_CardReErrData_Int();
	//ReadErrRecord(); 					//上电调出一次历史故障
	IIM42652_I2c_Bus_Init();    		//Gyro_IIM42652
}

u32 cpu_sr = 0;
u32 Isr_Test = 0;
void SysINit(void)
{
    CPU_CRITICAL_ENTER();      	// 关总中断
    HwInit();
    SwInit();

    //if (ReadPara(CAN_SEL))
	if (CANAddr)
    {
        CommuType = CANopen;   	// 设置通讯方式为CANopen
        CANopen_EN = 1;        	// CANopen打开
    }
    else
    {
        CommuType =  CAN232;   	// 设置通讯方式为CAN232
        CANopen_EN = 0;        	// CANopen关闭
    }
	
    CPU_CRITICAL_EXIT();        // 开总中断

	Ethernet_Init();
	ModBus_Function_Init();
	
    if (CANopen_EN)
    {
        canInit(500);          									// Initialize the CAN/CANopen bus	ReadPara(CAN232_BAUD)
        initTimer();                    						// Start timer for the CANopen stack
        setNodeId (&FD_ObjDict_Data, CANAddr);					// Init the Node ID
        setState(&FD_ObjDict_Data, Initialisation);				// Init the state ji
		
		UserPLCInit();
    }
    else
    {
        canInit(500); 											
    }
}

u8 CANBus_Init(u8 tmpNodeID, u16 bitrate)
{
    canInit(500);
    return (1);
}
