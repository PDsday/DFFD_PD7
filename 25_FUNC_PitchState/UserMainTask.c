#define  USER_GLOBALS
#include "UserMainTask.h"
#include "includes.h"
#include "data.h"
#include "ExternPrototype.h"
#include "state_machine.h"
#include "InterUart2.H"
#include <stm32f4xx.h>	
	
bool CapTestFlag = 0;
bool Silicon_Controlled_Rectifier = 0;			// 0=默认开半控；1=关闭半控桥

u32 ChargeRunEnable_Delay = 0;
u32 DisCharge_Delay = 0;
u32 CapTestFinishDelay = 0;
u16 CapTestState = 0;
u8 FanOnForce = 0;								// 1=HMI强制关闭内腔风机；2=HMI强制开启内腔风机

/*******************************************************************************
* 函数名 : UserPLCInit
* 描  述 : 
* 输  入 : 无
* 输  出 : 无
* 返  回 : 无
*******************************************************************************/
void UserPLCInit(void)
{
    AddUserTask(&UserMainTask, 2, 0); 							
}

/*******************************************************************************
* 函数名 : PDO_Data_Process
* 描  述 : 
* 输  入 : 无
* 输  出 : 无
* 返  回 : 无
*******************************************************************************/	
void PDO_Data_Process(void)
{
	
}

/*******************************************************************************
* 函数名 : UserMainTask
* 描  述 : 主任务
* 输  入 : 无
* 输  出 : 无
* 返  回 : 无
*******************************************************************************/
void UserMainTask(void)
{
	//PDO_Data_Process();
}
