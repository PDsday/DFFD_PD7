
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

union DEFECT_FLAGH DefectFlagInH;				//H故障输入(ARM)
union DEFECT_FLAGH DefectCodeH;					//H16位故障码最终输出
union DEFECT_FLAGH DefectCodeH_RstCnt;			//H16位故障码手动模式下的剩余自复位次数计数器

union DEFECT_FLAGM DefectFlagInM;				//M故障输入(ARM)
union DEFECT_FLAGM DefectCodeM;					//M16位故障码最终输出
union DEFECT_FLAGM DefectCodeM_RstCnt;			//M16位故障码手动模式下的剩余自复位次数计数器

bool DO8_OverLoad_Flag = 0;
bool OverPosition = 0;							//桨叶位置累加超限
bool TimeBase_3Secon_ForDO8 = 0;
bool TimeBase_5Secon_ForDO8 = 0;
bool TimeBase_3Secon_ForFan0Err = 0;
bool TimeBase_3Secon_ForFan1Err = 0;

u8 ChargeSaveFlag = 0;							//充电器保存标志
u16 Display_Cnt = 0;
u16 DO8_OverLoad_Cnt = 0;
u16 DefectFlagInH_Delay[16] = {0};
u16 DefectFlagInM_Delay[16] = {0};
u16 DefectFlagInM_Delay_Out[16] = {0};			//故障M退出延时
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
        }
        else														//AI1接-20mA~+20mA模拟电流输入
        {
            AI1_CULIN;

            VOL_Sum1 = VOL_Sum1 / AIX_Cnt1;
            VOL_Sum1 = 28193 - VOL_Sum1 + (s16)ReadPara(AI1P_OFFSET); 			
            VOL_Sum1 = VOL_Sum1 * (u16)ReadPara(AI1P_SCALE) * 20 / 655215;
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
					if (labs(DspSet) > labs(Angle))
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
	DefectCodeH_RstCnt.bit.RESERVE00 		= 5;
	DefectCodeH_RstCnt.bit.CANOPENERR 		= 5;
	DefectCodeH_RstCnt.bit.BKPOWERLOWVOL 	= 5;
	DefectCodeH_RstCnt.bit.POWER24VLOWVOL 	= 5;
	DefectCodeH_RstCnt.bit.RESERVE04 		= 5;
	DefectCodeH_RstCnt.bit.IGBTOVERTEMP11 	= 5;
	DefectCodeH_RstCnt.bit.MOTOOVERTEMP1 	= 5;
	DefectCodeH_RstCnt.bit.RESERVE07 		= 5;
	DefectCodeH_RstCnt.bit.CHARGECOMMERR 	= 5;
	DefectCodeH_RstCnt.bit.RESERVE09 		= 5;
	DefectCodeH_RstCnt.bit.RESERVE10 		= 5;
	DefectCodeH_RstCnt.bit.DC24VOVERTEMP 	= 5;
	DefectCodeH_RstCnt.bit.FAN1ERR 			= 5;
	DefectCodeH_RstCnt.bit.FAN0ERR 			= 5;
	DefectCodeH_RstCnt.bit.RESERVE14 		= 5;
	DefectCodeH_RstCnt.bit.BKPOWERLOWVOL 	= 5;
	DefectCodeH_RstCnt.bit.RESERVE15 		= 5;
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
		
		if ((DefectCodeH.bit.BKPOWERLOWVOL) && (DefectCodeH_RstCnt.bit.BKPOWERLOWVOL > 0))	
		{
			DefectCodeH.bit.BKPOWERLOWVOL = 0;
			DefectCodeH_RstCnt.bit.BKPOWERLOWVOL --;
		}
	}
	else					
	{
		DefectFlagInH.bit.BKPOWERLOWVOL = 1;					// Bit02：PWR1 24V辅源低压（5.0A抱闸电源）
	}
	
    if (READ_PWR3)				
	{
		DefectFlagInH.bit.POWER24VLOWVOL = 0;					
		
		if ((DefectCodeH.bit.POWER24VLOWVOL) && (DefectCodeH_RstCnt.bit.POWER24VLOWVOL > 0))	
		{
			DefectCodeH.bit.POWER24VLOWVOL = 0;
			DefectCodeH_RstCnt.bit.POWER24VLOWVOL --;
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
		
		if ((DefectCodeH.bit.IGBTOVERTEMP11) && (DefectCodeH_RstCnt.bit.IGBTOVERTEMP11 > 0))	
		{
			DefectCodeH.bit.IGBTOVERTEMP11 = 0;
			DefectCodeH_RstCnt.bit.IGBTOVERTEMP11 --;
		}
	}

	if ((s16)ReadPara(MOTO_TEMP) >= ReadPara(MOTO_SAFE_TEMP1))
	{
		DefectFlagInH.bit.MOTOOVERTEMP1 = 1;					// Bit06：电机过热1档,大于130°，回差10°
	}
	else if ((s16)ReadPara(MOTO_TEMP) < (ReadPara(MOTO_SAFE_TEMP1) -10))
	{
		DefectFlagInH.bit.MOTOOVERTEMP1 = 0;
		
		if ((DefectCodeH.bit.MOTOOVERTEMP1) && (DefectCodeH_RstCnt.bit.MOTOOVERTEMP1 > 0))	
		{
			DefectCodeH.bit.MOTOOVERTEMP1 = 0;
			DefectCodeH_RstCnt.bit.MOTOOVERTEMP1 --;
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

		if ((DefectCodeH.bit.CHARGECOMMERR) && (DefectCodeH_RstCnt.bit.CHARGECOMMERR > 0))	
		{
			DefectCodeH.bit.CHARGECOMMERR = 0;
			DefectCodeH_RstCnt.bit.CHARGECOMMERR --;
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
		
		if ((DefectCodeH.bit.DC24VOVERTEMP) && (DefectCodeH_RstCnt.bit.DC24VOVERTEMP > 0))	
		{
			DefectCodeH.bit.DC24VOVERTEMP = 0;
			DefectCodeH_RstCnt.bit.DC24VOVERTEMP --;
		}
    }

	if (Fan1ErrFlag)
	{
		DefectFlagInH.bit.FAN1ERR = 1;							// Bit12：内腔风扇故障
	}
	else
	{
		DefectFlagInH.bit.FAN1ERR = 0;	
		
		if ((DefectCodeH.bit.FAN1ERR) && (DefectCodeH_RstCnt.bit.FAN1ERR > 0))	
		{
			DefectCodeH.bit.FAN1ERR = 0;
			DefectCodeH_RstCnt.bit.FAN1ERR --;
		}
	}

	if (Fan0ErrFlag)
	{
		DefectFlagInH.bit.FAN0ERR = 1;							// Bit13：底座风扇故障
	}
	else
	{
		DefectFlagInH.bit.FAN0ERR = 0;
		
		if ((DefectCodeH.bit.FAN0ERR) && (DefectCodeH_RstCnt.bit.FAN0ERR > 0))	
		{
			DefectCodeH.bit.FAN0ERR = 0;
			DefectCodeH_RstCnt.bit.FAN0ERR --;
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
	DefectCodeM_RstCnt.bit.ENPOERR 			= 5;
	DefectCodeM_RstCnt.bit.OVERPOSITION 	= 5;
	DefectCodeM_RstCnt.bit.FLASHVALIFYERR 	= 5;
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
	
	if (OverPosition)
    {
        DefectFlagInM.bit.OVERPOSITION = 1;						// Bit01：桨叶位置超限
    }
    else
    {
        DefectFlagInM.bit.OVERPOSITION = 0;
		
		//故障源消失了、且故障码还在、且手动模式下的自复位次数大于0，则进行本故障的自复位操作
		//if (DefectFlagInM.bit.RESETTYPE == 0)  //不用增加此条件判断，因为如果RESETTYPE=1，此处就复位掉了，也是可以的
		if ((DefectCodeM.bit.OVERPOSITION) && (DefectCodeM_RstCnt.bit.OVERPOSITION > 0))	
		{
			DefectCodeM.bit.OVERPOSITION = 0;
			DefectCodeM_RstCnt.bit.OVERPOSITION --;
		}
    }
	
	if (((ReadPara(USERPARAVALIFYDATA1) != SAVE_SUCCESS_FLAG) || (ReadPara(USERPARAVALIFYDATA0) != SAVE_SUCCESS_FLAG)) ||
		((ReadPara(DEFTPARAVALIFYDATA1) != SAVE_SUCCESS_FLAG) || (ReadPara(DEFTPARAVALIFYDATA0) != SAVE_SUCCESS_FLAG)))
    {
        DefectFlagInM.bit.FLASHVALIFYERR = 1;					// Bit02：参数校验错误						
    }
    else
    {
        DefectFlagInM.bit.FLASHVALIFYERR = 0;
		
		if ((DefectCodeM.bit.FLASHVALIFYERR) && (DefectCodeM_RstCnt.bit.FLASHVALIFYERR > 0))	
		{
			DefectCodeM.bit.FLASHVALIFYERR = 0;
			DefectCodeM_RstCnt.bit.FLASHVALIFYERR --;
		}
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

// 手动模式下的自动复位机制：
// 上电后，故障故障的次数初始为设定值
// 故障源头不消失，不进行自复位，计数器不减
// 故障源消失了、且故障码还在、且手动模式下的自复位次数不为0，则进行自复位操作
// 收到一次手动复位命令，计数器重新置N

