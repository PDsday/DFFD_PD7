#include "InterUart.H"
#include "stm32f4xx_conf.h"
#include "ExternPrototype.h"
#include "TimeBase.h"
#include "CL2351.h"
#include "state_machine.h"
#include "CANopenParaPreocess.h"
#include "ParaProcess.h"
//#include "PitchParameter.h"

#define USART2_DR_Base 0x40004404
#define INUART_RX_OVERTIME 10
#define INUART_TX_OVERTIME 10

#define READ_QUEUE_LEN (sizeof(ReadDspFrameQueue)/sizeof(u16))
u16	ReadDspFrameQueue[] =	//DSP本地轮询参数
{
	SYS_ST_CODE,			//DSP系统状态
	DEFECT_CODET,			//DSP高16位故障码
	V_SET,					//速度设定
	V_FEEDBACK,				//速度反馈
	I_FEEDBACK,				//电流设定
	T_SET,					//力矩设定
	ACTUALTORQUE,			//扭矩反馈
	MOTO_TEMP,				//电机温度	
	IGBT_TEMP,				//IGBT温度
	C_VOL,					//母线电压
	OVER_I_TOTAL,			//驱动器超载量
	MOTOOVERLOADDISP,		//电机超载量
	MOTOR_ANGLE,			//桨叶角度
	0,						//低速轮询其它参数
};

#define WRITE_QUEUE_LEN (sizeof(WriteDspFrameQueue)/sizeof(u16))

u16	WriteDspFrameQueue[] =	//DSP本地下传参数
{
	(0x8000 | WORK_MOD            ),         
	(0x8000 | BRAKE_ON_DELAY      ),         
	(0x8000 | BRAKE_OFF_DELAY     ),         
	(0x8000 | V_PP                ),         
	(0x8000 | V_PI                ),         
	(0x8000 | V_DIR_MOD           ),         
	(0x8000 | SCALE_A             ),         
	(0x8000 | SCALE_B             ),         
	(0x8000 | Q_RESISTANCE        ),         
	(0x8000 | PM_FLUX             ),         
	(0x8000 | MOTOR_LD            ),         
	(0x8000 | MOTOR_LQ            ),  
	(0x8000 | HAND_SLOW_SPEED     ), 
	(0x8000 | P_PV                ),         
	(0x8000 | MOTO_PP_NUM         ),         
	(0x8000 | P_PACC              ),         
	(0x8000 | P_PDEC              ),         
	(0x8000 | OFFSET_ANGLE        ),         
	(0x8000 | WAVE_ADJ10          ),         
	(0x8000 | WAVE_ADJ12          ),         
	(0x8000 | WAVE_ADJ13          ),         
	(0x8000 | WAVE_ADJ14          ),         
	(0x8000 | WAVE_ADJ15          ),         
	(0x8000 | CAN_CURRE_FIR       ),         
	(0x8000 | CAN_MXVOL_FIR       ),         
	(0x8000 | CAN_SPEED_FIR       ),         
	(0x8000 | SAFE_CLOSE_SPEED    ),         
	(0x8000 | MOTOOVERLOADMAXI    ),         
	(0x8000 | MOTOOVERLOADTIMES   ),         
	(0x8000 | MOTOOVERLOADI       ),         
	(0x8000 | DSP_AUTORUN_OVERTIME)          
};

u8 InUart_RxBuf[INUART_RX_DATA_FRAMELEN];
u8 InUart_TxBuf[INUART_TX_DATA_FRAMELEN];
u8 InUartRxLoc = 0;
u8 InUartTxLoc = 0;
u8 InUartRxFullFlag = 0;
u8 InUartStartSend_Delay = 0;
u16	ReadQueueLoc = 0;
u16	WriteQueueLoc = 0;
u16 DdtaChannel = 0;				//0 发送本地查询帧 1 发送PC通讯帧
u16 ActiveDdtaChannel = 0;			//0 发送本地查询帧 1 发送PC通讯帧
u16 DSPErrCode = 0;
s32	DspSet = 0;
u16	InUartStartFlag = 0;
u16	InUartResendCnt = 0;
u16	InUartTxOverTimer = 0;
u16	InUartTxOverFlag = 0;
u16	InUartRxOverTimer = 0;
u16	InUartAckFlag = 1;				// 0 DSP未返回 1 DSP已返回
u32 InUartIdeCnt = 0; 				// 与DSP通讯空闲计数
u16	PcFrameWaitFlag = 0;
u8 DSPReturnPCFlag = 1; 			// DSP返回PC数据标志：0未返回数据，1已返回数据 初始值应为1
u8 Arm_Dsp_CommErr_Flag = 0;
u8 Arm_Dsp_CommErr_Step = 0;
u8 InUartErrFlag = 2; 				// 与DSP通讯失败标志：1失败
u16	PcFrameCmd = 0, PcFrameData = 0;
u16 Filter_V_Back = 0;        		// 平均值滤波后的反馈速度
u16 Filter_I_Back = 0;        		// 平均值滤波后的反馈电流
u16 Filter_T_Set  = 0;        		// 平均值滤波后的力矩设定
s32 PosReg = 0;           			// 桨叶角度 精度0.01°
s16 FastVol = 0;
u16 TxCrc = 0;
u16 RxCrc = 0;
u16 CrcErrCnt = 0;
u16 CrcPassFlag = 0;
u16 VsetTemp = 0;
u16 VfebTemp = 0;
u16 DSP_Status = 0;					// Bit7=抱闸实际状态反馈；Bit6=底座风机状态反馈；Bit5桨叶角度初始化完成标志；Bit4DSP心跳位(2ms翻转一次)
u16 DspCommErrOverTime_Cnt = 0;
u16 DspCommErrOverTime_Cnt1 = 0;
s32 UserTargetPosition = 8900; 		// 位置给定8900代表89°
s32 UserTargetSpeed = 0; 			// 速度给定200代表2°/S
s16 SpeedLimit = 200;				// 位置环模式下的桨叶速度限幅，200代表2°/S	最终下传给DSP的速度限幅
s16 PitchSpeedLimit = 200;			// 位置环模式下的桨叶速度限幅，200代表2°/S	东方设置的速度限幅
u8 SysParaInitDone_OldVal = 0;		// 系统层级的参数已准备就绪(0到1上升沿)，需下传更新到DSP
u16 dsp_slowly_para_id = DSP_BUILD_YEAR;

#ifdef STARS_TEST
u8 SysParaInitDone = 0;				// 系统层级的参数已准备就绪(0到1上升沿)，需下传更新到DSP（星辰测试用）
#endif

long long Delay = 0;
bool DspHeartBeatFlagOld = 0;
bool MotorHeat = 0; 				// 电机预热（预留）
bool DisCharge = 0;					// 放电指令
bool Break24V = 0;					// 抱闸指令
bool Fan0On = 0;					// 强制开启底座风机
bool Fan1On = 0;					// 强制开启内腔风机
bool PitchAngleSet = 0;				// 桨叶角度校准指令
bool Reset= 0;						// 故障复位总指令
bool ErrReset= 0;					// 东方复位指令
bool ErrReset_Stars = 0;			// 星辰复位指令
bool Run = 0;						// 运行总指令
bool MotorRun = 0;					// 东方运行指令
bool MotorRun_Stars = 0;			// 星辰运行指令
bool RunMode = 0;					// 运行模式（0=位置；1=速度）
bool CurrentMode = 0;				// 星辰调试模式（0=非电流环；1=电流环）
bool SysParaDownloadToDsp = 0;		// 系统层级的参数已准备就绪，需下传更新到DSP
bool WriteDspFrameQueue_Ready = 0;

#ifndef STARS_TEST
extern u8 SysParaInitDone;			// 系统层级的参数已准备就绪(0到1上升沿)，需下传更新到DSP
#endif

extern u8 displayBuff[];
extern u8 hexCode[];
extern u8 selectBuf[];
extern u8 InUart2ErrFlag;
extern u8 Arm_Dsp_CommErr_Flag;
extern u8 Arm_Dsp_CommErr_Step;
extern s32 MotorAngle;
extern bool WatchDogLock;
extern bool Arm_Dsp_CommErr_Handle_Flag;	   			// 2.5秒后才允许打包参数给DSP

union DSPCONTROLWORD DSP_Controlword;

/*******************************************************************************
* Function Name  : DMA_Configuration
* Description    : Configures the DMA.
* Input          : None
* Output         : None
* Return         : None
*******************************************************************************/
void DMA_Configuration(void)
{
    DMA_InitTypeDef DMA_InitStructure;

    DMA_DeInit(DMA1_Stream5);
    DMA_InitStructure.DMA_Channel = DMA_Channel_4;
    DMA_InitStructure.DMA_PeripheralBaseAddr = USART2_DR_Base;                  //外设地址
    DMA_InitStructure.DMA_Memory0BaseAddr = (u32)InUart_RxBuf;                  //内存地址
    DMA_InitStructure.DMA_DIR = DMA_DIR_PeripheralToMemory;                     //dma传输方向方向
    DMA_InitStructure.DMA_BufferSize = INUART_RX_DATA_FRAMELEN;                 //设置DMA在传输时缓冲区的长度
    DMA_InitStructure.DMA_PeripheralInc = DMA_PeripheralInc_Disable;            //设置DMA的外设递增模式，一个外设
    DMA_InitStructure.DMA_MemoryInc = DMA_MemoryInc_Enable;                     //设置DMA的内存递增模式
    DMA_InitStructure.DMA_PeripheralDataSize = DMA_PeripheralDataSize_Byte;     //外设数据字长
    DMA_InitStructure.DMA_MemoryDataSize = DMA_MemoryDataSize_Byte;             //内存数据字长
    DMA_InitStructure.DMA_Mode =DMA_Mode_Circular;        						//设置DMA的传输模式：连续不断的循环模式
    DMA_InitStructure.DMA_Priority = DMA_Priority_VeryHigh;                     //设置DMA的优先级别
    DMA_InitStructure.DMA_FIFOMode = DMA_FIFOMode_Disable;
    DMA_InitStructure.DMA_FIFOThreshold =  DMA_FIFOThreshold_HalfFull;
    DMA_InitStructure.DMA_MemoryBurst =  DMA_MemoryBurst_Single;
    DMA_InitStructure.DMA_PeripheralBurst = DMA_PeripheralBurst_Single;
    DMA_Init(DMA1_Stream5, &DMA_InitStructure);

    DMA_Cmd(DMA1_Stream5, ENABLE);
    DMA_ITConfig(DMA1_Stream5, DMA_IT_TC, ENABLE);
    USART_DMACmd(USART2, USART_DMAReq_Rx, ENABLE);
}

/*******************************************************************************
* 函数名 : USART_Configuration
* 描  述 : 配置与DSP相连的USART
* 输  入 : 无
* 输  出 : 无
* 返  回 : 无
*******************************************************************************/
void InUart_Configuration(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;
    USART_InitTypeDef USART_InitStructure;
    NVIC_InitTypeDef NVIC_InitStructure;

    //与STM32F10X不同，STM32F40X使用端口复用时需要使用GPIO_PinAFConfig函数进行指定引脚的挂载,
    //除ADC和DAC外的所有非GPIO功能，都要使用GPIO_PinAFConfig函数进行端口复用，端口复用没有时钟，直接使用即可

    /*AF功能的映射*/
    GPIO_PinAFConfig(GPIOD,GPIO_PinSource5, GPIO_AF_USART2);
    GPIO_PinAFConfig(GPIOD,GPIO_PinSource6, GPIO_AF_USART2);

    /* Configure USART2 Tx (PD.05) as alternate function push-pull */
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_5;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF;
    GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
    GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_NOPULL;
    GPIO_Init(GPIOD, &GPIO_InitStructure);

    /* Configure USART2 Rx (PD.06) as input floating */
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_6;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF;
    GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
    GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_NOPULL;
    GPIO_Init(GPIOD, &GPIO_InitStructure);

    /* 允许USART2中断 */
    NVIC_InitStructure.NVIC_IRQChannel = USART2_IRQn;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = USART2_TX_PREPRIORITY;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = USART2_TX_SBUPRIORITY;
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&NVIC_InitStructure);

    /* 允许DMA1中断 */
    NVIC_InitStructure.NVIC_IRQChannel = DMA1_Stream5_IRQn;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = USART2_DMA1_4_5_PREPRIORITY;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = USART2_DMA1_4_5_SBUPRIORITY;
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&NVIC_InitStructure);

    /* Enable USART2 clock */
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_USART2, ENABLE);

    /* DMA1 clock enable */
    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_DMA1, ENABLE);

    USART_InitStructure.USART_BaudRate = INTER_USART_BAUDRATE; //
    USART_InitStructure.USART_WordLength = USART_WordLength_8b;
    USART_InitStructure.USART_StopBits = USART_StopBits_1;
    USART_InitStructure.USART_Parity = USART_Parity_No;
    USART_InitStructure.USART_Mode = USART_Mode_Rx | USART_Mode_Tx;
    USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;

    /* 配置USART2 */
    USART_Init(USART2, &USART_InitStructure);

    /* 允许USART2接收、发送中断 */
    USART_ITConfig(USART2, USART_IT_TXE, DISABLE);   	//DISABLE
    USART_ITConfig(USART2, USART_IT_ERR, ENABLE);      	//允许串口接收错误中断

    DMA_Configuration();

    /* 允许 USART2 */
    USART_Cmd(USART2, ENABLE);
}

/*******************************************************************************
* Function Name  : DMA1_Channel6_IRQHandler
* Description    : This function handles DMA1 Channel 6 interrupt request.
* Input          : None
* Output         : None
* Return         : None
*******************************************************************************/
void DMA1_Stream5_IRQHandler(void)
{
    if(DMA_GetITStatus(DMA1_Stream5,DMA_IT_TCIF5) != RESET)
    {
        DMA_ClearITPendingBit (DMA1_Stream5,DMA_IT_TCIF5);

        InUartRxFullFlag = 1;
        InUartRxOverTimer = 0;      // 超时计数清零
        InUartRxLoc = 0;

        DMA_Configuration();        // 重新初始化DMA确保DMA传输目的起始地址为InUart_RxBuf[0]
    }
}

void USART2_IRQHandler(void)
{
    CPU_CRITICAL_ENTER();         // 关总中断

    if(USART_GetITStatus(USART2, USART_IT_TXE) != RESET)
    {
        if(InUartTxLoc > (INUART_TX_DATA_FRAMELEN - 1))
        {
            InUartTxLoc = 0;
            USART_ITConfig(USART2, USART_IT_TXE, DISABLE);
        }
        else
        {
            USART_SendData(USART2, InUart_TxBuf[InUartTxLoc]);
            InUartTxLoc++;
        }
    }

    /* 串口错误中断处理 */
    if(USART_GetITStatus(USART2, USART_IT_ORE) != RESET) 	// 溢出错误
    {
        USART_GetFlagStatus(USART2, USART_FLAG_ORE);       	// 清除错误标志：先读取错误标志, 再读取接收寄存器的内容
        USART_ReceiveData(USART2);    //

        InUartRxOverTimer = 0;                           	// 超时计数清零
        InUartRxLoc = 0;                                 	// 接收计数清零  重发
    }
	
	if(USART_GetITStatus(USART2, USART_IT_FE)  != RESET)   	// 帧错误
	{
		USART_GetFlagStatus(USART2, USART_FLAG_FE);       	// 清除错误标志：先读取错误标志, 再读取接收寄存器的内容
		USART_ReceiveData(USART2);    						// 不读就无法清除这个标志
		InUartRxOverTimer = 0;                           	// 超时计数清零
        InUartRxLoc = 0;                                 	// 接收计数清零  重发
	}
	
	if(USART_GetITStatus(USART2, USART_IT_NE)  != RESET)   	// 帧错误
	{
		USART_GetFlagStatus(USART2, USART_FLAG_NE);       	// 清除错误标志：先读取错误标志, 再读取接收寄存器的内容
		USART_ReceiveData(USART2);    						// 不读就无法清除这个标志
		InUartRxOverTimer = 0;                           	// 超时计数清零
        InUartRxLoc = 0;                                 	// 接收计数清零  重发
	}
	
	if(USART_GetITStatus(USART2, USART_IT_PE)  != RESET)   	// 帧错误
	{
		USART_GetFlagStatus(USART2, USART_FLAG_PE);       	// 清除错误标志：先读取错误标志, 再读取接收寄存器的内容
		USART_ReceiveData(USART2);    						// 不读就无法清除这个标志
		InUartRxOverTimer = 0;                           	// 超时计数清零
        InUartRxLoc = 0;                                 	// 接收计数清零  重发
	}

    CPU_CRITICAL_EXIT();          // 开总中断
}

void	UpdateInUartTxFrame(u16 Cmd,u16 Data)				// 更新发往DSP的数据帧
{
    DdtaChannel = 1;										// 0 发送本地查询帧 1 发送PC通讯帧
    PcFrameCmd = Cmd;
    PcFrameData = Data;
    PcFrameWaitFlag = 1;
}

extern s16 Pset_Test;
void Dsp_Set(void)
{
	if (ReadPara(ARM_RESERVE_PARA_831) != 5555)				//东方设置						
	{
		//RunMode = 0;										//位置环
		CurrentMode = 0;									//注意！此标志必须设置为0！仅星辰上位机调试才允许设置为电流环！
		
		if ((RunMode == 0) && (CurrentMode == 0))			//位置环
		{
			DspSet = (s32)UserTargetPosition; 				//东方位置给定	8900对应位置给定89°
		}
		else if ((RunMode == 1) && (CurrentMode == 0))		//速度环 	
		{
			DspSet = (s32)UserTargetSpeed * ReadPara(SCALE_B) / 600 * 27648 / ReadPara(SCALE_A) / ReadPara(MAX_V);	//东方速度给定UserTargetSpeed=200代表2°/S
		}
		else
		{
			RunMode = 0;
			CurrentMode = 0;
			DspSet = 8900;  
		}
	}
	else													//仅星辰调试用！
	{
		if (ReadPara(WORK_MOD) == 1)						//1=位置环
		{
			RunMode = 0;
			CurrentMode = 0;
		}
		else if (ReadPara(WORK_MOD) == 2)					//2=速度环
		{
			RunMode = 1;
			CurrentMode = 0;
		}
		else if (ReadPara(WORK_MOD) == 3)					//3=电流环
		{
			RunMode = 0;
			CurrentMode = 1;
		}
		
		if ((RunMode == 0) && (CurrentMode == 0))			//位置环
		{
			DspSet = (s32)ReadPara(ARM_RESERVE_PARA_832); 	//星辰位置给定	8900对应位置给定89°
			
			//DspSet = Pset_Test;
		}
		else if ((RunMode == 1) && (CurrentMode == 0))		//速度环 	
		{
			DspSet = (s32)PcSet;							//速度给定		RPM转速=PcSet / 27648 * 最高转速
		}
		else if (CurrentMode == 1)							//电流环
		{
			DspSet = (s32)PcSet;                       		//电流给定
		}
		else
		{
			DspSet = 0;  
		}
	}
}

void InUartTxFrameAsm(u16 Cmd,u16 Data)
{
    u16	i; 

	MotorRun_Stars = PcCtrlFlag;									//星辰调试运行命令
	
	if (ReadPara(ARM_RESERVE_PARA_831) != 5555)						//星辰出厂设置：ReadPara(ARM_RESERVE_PARA_831)=0
	{
		SpeedLimit = PitchSpeedLimit;								//东方设置：位置环模式下的桨叶速度限幅，200代表2°/S
		MotorRun_Stars = 0;											//星辰运行命令强制清零
	}
	else
	{
		SpeedLimit = ReadPara(P_PV);								//星辰调试：位置环模式下的桨叶速度限幅，200代表2°/S
		MotorRun = 0;												//东方运行命令强制清零
	}
	
	Run = MotorRun || MotorRun_Stars;								//运行总命令 = 东方运行命令 | 星辰调试运行命令

	if (((ReadPara(DEFECT_CODE) & 0xFFFF) != 0)	||					//DSP低16位处理方式为自由停车的故障
	   ((ReadPara(DEFECT_CODET) & 0x03F8) != 0)	||					//DSP高16位处理方式为自由停车的故障
	   ((ReadPara(DEFECT_CODEM) & 0x0006) != 0))					//ARM高16位处理方式为自由停车的故障
	{
		Run = 0;													//产生了处理方式为自由停车的故障，给DSP下发关使能命令
	}

	ErrReset_Stars = ReadPara(ERR_RST);								//星辰复位命令
	Reset = ErrReset || ErrReset_Stars;								//驱动器复位总命令 = 东方复位命令 | 星辰复位命令	
	
	if (((ReadPara(SYS_ST_CODE) & 0x0004) == 0) && ((ReadPara(CHARG_SYS_ST_CODE) & 0x0001) == 0) //驱动器关使能 && 充电器关使能
	&& ((ReadPara(CHARG_SYS_ST_CODE) & 0x0100) == 0) && (ReadPara(C_VOL) < 460))				 //半控桥关使能 && 母线电压小于460VDC，才允许进入主动泄放功能			
	{
		;															//需根据实际接的泄放电阻设置相关参数，如设置ID182泄放电阻=9Ω、ID178泄放功率=800W
	}	
	else
	{
		DisCharge = 0;												//不满足以上条件，不允许手动泄放操作
	}
	
	DSP_Controlword.bit.WatchDogLock = 0;							//Bit00 锁定DSP硬件看门狗（预留）
	DSP_Controlword.bit.DisCharge = DisCharge;						//Bit01 手动泄放
	DSP_Controlword.bit.PitchAngleSet = PitchAngleSet;				//Bit02 校值指令
	DSP_Controlword.bit.MotorHeat = 0; 								//Bit03 电机预热（预留）
	DSP_Controlword.bit.Fan0On = 0;									//Bit04 强制开启底座风机（预留）
	DSP_Controlword.bit.Fan1On = 0;									//Bit05 强制开启内腔风机（预留）
	DSP_Controlword.bit.rsvd6 = 0;									//Bit06 预留
	DSP_Controlword.bit.rsvd7 = 0;									//Bit07 预留
	DSP_Controlword.bit.MotorRunCtrl = 1;							//Bit08	控制权(星辰用)									
	DSP_Controlword.bit.MotorRun = Run;								//Bit09	运行指令
	DSP_Controlword.bit.MotorRunSet = 1;							//Bit10 设定控制权(星辰用)
	DSP_Controlword.bit.rsvd11 = 0;									//Bit11 预留
	DSP_Controlword.bit.ErrReset = Reset; 							//Bit12 故障复位指令
	DSP_Controlword.bit.RunMode = RunMode;							//Bit13 运行模式（0=位置环；1=速度环）
	DSP_Controlword.bit.CurrentMode = CurrentMode;					//BIT14	电流环模式（0=非电流环；1=电流环） 
	DSP_Controlword.bit.Break = 0;									//BIT15	抱闸指令（预留）
	
    InUart_TxBuf[SEND_CMDH_NO] = (u8)(Cmd/256);
    InUart_TxBuf[SEND_CMDL_NO] = (u8)Cmd;
	
    InUart_TxBuf[SEND_DATAH_NO] = Data/256;
    InUart_TxBuf[SEND_DATAL_NO] = (u8)Data;
	
    InUart_TxBuf[SEND_SETH_NO] = (u8)((u32)DspSet/256);
    InUart_TxBuf[SEND_SETL_NO] = (u8)DspSet;
    InUart_TxBuf[SEND_EXSETH_NO] = (u8)((u32)DspSet/65536/256);
    InUart_TxBuf[SEND_EXSETL_NO] = (u8)((u32)DspSet/65536);
	
    InUart_TxBuf[SEND_STMSTATUSH_NO] = DSP_Controlword.all/256;
    InUart_TxBuf[SEND_STMSTATUSL_NO] = (u8)DSP_Controlword.all;
	
    InUart_TxBuf[SEND_DECODEH_NO] = SpeedLimit/256;					//位置环模式下的速度限幅值高8位		0x00C8=200代表2°/S
    InUart_TxBuf[SEND_DECODEL_NO] = (u8)SpeedLimit;					//位置环模式下的速度限幅值低8位
	
    i=CRC16(InUart_TxBuf, INUART_TX_DATA_FRAMELEN-2);
    InUart_TxBuf[INUART_TX_DATA_FRAMELEN-2]	= (u8)(i/256);
    InUart_TxBuf[INUART_TX_DATA_FRAMELEN-1]	= (u8)i;
	
    ActiveDdtaChannel = DdtaChannel;								//0 发送本地查询帧 1 发送PC通讯帧
}

u16 IsWaitStatus(void)
{
    return(PcFrameWaitFlag);
}

void Dsp_Slowly_Para_Pro(void)			//低速轮询DSP参数												
{
	switch (dsp_slowly_para_id)
	{
		case DSP_BUILD_YEAR:												
		{
			dsp_slowly_para_id = DSP_BUILD_DATE;							
			break;
		}	
		
		case DSP_BUILD_DATE:														
		{
			dsp_slowly_para_id = DSP_BUILD_TIME;										 
			break;
		}	
		
		case DSP_BUILD_TIME:														
		{
			dsp_slowly_para_id = DSP_BUILD_YEAR;										
			break;
		}	
		
		default:
		{
			dsp_slowly_para_id = DSP_BUILD_YEAR;
			break;
		}
	}	
}

void InUartSelectFrameAsm(void)
{
    if(InUartAckFlag == 1)
    {
        if(DdtaChannel == 0)		//0 发送本地查询帧 
        {
			if (SysParaDownloadToDsp == 0)
			{
				if (++ReadQueueLoc >= READ_QUEUE_LEN)
				{
					ReadQueueLoc = 0;
				}
				//InUartTxFrameAsm(ReadDspFrameQueue[ReadQueueLoc],ReadPara(ReadDspFrameQueue[ReadQueueLoc]&0x3FFF)); 	// 0x3FFF提取命令中的ID
				
				if (ReadQueueLoc == (READ_QUEUE_LEN - 1))					// 低速轮询参数
				{
					Dsp_Slowly_Para_Pro();
					InUartTxFrameAsm(dsp_slowly_para_id,ReadPara(dsp_slowly_para_id&0x3FFF)); 		// 0x3FFF提取命令中的ID
				}
				else
				{
					InUartTxFrameAsm(ReadDspFrameQueue[ReadQueueLoc],ReadPara(ReadDspFrameQueue[ReadQueueLoc]&0x3FFF)); 	// 0x3FFF提取命令中的ID
				} 
			}
			else
			{
				if(WriteDspFrameQueue_Ready == 0)
				{
					InUartTxFrameAsm(WriteDspFrameQueue[WriteQueueLoc],ReadPara(WriteDspFrameQueue[WriteQueueLoc]&0x3FFF)); // 0x3FFF提取命令中的ID
					WriteDspFrameQueue_Ready = 1;
				}
			}
        }
        else						//1 发送星辰上位机通讯帧
        {
            InUartTxFrameAsm(PcFrameCmd,PcFrameData);
        }
    }
}

void InUartStartSend()

{
    InUartRxLoc = 0;
    DMA_Configuration();        // 发送前重新初始化DMA确保DMA传输目的起始地址为InUart_RxBuf[0]
	InUartStartSend_Delay = 0;
    InUartStartFlag = 1;
    InUartTxOverFlag = 0;
    InUartTxOverTimer = 0;
    InUartAckFlag = 0;
    InUartTxLoc = 1;
    USART_ITConfig(USART2, USART_IT_TXE, ENABLE);
    USART_SendData(USART2, InUart_TxBuf[0]);
}

void InUartOverHandel(void)
{
    if((InUartStartFlag == 1) && (InUartAckFlag == 0))//发送超时处理
    {
        if(SlowTimeBaseFlag.bit.INUART == 1)
        {
            if(InUartTxOverTimer < INUART_TX_OVERTIME)
            {
                InUartTxOverTimer++;
            }
            else
            {
                InUartStartFlag = 0;
                InUartTxOverFlag = 1;
            }
            SlowTimeBaseFlag.bit.INUART = 0;
        }
    }
    else
    {
        InUartTxOverTimer = 0;
    }

    if(InUartRxLoc != 0)			//接收超时处理
    {
        if(InUartRxOverTimer < INUART_RX_OVERTIME)
        {
            InUartRxOverTimer++;
        }
        else  // 超时处理
        {
            InUartRxOverTimer = 0;
            //InUartRxLoc = 0;
        }
    }
    else
    {
        InUartRxOverTimer = 0;
    }
}

void InUartRevDataProcess(void)
{
    u16 Data;
    //static u32 InUartIdeCnt = 0; // 与DSP通讯空闲计数

    if(InUartRxFullFlag == 1)
    {
        InUartRxFullFlag = 0;
        InUartStartFlag = 0;

        if(CRC16(InUart_RxBuf,INUART_RX_DATA_FRAMELEN - 2)
        == InUart_RxBuf[INUART_RX_DATA_FRAMELEN - 2] * 256 + InUart_RxBuf[INUART_RX_DATA_FRAMELEN - 1])
        {
            InUartIdeCnt = 0; 	// 与DSP通讯空闲计数清零
			if (InUartErrFlag == 1) 
			{
				InUartErrFlag = 2; 	// 从1到2，说明ARM需拉低WKO，与DSP同步时序后，打包数据给DSP
			}

            Data = InUart_RxBuf[REV_DATAH_NO] * 256 + InUart_RxBuf[REV_DATAL_NO];          					// 数据
            MoutValue[1] =  InUart_RxBuf[REV_VFBH_NO] * 256 + InUart_RxBuf[REV_VFBL_NO];   					// 速度反馈(bit15=1)或速度设定(bit15=0) 精度0.01°/S
			
			if (MoutValue[1] & 0x8000)										// 速度反馈
			{
				if (MoutValue[1] & 0x4000)
				{
					VfebTemp = MoutValue[1] | 0x8000;
				}
				else
				{
					VfebTemp = MoutValue[1] & 0x7FFF;
				}
			}
			else															// 速度设定
			{
				if (MoutValue[1] & 0x4000)
				{
					VsetTemp = MoutValue[1] | 0x8000;
				}
				else
				{
					VsetTemp = MoutValue[1] & 0x7FFF;
				}
			}
			
            MoutValue[3] 	= InUart_RxBuf[REV_IFBH_NO] * 256 + InUart_RxBuf[REV_IFBL_NO];   				// 电流反馈
            FastVol 		= InUart_RxBuf[REV_TSETH_NO] * 256 + InUart_RxBuf[REV_TSETL_NO]; 				// 母线电压
            DSPErrCode 		= InUart_RxBuf[REV_DSPSTATUSH_NO] * 256 + InUart_RxBuf[REV_DSPSTATUSL_NO];  	// 驱动器故障码L（DSP故障码）
		  //PosReg = (s32)((u32)(InUart_RxBuf[REV_POSITIONHH_NO] << 24) | (u32)(InUart_RxBuf[REV_POSITIONLH_NO] << 16) | (u32)(InUart_RxBuf[REV_POSITIONLL_NO] << 8)) / 256;	
			PosReg = (s16)(InUart_RxBuf[REV_POSITIONLH_NO] * 256 + InUart_RxBuf[REV_POSITIONLL_NO]);

		  //DSP_Status = InUart_RxBuf[REV_EX_NO];// Bit7=抱闸实际状态反馈；Bit6=底座风机状态反馈；Bit5桨叶角度初始化完成标志；Bit4DSP心跳位(2ms翻转一次)
			DSP_Status = InUart_RxBuf[REV_POSITIONHH_NO] * 256 + InUart_RxBuf[REV_EX_NO];
			
			if (((DSP_Status >> 4) & 0x01) != DspHeartBeatFlagOld)
			{
				ReadPara(DSP_HEARTBEAT_COUNT1) = ReadPara(DSP_HEARTBEAT_COUNT1) + 1;
			}
			DspHeartBeatFlagOld = (DSP_Status >> 4) & 0x01;                   	
			
            if(ActiveDdtaChannel == 0)
            {
                //WritePara((ReadDspFrameQueue[QueueLoc]&0x3FFF), Data); 		// 0x3FFF提取命令中的ID
				
				if (SysParaDownloadToDsp == 0)
				{
					if (ReadQueueLoc == (READ_QUEUE_LEN - 1))					// 低速轮询参数
					{
						WritePara(dsp_slowly_para_id, Data);
					}
					else
					{
						WritePara((ReadDspFrameQueue[ReadQueueLoc]&0x3FFF), Data); 		// 0x3FFF提取命令中的ID
					}
				}
				else
				{
					if(WriteDspFrameQueue_Ready == 1)
					{
						WritePara((WriteDspFrameQueue[WriteQueueLoc]&0x3FFF), Data); 	// 0x3FFF提取命令中的ID
						WriteDspFrameQueue_Ready = 0;
						
						if (++WriteQueueLoc >= WRITE_QUEUE_LEN)
						{
							WriteQueueLoc = 0;
							SysParaDownloadToDsp = 0;
						}
					}
				}
            }
            else
            {
                if(PcFrameData != Data)
                {
                    WritePara((PcFrameCmd & 0x7fff),Data);
                }
                PcFrameWaitFlag = 0;
                DdtaChannel = 0;		// 恢复发送本地查询帧状态
                DSPReturnPCFlag = 1;    // 置DSP返回PC数据标志
            }
            InUartAckFlag = 1;
            InUartResendCnt = 0;
        }
        else
        {
            InUartTxOverFlag = 1;      // 接收CRC错误置发送超时标志重发
            InUartTxOverTimer = 0;
        }
    }

    if (InUartIdeCnt < 1000)			// 300us*1000=300ms：DSP判断与ARM通讯中断大于300ms则自主收桨
    {
        InUartIdeCnt++; 				// 与DSP通讯中断计数
    }
    else
    {
        InUartErrFlag = 1; 				// 置与DSP通讯失败标志
    }
}

/*******************************************************************************
* 函数名 : Arm_Dsp_CommErr_Handle
* 描  述 : 300us
* 输  入 : 无
* 输  出 : 无
* 返  回 : 无
*******************************************************************************/
void Arm_Dsp_CommErr_Handle(void)
{
	static u32 cnt = 0;
	
	switch (Arm_Dsp_CommErr_Step)
	{
		case 0:
		{
			if (READ_WKI)
			{
				cnt = 0;
				WKO_LOW;											//t0 ~= 10ms（此时间为DSP判断WKO为低电平，保持10ms后，再将WKI拉低）
			}
			else if ((READ_WKI == 0) && (cnt < 93))					//t1 ~= 300us*93 ~= 28ms
			{
				cnt++;
				WKO_LOW;
			}
			else if (cnt >= 93)	
			{
				cnt = 0;
				Arm_Dsp_CommErr_Step = 1;
			}
			break;
		}

		case 1:
		{
			WKO_HIGH;
			
			if (READ_WKI == 0)										//t2 ~= 10ms（此时间为DSP判断WKO为高电平，保持10ms后，再将WKI置高）
			{
				cnt = 0;
			}
			else if ((READ_WKI) && (cnt < 26))						//t3 ~= 300us*26 ~= 7.8ms(读取DSP输出的WKI信号低电平保持)，才进入SendParaPackToDsp() 
			{
				cnt++;
			}
			else
			{
				cnt = 0;
				Arm_Dsp_CommErr_Step = 2;
			}
			break;
		}
		
		case 2:
		{
			SendParaPackToDsp();
			break;
		}
		
		default:
		{
			cnt = 0;
			Arm_Dsp_CommErr_Step = 0;
			break;
		}
	}
}

void InUartDataProcess(void)			// 数据帧处理
{
	if (InUartStartSend_Delay < 3)
	{
		InUartStartSend_Delay ++;
	}
	
	if(Arm_Dsp_CommErr_Handle_Flag)	   			// 2.5秒后才允许打包参数给DSP
	{
		if ((InUartErrFlag == 2) || (Arm_Dsp_CommErr_Flag == 0))
		{
			Arm_Dsp_CommErr_Handle();
		}
	}
	
   //if (InUartAckFlag) 
    if ((InUartAckFlag) && (InUartStartSend_Delay > 2))    //InUartStartSend_Delay=3
    {
        InUartSelectFrameAsm();
		
		//if (InUartErrFlag != 2)
		if (Arm_Dsp_CommErr_Step == 0)
		{
			InUartStartSend();
		}
    }
    else
    {
        InUartRevDataProcess();
    }
	
// 	if ((SysParaInitDone == 1) && (SysParaInitDone_OldVal == 0))
// 	{
// 		SysParaDownloadToDsp = 1;
// 	}
// 	SysParaInitDone_OldVal = SysParaInitDone;
	
    if(InUartTxOverFlag == 1)
    {
		//if (InUartErrFlag != 2)
		if (Arm_Dsp_CommErr_Step == 0)
		{
			InUartStartSend();
		}
		
        if(InUartResendCnt < 100)
        {
            InUartResendCnt++;
        }

        InUartTxOverFlag = 0;
        InUartTxOverTimer = 0;
    }
}

void DspCommErrOverTimeClearHandle(void)
{
	if (Arm_Dsp_CommErr_Flag ==0)
	{
		Arm_Dsp_CommErr_Flag = 1;
	}		
	InUartIdeCnt = 0; 	
	InUartErrFlag = 0;
	Arm_Dsp_CommErr_Step = 0;
	InUartAckFlag = 1;
	Delay = 0;
    WritePara(CTRL_CMD, 0);
    InUart_Configuration();
    TIM_Cmd(TIM3, ENABLE);
	__enable_irq() ; 
}

/*******************************************************************************
* 函数名 : SendParaPackToDsp
* 描  述 : 将参数发送到DSP初始化并返回DSP参数
* 输  入 : 无
* 输  出 : 无
* 返  回 : 无
*******************************************************************************/
void SendParaPackToDsp(void)//将参数发送到DSP初始化并返回DSP参数
{
    u16 i,j;

	__disable_irq() ; //关闭总中断
	USART_ITConfig(USART2, USART_IT_RXNE, DISABLE);
	USART_ITConfig(USART2, USART_IT_TXE, DISABLE);//禁用中断方式
	USART_DMACmd(USART2, USART_DMAReq_Rx, DISABLE);
	TIM_Cmd(TIM3, DISABLE); 
	
	//LEDON;
	
	ReadPara(MOTO_ANGLE_SET) = 65535;			// ARM打包数据下传给DSP（如DSP以太网升级完成后、ARM升级APP、通讯故障恢复等），部分重要参数需确保重置
    ReadPara(MOTOR_POS_RST)  = 0;
    ReadPara(SYS_ST_CODE) = 0;
	ReadPara(DEFECT_CODE) = 0;
	ReadPara(DEFECT_CODET) = 0;
    ReadPara(FLASHSAVEFLAG) = 0;
    ReadPara(ARM_DSP_COMMPARA0) = 0;
    ReadPara(ERRSAVE_ENABLE) = 0;
	ReadPara(MOTOOVERLOADDISP) = 0;

	CRC16ForSingleReset();
	
	//t4 ~= 5.4ms（429*2Byte*10bit/1565127~=5.4ms）
	for(i = 0; i < DSP_PARA_LEN; i++)
	{
		USART_SendData(USART2, SysParaTable[i].DATA/256);		
		while(USART_GetFlagStatus(USART2, USART_FLAG_TXE) == RESET)	{}			
		USART_SendData(USART2, SysParaTable[i].DATA);			
		while(USART_GetFlagStatus(USART2, USART_FLAG_TXE) == RESET)	{}
			
		TxCrc = CRC16ForSingle(SysParaTable[i].DATA);
	}
	
	{
		USART_SendData(USART2, TxCrc/256);		
		while(USART_GetFlagStatus(USART2, USART_FLAG_TXE) == RESET)	{}			
		USART_SendData(USART2, TxCrc);			
		while(USART_GetFlagStatus(USART2, USART_FLAG_TXE) == RESET)	{}	
	}
			
	CRC16ForSingleReset();
	
	Delay = 0;
	
	//t5 ~= 9.2ms（ARM打包数据发送完毕到接收DSP回复数据时间）
	
	//t6 ~= 5.4ms（429*2Byte*10bit/1.565127M ~= 5.4ms）
	//for(i = 0; i < (DSP_PARA_LEN + 1); i++)
	{
		while(USART_GetFlagStatus(USART2, USART_FLAG_RXNE) == RESET)
		{
			{
				DspCommErrOverTime_Cnt1 ++;
				
				if (Delay ++ > 75000)	//t7 ~= 33ms（75000对应约33ms）
				{
					Delay = 0;
					DspCommErrOverTime_Cnt ++;			//超时计数器
					DspCommErrOverTimeClearHandle();
					InUartErrFlag = 1;
					//LEDOFF;
					return;
				}
			}				
		}
		j =  USART_ReceiveData(USART2)*256;

		while(USART_GetFlagStatus(USART2, USART_FLAG_RXNE) == RESET)
		{		
			{
				DspCommErrOverTime_Cnt1 ++;
				
				if (Delay ++ > 75000)	//t7 ~= 33ms（75000对应约33ms）
				{
					Delay = 0;
					DspCommErrOverTime_Cnt ++;			//超时计数器
					DspCommErrOverTimeClearHandle();
					InUartErrFlag = 1;
					//LEDOFF;
					return;
				}
			}	
		}
		j +=  USART_ReceiveData(USART2);

// 		if (i < DSP_PARA_LEN)				//系统数据
// 		{	
// 			SysParaTable[i].DATA = j;
// 			RxCrc = CRC16ForSingle(j);
// 		}
// 		else								//校验数据
		{
		  //if (j == RxCrc)
			if (j == TxCrc)
			{ 
				
				/*
				for(i=0; i<SYS_PARA_LEN_STARS; i++)
				{
					CalculPara(i);
				}
				*/
				
				CalculPara1();
				
				WritePara(CRC_ERRCNT, CrcErrCnt);
				CrcPassFlag = 666;
				WritePara(CRC_RIGCNT, CrcPassFlag);
				DspCommErrOverTimeClearHandle();
			}
			else
			{
				if (CrcErrCnt < 65535)
				{
					CrcErrCnt ++;
				}			
				WritePara(CRC_ERRCNT, CrcErrCnt);
				CrcPassFlag = 0;
				WritePara(CRC_RIGCNT, CrcPassFlag);
				DspCommErrOverTimeClearHandle();
				InUartErrFlag = 1;
			}
		}
	}
}

