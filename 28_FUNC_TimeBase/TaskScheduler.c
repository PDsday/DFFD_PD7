#include "ExternPrototype.h"
#include "TaskScheduler.h"
#include "TimeBase.h"
#include "math.h"
#include "InterUart.H"
#include "sdio_sdcard.h"
#include "sdcard.h"
#include <stm32f4xx.h>
#include "InterUart.H"
#include "stdlib.h"
#include "CabinetTemp.h"
#include "stm32f4xx_i2c.h"
#include "iim42652.h"
#include "mpu6050.h"

extern s16	GetCabinetTemp1(u8 CabNum);
extern s16	GetCabinetTemp(u8 CabNum);
union DEFECT_FLAGH DefectFlagInH;				//H故障源
union DEFECT_FLAGH DefectCodeH;					//H故障码最终输出
union DEFECT_FLAGM DefectFlagInM;				//M故障源
union DEFECT_FLAGM DefectCodeM;					//M故障码最终输出

bool DO8_OverLoad_Flag = 0;
bool OverPosition = 0;						
bool TimeBase_3Secon_ForDO8 = 0;
bool TimeBase_5Secon_ForDO8 = 0;
bool TimeBase_3Secon_ForFan0Err = 0;
bool TimeBase_3Secon_ForFan1Err = 0;
bool I2C_Err_Flag = 0;

u16 GyroTime = 0;
u16 DefectCodeH_RstTimes = 10; 				//H故障码手动模式下的自复位次数设置 默认10次
u16 DefectCodeH_RstCnt[16] = {0};			//H故障码手动模式下的自复位当前剩余次数
u16 DefectCodeH_AutoRst_Delay = 2000; 		//H故障码手动模式下的自复位时间间隔设置 默认2s
u16 DefectCodeH_RstDelay[16] = {1000};		//H故障码手动模式下的自复位当前剩余时间间隔

u16 DefectCodeM_RstTimes = 10; 				//M故障码手动模式下的自复位次数设置 默认10次
u16 DefectCodeM_RstCnt[16] = {0};			//M故障码手动模式下的自复位当前剩余次数
u16 DefectCodeM_AutoRst_Delay = 2000;  		//M故障码手动模式下的自复位时间间隔设置 默认2s
u16 DefectCodeM_RstDelay[16] = {1000}; 		//M故障码手动模式下的自复位当前剩余时间间隔

u8 ChargeSaveFlag = 0;	
u16 Display_Cnt = 0;
u16 DO8_OverLoad_Cnt = 0;
s32 Angle_Old = 0x0;
s32 Angle = 0x0;
u64 ServerFault = 0;
s16 Pt100Temp[5] = {0};
u16 Pt100Channel = 0;
s16 Current_actual_value;
u16 DC_link_circuit_voltage;
s16 PcuEncoderActValue;
s16 PcuActVelocity;

extern s32 PosReg;
extern u8 InUartErrFlag;
extern s16 FastVol;
extern u16 DSPErrCode;
extern u16 ChargeRunEnable;
extern u16 SaveMode;
extern u8 Init_flag;
extern u8 Init_flag1;
extern u8 Init_flag2;
extern u8 Init_flag3;
extern u16 DSP_Status;
extern u16 CrcPassFlag;
extern u16 MotoOffLineFlag;
extern u8 InUart2ErrFlag;
extern u16 FlashValifyErr;
extern u16 VsetTemp;
extern u16 VfebTemp;
extern bool Fan0ErrFlag;
extern bool Fan1ErrFlag;
extern bool PWR1;
extern bool ENPO;
extern bool Reset;
extern bool ErrReset_Stars;
extern bool PitchAngleSet;
extern union DI_STATUS DIStatus;

/*******************************************************************************
* 函数名 : Task2
* 描  述 : 500us调用周期
* 输  入 : 无
* 输  出 : 无
* 返  回 : 无
*******************************************************************************/
void Task2(void)							
{
    if (SlowTimeBaseFlag.bit.SLOW)						// 1ms
    {
        {
            static long Cvol_Total = 0;
            static u16 Cvol_Cnt=0;

            if(ReadPara(CAN_MXVOL_FIR))
            {
                Cvol_Total += FastVol;	 							
                Cvol_Cnt++;
                if (Cvol_Cnt == ReadPara(CAN_MXVOL_FIR))
                {
                    DC_link_circuit_voltage = Cvol_Total / Cvol_Cnt;
                    Cvol_Total = 0;
                    Cvol_Cnt = 0;
                }
                else if(Cvol_Cnt > ReadPara(CAN_MXVOL_FIR))
                {
                    Cvol_Cnt = 0;
                    Cvol_Total = 0;
                }
            }
            else													
            {
                DC_link_circuit_voltage = FastVol;
            }
        }
		
		{
			static s32 FilData = 0;
			static s32 FilTemp = 0;
			static s32 FilBuf = 0;
			s32 FilCnt = 5;

			FilCnt  = ReadPara(CAN_SPEED_FIR); 
			FilTemp = (s32)((s16)VfebTemp);
			FilTemp = FilTemp + FilBuf - FilData;
			FilBuf  = FilTemp % FilCnt;
			FilTemp = FilTemp / FilCnt;
			FilData += FilTemp;

			PcuActVelocity = (s16)FilData;								// 桨叶速度反馈，精度0.01°/S
			ReadPara(PITCH_SPEED) = PcuActVelocity;	
		}
		
		if (GyroTime ++< 9)
        {       	
			IIM42652_Handle();		//if (MPU_ChipFlag == 1) 
			//MPU6050_Handle();		//if (MPU_ChipFlag == 0)
        }
        else
        {
            	GyroTime = 0;
        }
		
        SlowTimeBaseFlag.bit.SLOW=0;
    }

    ExUartOverHandel();												//与上位机通讯超时处理
    InUartOverHandel();												//与DSP通讯超时处理
    ChangePara();
}

/*******************************************************************************
* 函数名 : Task10ms
* 描  述 : 
* 输  入 : 无
* 输  出 : 无
* 返  回 : 无
*******************************************************************************/
void Task10ms(void)
{
    double DataBuf = 0;
    static s32 VOL_Sum0 = 0;
    static u16 AIX_Cnt0 = 0;
    static s32 VOL_Sum1 = 0;
    static u16 AIX_Cnt1 = 0;
	
    ADC_SoftwareStartConv(ADC3);

    VOL_Sum0 += ADC_ConvValue[9];
    AIX_Cnt0++;
    if (AIX_Cnt0 == 50)
    {
        if (ReadPara(IN1_SEL) == 0)									//AI0接-10V~+10V模拟电压输入
        {
            AI0_VOLIN;

            VOL_Sum0 = VOL_Sum0 / AIX_Cnt0;
            VOL_Sum0 = 28193 - VOL_Sum0 + (s16)ReadPara(CAP_VOLT_OFFSET); 		
            VOL_Sum0 = VOL_Sum0 * (u16)ReadPara(CAP_VOLT_SCALE) * 10 / 655215; 
        }
        else														//AI0接-20mA~+20mA模拟电流输入
        {
            AI0_CULIN;

            VOL_Sum0 = VOL_Sum0 / AIX_Cnt0;
            VOL_Sum0 = 28193 - VOL_Sum0 + (s16)ReadPara(CAP_VOLT_OFFSET); 		
            VOL_Sum0 = VOL_Sum0 * (u16)ReadPara(CAP_VOLT_SCALE) * 20 / 655215; 	
			if (VOL_Sum0 < 400)
			{
				VOL_Sum0 = 400;										//显示范围4~20mA
			}
        }

        ReadPara(CAP_VOLT) = VOL_Sum0;
        ReadPara(ANALOG_IN0) = VOL_Sum0;
        VOL_Sum0 = 0;
        AIX_Cnt0 = 0;
    }

    VOL_Sum1 += ADC_ConvValue[8];
    AIX_Cnt1++;
    if (AIX_Cnt1 == 51)												//与AI1错开一个周期
    {
        if (ReadPara(IN2_SEL) == 0)									//AI1接-10V~+10V模拟电压输入
        {
            AI1_VOLIN;

            VOL_Sum1 = VOL_Sum1 / AIX_Cnt1;
            VOL_Sum1 = 28193 - VOL_Sum1 + (s16)ReadPara(AI1P_OFFSET); 			
            VOL_Sum1 = VOL_Sum1 * (u16)ReadPara(AI1P_SCALE) * 10 / 655215; 	
			VOL_Sum1 = -VOL_Sum1;
        }
        else														//AI1接-20mA~+20mA模拟电流输入
        {
            AI1_CULIN;

            VOL_Sum1 = VOL_Sum1 / AIX_Cnt1;
            VOL_Sum1 = 28193 - VOL_Sum1 + (s16)ReadPara(AI1P_OFFSET); 			
            VOL_Sum1 = VOL_Sum1 * (u16)ReadPara(AI1P_SCALE) * 20 / 655215;
			VOL_Sum1 = -VOL_Sum1;
			if (VOL_Sum1 < 400)
			{
				VOL_Sum1 = 400;										//显示范围4~20mA
			}
        }

        ReadPara(AI1P_DISP) = VOL_Sum1;
        VOL_Sum1 = 0;
        AIX_Cnt1 = 0;
    }
	
	if (Pt100Channel < 4)
	{
		Pt100Channel ++;
	}
	else
	{
		Pt100Channel = 0;
	}
	
	Pt100Temp[Pt100Channel] = GetCabinetTemp(Pt100Channel);
	
	WritePara(TEMP0, Pt100Temp[0]);  								// X2A:01-02 		T0
	WritePara(TEMP1, Pt100Temp[1]);  								// X2A:03-04 		T1
	WritePara(TEMP2, Pt100Temp[2]);  								// X2B:10-22 		T2
	WritePara(TEMP3, Pt100Temp[3]);  								// X2B:11-23 		T3

	if (ReadPara(CAN_CURRE_FIR))
	{
		DataBuf = (s32)((s16)MoutValue[3]);
		DataBuf *= ReadPara(MAX_I);
		DataBuf *= 10;
		DataBuf /= 0x6c00;
		if (DataBuf > 32767) // 限幅
		{
			DataBuf = 32767;
		}
		else if (DataBuf < -32767)
		{
			DataBuf = -32767;
		}
		{
			// 滤波
			static s32 FilData = 0;
			static s32 FilTemp = 0;
			static s32 FilBuf = 0;
			s32 FilCnt = 0;

			FilCnt  = ReadPara(CAN_CURRE_FIR); // 取滤波常数
			FilTemp = DataBuf;

			FilTemp = FilTemp + FilBuf - FilData;
			FilBuf  = FilTemp % FilCnt;
			FilTemp = FilTemp / FilCnt;
			FilData += FilTemp;

			Current_actual_value = (s16)FilData;
		}
	}
	
	PcuEncoderActValue = PosReg;							//精度0.01°  		
	ReadPara(PITCH_ANGLE) = PcuEncoderActValue;
	ReadPara(PITCH_ANGLE1) = PcuEncoderActValue/100;

    Angle = PcuEncoderActValue;										

    {
        static u16 cnt = 0;
        cnt++;

        if (cnt > 20)													//10ms * 20 = 200ms
        {
            if (((labs(Angle) / 100) >= ReadPara(OVER_POSITION)) && (ReadPara(WORK_MOD) == 1))		//当前桨叶角度绝对值大于门槛值且当前为位置环模式
            {
                if ((ReadPara(SYS_ST_CODE) & 0x0004) == 0x0004)			//运行时才进行位置超限判断
                {
					//if (labs(DspSet) > labs(Angle))					
					{	
						OverPosition = 1;
					}
                }
            }
            else
            {
                OverPosition = 0;
            }

            Angle_Old = Angle;
            cnt = 0;
        }

		if (Reset)
        {
            OverPosition = 0;											//复位指令可强行清除桨叶位置累加超限故障
        }
    }

	EraseErrRecord();													//擦除
}

/*******************************************************************************
* 函数名 : Read_DO8_State
* 描  述 : 读DO8状态
* 输  入 : 无
* 输  出 : 无
* 返  回 : 无
*******************************************************************************/
void Read_DO8_State(void)
{
	if ((READ_DO8FEB) && (DO8_OverLoad_Cnt < 100))			
	{													
		DO8_OverLoad_Cnt ++;
	}
	
	if (DO8_OverLoad_Cnt >= 20)								
	{														
		DO8_OverLoad_Flag = 1;
	}
	else
	{
		DO8_OverLoad_Flag = 0;
	}
	
	if (TimeBase_5Secon_ForDO8)
	{
		TimeBase_5Secon_ForDO8 = 0;
		DO8_OverLoad_Cnt = 0;
	}
}

/*******************************************************************************
* 函数名 : Task1
* 描  述 : 任务1
* 输  入 : 无
* 输  出 : 无
* 返  回 : 无
*******************************************************************************/
void Task1(void)
{
	DI_DO_Pro();
	
	//if ((Init_flag2 && (CrcPassFlag == 666)) && (((DSP_Status >> 5) & 0x01) == 0x01))   
	{
        Dsp_Set();			//DSP位置、或速度、或力矩给定			
    }
	
    ExUartDataProcess();
    InUartDataProcess();
	Read_DO8_State();
					
    if ((CommuType == CANopen) && Reset)
    {
        TxToPCCompleteFlag = 1;
    }
}

/*******************************************************************************
* 函数名 : AddUserTask
* 描  述 : 添加用户任务
* 输  入 : u32* pUserTask         32位用户任务函数指针
*          u16 UesrTaskLoopTime	  16位用户任务循环时间，单位为ms
           u8  UesrTaskPriority   任务优先级
* 输  出 : 无
* 返  回 : 无
*******************************************************************************/
USERTASK_TypeDef  UserTaskArray[USER_TASK_NUM];
void AddUserTask(void (*pUserTask)(), u16 UesrTaskLoopTime, u8 UesrTaskPriority)
{
    if (UesrTaskPriority >= USER_TASK_NUM) return;    					// 用户任务优先级超出则跳出
    if (UesrTaskLoopTime == 0) return;                					// 用户任务循环时间为0则跳出
    if (UserTaskArray[UesrTaskPriority].TaskLoopTime != 0) return;    	// 用户任务已存在则跳出

    UserTaskArray[UesrTaskPriority].TaskLoopTime  = UesrTaskLoopTime;
    UserTaskArray[UesrTaskPriority].TaskHand      = pUserTask;
    UserTaskArray[UesrTaskPriority].TaskStartFlag = 0;
    UserTaskArray[UesrTaskPriority].TaskTimeCnt   = 0;
}

/*******************************************************************************
* 函数名 : UserTaskSchedule
* 描  述 : 用户任务调度  1ms调用一次
* 输  入 : 无
* 输  出 : 无
* 返  回 : 无
*******************************************************************************/
void UserTaskSchedule(void)
{
    u8 i = 0;

    for (i = 0; i < USER_TASK_NUM; i++)
    {
        if (UserTaskArray[i].TaskLoopTime == 0) continue;  						// 用户任务不存在则跳过本次循环
        UserTaskArray[i].TaskTimeCnt++;  										// 用户任务循环时间计数
        if (UserTaskArray[i].TaskTimeCnt == UserTaskArray[i].TaskLoopTime)		// 用户任务循环时间到
        {
            UserTaskArray[i].TaskTimeCnt = 0;	  								// 用户任务循环时间清零重新计数
            UserTaskArray[i].TaskStartFlag = 1;	  								// 启动一次用户任务
        }
    }
}

/*******************************************************************************
* 函数名 : UserTaskPrecess
* 描  述 : 执行用户任务
* 输  入 : 无
* 输  出 : 无
* 返  回 : 无
*******************************************************************************/
void UserTaskPrecess(void)
{
    u8 i = 0;

    for (i = 0; i < USER_TASK_NUM; i++)
    {
        if (UserTaskArray[i].TaskStartFlag == 1)	// 用户任务循环时间到
        {
            UserTaskArray[i].TaskStartFlag = 0;	    // 清除用户任务启动标志, 防止重复进入
            (*(UserTaskArray[i].TaskHand))();
        }
    }
}

/*****************************************************************************
* 函数名 : ReadDefectCodeL
* 描  述 :
* 输  入 : 无
* 输  出 : 无
* 返  回 : 无
*****************************************************************************/
void ReadDefectCodeL(void)
{
	ReadPara(DEFECT_CODE) = DSPErrCode;				// DSP抱闸停机故障L
}

/*****************************************************************************
* 函数名 : DefectCodeH_RstCnt_Default
* 描  述 : 手动模式下的自复位次数默认重置
* 输  入 : 无
* 输  出 : 无
* 返  回 : 无
*****************************************************************************/
void DefectCodeH_RstCnt_Default(void)
{
	DefectCodeH_RstCnt[0]  = DefectCodeH_RstTimes;	// 2026-06-26 原2次改为10次
	DefectCodeH_RstCnt[1]  = DefectCodeH_RstTimes;		
	DefectCodeH_RstCnt[2]  = DefectCodeH_RstTimes;	
	DefectCodeH_RstCnt[3]  = DefectCodeH_RstTimes;		
	DefectCodeH_RstCnt[4]  = DefectCodeH_RstTimes;		
	DefectCodeH_RstCnt[5]  = DefectCodeH_RstTimes;	
	DefectCodeH_RstCnt[6]  = DefectCodeH_RstTimes;		
	DefectCodeH_RstCnt[7]  = DefectCodeH_RstTimes;
	DefectCodeH_RstCnt[8]  = DefectCodeH_RstTimes;
	DefectCodeH_RstCnt[9]  = DefectCodeH_RstTimes;
	DefectCodeH_RstCnt[10] = DefectCodeH_RstTimes;
	DefectCodeH_RstCnt[11] = DefectCodeH_RstTimes;
	DefectCodeH_RstCnt[12] = DefectCodeH_RstTimes;
	DefectCodeH_RstCnt[13] = DefectCodeH_RstTimes;
	DefectCodeH_RstCnt[14] = DefectCodeH_RstTimes;
	DefectCodeH_RstCnt[15] = DefectCodeH_RstTimes;
}

/*****************************************************************************
* 函数名 : ReadDefectCodeH
* 描  述 : 故障H
* 输  入 : 无
* 输  出 : 无
* 返  回 : 无
*****************************************************************************/
void ReadDefectCodeH(void)
{
	if (Init_flag == 0)
    {
		return;
    }
	
	DefectFlagInH.bit.RESERVE00 = 0;							// Bit00：预留
	
	DefectFlagInH.bit.CANOPENERR = 0;							// Bit01：CANopen通讯故障(东方编写？)
	
    if (PWR1)	
	{		
		DefectFlagInH.bit.BKPOWERLOWVOL = 0;					
		

		if ((DefectCodeH.bit.BKPOWERLOWVOL) && (DefectCodeH_RstCnt[2] > 0) &&(((~ReadPara(ALARM_AUTO_RST_ENH)) >> 2) & 0x0001))	
		{
			DefectCodeH.bit.BKPOWERLOWVOL = 0;
			DefectCodeH_RstCnt[2] --;
		}
	}
	else					
	{
		DefectFlagInH.bit.BKPOWERLOWVOL = 1;					// Bit02：PWR1 24V辅源低压（5.0A抱闸电源）
	}
	
    if (READ_PWR3)				
	{
		DefectFlagInH.bit.POWER24VLOWVOL = 0;					
		
		if ((DefectCodeH.bit.POWER24VLOWVOL) && (DefectCodeH_RstCnt[3] > 0) &&(((~ReadPara(ALARM_AUTO_RST_ENH)) >> 3) & 0x0001))	
		{
			DefectCodeH.bit.POWER24VLOWVOL = 0;
			DefectCodeH_RstCnt[3] --;
		}
	}
	else					
	{
		DefectFlagInH.bit.POWER24VLOWVOL = 1;					// Bit03：PWR3 开关电源欠压（7.5A开关电源）
	}
	
	DefectFlagInH.bit.RESERVE04 = 0;							// Bit04：预留
	
	if ((s16)ReadPara(IGBT_TEMP) >= ReadPara(IGBTOVERTEMP1))
	{
		DefectFlagInH.bit.IGBTOVERTEMP11 = 1;					// Bit05：IGBT过热1档,大于100°，回差10°
	}
	else if ((s16)ReadPara(IGBT_TEMP) < (ReadPara(IGBTOVERTEMP1) -10))
	{
		DefectFlagInH.bit.IGBTOVERTEMP11 = 0;
		
		
		if ((DefectCodeH.bit.IGBTOVERTEMP11) && (DefectCodeH_RstCnt[5] > 0) &&(((~ReadPara(ALARM_AUTO_RST_ENH)) >> 5) & 0x0001))	
		{
			DefectCodeH.bit.IGBTOVERTEMP11 = 0;
			DefectCodeH_RstCnt[5] --;
		}
	}

	if ((s16)ReadPara(MOTO_TEMP) >= ReadPara(MOTO_SAFE_TEMP1) && ((ReadPara(DEFECT_CODET) & 0x1000) == 0))
	{
		DefectFlagInH.bit.MOTOOVERTEMP1 = 1;					// Bit06：电机过热1档,大于130°，回差10°
	}
	else if ((s16)ReadPara(MOTO_TEMP) < (ReadPara(MOTO_SAFE_TEMP1) -10))
	{
		DefectFlagInH.bit.MOTOOVERTEMP1 = 0;

		if ((DefectCodeH.bit.MOTOOVERTEMP1) && (DefectCodeH_RstCnt[6] > 0) &&(((~ReadPara(ALARM_AUTO_RST_ENH)) >> 6) & 0x0001))	
		{
			DefectCodeH.bit.MOTOOVERTEMP1 = 0;
			DefectCodeH_RstCnt[6] --;
		}
	}
	
	DefectFlagInH.bit.RESERVE07 = 0;							// Bit07：预留
	
	if (InUart2ErrFlag)
	{
		DefectFlagInH.bit.CHARGECOMMERR = 1; 					// Bit08：与充电器通信故障
	}
	else
	{
		DefectFlagInH.bit.CHARGECOMMERR = 0; 	

		if ((DefectCodeH.bit.CHARGECOMMERR) && (DefectCodeH_RstCnt[8] > 0) &&(((~ReadPara(ALARM_AUTO_RST_ENH)) >> 8) & 0x0001))	
		{
			DefectCodeH.bit.CHARGECOMMERR = 0;
			DefectCodeH_RstCnt[8] --;
		}		
	}

    DefectFlagInH.bit.RESERVE09 = 0;							// Bit09：充预留

	DefectFlagInH.bit.RESERVE10 = 0;							// Bit10：预留

    if((s16)ReadPara(CHARG_DC24V_TEMP) >= ReadPara(POWER75_OVER_TEMP))
    {
        DefectFlagInH.bit.DC24VOVERTEMP = 1;					// Bit11：电源板7.5A开关电源温度>95°
    }
    else if((s16)ReadPara(CHARG_DC24V_TEMP) < (ReadPara(POWER75_OVER_TEMP) - 10))
    {
        DefectFlagInH.bit.DC24VOVERTEMP = 0;
		
		if ((DefectCodeH.bit.DC24VOVERTEMP) && (DefectCodeH_RstCnt[11] > 0) &&(((~ReadPara(ALARM_AUTO_RST_ENH)) >> 11) & 0x0001))	
		{
			DefectCodeH.bit.DC24VOVERTEMP = 0;
			DefectCodeH_RstCnt[11] --;
		}
    }

	if (Fan1ErrFlag)
	{
		DefectFlagInH.bit.FAN1ERR = 1;							// Bit12：内腔风扇故障
	}
	else
	{
		DefectFlagInH.bit.FAN1ERR = 0;	
		
		if ((DefectCodeH.bit.FAN1ERR) && (DefectCodeH_RstCnt[12] > 0) &&(((~ReadPara(ALARM_AUTO_RST_ENH)) >> 12) & 0x0001))	
		{
			DefectCodeH.bit.FAN1ERR = 0;
			DefectCodeH_RstCnt[12] --;
		}
	}

	if (Fan0ErrFlag)
	{
		DefectFlagInH.bit.FAN0ERR = 1;							// Bit13：底座风扇故障
	}
	else
	{
		DefectFlagInH.bit.FAN0ERR = 0;
		
		if ((DefectCodeH.bit.FAN0ERR) && (DefectCodeH_RstCnt[13] > 0) &&(((~ReadPara(ALARM_AUTO_RST_ENH)) >> 13) & 0x0001))	
		{
			DefectCodeH.bit.FAN0ERR = 0;
			DefectCodeH_RstCnt[13] --;
		}
	}
	
	DefectFlagInH.bit.RESERVE14 = 0;							// Bit14：预留		
	
	DefectFlagInH.bit.RESERVE15 = 0;							// Bit15：预留
	
    DefectCodeH.all |= (DefectFlagInH.all & (~ReadPara(ALARM_MASKH)));										// H故障更新

	if (Reset)
    {
        DefectCodeH.all &= ((DefectFlagInH.all & ~ReadPara(ALARM_MASKH)) | (ReadPara(ALARM_AUTO_RST_ENH)));	// 手动复位

		DefectCodeH_RstCnt_Default();																		// 手动模式下的自复位次数重置默认值
    }

    DefectCodeH.all &= ((DefectFlagInH.all & ~ReadPara(ALARM_MASKH)) | (~ReadPara(ALARM_AUTO_RST_ENH))); 	// 自动复位

    ReadPara(DEFECT_CODEH) = DefectCodeH.all;
}


/*****************************************************************************
* 函数名 : DefectCodeM_RstCnt_Default
* 描  述 : 手动模式下的自复位次数默认重置
* 输  入 : 无
* 输  出 : 无
* 返  回 : 无
*****************************************************************************/
void DefectCodeM_RstCnt_Default(void)
{
	DefectCodeM_RstCnt[1]  = DefectCodeM_RstTimes;
	DefectCodeM_RstCnt[2]  = 0;					// 参数校验错误是上电判断处理的，是特殊故障，不允许自复位，自复位次数置0
}

/*****************************************************************************
* 函数名 : ReadDefectCodeM
* 描  述 : 故障M
* 输  入 : 无
* 输  出 : 无
* 返  回 : 无
*****************************************************************************/
void ReadDefectCodeM(void)
{
    if (Init_flag == 0)
    {
        return;
    }
	
// 	if (OverPosition)
// 	{
// 		DefectFlagInM.bit.OVERPOSITION = 1;						// Bit01：桨叶位置超限
// 	}
// 	else
// 	{
// 		DefectFlagInM.bit.OVERPOSITION = 0;
// 		
// 		//故障源消失了、且故障码还在、且手动模式下的自复位次数大于0，则进行本故障的自复位操作
// 		//if (DefectFlagInM.bit.RESETTYPE == 0)  //不用增加此条件判断，因为如果RESETTYPE=1，此处就复位掉了，也是可以的
// 		if ((DefectCodeM.bit.OVERPOSITION) && (DefectCodeM_RstCnt[1] > 0) &&(((~ReadPara(ALARM_AUTO_RST_ENM)) >> 1) & 0x0001))	
// 		{
// 			DefectCodeM.bit.OVERPOSITION = 0;
// 			DefectCodeM_RstCnt[1] --;
// 		}
// 	}
	
	if (OverPosition)
    {
        DefectFlagInM.bit.OVERPOSITION = 1;				 		//Bit01：桨叶位置超限
        DefectCodeM_RstDelay[1] = DefectCodeM_AutoRst_Delay;    //只要源头有故障就重置自复位时间间隔 1ms*2000=2s
    }
    else
    {
		DefectFlagInM.bit.OVERPOSITION = 0;
		
        if ((Reset == 0) && (DefectCodeM_RstDelay[1] == 0)) //无手动复位命令，则需要等故障间隔时间到，才允许复位
        {
			//故障源消失但故障码还在、且手动模式下的自复位次数大于0、且本故障设置为手动复位方式，则进行本故障手动模式下的自复位操作，复位次数减1
			if ((DefectCodeM.bit.OVERPOSITION) && (DefectCodeM_RstCnt[1] > 0) && (((~ReadPara(ALARM_AUTO_RST_ENM)) >> 1) & 0x0001))
			{
				DefectCodeM.bit.OVERPOSITION = 0;
				DefectCodeM_RstCnt[1] --;
			}
        }
		else if (Reset) //有手动复位命令，无需等故障间隔时间，允许马上复位
		{
			DefectCodeM.bit.OVERPOSITION = 0;	//复位次数重置在下面的DefectCodeM_RstCnt_Default()执行
		}
    }

    if (DefectCodeM_RstDelay[1])   //注意！如果故障处理函数不是放在1ms时基，这里的--处理需要作改动
    {
        DefectCodeM_RstDelay[1] --;
    }
	
// 	if (((ReadPara(USERPARAVALIFYDATA1) != SAVE_SUCCESS_FLAG) || (ReadPara(USERPARAVALIFYDATA0) != SAVE_SUCCESS_FLAG)) ||
// 		((ReadPara(DEFTPARAVALIFYDATA1) != SAVE_SUCCESS_FLAG) || (ReadPara(DEFTPARAVALIFYDATA0) != SAVE_SUCCESS_FLAG)))
// 	{
// 		DefectFlagInM.bit.FLASHVALIFYERR = 1;					// Bit02：参数校验错误						
// 	}
// 	else
// 	{
// 		DefectFlagInM.bit.FLASHVALIFYERR = 0;
// 		
// 		if ((DefectCodeM.bit.FLASHVALIFYERR) && (DefectCodeM_RstCnt[2] > 0)&&(((~ReadPara(ALARM_AUTO_RST_ENM)) >> 2) & 0x0001))	
// 		{
// 			DefectCodeM.bit.FLASHVALIFYERR = 0;
// 			DefectCodeM_RstCnt[2] --;
// 		}
// 	}	
	
	if (((ReadPara(USERPARAVALIFYDATA1) != SAVE_SUCCESS_FLAG) || (ReadPara(USERPARAVALIFYDATA0) != SAVE_SUCCESS_FLAG)) ||
		((ReadPara(DEFTPARAVALIFYDATA1) != SAVE_SUCCESS_FLAG) || (ReadPara(DEFTPARAVALIFYDATA0) != SAVE_SUCCESS_FLAG)))
    {
        DefectFlagInM.bit.FLASHVALIFYERR = 1;					//Bit02：参数校验错误
        DefectCodeM_RstDelay[2] = DefectCodeM_AutoRst_Delay;    //只要源头有故障就重置自复位时间间隔 1ms*2000=2s
    }
    else
    {
		DefectFlagInM.bit.FLASHVALIFYERR = 0;
		
        if ((Reset == 0) && (DefectCodeM_RstDelay[2] == 0)) //无手动复位命令，则需要等故障间隔时间到，才允许复位
        {
			//故障源消失但故障码还在、且手动模式下的自复位次数大于0、且本故障设置为手动复位方式，则进行本故障手动模式下的自复位操作，复位次数减1
			if ((DefectCodeM.bit.FLASHVALIFYERR) && (DefectCodeM_RstCnt[2] > 0) && (((~ReadPara(ALARM_AUTO_RST_ENM)) >> 2) & 0x0001))
			{
				DefectCodeM.bit.FLASHVALIFYERR = 0;
				DefectCodeM_RstCnt[2] --;
			}
        }
		else if (Reset) //有手动复位命令，无需等故障间隔时间，允许马上复位
		{
			DefectCodeM.bit.FLASHVALIFYERR = 0;	//复位次数重置在下面的DefectCodeM_RstCnt_Default()执行
		}
    }

    if (DefectCodeM_RstDelay[2])   //注意！如果故障处理函数不是放在1ms时基，这里的--处理需要作改动
    {
        DefectCodeM_RstDelay[2] --;
    }

    DefectCodeM.all |= (DefectFlagInM.all & (~ReadPara(ALARM_MASKM)));										// M故障更新

	if (Reset)
    {
        DefectCodeM.all &= ((DefectFlagInM.all & ~ReadPara(ALARM_MASKM)) | (ReadPara(ALARM_AUTO_RST_ENM)));	// 手动复位
		
		DefectCodeM_RstCnt_Default();																		// 手动模式下的自复位次数重置默认值
	}

    DefectCodeM.all &= ((DefectFlagInM.all & ~ReadPara(ALARM_MASKM)) | (~ReadPara(ALARM_AUTO_RST_ENM))); 	// 自动复位

    ReadPara(DEFECT_CODEM) = DefectCodeM.all;
}

/*
PD7故障复位机制改进说明 2026-06-26 
【一】、DSP故障 
1、DSP的低16位故障L，由于全部是自由停车类型，涉及系统安全，本次升级改进为：自动复位次数由2次改为10次（驱动器硬件过流2档除外）、增加故障的自复位2s时间间隔逻辑（超载除外）。另外，几个特殊的故障需作如下改动：
（1）、驱动器超载故障：首次退出时间由原30s改为1s（星辰需做摸底实验），后续若再发生超载，则超载退出时间就在上一次的基础上加1s，上限是6s？超载无2s间隔逻辑
（2）、驱动器硬件过流(2档)故障：5s的复位时间间隔逻辑改为3s，本次新增2s复位间隔。如果是自复位需要3+2=5s。注意：即使有手动复位命令最少也要等3s；
（3）、驱动器硬件过流(1档)故障：5s的复位时间间隔逻辑取消（1档较2档风险小一些），使用本次新增2s复位间隔；
（4）、电机超载故障：超载退出时间由原15s改为1s，同时故障2s间隔逻辑有效，即需等1s+2s=3s才会自动复位
（5）、顺桨超时故障：增加计时器和故障码的清除条件：压限位开关（即：报顺桨超时故障后，必须登塔处理，人为操作压限位开关）；

2、DSP的高16位故障T，由于大部分也是自由停车类型，涉及系统安全，本次升级改进为：自动复位次数由2次改为10次、增加故障的自复位2s时间间隔逻辑；

【二】、ARM故障 
1、ARM的低16位故障H，是警告类型，不做大改动，自动复位次数由上一版的2次改为10次，其它逻辑仍保持上一版状态；
2、ARM的高16位故障M，由于是自由停车类型，涉及系统安全，本次升级改进为：自动复位次数由2次改为10次、增加故障的自复位2s时间间隔逻辑；

【三】、CHG故障 
1、CHG的低16位故障C，由于全部是警告类型，不做任何改动，完全保存上一版状态（即充电器程序不作升级）

附：DSP的低16位故障L、DSP的高16位故障T、ARM的高16位故障M，升级后的故障复位机制如下：

[一]、复位类型设置为1，代表复位类型为自动复位；当故障源头消失，则此故障码马上被清除（无复位间隔），且自动复位的次数为无限次
举例：母线欠压故障
1、自复位类型参数ID62=0x0001，代表母线欠压复位类型为自动复位类型（其它故障为手动复位类型） 
2、当母线电压小于160VDC时，马上报出母线欠压故障；
3、故障源不消失：母线电压一直小于160VDC，则一直报故障码；
4、故障源头消失：母线电压大于欠压阈值160VDC+回差值，则母线欠压故障马上被清除，无需等待上位机下发的手动复位命令；
5、故障的自动复位次数不受限，只要故障源头消失，即可马上自动复位；

[二]、复位类型设置为0，代表复位类型为手动复位
举例：母线过压故障
1、自复位类型参数ID62=0x0001，代表母线过压复位类型为手动复位类型（0x0001代表只有母线欠压被设置为自动复位类型） 
2、当母线电压大于790VDC时，马上报出母线过压故障；
3、故障源不消失：母线电压一直大于790VDC，则一直报故障码，此故障的自复位时间间隔计数器一直被重置为1ms*2000=2s
4、故障源头消失：母线电压小于过压阈值790VDC-回差值，故障复位间隔计数器开始减减，当从2000减到0(即2s)、
   且当前自复位次数不为0，则母线过压故障被清除，同时此故障的自复位次数被减1；
5、故障的自复位次数是受限的，如果自复位次数已经减到0，则后续无法再自动复位，需等待手动复位命令；
6、故障源头消失，且收到东方复位命令ErrReset=1、或星辰复位参数ID307=1，则无需等待复位间隔时间，
   也不受复位次数限制，母线过压故障被马上清除。同时，所有故障的自动复位次数被重置为默认值（10次）；

备注：
新增的故障复位间隔时间（2s），对于一些涉及驱动器安全的故障如过流FAULT故障,是有意义的；
这种故障不建议进行快速的自复位操作，否则可能存在炸机的风险，每次故障后，需强行等待3s+2s才允许自复位一次；如果是收到收到复位命令，则最少需3s；
对于本身就带了回差效果的故障如IGBT过热，等到温度小于回差值后，也仍需等待2s，才允许自复位。

 */
