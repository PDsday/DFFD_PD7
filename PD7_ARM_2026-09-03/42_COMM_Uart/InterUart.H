#ifndef	_INTERUART_
#define	_INTERUART_
#include "stm32f4xx.h"

#define	INUART_TX_DATA_FRAMELEN	12+2			//发送数据帧长度
#define	INUART_RX_DATA_FRAMELEN	12+4				//接收数据帧长度

#define	SEND_CMDH_NO		0			//CMDH在发送数据缓冲区中的位置
#define	SEND_CMDL_NO		1			//CMDL在发送数据缓冲区中的位置
#define	SEND_DATAH_NO		2			//DATAH在发送数据缓冲区中的位置
#define	SEND_DATAL_NO		3			//DATAL在发送数据缓冲区中的位置
#define	SEND_SETH_NO		4			//SETH在发送数据缓冲区中的位置
#define	SEND_SETL_NO		5			//SETL在发送数据缓冲区中的位置
#define	SEND_EXSETH_NO		6			//扩展SETH在发送数据缓冲区中的位置
#define	SEND_EXSETL_NO		7			//扩展SETL在发送数据缓冲区中的位置
#define	SEND_STMSTATUSH_NO	8			//STM状态H在发送数据缓冲区中的位置
#define	SEND_STMSTATUSL_NO	9			//STM状态L在发送数据缓冲区中的位置
#define	SEND_DECODEH_NO	   10			//高十六位故障码H在发送数据缓冲区中的位置
#define	SEND_DECODEL_NO	   11			//高十六位故障码L在发送数据缓冲区中的位置
#define	SEND_AUTOH_NO	   12			//高十六位故障码H在发送数据缓冲区中的位置
#define	SEND_AUTOL_NO	   13			//高十六位故障码L在发送数据缓冲区中的位置

#define	REV_DATAH_NO		0			//DATAH在接收数据缓冲区中的位置
#define	REV_DATAL_NO		1			//DATAL在接收数据缓冲区中的位置
#define	REV_VFBH_NO			2			//速度反馈H在接收数据缓冲区中的位置
#define	REV_VFBL_NO			3			//速度反馈L在接收数据缓冲区中的位置
#define	REV_TSETH_NO		4			//力矩设定H在接收数据缓冲区中的位置
#define	REV_TSETL_NO		5			//力矩设定L在接收数据缓冲区中的位置
#define	REV_IFBH_NO			6			//电流反馈H在接收数据缓冲区中的位置
#define	REV_IFBL_NO			7			//电流反馈L在接收数据缓冲区中的位置
#define	REV_DSPSTATUSH_NO	8			//DSP状态H在接收数据缓冲区中的位置
#define	REV_DSPSTATUSL_NO	9			//DSP状态L在接收数据缓冲区中的位置

#define	REV_POSITIONLL_NO	10			//位置码H在接收数据缓冲区中的位置
#define	REV_POSITIONLH_NO	11			//位置码L在接收数据缓冲区中的位置
#define	REV_POSITIONHH_NO	12			//位置圈数H在接收数据缓冲区中的位置
#define	REV_EX_NO			13			//位置圈数L在接收数据缓冲区中的位置

struct	INUART_COMMAND_BIT{
u16 PARAID:14;			//参数ID					BIT0~13
u16 CONTENT:1;			//命令/ID	0 ID   1 命令	BIT14
u16 RWBIT:1;			//读写标志 	0 读   1 写		BIT15
};
union	INUART_COMMAND{
u16 all;
struct	INUART_COMMAND_BIT	bit;
};

struct	DSPCONTROLWORD_BIT{
u16 WatchDogLock:1;			//BIT00 锁定DSP硬件看门狗
u16 DisCharge:1;			//BIT01 手动泄放
u16 PitchAngleSet:1;		//BIT02 校值指令
u16 MotorHeat:1;			//BIT03 电机预热
u16 Fan0On:1;				//BIT04	强制开启底座风机
u16 Fan1On:1;				//BIT04	强制开启内腔风机
u16 rsvd6:1;				//BIT06	预留
u16 rsvd7:1;				//BIT07	预留
u16 MotorRunCtrl:1;			//BIT08 运行控制权
u16 MotorRun:1;				//BIT09 运行指令
u16 MotorRunSet:1;			//BIT10 运行设定控制权
u16 rsvd11:1;			    //BIT11	预留
u16 ErrReset:1;				//BIT12	故障复位
u16 RunMode:1;				//BIT13	运行模式（0=位置环；1=速度环）
u16 CurrentMode:1;			//BIT14	电流环模式（0=非电流环；1=电流环）
u16 Break:1;				//BIT15	抱闸指令  
};
union	DSPCONTROLWORD{
u16 all;
struct	DSPCONTROLWORD_BIT	bit;
};

void InUart_Configuration(void);
extern u8 DSPReturnPCFlag; // DSP返回数据标志：0未返回数据，1已返回数据
extern u8 InUartErrFlag; // 与DSP通讯失败标志：1失败
void Dsp_Set(void);
#endif
