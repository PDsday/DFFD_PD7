#include "PARAPROCESS.H"
#include "ExternPrototype.h"
#include "InterUart.H"
#include "InterUart2.H"
#include "sdio_sdcard.h"
#include "sdcard.h"

extern u16 CrcPassFlag;
extern u16 BuildYear;
extern u16 BuildMonth;
extern u16 BuildDay;
extern u16 BuildDate;
extern u16 BuildHour;
extern u16 BuildMinute;
extern u16 BuildTime;
extern u16 ErrRecordDataArray[GZM_InfoNum * GZM_Num]; 	//故障代码记录数组
extern u16 ReturnSelect;								//0 返回ARM数据 1 返回DSP数据
extern u16 PendParaID;									//需要DSP返的帧ID
extern u32 ChipUniqueID[];
extern u16 FlashValifyErr;
extern u16 UserParaValifyData[2];
extern u16 DeftParaValifyData[2];
extern void GetBuildInfo(void);
extern union DEFECT_FLAGH DefectFlagInH;				//故障输入

u16	RefreshFlag=0;										//数据刷新标志	1 需要刷新 0 不需要刷新
u16	UpDateFlag=0;										//参数更改标志	0 参数未更改 1 参数已更改
u16	UpDateParaID=0;										//待更改参数ID
u8 DownLoadToDsp=0;										//0=无需下传到DSP的ID；1=需下传到DSP的ID

void CalculPara(u16 ParaID);
void CalculPara1(void);

extern void Get_ChipID(void);

struct  SysPara  SysParaTable[SYS_PARA_LEN_MAX];
struct  SysPara  SysParaTable2[PWR_PARA_LEN];

extern void DefectCodeH_RstCnt_Default(void);
extern void DefectCodeM_RstCnt_Default(void);

u16	ParaProcess(u16 ProcessCode,u16 ParaID,u16 NewPara)
{
    u16 ReSult;
    union ATTR Attr;

    if (ParaID >= SYS_PARA_LEN_STARS) // 参数ID超出范围
    {
        //if ((ParaID >= GZM_StartID) && (ParaID <= GZM_EndID))
        if ((ParaID >= GZM_StartID) && (ParaID <= (SYS_PARA_LEN_MAX - 1)))
        {
            ReSult=SysParaTable[ParaID].DATA;
        }
        else
        {
            ReSult = 0;
        }

        return (ReSult);
    }

    if (ParaID == COMM_ADDR) // 通讯波特率不允许更改
    {
        return (SysParaTable[ParaID].DATA);
    }

    ReSult=SysParaTable[ParaID].DATA;	//读参数或更改参数不成功均返回当前实际参数值

    if(ProcessCode)
    {
        Attr.all=SysParaTable[ParaID].ATTR.all;
        if(Attr.bit.WREN || AdjModFlag)
        {
            if(Attr.bit.RUNWREN || ((ReadPara(SYS_ST_CODE) & (1 << 2)) == 0))
            {
                UpDateParaID=ParaID;	//待更改参数ID

                if(Attr.bit.SIGN)//有符号数
                {
                    if(((s16)NewPara>=(s16)SysParaTable[ParaID].LOWLIMIT) && ((s16)NewPara<=(s16)SysParaTable[ParaID].UPLIMIT))
                    {   //有符号数参数未超限
                        SysParaTable[ParaID].DATA=NewPara;
                        ReSult=NewPara;
                        UpDateFlag=1;		//参数有更改，待慢速层中进行后续计算
                    }
                    else
                    {
                        ReSult=SysParaTable[ParaID].DATA;
                    }
                }
                else//无符号数
                {
                    if(NewPara>=SysParaTable[ParaID].LOWLIMIT&&NewPara<=SysParaTable[ParaID].UPLIMIT)//无符号数参数未超限
                    {
                        SysParaTable[ParaID].DATA=NewPara;
                        ReSult=NewPara;
                        UpDateFlag=1;		//参数有更改，待慢速层中进行后续计算
                    }
                    else
                    {
                        ReSult=SysParaTable[ParaID].DATA;
                    }
                }
            }
        }

        if (AdjModFlag) // 调试模式下不受属性表限制
        {
            SysParaTable[ParaID].DATA=NewPara;
            ReSult=NewPara;
            UpDateFlag=1;		//参数有更改，待慢速层中进行后续计算
        }
    }
    return	(ReSult);
}

void Read_Para_From_ROM(void)
{
    u16 i = 0;

	{
		u32 Delay = 0;
		u32 PVDLevel_Cnt = 0;
		
		while (PVDLevel_Cnt < 277)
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
	
	if (ReadStarsSdcardPara(0) == 0)					// 0 
	{
		for (i=SYS_PARA_AUTOSTUDY; i<SYS_PARA_LEN_MAX; i++)
		{
			SysParaTable[i].DATA = 0;      				// 全部初始化为0
		}
			
		if (ReadStarsSdcardPara(1) == 0)				// 1
		{
			for (i=0; i<SYS_PARA_LEN_STARS; i++)
			{
				SysParaTable[i].DATA = 0;      			// 全部初始化为0
			}
			
			for (i=SYS_PARA_AUTOSTUDY; i<SYS_PARA_LEN_MAX; i++)
			{
				SysParaTable[i].DATA = 0;      			// 全部初始化为0
			}

			for (i=0; i < DefaultParaTableNum; i++)
			{
				SysParaTable[DefaultParaTable[i].ParaID].DATA = DefaultParaTable[i].DATA; // 读默认参数
			}

			ReadPara(PARAVALIFYERR) = FlashValifyErr;
			ReadPara(USERPARAVALIFYDATA0) = UserParaValifyData[0];
			ReadPara(USERPARAVALIFYDATA1) = UserParaValifyData[1];
			ReadPara(DEFTPARAVALIFYDATA0) = DeftParaValifyData[0];
			ReadPara(DEFTPARAVALIFYDATA1) = DeftParaValifyData[1];
		}
	}
	else
	{
		ReadUserSdcardPara(0);						// 0 
		ReadUserSdcardPara(1);						// 1 
	}
}

void ParaInit(void)	//内部参数初始化
{
    u16 i = 0;

    /* 读默认参数初始化 */
    for(i=0; i<SYS_PARA_LEN_STARS; i++)
    {
        SysParaTable[i].DATA = 0;      		// 全部初始化为0
        SysParaTable[i].ATTR.all = 0x0003;  // 全部初始化为可更改，无符号
        SysParaTable[i].UPLIMIT = 65535;   	// 全部初始化为65535
        SysParaTable[i].LOWLIMIT = 0;      	// 全部初始化为0
    }
    for(i=SYS_PARA_AUTOSTUDY; i<SYS_PARA_LEN_MAX; i++)
    {
        SysParaTable[i].DATA = 0;      		// 全部初始化为0
        SysParaTable[i].ATTR.all = 0x0003;  // 全部初始化为可更改，无符号
        SysParaTable[i].UPLIMIT = 65535;   	// 全部初始化为65535
        SysParaTable[i].LOWLIMIT = 0;      	// 全部初始化为0
    }
    for(i=0; i < DefaultParaTableNum; i++)
    {
        SysParaTable[DefaultParaTable[i].ParaID].DATA = DefaultParaTable[i].DATA; 			// 读默认参数值
        SysParaTable[DefaultParaTable[i].ParaID].ATTR.all = DefaultParaTable[i].ATTR.all;	// 读默认参数属性
        SysParaTable[DefaultParaTable[i].ParaID].UPLIMIT = DefaultParaTable[i].UPLIMIT; 	// 读默认参数上限
        SysParaTable[DefaultParaTable[i].ParaID].LOWLIMIT = DefaultParaTable[i].LOWLIMIT; 	// 读默认参数下限
    }

    Read_Para_From_ROM();

    Get_ChipID();
    GetBuildInfo(); 							
    ReadPara(ARM_BUILD_YEAR) = BuildYear; 		
    ReadPara(ARM_BUILD_DATE) = BuildDate; 		
    ReadPara(ARM_BUILD_TIME) = BuildTime; 		

    WritePara(CO_NODE_ID, CANAddr); 			// CAN地址写入参数
	ChangeCommBDR(9);
	
    if (CANAddr == 0)
    {
        WritePara(CAN_SEL, 0);
    }
    else
    {
        WritePara(CAN_SEL, 1);
    }

    DefectFlagInH.all=0;
	
	ReadPara(MOTOR_ANGLE_OFFSETL)  = 0;
	ReadPara(MOTOR_ANGLE_OFFSETH)  = 0;
    ReadPara(MOTO_ANGLE_SET) = 65535;
    ReadPara(MOTOR_POS_RST)  = 0;
	ReadPara(MOTO_TEMP)  = 0;
	ReadPara(C_VOL)  = 0;
	ReadPara(IGBT_TEMP)  = 0;
	ReadPara(V_FEEDBACK)  = 0;
	ReadPara(I_FEEDBACK)  = 0;
	ReadPara(OVER_I_TOTAL)  = 0;
	ReadPara(DEFECT_CODE) = 0;
	ReadPara(DEFECT_CODET) = 0;
	ReadPara(DEFECT_CODEH) = 0;
	ReadPara(DEFECT_CODEM) = 0;	
    ReadPara(SYS_ST_CODE) = 0;
    ReadPara(FLASHSAVEFLAG) = 0;
    ReadPara(ARM_DSP_COMMPARA0) = 0;
    ReadPara(ERRSAVE_ENABLE) = 0;
    ReadPara(CONFIGWORDS) = 0;
	ReadPara(CLEAR_STARS_PARA_CMD) = 0;
	ReadPara(ERR_RST) = 0;
	ReadPara(RESOLVER_ERR_RESET) = 0;
	ReadPara(MOTOOVERLOADDISP) = 0;
	ReadPara(DI_STA) = 0xFFFF;
	ReadPara(DIH_STA) = 0xFFFF;
	ReadPara(ACTUALTORQUE) = 0;
	
    ReadPara(CHARG_AC_VOL) 			= 0;		//电网电压值
    ReadPara(CHARG_DEFECT_CODE)		= 0; 		//告警码
    ReadPara(CHARG_SYS_ST_CODE) 	= 0; 		//系统状态
    ReadPara(CHARG_IGBT_TEMP)   	= 0;   		//IGBT温度
    ReadPara(CHARG_VOL)         	= 0;        //母线电压
    ReadPara(CHARG_V_FEEDBACK)  	= 0;  		//电容电压
    ReadPara(CHARG_I_FEEDBACK)  	= 0;  		//充电电流
    ReadPara(CHARG_DC24V_TEMP)  	= 0;  		//充电器DC24V电源温度
    ReadPara(CHARG_INTERSPACE_TEMP) = 0;		//充电器内腔温度
	ReadPara(CHARG_CTRL_REG) 		= 0;		//充电器控制寄存器

	ReadPara(GYRO_SPARE1) = 0;
	ReadPara(GYRO_SPARE2) = 0;
	ReadPara(GYRO_SPARE3) = 0;

    ReadPara2(CP_DEFECT_CODE)		= 0; 		//告警码
    ReadPara2(CP_SYS_ST_CODE)		= 0; 		//系统状态
    ReadPara2(CP_IGBT_TEMP)			= 0;   		//IGBT温度
    ReadPara2(CP_VOL)				= 0;        //母线电压
    ReadPara2(CP_V_FEEDBACK)		= 0;  		//电容电压
    ReadPara2(CP_I_FEEDBACK)		= 0;  		//充电电流
    ReadPara2(CP_DC24V_TEMP)		= 0;  		//充电器DC24V电源温度
    ReadPara2(CP_INTERSPACE_TEMP)	= 0;		//充电器内腔温度
    ReadPara2(CP_AC_LOWVOL) 		= 100;  	//电网欠压值
    ReadPara2(CP_AC_LOWVOL_BACK) 	= 40;  		//电网欠压回差值
    ReadPara2(CP_AC_OVERVOL) 		= 540;  	//电网过压值
    ReadPara2(CP_AC_OVERVOL_BACK) 	= 40;  		//电网过压回差值
    ReadPara2(CP_ARM_BUILD_YEAR) 	= 0;  		//充电器ARM编译年
    ReadPara2(CP_ARM_BUILD_DATE) 	= 0;  		//充电器ARM编译月日
	ReadPara2(CP_ARM_BUILD_TIME) 	= 0;  		//充电器ARM编译时分
	
	DefectCodeH_RstCnt_Default();				// 手动模式下的自复位次数重置默认值
	DefectCodeM_RstCnt_Default();				// 手动模式下的自复位次数重置默认值
}

void CalculPara(u16 ParaID)
{

    switch(ParaID)
    {
		case COMM_ADDR:
		{
			ChangeCommAddr(ReadPara(COMM_ADDR));
			break;
		}
		case COMM_BDR:
		{
			if (CrcPassFlag == 666)
			{
				ChangeCommBDR(ReadPara(COMM_BDR));
			}
			break;
		}
		case MOD_CTRL:
		{
			if((ReadPara(MOD_CTRL)&0xf0)==0x40)
			{
				WritePara(WORK_MOD, 3);			
			}
			break;
		}
		case CHARG_V_SET:
		{
			WriteChargPara((CP_V_SET | 0x8000), ReadPara(CHARG_V_SET));
			break;
		}
		case CHARG_I_SET:
		{
			WriteChargPara((CP_I_SET | 0x8000), ReadPara(CHARG_I_SET));
			break;
		}
		case ERR_RST:
		{
			WriteChargPara((CP_ERR_RST | 0x8000), ReadPara(ERR_RST));
			break;
		}
		case CHARG_ALARM_AUTO_RST_EN:
		{
			WriteChargPara((CP_ALARM_AUTO_RST_EN | 0x8000), ReadPara(CHARG_ALARM_AUTO_RST_EN));
			break;
		}
		case CHARG_ALARM_EN:
		{
			WriteChargPara((CP_ALARM_EN | 0x8000), ReadPara(CHARG_ALARM_EN));
			break;
		}
		default:
		{
			break;
		}
    }

    UpDateFlag=0;		//参数已更改完毕
}

void CalculPara1 (void)
{
	if (CrcPassFlag == 666)
	{
		ChangeCommBDR(ReadPara(COMM_BDR));
	}
	
	if((ReadPara(MOD_CTRL)&0xf0)==0x40)
	{
		WritePara(WORK_MOD, 3);			
	}

	ChangeCommAddr(ReadPara(COMM_ADDR));
	WriteChargPara((CP_V_SET | 0x8000), ReadPara(CHARG_V_SET));
	WriteChargPara((CP_I_SET | 0x8000), ReadPara(CHARG_I_SET));
	WriteChargPara((CP_ERR_RST | 0x8000), ReadPara(ERR_RST));
	WriteChargPara((CP_ALARM_AUTO_RST_EN | 0x8000), ReadPara(CHARG_ALARM_AUTO_RST_EN));
	WriteChargPara((CP_ALARM_EN | 0x8000), ReadPara(CHARG_ALARM_EN));
}

void DownLoadToDsp_Judge (u16 PARAID)			
{
	//union	EXUART_COMMAND Command;
	
	switch (PARAID)
	{
		case	DEFECT_CODE	:{	DownLoadToDsp = 0;	break;}
		case	SYS_ST_CODE	:{	DownLoadToDsp = 0;	break;}
		case	V_SET	:{	DownLoadToDsp = 0;	break;}
		case	C_VOL	:{	DownLoadToDsp = 0;	break;}
		case	IGBT_TEMP	:{	DownLoadToDsp = 0;	break;}
		case	MOTO_TEMP	:{	DownLoadToDsp = 0;	break;}
		case	TEMP0	:{	DownLoadToDsp = 0;	break;}
		case	TEMP1	:{	DownLoadToDsp = 0;	break;}
		case	TEMP2	:{	DownLoadToDsp = 0;	break;}
		case	V_FEEDBACK	:{	DownLoadToDsp = 0;	break;}
		case	I_FEEDBACK	:{	DownLoadToDsp = 0;	break;}
		case	T_SET	:{	DownLoadToDsp = 0;	break;}
		case	SEC_POS_NUM	:{	DownLoadToDsp = 0;	break;}
		case	SEC_POS	:{	DownLoadToDsp = 0;	break;}
		case	SEC_CODER_ANGLE	:{	DownLoadToDsp = 0;	break;}
		case	DISCHARGE_TIM	:{	DownLoadToDsp = 0;	break;}
		case	DISCHARGE_ACCTIM	:{	DownLoadToDsp = 0;	break;}
		case	ALARM_LOCKH	:{	DownLoadToDsp = 0;	break;}
		case	ALARM_AUTO_RST_ENH	:{	DownLoadToDsp = 0;	break;}
		case	CAP_VOLT	:{	DownLoadToDsp = 0;	break;}
		case	ANALOG_IN0	:{	DownLoadToDsp = 0;	break;}
		case	ALARM_MASKH	:{	DownLoadToDsp = 0;	break;}
		case	DEFECT_CODEH	:{	DownLoadToDsp = 0;	break;}
		case	MOTO_SAFE_TEMP	:{	DownLoadToDsp = 0;	break;}
		case	PITCH_PLC_STATE	:{	DownLoadToDsp = 0;	break;}
		case	DIH_STA	:{	DownLoadToDsp = 0;	break;}
		case	DI_STA	:{	DownLoadToDsp = 0;	break;}
		case	DO_STA	:{	DownLoadToDsp = 0;	break;}
		case	USER_ARM_BUILD_YEAR	:{	DownLoadToDsp = 0;	break;}
		case	USER_ARM_BUILD_DATE	:{	DownLoadToDsp = 0;	break;}
		case	USER_ARM_BUILD_TIME	:{	DownLoadToDsp = 0;	break;}
		case	USER_PARA1_H	:{	DownLoadToDsp = 0;	break;}
		case	USER_PARA1_L	:{	DownLoadToDsp = 0;	break;}
		case	USER_PARA2_H	:{	DownLoadToDsp = 0;	break;}
		case	USER_PARA2_L	:{	DownLoadToDsp = 0;	break;}
		case	USER_PARA3_H	:{	DownLoadToDsp = 0;	break;}
		case	USER_PARA3_L	:{	DownLoadToDsp = 0;	break;}
		case	CONTROLWORD_DISP	:{	DownLoadToDsp = 0;	break;}
		case	TARGET_POSITION_L	:{	DownLoadToDsp = 0;	break;}
		case	TARGET_POSITION_H	:{	DownLoadToDsp = 0;	break;}
		case	DATAINIT_SELECT	:{	DownLoadToDsp = 0;	break;}
		case	SAVE_PARA	:{	DownLoadToDsp = 0;	break;}
		case	SEC_CODER_ANGLEH	:{	DownLoadToDsp = 0;	break;}
		case	REAL_ANGLE	:{	DownLoadToDsp = 0;	break;}
		case	REAL_ANGLEH	:{	DownLoadToDsp = 0;	break;}
		case	PITCH_SPEED	:{	DownLoadToDsp = 0;	break;}
		case	FAN_ON_DELAY	:{	DownLoadToDsp = 0;	break;}
		case	CO_CONSUMER_HEARTBEAT_TIME	:{	DownLoadToDsp = 0;	break;}
		case	ZLG7289_RES	:{	DownLoadToDsp = 0;	break;}
		case	BOFFCNT	:{	DownLoadToDsp = 0;	break;}
		case	TECCNT	:{	DownLoadToDsp = 0;	break;}
		case	ARM_DSP_COMMPARA0	:{	DownLoadToDsp = 0;	break;}
		case	C_VOL_ONOFF	:{	DownLoadToDsp = 0;	break;}
		case	C_VOL_ONOFF_SEL	:{	DownLoadToDsp = 0;	break;}
		case	ERRSAVE_ADDR_DISPL	:{	DownLoadToDsp = 0;	break;}
		case	ERRSAVE_ADDR_DISPH	:{	DownLoadToDsp = 0;	break;}
		default		:{	DownLoadToDsp = 1;	break;}
	}
}

void	ChangePara(void)
{
    if(UpDateFlag)		//参数有更改
    {
        CalculPara(UpDateParaID);
    }
}

const s16 crc_ta[256]=
{
    // CRC 余式表
    0x0000, 0x1021, 0x2042, 0x3063, 0x4084, 0x50a5, 0x60c6, 0x70e7,
    0x8108, 0x9129, 0xa14a, 0xb16b, 0xc18c, 0xd1ad, 0xe1ce, 0xf1ef,
    0x1231, 0x0210, 0x3273, 0x2252, 0x52b5, 0x4294, 0x72f7, 0x62d6,
    0x9339, 0x8318, 0xb37b, 0xa35a, 0xd3bd, 0xc39c, 0xf3ff, 0xe3de,
    0x2462, 0x3443, 0x0420, 0x1401, 0x64e6, 0x74c7, 0x44a4, 0x5485,
    0xa56a, 0xb54b, 0x8528, 0x9509, 0xe5ee, 0xf5cf, 0xc5ac, 0xd58d,
    0x3653, 0x2672, 0x1611, 0x0630, 0x76d7, 0x66f6, 0x5695, 0x46b4,
    0xb75b, 0xa77a, 0x9719, 0x8738, 0xf7df, 0xe7fe, 0xd79d, 0xc7bc,
    0x48c4, 0x58e5, 0x6886, 0x78a7, 0x0840, 0x1861, 0x2802, 0x3823,
    0xc9cc, 0xd9ed, 0xe98e, 0xf9af, 0x8948, 0x9969, 0xa90a, 0xb92b,
    0x5af5, 0x4ad4, 0x7ab7, 0x6a96, 0x1a71, 0x0a50, 0x3a33, 0x2a12,
    0xdbfd, 0xcbdc, 0xfbbf, 0xeb9e, 0x9b79, 0x8b58, 0xbb3b, 0xab1a,
    0x6ca6, 0x7c87, 0x4ce4, 0x5cc5, 0x2c22, 0x3c03, 0x0c60, 0x1c41,
    0xedae, 0xfd8f, 0xcdec, 0xddcd, 0xad2a, 0xbd0b, 0x8d68, 0x9d49,
    0x7e97, 0x6eb6, 0x5ed5, 0x4ef4, 0x3e13, 0x2e32, 0x1e51, 0x0e70,
    0xff9f, 0xefbe, 0xdfdd, 0xcffc, 0xbf1b, 0xaf3a, 0x9f59, 0x8f78,
    0x9188, 0x81a9, 0xb1ca, 0xa1eb, 0xd10c, 0xc12d, 0xf14e, 0xe16f,
    0x1080, 0x00a1, 0x30c2, 0x20e3, 0x5004, 0x4025, 0x7046, 0x6067,
    0x83b9, 0x9398, 0xa3fb, 0xb3da, 0xc33d, 0xd31c, 0xe37f, 0xf35e,
    0x02b1, 0x1290, 0x22f3, 0x32d2, 0x4235, 0x5214, 0x6277, 0x7256,
    0xb5ea, 0xa5cb, 0x95a8, 0x8589, 0xf56e, 0xe54f, 0xd52c, 0xc50d,
    0x34e2, 0x24c3, 0x14a0, 0x0481, 0x7466, 0x6447, 0x5424, 0x4405,
    0xa7db, 0xb7fa, 0x8799, 0x97b8, 0xe75f, 0xf77e, 0xc71d, 0xd73c,
    0x26d3, 0x36f2, 0x0691, 0x16b0, 0x6657, 0x7676, 0x4615, 0x5634,
    0xd94c, 0xc96d, 0xf90e, 0xe92f, 0x99c8, 0x89e9, 0xb98a, 0xa9ab,
    0x5844, 0x4865, 0x7806, 0x6827, 0x18c0, 0x08e1, 0x3882, 0x28a3,
    0xcb7d, 0xdb5c, 0xeb3f, 0xfb1e, 0x8bf9, 0x9bd8, 0xabbb, 0xbb9a,
    0x4a75, 0x5a54, 0x6a37, 0x7a16, 0x0af1, 0x1ad0, 0x2ab3, 0x3a92,
    0xfd2e, 0xed0f, 0xdd6c, 0xcd4d, 0xbdaa, 0xad8b, 0x9de8, 0x8dc9,
    0x7c26, 0x6c07, 0x5c64, 0x4c45, 0x3ca2, 0x2c83, 0x1ce0, 0x0cc1,
    0xef1f, 0xff3e, 0xcf5d, 0xdf7c, 0xaf9b, 0xbfba, 0x8fd9, 0x9ff8,
    0x6e17, 0x7e36, 0x4e55, 0x5e74, 0x2e93, 0x3eb2, 0x0ed1, 0x1ef0
};

u16 CRC16(u8 *ptr, u8 len)
{
    u16 crc;
    unsigned char da;
    crc=0;
    while(len--!=0)
    {
        da=(unsigned char) (crc/0x100);		// 以8 位二进制数的形式暂存CRC 的高8 位
        crc<<=8; 							// 左移8 位，相当于CRC 的低8 位乘以28
        crc^=crc_ta[da^*ptr]; 				// 高8 位和当前字节相加后再查表求CRC,再加上以前的CRC
        ptr++;
    }
    return(crc);
}

unsigned int crcForSingle;
unsigned int CRC16ForSingle(unsigned int Data) //不允许同一时刻在不同的地方调用，调用前必须用CRC16ForSingleReset清零
{
    unsigned char da;
    {
        //高8 位
        da=(unsigned char) (crcForSingle/0x100); // 以8 位二进制数的形式暂存CRC 的高8 位
        crcForSingle<<=8;                            // 左移8 位，相当于CRC 的低8 位乘以28
        crcForSingle^=crc_ta[da^(unsigned char)(Data / 256)]; //高8 位和当前字节相加后再查表求CRC,再加上以前的CRC

        //低8 位
        da=(unsigned char) (crcForSingle/0x100); // 以8 位二进制数的形式暂存CRC 的高8 位
        crcForSingle<<=8;                            // 左移8 位，相当于CRC 的低8 位乘以28
        crcForSingle^=crc_ta[da^(unsigned char) (Data & 0xff)]; //低8 位和当前字节相加后再查表求CRC,再加上以前的CRC
    }
    return(crcForSingle);
}

void CRC16ForSingleReset(void)
{
    crcForSingle = 0;
}


