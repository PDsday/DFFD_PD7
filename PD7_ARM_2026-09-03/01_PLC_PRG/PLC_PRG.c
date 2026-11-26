/******************************************************************************
 XXXX 版权所有（C）All rights reserved.
 文件名：PLC_PRG.c
 创建人：XXX                 创建日期：
 修订人：XXX                 修订日期：
 描述： 
 1、
 2、
******************************************************************************/

#include "ExternPrototype.h"
#include "IO.h"
#include "stm32f4xx.h"
#include "PLC_PRG.h" 

/*******************************************************************************
* 函数名 : UserTask_1ms
* 描  述 : 二次开发任务调度，周期1ms
* 输  入 : 无
* 输  出 : 无
* 返  回 : 无
*******************************************************************************/
void UserTask_1ms(void)
{
	//<二次开发编程示例>
		
	if (ReadPara(CHARG_V_FEEDBACK) >= 440) 	//超级电容电压大于440VDC，则OD0输出高电平
	{
		OD0  = TRUE;
	}
	else									//超级电容电压小于440VDC，则OD0输出低电平
	{
		OD0  = FALSE;
	}
	
	if (ReadPara(MOTO_TEMP) >= 50) 			//电机温度大于50°，则OD1输出高电平
	{
		OD1  = TRUE;		
	}
	else									//电机温度小于50°，则OD1输出低电平
	{
		OD1  = FALSE;
	}

	/*
	if (...)
	{
		OD2  = TRUE;
		OD3  = FALSE;
		OD4  = TRUE;
		OD5  = FALSE;
		OD6  = TRUE;
		OD7  = FALSE; 
		OD8  = TRUE;
		OD9  = FALSE;
		OD10 = TRUE;
		OD11 = FALSE;
		OD12 = TRUE;
		OD13 = FALSE;							//O13对应安全继电器REL	
		OD14 = TRUE;
		OD15 = FALSE;
	}
	*/
	
	/*
	二次开发常用到的读属性数据：
	ReadPara(PITCH_ANGLE)					//桨叶角度					0.01°
	ReadPara(PITCH_SPEED);           		//桨叶转速					0.01°/S
	ReadPara(ACTUALTORQUE);					//输出转矩					0.1NM	
	ReadPara(C_VOL)							//母线电压					0.1VDC
	ReadPara(CHARG_V_FEEDBACK);       		//超容电压					0.1VDC
	ReadPara(CHARG_I_FEEDBACK);       		//充电电流					0.1A
	ReadPara(MOTO_TEMP);                	//电机温度					0.1℃
	ReadPara(IGBT_TEMP);             		//IGBT温度					0.1℃
	ReadPara(TEMP1);		              	//PT1温度					0.1℃
	ReadPara(TEMP2);		              	//PT2温度					0.1℃
	ReadPara(TEMP3);		              	//PT3温度					0.1℃
	ReadPara(TEMP4);		              	//PT4温度					0.1℃
	ReadPara(DI_STA)						//DI低16位输入口状态
	ReadPara(DIH_STA)						//DI高16位输入口状态
	ReadPara(DEFECT_CODE)					//驱动器故障码
	*/
	
	/*
	二次开发常用到的写属性数据：
	Controlword;							//控制字
	Target_position;						//位置给定 					0.01°
	ProfileVel;								//位置环下的速度限制值		0.01°/S
	Target_velocity ;						//手动模式下的速度给定		0.01°/S
	ChargeVoltageSet;  						//充电电压设定,				0.1V
	ChargeCurrentSet;  						//充电电流设定,				0.1A
	*/
}

/*******************************************************************************
* 函数名 : UserTask_5ms
* 描  述 : * 描  述 : 二次开发任务调度，周期5ms
* 输  入 : 无
* 输  出 : 无
* 返  回 : 无
*******************************************************************************/
void UserTask_5ms(void)
{
	//二次开发编程
}

/*******************************************************************************
* 函数名 : UserTask_10ms
* 描  述 : * 描  述 : 二次开发任务调度，周期10ms
* 输  入 : 无
* 输  出 : 无
* 返  回 : 无
*******************************************************************************/
void UserTask_10ms(void)
{
	//二次开发编程
}

/*******************************************************************************
* 函数名 : UserTask_1000ms
* 描  述 : * 描  述 : 二次开发任务调度，周期1000ms
* 输  入 : 无
* 输  出 : 无
* 返  回 : 无
*******************************************************************************/
void UserTask_1000ms(void)
{
	//二次开发编程
}
