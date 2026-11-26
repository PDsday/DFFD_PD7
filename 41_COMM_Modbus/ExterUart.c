#include "ExterUart.H"
#include "stm32f4xx_conf.h"
#define   EXUSART_GLOBALS
#include "ExternPrototype.h"
#include "TimeBase.h"
#include "InterUart.h"
#include "InterUart2.H"
#include "UserMainTask.h"

#define USART1BAURATE     	115200
	
#define	RS485_RDE1 	    	GPIOG	
#define	RS485_RDE1_PIN 		GPIO_Pin_5	
#define RS485_RDE1_RX       GPIO_WriteBit(RS485_RDE1, RS485_RDE1_PIN, (BitAction)1)  
#define RS485_RDE1_TX      	GPIO_WriteBit(RS485_RDE1, RS485_RDE1_PIN, (BitAction)0)   
#define READ_RDE1      		GPIO_ReadInputDataBit(RS485_RDE1, RS485_RDE1_PIN)  

u16 PcCtrl = 0; 						// 上位机控制标志：1上位机控制，0上位机不控制
u16 PcCtrlFlag = 0; 					// 上位机开关使能标志：1开使能，0关使能
u16	PcCtrlSet = 0;
s16 PcSet = 0;
u16	CommAddr;
u16	CANAddr = 0; 						// CAN通讯地址，0为星辰上位机协议通讯用
u8 Time_Adjust_Flag = 0;
u8 Charge_Ctrl_Flag = 0;

//USART1
u8 ExUart_RxBuf_Temp[USART1_DMA_DATA_LEN] = {0};			// 星辰协议、Modbus协议共用接收缓存数组。0x10功能码连续写300~329地址时最大，字节数为30*2+9=69Byte
u8 ExUart_RxBuf[USART1_DMA_DATA_LEN] = {0};					// 星辰协议、Modbus协议共用接收缓存数组。0x10功能码连续写300~329地址时最大，字节数为30*2+9=69Byte
u8 ExUart_TxBuf[USART1_DMA_DATA_LEN] = {0};					// 星辰协议下的串口发送数组(7Byte即可)
u8 ExCANopen_RxBuf[11];
u8 ExCANopenRxFullFlag;   									// 模拟ARM接收CANopen一帧完成标志
u16	ExUartRxLoc = 0;
u16 ExUartTxLoc = 0;
u16	ExUartRxFullFlag = 0;
u16	ExUartRxOverTimer = 0;
u16	ExUartRxOverTime = 12;
u16	ExUartTxOverTime = 12;
u16 Tx1Cnt = 400;
u16 DMA2_Rev_Data_Len = 0;
u16 DMA2_Rev_Data_Len1 = 0;
u16 DMA2_Rev_Data_Len_Remain = 0;
u8 IAP_Cnt = 0;
u8 IAP_Flag = 0;
u16	CANAddr_Real = 0; 					// 拨码开关实时地址
u16 Rs485ModbusSndLen = 147;			// 握手广播帧，ARM需发送字节数 = Rs485ModbusSndLen = BroadcastAddrLen * 2 + 5 = 147

vu8 USARTErrCnt = 0;
vu8 SetNewBDR = 0;
vu8 USARTErrFlag = 0;
u16	ExRxFullFlag = 0;       			// 接收上位机一帧数据完成标志
u16	ExUartReturnFlag = 0;				// 0 不需要返回帧到上位机 1 需要返回帧到上位机
u16	ReturnSelect = 0;					// 0 返回ARM数据 1 返回DSP数据
u16	PendParaID = 0;						// 需要DSP返的帧ID
u16	SaveMode = 0;						// 0 无需保存 1 需要保存用户参数 2 需要保存用户参数和出厂默认参数
u8 AdjModFlag = 0; 						// 0：正常模式 1：调试模式
u8 LoadDefaultParaFlag = 0;				// 调出厂参数标志: 1调出厂参数
u8 *pExRxBuf;

u8 ClrFaultFlag = 0;
bool FlashErrFlag = 0;
bool WatchDogLock = 0;

extern u8 DownLoadToDsp;										
extern u8 SdCardErrDataCnt;
extern u16 ReadErrRecordOK;
extern u16 DSP_ComSta;
extern u16 DSP_ComCMD;
extern u16 DSP_ComData;
extern s16 Current_actual_value;
extern u16 FirstErrCode;
extern u64 ServerFault;
extern u16 ErrRecordDataArray[]; 
extern u16* ErrRecordAddr; 
extern union DI_STATUS DIStatus;
extern u8 EraseFlash_IAP(u32 StartAddr, u8 FlashNum);

#define SJFlagADDR 0x08004000

typedef void (*pFunction)(void);
pFunction Jump_To_Bootloader;
u32 JumpAddress;
u8 UpdataFlag=0; 
u16 IAP_fLAG[2] = {0xAA55, 0xAA55}; 

/*******************************************************************************
* 函数名 : 
* 描  述 : 
* 输  入 : 无
* 输  出 : 无
* 返  回 : 无
*******************************************************************************/
void Jump_bootloader()
{
    CPU_CRITICAL_ENTER();       												//关总中断
	EraseFlash_IAP((u32)SJFlagADDR, ErrRecord_PAGE_NUM);						//先擦除刷机标志位所在16K扇区
    WriteHalfWordToFlash(SJFlagADDR,IAP_fLAG,2); 								//再写入刷机标志位
    NVIC_SystemReset(); 														//复位
}

/*******************************************************************************
* 函数名 : 串口1_DMA2_数据流7发送初始化函数
* 描  述 : 星辰协议
* 输  入 : 无
* 输  出 : 无
* 返  回 : 无
*******************************************************************************/
void USART1_DMA2_Tx_Configuration_STARTS(void)
{
    DMA_InitTypeDef DMA_InitStructure;
    NVIC_InitTypeDef NVIC_InitStructure;

	DMA_DeInit(DMA2_Stream7);
	DMA_InitStructure.DMA_Channel = DMA_Channel_4;								//配置串口1接收：DMA2_通道4_数据流2
    DMA_InitStructure.DMA_PeripheralBaseAddr = USART1_DR_Base;                  //外设地址
    DMA_InitStructure.DMA_Memory0BaseAddr = (u32)ExUart_TxBuf;             		//内存地址：STARS Protocol Buff
    DMA_InitStructure.DMA_DIR = DMA_DIR_MemoryToPeripheral;                     //DMA传输方向：从外设读取，发送到内存
    DMA_InitStructure.DMA_BufferSize = EXUART_TX_DATA_FRAMELEN;                 //设置DMA在传输时缓冲区的长度：星辰协议帧长固定7字节
    DMA_InitStructure.DMA_PeripheralInc = DMA_PeripheralInc_Disable;            //设置DMA的外设递增模式，一个外设
    DMA_InitStructure.DMA_MemoryInc = DMA_MemoryInc_Enable;                     //设置DMA的内存递增模式
    DMA_InitStructure.DMA_PeripheralDataSize = DMA_PeripheralDataSize_Byte;     //外设数据单位为字节
    DMA_InitStructure.DMA_MemoryDataSize = DMA_MemoryDataSize_Byte;             //内存数据单位为字节
    DMA_InitStructure.DMA_Mode = DMA_Mode_Normal;        						//设置DMA的传输模式：正常模式
    DMA_InitStructure.DMA_Priority = DMA_Priority_VeryHigh;                     //设置DMA的优先级别
    DMA_InitStructure.DMA_FIFOMode = DMA_FIFOMode_Disable;
    DMA_InitStructure.DMA_FIFOThreshold = DMA_FIFOThreshold_HalfFull;
    DMA_InitStructure.DMA_MemoryBurst = DMA_MemoryBurst_Single;
    DMA_InitStructure.DMA_PeripheralBurst = DMA_PeripheralBurst_Single;
	DMA_Init(DMA2_Stream7, &DMA_InitStructure);
	
	NVIC_InitStructure.NVIC_IRQChannel = DMA2_Stream7_IRQn;						//开启DMA2数据流7发送中断
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = DMA2_Stream7_PREPRIORITY;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = DMA2_Stream7_SBUPRIORITY;
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&NVIC_InitStructure);
		
    DMA_ITConfig(DMA2_Stream7, DMA_IT_TC, ENABLE);
	USART_DMACmd(USART1, USART_DMAReq_Tx, ENABLE);
	DMA_Cmd(DMA2_Stream7, ENABLE);
}

void USART1_DMA2_Tx_Configuration_STARTS_IAP(void)
{
    DMA_InitTypeDef DMA_InitStructure;
    NVIC_InitTypeDef NVIC_InitStructure;

	DMA_DeInit(DMA2_Stream7);
	DMA_InitStructure.DMA_Channel = DMA_Channel_4;								//配置串口1接收：DMA2_通道4_数据流2
    DMA_InitStructure.DMA_PeripheralBaseAddr = USART1_DR_Base;                  //外设地址
    DMA_InitStructure.DMA_Memory0BaseAddr = (u32)ExUart_TxBuf;             		//内存地址：STARS Protocol Buff
    DMA_InitStructure.DMA_DIR = DMA_DIR_MemoryToPeripheral;                     //DMA传输方向：从外设读取，发送到内存
    DMA_InitStructure.DMA_BufferSize = EXUART_TX_DATA_FRAMELEN;                 //设置DMA在传输时缓冲区的长度：星辰协议帧长固定7字节
    DMA_InitStructure.DMA_PeripheralInc = DMA_PeripheralInc_Disable;            //设置DMA的外设递增模式，一个外设
    DMA_InitStructure.DMA_MemoryInc = DMA_MemoryInc_Enable;                     //设置DMA的内存递增模式
    DMA_InitStructure.DMA_PeripheralDataSize = DMA_PeripheralDataSize_Byte;     //外设数据单位为字节
    DMA_InitStructure.DMA_MemoryDataSize = DMA_MemoryDataSize_Byte;             //内存数据单位为字节
    DMA_InitStructure.DMA_Mode = DMA_Mode_Normal;        						//设置DMA的传输模式：正常模式
    DMA_InitStructure.DMA_Priority = DMA_Priority_VeryHigh;                     //设置DMA的优先级别
    DMA_InitStructure.DMA_FIFOMode = DMA_FIFOMode_Disable;
    DMA_InitStructure.DMA_FIFOThreshold = DMA_FIFOThreshold_HalfFull;
    DMA_InitStructure.DMA_MemoryBurst = DMA_MemoryBurst_Single;
    DMA_InitStructure.DMA_PeripheralBurst = DMA_PeripheralBurst_Single;
	DMA_Init(DMA2_Stream7, &DMA_InitStructure);
	
	NVIC_InitStructure.NVIC_IRQChannel = DMA2_Stream7_IRQn;						//开启DMA2数据流7发送中断
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = DMA2_Stream7_PREPRIORITY;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = DMA2_Stream7_SBUPRIORITY;
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&NVIC_InitStructure);
		
    DMA_ITConfig(DMA2_Stream7, DMA_IT_TC, ENABLE);
	//USART_DMACmd(USART1, USART_DMAReq_Tx, ENABLE);
	//DMA_Cmd(DMA2_Stream7, ENABLE);
}

/*******************************************************************************
* 函数名 : 串口1_DMA2_数据流2接收初始化函数
* 描  述 : 最大长度100字节（预留），目前实际最多接收21字节
* 输  入 : 无
* 输  出 : 无
* 返  回 : 无
*******************************************************************************/
void USART1_DMA2_Rx_Configuration(void)
{
    DMA_InitTypeDef DMA_InitStructure;

    DMA_DeInit(DMA2_Stream2);
    DMA_InitStructure.DMA_Channel = DMA_Channel_4;								//配置串口1接收：DMA2_通道4_数据流2
    DMA_InitStructure.DMA_PeripheralBaseAddr = USART1_DR_Base;                  //外设地址
    DMA_InitStructure.DMA_Memory0BaseAddr = (u32)ExUart_RxBuf_Temp;             //内存地址
    DMA_InitStructure.DMA_DIR = DMA_DIR_PeripheralToMemory;                     //DMA传输方向：从外设读取，发送到内存
    DMA_InitStructure.DMA_BufferSize = USART1_DMA_DATA_LEN;                 	//设置DMA在传输时缓冲区的长度：最大100
    DMA_InitStructure.DMA_PeripheralInc = DMA_PeripheralInc_Disable;            //设置DMA的外设递增模式，一个外设
    DMA_InitStructure.DMA_MemoryInc = DMA_MemoryInc_Enable;                     //设置DMA的内存递增模式
    DMA_InitStructure.DMA_PeripheralDataSize = DMA_PeripheralDataSize_Byte;     //外设数据单位为字节
    DMA_InitStructure.DMA_MemoryDataSize = DMA_MemoryDataSize_Byte;             //内存数据单位为字节
    DMA_InitStructure.DMA_Mode = DMA_Mode_Circular;        						//设置DMA的传输模式：循环模式
    DMA_InitStructure.DMA_Priority = DMA_Priority_VeryHigh;                     //设置DMA的优先级别
    DMA_InitStructure.DMA_FIFOMode = DMA_FIFOMode_Disable;
    DMA_InitStructure.DMA_FIFOThreshold = DMA_FIFOThreshold_HalfFull;
    DMA_InitStructure.DMA_MemoryBurst = DMA_MemoryBurst_Single;
    DMA_InitStructure.DMA_PeripheralBurst = DMA_PeripheralBurst_Single;
    DMA_Init(DMA2_Stream2, &DMA_InitStructure);

    USART_DMACmd(USART1, USART_DMAReq_Rx, ENABLE);								//允许串口1_DMA2请求，但不启用DMA接收中断，由串口1空闲中断执行接收处理
	DMA_Cmd(DMA2_Stream2, ENABLE);												//允许DMA2数据流2
}

/*******************************************************************************
* 函数名 : USART1_Configuration
* 描  述 : 配置与上位机RS485通讯的USART1
* 输  入 : 无
* 输  出 : 无
* 返  回 : 无
*******************************************************************************/
void ExUart1_Configuration(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;
    USART_InitTypeDef USART_InitStructure;
    NVIC_InitTypeDef NVIC_InitStructure;

    //与STM32F10X不同，STM32F40X使用端口复用时需要使用GPIO_PinAFConfig函数进行指定引脚的挂载,
    //除ADC和DAC外的所有非GPIO功能，都要使用GPIO_PinAFConfig函数进行端口复用，端口复用没有时钟，直接使用即可

    /*AF功能的映*/
    GPIO_PinAFConfig(GPIOA,GPIO_PinSource10, GPIO_AF_USART1);
    GPIO_PinAFConfig(GPIOA,GPIO_PinSource9, GPIO_AF_USART1);

    /* Configure USART1 Rx (PA.10) as input floating */
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_10;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF;
    GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
    GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_NOPULL;
    GPIO_Init(GPIOA, &GPIO_InitStructure);

    /* Configure USART1 Tx (PA.09) as alternate function push-pull */
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_9;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF;
    GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
    GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_NOPULL;
    GPIO_Init(GPIOA, &GPIO_InitStructure);

    /* 配置485通信方向控制引脚：RDE1 (PG.5) */
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_5;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_OUT;
    GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
    GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_NOPULL;
    GPIO_Init(GPIOG, &GPIO_InitStructure);
	RS485_RDE1_RX;												// 初始化485通信方向为接收
    
    NVIC_InitStructure.NVIC_IRQChannel = USART1_IRQn;			// 允许USART1中断
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = USART1_PREPRIORITY;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = USART1_SBUPRIORITY;
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&NVIC_InitStructure);

    RCC_APB2PeriphClockCmd(RCC_APB2Periph_USART1, ENABLE);		// 开启USART1时钟
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_DMA2, ENABLE);		// 开启DMA2时钟
	
	USART_InitStructure.USART_BaudRate = USART1BAURATE;
    USART_InitStructure.USART_WordLength = USART_WordLength_8b;
    USART_InitStructure.USART_StopBits = USART_StopBits_1;
    USART_InitStructure.USART_Parity = USART_Parity_No;
    USART_InitStructure.USART_Mode = USART_Mode_Rx | USART_Mode_Tx;
    USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
	
    USART_Init(USART1, &USART_InitStructure);		
    USART_ITConfig(USART1, USART_IT_TC, ENABLE); 				// 允许发送寄存器为空、发送完成中断
	USART_ITConfig(USART1, USART_IT_IDLE, ENABLE); 				// 允许串口空闲中断（从有数据状态到无数据状态，持续时间大于一个字节，即判定为总线空闲）
		
	USART1_DMA2_Rx_Configuration();								// 配置串口1_DMA2_通道4_数据流2接收（接收长度最大=100Byte）
	//USART1_DMA2_Tx_Configuration_USER();						// 配置串口1_DMA2_通道4_数据流7发送
	USART1_DMA2_Tx_Configuration_STARTS();	
    USART_Cmd(USART1, ENABLE);									// 注意：需保证USART的使能在DMA初始化之后
	
    TxToPCCompleteFlag = 1;          							// 初始化发送完成标志为发送完成
}

/*******************************************************************************
* Function Name  : 串口1_DMA2_通道4_数据流2接收处理函数：判断接收到何种协议数据帧：星辰协议（7个字节）、或客户Modbus协议（包含0x03、0x06、0x10）
* Description    : 
* Input          : None
* Output         : None
* Return         : None
*******************************************************************************/
void USART1_DMA2_Rx_Process(void)
{			
	DMA2_Rev_Data_Len_Remain = DMA_GetCurrDataCounter(DMA2_Stream2);// DMA方式接收到的字节数=定义的总数-剩余数	
	DMA2_Rev_Data_Len = USART1_DMA_DATA_LEN - DMA2_Rev_Data_Len_Remain;	
	
	if (DMA2_Rev_Data_Len == USART1_STARS_DATA_LEN)
	{
		ExUartRxOverTimer = 0;
		ExUartRxFullFlag = 1;
		
		if ((ExUart_RxBuf[0] != CommAddr) && (ExUart_RxBuf[0] != 201)  && (ExUart_RxBuf[0] != 0xFF))		
		{
			ExUartRxFullFlag = 0;								// 通讯地址不符
		}
	}
}

/*******************************************************************************
* Function Name  : DMA2数据流7传输完成中断
* Description    : 数据从内存ExUart_TxBuf[]、或Rs485ModbusSnd[]到串口1传输完成
* Input          : None
* Output         : None
* Return         : None
*******************************************************************************/
void DMA2_Stream7_IRQHandler(void)
{
    if(DMA_GetITStatus(DMA2_Stream7, DMA_IT_TCIF7) != RESET)
    {
        DMA_ClearITPendingBit (DMA2_Stream7,DMA_IT_TCIF7);
        USART_ClearITPendingBit(USART1, USART_IT_TC);
        USART_ITConfig(USART1, USART_IT_TC, ENABLE); 				// 允许串口1发送完成中断（数据先从内存地址搬运至串口外设，再由串口发出）
    }
}

/*******************************************************************************
* Function Name  : USART1_IRQHandler
* Description    : This function handles USART1 global interrupt request.
* Input          : None
* Output         : None
* Return         : None
*******************************************************************************/
void USART1_IRQHandler(void)
{	
    u16 i = 0;

    if (USART_GetITStatus(USART1, USART_IT_IDLE) != RESET)   		// USART1产生了空闲中断
    {	
		
        USART_ClearITPendingBit(USART1, USART_IT_IDLE);				// 清除USART1空闲中断中断标志（注意：先读SR，再读DR，才能清除空闲中断标志IDLE）
		USART_ReceiveData(USART1); 
		
		DMA2_Rev_Data_Len1 = USART1_DMA_DATA_LEN - DMA_GetCurrDataCounter(DMA2_Stream2);
		
        for (i = 0; i < DMA2_Rev_Data_Len1; i++)					// 将DMA接收的数据转移到ExUart_RxBuf数组中
        {
            ExUart_RxBuf[i] = ExUart_RxBuf_Temp[i];
        }
		
		USART1_DMA2_Rx_Process();									// 判断接收到何种协议数据帧：星辰协议（7个字节）、或Modbus协议（包含0x03、0x06、0x10功能码）
		
        DMA_Cmd(DMA2_Stream2, DISABLE);
        DMA_ClearFlag(DMA2_Stream2,DMA_IT_TCIF2);					// 串口1空闲中断已完成数据接收协议判断，清DMA传输完成标志（接收完成）
        DMA2_Stream2->NDTR = USART1_DMA_DATA_LEN;					// 重置DMA接收长度：100个字节
        DMA_Cmd(DMA2_Stream2, ENABLE);
    }
    else if(USART_GetITStatus(USART1, USART_IT_FE)  != RESET)   	// 帧错误
    {
        USART_GetFlagStatus(USART1, USART_FLAG_FE);       			// 清除错误标志：先读取错误标志, 再读取接收寄存器的内容
        USART_ReceiveData(USART1);
    }
    else if(USART_GetITStatus(USART1, USART_IT_ORE) != RESET) 		// 溢出错误
    {
        USART_GetFlagStatus(USART1, USART_FLAG_ORE);       			// 清除错误标志：先读取错误标志, 再读取接收寄存器的内容
        USART_ReceiveData(USART1);
    }
    else if (USART_GetITStatus(USART1, USART_IT_NE)  != RESET) 		// 噪声错误
    {
        USART_GetFlagStatus(USART1, USART_FLAG_NE);       			// 清除错误标志：先读取错误标志, 再读取接收寄存器的内容
        USART_ReceiveData(USART1);
    }
    else if(USART_GetITStatus(USART1, USART_IT_TC) != RESET)   		// 发送完成中断
    {
        USART_ClearITPendingBit(USART1, USART_IT_TC);				// 清除USART1发送完成中断标志
        USART_ITConfig(USART1, USART_IT_TC, DISABLE); 				// 禁止中断
        RS485_RDE1_RX;												// 控制485通信方向为接收
		TxToPCCompleteFlag = 1;                       				// 置一帧发送完成标志
    }
}

void ExUartTxFrameAsm(u16 Data)
{
    u16	i;
    ExUart_TxBuf[0] = pExRxBuf[0]; 									// CommAddr;
    ExUart_TxBuf[1] = pExRxBuf[1]; 									// ExUart_RxBuf[1];
    ExUart_TxBuf[2] = pExRxBuf[2]; 									// ExUart_RxBuf[2];通讯ID
    ExUart_TxBuf[3] = Data/256;
    ExUart_TxBuf[4] = (u8)Data;										// 返回数据
    i=CRC16(ExUart_TxBuf, EXUART_TX_DATA_FRAMELEN-2);
    ExUart_TxBuf[EXUART_TX_DATA_FRAMELEN-2]	= i/256;
    ExUart_TxBuf[EXUART_TX_DATA_FRAMELEN-1]	= (u8)i;
}

void PwrTxFrameAsm(u8 Addr, u16 CMD, u16 Data)
{
    u16	i;
    ExUart_TxBuf[0] = Addr;
    ExUart_TxBuf[1] = CMD/256;
    ExUart_TxBuf[2] = (u8)CMD;
    ExUart_TxBuf[3] = Data/256;
    ExUart_TxBuf[4] = (u8)Data;
    i=CRC16(ExUart_TxBuf, EXUART_TX_DATA_FRAMELEN-2);
    ExUart_TxBuf[EXUART_TX_DATA_FRAMELEN-2]	= i/256;
    ExUart_TxBuf[EXUART_TX_DATA_FRAMELEN-1]	= (u8)i;
}

/************************************************************************
 CRC计算函数  MODBUS标准CRC计算
 功能：MODBUS的CRC-16快速查表计算函数
************************************************************************/
u16 MODBUS_CRC16 (u8 *nData, u8 wLength)
{
    static const u16 wCRCTable[] = 
	{
        0X0000, 0XC0C1, 0XC181, 0X0140, 0XC301, 0X03C0, 0X0280, 0XC241,
        0XC601, 0X06C0, 0X0780, 0XC741, 0X0500, 0XC5C1, 0XC481, 0X0440,
        0XCC01, 0X0CC0, 0X0D80, 0XCD41, 0X0F00, 0XCFC1, 0XCE81, 0X0E40,
        0X0A00, 0XCAC1, 0XCB81, 0X0B40, 0XC901, 0X09C0, 0X0880, 0XC841,
        0XD801, 0X18C0, 0X1980, 0XD941, 0X1B00, 0XDBC1, 0XDA81, 0X1A40,

        0X1E00, 0XDEC1, 0XDF81, 0X1F40, 0XDD01, 0X1DC0, 0X1C80, 0XDC41,
        0X1400, 0XD4C1, 0XD581, 0X1540, 0XD701, 0X17C0, 0X1680, 0XD641,
        0XD201, 0X12C0, 0X1380, 0XD341, 0X1100, 0XD1C1, 0XD081, 0X1040,
        0XF001, 0X30C0, 0X3180, 0XF141, 0X3300, 0XF3C1, 0XF281, 0X3240,
        0X3600, 0XF6C1, 0XF781, 0X3740, 0XF501, 0X35C0, 0X3480, 0XF441,
        0X3C00, 0XFCC1, 0XFD81, 0X3D40, 0XFF01, 0X3FC0, 0X3E80, 0XFE41,
        0XFA01, 0X3AC0, 0X3B80, 0XFB41, 0X3900, 0XF9C1, 0XF881, 0X3840,
        0X2800, 0XE8C1, 0XE981, 0X2940, 0XEB01, 0X2BC0, 0X2A80, 0XEA41,

        0XEE01, 0X2EC0, 0X2F80, 0XEF41, 0X2D00, 0XEDC1, 0XEC81, 0X2C40,
        0XE401, 0X24C0, 0X2580, 0XE541, 0X2700, 0XE7C1, 0XE681, 0X2640,
        0X2200, 0XE2C1, 0XE381, 0X2340, 0XE101, 0X21C0, 0X2080, 0XE041,
        0XA001, 0X60C0, 0X6180, 0XA141, 0X6300, 0XA3C1, 0XA281, 0X6240,
        0X6600, 0XA6C1, 0XA781, 0X6740, 0XA501, 0X65C0, 0X6480, 0XA441,
        0X6C00, 0XACC1, 0XAD81, 0X6D40, 0XAF01, 0X6FC0, 0X6E80, 0XAE41,
        0XAA01, 0X6AC0, 0X6B80, 0XAB41, 0X6900, 0XA9C1, 0XA881, 0X6840,
        0X7800, 0XB8C1, 0XB981, 0X7940, 0XBB01, 0X7BC0, 0X7A80, 0XBA41,

        0XBE01, 0X7EC0, 0X7F80, 0XBF41, 0X7D00, 0XBDC1, 0XBC81, 0X7C40,
        0XB401, 0X74C0, 0X7580, 0XB541, 0X7700, 0XB7C1, 0XB681, 0X7640,
        0X7200, 0XB2C1, 0XB381, 0X7340, 0XB101, 0X71C0, 0X7080, 0XB041,
        0X5000, 0X90C1, 0X9181, 0X5140, 0X9301, 0X53C0, 0X5280, 0X9241,
        0X9601, 0X56C0, 0X5780, 0X9741, 0X5500, 0X95C1, 0X9481, 0X5440,
        0X9C01, 0X5CC0, 0X5D80, 0X9D41, 0X5F00, 0X9FC1, 0X9E81, 0X5E40,
        0X5A00, 0X9AC1, 0X9B81, 0X5B40, 0X9901, 0X59C0, 0X5880, 0X9841,
        0X8801, 0X48C0, 0X4980, 0X8941, 0X4B00, 0X8BC1, 0X8A81, 0X4A40,

        0X4E00, 0X8EC1, 0X8F81, 0X4F40, 0X8D01, 0X4DC0, 0X4C80, 0X8C41,
        0X4400, 0X84C1, 0X8581, 0X4540, 0X8701, 0X47C0, 0X4680, 0X8641,
        0X8201, 0X42C0, 0X4380, 0X8341, 0X4100, 0X81C1, 0X8081, 0X4040
    };

    u8 nTemp;
    u16 wCRCWord = 0xFFFF;

    while (wLength--)
    {
        nTemp = *nData++ ^ wCRCWord;
        wCRCWord >>= 8;
        wCRCWord  ^= wCRCTable[nTemp];
    }
    return wCRCWord;
}

void ExUartFrameProcess(void)
{
    u16 	Data;
    u16     CrcData = 0;
    union	EXUART_COMMAND Command;

    if (ExUartRxFullFlag)            			// 接收到USART1发送过来的数据
    {
        pExRxBuf     = ExUart_RxBuf;       		// 通过USART1接收上位机数据
        ExRxFullFlag = ExUartRxFullFlag;   		// 置ARM一帧数据接收完成标志
        CommuType    = USART_1;         		// 置通讯方式
        TxToPCCompleteFlag = 0;            		// 清除发送完成标志
    }
    else if (ExCANRxFullFlag)              		// 接收到CAN发送过来的数据
    {
        pExRxBuf     = ExCAN_RxBuf;       		// 通过CAN接收上位机数据
        ExRxFullFlag = ExCANRxFullFlag;   		// 置ARM一帧数据接收完成标志
        CommuType    = CAN232;            		// 置通讯方式
    }
    else if (ExCANopenRxFullFlag)          		// 接收到CANopen发送过来的数据
    {
        if (TxToPCCompleteFlag == 1)        	// ARM与PC通信一帧完成
        {
            pExRxBuf     = ExCANopen_RxBuf;     // 通过CANopen接收上位机数据
            ExRxFullFlag = ExCANopenRxFullFlag; // 置ARM一帧数据接收完成标志
            CommuType    = CANopen;             // 置通讯方式
        }
    }

    if ((ExRxFullFlag == 1) && (DSPReturnPCFlag == 1))
    {
        ExRxFullFlag        = 0;

        Command.all = pExRxBuf[1] * 256 + pExRxBuf[2]; 	// ExUart_RxBuf[1] * 256 + ExUart_RxBuf[2];
        Data = pExRxBuf[3] * 256 + pExRxBuf[4]; 		// ExUart_RxBuf[3] * 256 + ExUart_RxBuf[4];
        CrcData = pExRxBuf[5] * 256 + pExRxBuf[6]; 		// 读取CRC校验数据

        if(CRC16(pExRxBuf, EXUART_TX_DATA_FRAMELEN-2) == CrcData)
        {
            if (pExRxBuf[0] == 201) 					// 通讯地址
            {
                DSP_ComSta = 0x11;
                DSP_ComCMD = Command.all;
                DSP_ComData = Data;
                Charge_Ctrl_Flag = 1;
                ExUartReturnFlag = 0;
            }
            else
            {
                ExUartReturnFlag = 1;					 	//1 需要返回帧到上位机

                if( Command.bit.CONTENT == 0 )			 	//读写参数处理
                {
                    Data = 	ParaProcess(Command.bit.RWBIT,Command.bit.PARAID,Data);
					DownLoadToDsp_Judge (Command.bit.PARAID);	
					
                    if((Command.bit.PARAID == COMM_BDR) && (Command.bit.RWBIT))	//更改波特率无需返回
                    {
                        ExUartReturnFlag = 0;				//0 不需要返回帧到上位机
                        DSPReturnPCFlag = 1; 			 	//置DSP已返回PC数据标志
                    }
					else if (((Command.bit.PARAID < DSP_PARA_LEN) && (Command.bit.RWBIT)) ||  	// 需发送给DSP的参数	DSP_PARA_LEN = 429					
							 ((Command.bit.PARAID < DSP_PARA_LEN) && (DownLoadToDsp)))
                    {
                        UpdateInUartTxFrame(Command.all,Data);	// 更新发往DSP的数据帧
                        PendParaID = Command.bit.PARAID;
                        ReturnSelect = 1;	                    // 需要从DSP返回数据
                        DSPReturnPCFlag = 0; 					// 清DSP已返回数据标志
                    }
                    else                                        // 不需发送给DSP的参数
                    {
                        ReturnSelect = 0;	                    // 不需要从DSP返回数据
                        ExUartTxFrameAsm(Data);                 // 将上位机发送的数据返回给上位机
                        DSPReturnPCFlag = 1; 					// 置DSP已返回PC数据标志
                    }
                }
                else if(Command.bit.RWBIT == 1)					//写控制命令
                {

                    ExUartTxFrameAsm(0);    					// 组装返回帧

                    switch(Command.bit.PARAID)
                    {
						case 1:									//设定命令
						{
							PcCtrlSet = 1;
							PcSet = (s16)Data;
							ExUartTxFrameAsm(Data);   			// 组装返回帧
							if(CommuType != CANopen)            // 接收到RS485发送过来的写控制命令
							{
								ReadPara(CAN_SEL) = 0; 			// 禁用CANopen
							}

							break;
						}

						case 2:									//速传命令
						{
							PcCtrlSet = 1;
							PcSet = (s16)Data;
							//ExUartReturnFlag = 0;				// 不需要返回帧
							if(CommuType != CANopen)            // 接收到RS485发送过来的写控制命令
							{
								ReadPara(CAN_SEL) = 0; 			// 禁用CANopen
							}

							break;
						}

						case 3:									//开使能命令
						{
							if(Data == 0xAA55)
							{
								PcCtrl = 1;
								PcCtrlFlag = 1;
								PcCtrlSet = 1;
								//ExUartTxFrameAsm(0);   				// 组装返回帧
								if(CommuType != CANopen)        		// 接收到RS485发送过来的写控制命令
								{
									ReadPara(CAN_SEL) = 0; 				// 禁用CANopen
								}
	 
								break;
							}
						}

						case 4:											//关使能命令
						{
							if(Data == 0x55AA)
							{
								PcCtrl = 1;
								PcCtrlFlag = 0;
								PcCtrlSet = 1;
								//ExUartTxFrameAsm(0);    				// 组装返回帧
								if(CommuType != CANopen)            	// 接收到RS485发送过来的写控制命令
								{
									ReadPara(CAN_SEL) = 0; 				// 禁用CANopen
								}

								break;
							}
						}

						case 5:										// 保存命令
						{
							switch (Data)
							{
							case 0xa151:  							// 保存用户参数
							{
								SaveMode = 1;						// 0 无需保存 1 需要保存用户参数 2 需要保存用户参数和出厂默认参数
								WriteChargPara(0xC005, 0xA151);
								break;
							}
							case 0xa152:  							// 保存用户参数和出厂参数
							{
								SaveMode = 2;						// 0 无需保存 1 需要保存用户参数 2 需要保存用户参数和出厂默认参数
								break;
							}
							case 0xa153:  							// 调出厂参数到内存
							{
								LoadDefaultParaFlag = 1; 			// 置调出厂参数标志
								break;
							}
							case 0xa154:  							// 清除所有历史故障
							{
								ExUartTxFrameAsm(1);    			// 成功返回1
								break;
							}
							case 0xa156:  							// 调出历史故障到内存
							{
								ExUartTxFrameAsm(1);   		 		// 成功返回1
								break;
							}
							case 0xa157:  							// 读调出历史故障到内存完成标志
							{
								ExUartTxFrameAsm(ReadErrRecordOK);  // 组装返回完成标志
								break;
							}
							default:
							{
								break;
							}
							}
							break;
						}

						case 6:										//切换调试模式命令
						{

							switch (Data)
							{
							case 0xaa55:							//进入调试模式
							{
								AdjModFlag=1;						//调试模式标志
								break;
							}
							case 0x55aa:							//退出调试模式
							{
								AdjModFlag=0;						//调试模式标志
								break;
							}
							}
							break;
						}

						case 7:
						{
							switch(Data)
							{
								case 0xAA55:
								{							
									UpdataFlag = 1; 					
									//DSP_Controlword.bit.IO_IN0 = 1;	//置位DSP_Controlword.bit.IO_IN0和SET_WKO并不能锁住看门狗
									WatchDogLock = 1;					//置位DSP_Controlword.bit.IO_IN0和SET_WKO并不能锁住看门狗
									ExUartTxFrameAsm(Data);
									ReturnSelect = 0;	            //不需要从DSP返回数据
									USART1_DMA2_Tx_Configuration_STARTS_IAP();
									break;
								}
								
								case 0x55AA:
								{
									if (UpdataFlag == 1)
									{             
										UpdataFlag =0;
										IAP_Flag = 0;
										Jump_bootloader(); 
									}
									else
									{
										UpdataFlag = 0;
										IAP_Flag = 0;
										ExUartTxFrameAsm(0); 
									}
									break;
								}               
							}

							break;
						}

						case 8:										//切换参数/属性配置 命令
						{
							break;
						}

						case 9:										//取消通信控制
						{
							if(Data == 0xAA12)
							{
								PcCtrl = 0;
								PcCtrlFlag = 0;
								PcCtrlSet = 0;

								if (CANAddr == 0)
								{
									WritePara(CAN_SEL, 0);
								}
								else
								{
									WritePara(CAN_SEL, 1);
								}

								break;
							}
						}

						case 10:
						{
							break;
						}
						default:
						{
							break;
						}
                    }
                }
                else
                {
                    ExUartReturnFlag = 0;     		// 读控制命令,不需要返回帧到上位机
                }
            }
        }
        else
        {
            ExUartRxLoc = 0;  						// 复位指针
        }

        if(ExUartReturnFlag == 0)					// 0不需要返回帧到上位机
        {
            ExUartRxLoc = 0;
        }

        /* 待数据处理完再清除接收完成标志 */
        if(CommuType == USART_1)            		// 接收到RS485发送过来的数据
        {
            ExUartRxFullFlag = 0;		   			// 清除RS485接收完成标志
        }
        else if (CommuType == CAN232)           	// 接收到CAN发送过来的数据
        {
            ExCANRxFullFlag = 0;		 	 		// 清除CAN232接收完成标志
        }
        else if(CommuType == CANopen)        		// 接收到CANopen发送过来的数据
        {
            ExCANopenRxFullFlag = 0;			 	// 清除CANopen接收完成标志
        }
    }
}

void	ExUartStartSend(void)						// 启动发送, 300us的周期
{
    static u16 DlyCnt1 = 0; 						// USART1延时计数

    if (CommuType == USART_1)
    {
		RS485_RDE1_TX;								// 控制485通信方向为发送
        TxToPCCompleteFlag = 0;                     // 置一帧发送中标志    
        DlyCnt1 ++;
		
		if (DlyCnt1 == 5) 							// 发送延时300us*5~=1.5ms
        {
			DMA_Cmd(DMA2_Stream7, DISABLE);
			DMA2_Stream7->NDTR = EXUART_TX_DATA_FRAMELEN;	
			DMA_Cmd(DMA2_Stream7, ENABLE); 			// 发送前重新初始化DMA确保DMA传输目的起始地址为Uart1_TxBuf
			
            ExUartReturnFlag = 0;
            ReturnSelect = 0;
            DlyCnt1 = 0;
			
			if (DSP_ComSta == 0x12)
			{
				DSP_ComSta = 0;
			}
        }
    }
    else if (CommuType == CAN232)
    {
        CAN_TXFrame((u8*)(&ExUart_TxBuf));
        ExUartReturnFlag = 0;                      	// 标志复位
        ReturnSelect = 0;                          	// 标志复位
    }
    else if (CommuType == CANopen)
    {
        ExUartReturnFlag = 0;                      	// 标志复位
        ReturnSelect = 0;                          	// 标志复位
    }
	else
	{
        DlyCnt1 = 0;
	}
}

void	ExUartTrans(void)
{
    if (CommAddr == 0xFF)													// 广播帧不返回，清标志后退出
    {
        ExUartReturnFlag = 0;                      							// 标志复位
        ReturnSelect = 0;                          							// 标志复位		
        return;
    }

    if (DSP_ComSta == 0x12)
    {
        PwrTxFrameAsm(201, DSP_ComCMD, DSP_ComData);						// 组装数据
        ExUartStartSend();

		if (CommuType == CAN232)
		{
			DSP_ComSta = 0;
			ExUartReturnFlag = 0;
		}
    }

    //启动发送
    if(ExUartReturnFlag == 1)												// 1 需要返回帧到上位机
    {
		if(ReturnSelect == 1)												// 需要从DSP返回数据
		{
			if(IsWaitStatus() != 1)											// DSP已有返回帧
			{
				ExUartTxFrameAsm(ReadPara(PendParaID));
				ExUartStartSend();
			}
		}
		else
		{
			ExUartStartSend();
		}
    }
}

u16 GetSaveMode(void)														// 0 无需保存 1 需要保存用户参数 2 需要保存用户参数和出厂默认参数
{
    return(SaveMode);
}

void ResetSaveFlag(void)
{
    SaveMode = 0;
}

void ChangeCommAddr(unsigned int NewBDR)									// 更改通讯地址
{
    //CommAddr=NewBDR;
	CommAddr=1;
    if (CommAddr > 200) CommAddr = 200;
    WritePara(COMM_ADDR, CommAddr);
}

void ChangeCommBDR(unsigned int NewBDR)										// 更改波特率
{
    unsigned long i;
    USART_InitTypeDef USART_InitStructure;

	NewBDR = 6;
	
	switch(NewBDR)
	//switch(6)
	{
		case 1:{i=1200;ExUartRxOverTime=100/SLOW_TIME_TICK+1;break;}		// 超时50ms+20ms
		case 2:{i=2400;ExUartRxOverTime=44/SLOW_TIME_TICK+1;break;}			// 超时24ms+20ms
		case 3:{i=4800;ExUartRxOverTime=32/SLOW_TIME_TICK+1;break;}			// 超时12ms+20ms
		case 4:{i=9600;ExUartRxOverTime=26/SLOW_TIME_TICK+1;break;}			// 超时6ms+20ms
		case 5:{i=14400;ExUartRxOverTime=24/SLOW_TIME_TICK+1;break;}		// 超时4ms+20ms
		case 6:{i=19200;ExUartRxOverTime=22/SLOW_TIME_TICK+1;break;}		// 超时2ms+20ms
		case 7:{i=38400;ExUartRxOverTime=20/SLOW_TIME_TICK+1;break;}		// 超时0ms+20ms
		case 8:{i=57600;ExUartRxOverTime=20/SLOW_TIME_TICK+1;break;}		// 超时0ms+20ms
		case 9:{i=115200;ExUartRxOverTime=20/SLOW_TIME_TICK+1;break;}		// 超时0ms+20ms		

		default:{i=19200;ExUartRxOverTime=22/SLOW_TIME_TICK+1;break;}		// 超时2ms+20ms
	}

    USART_InitStructure.USART_BaudRate = i;									// 新波特率
    USART_InitStructure.USART_WordLength = USART_WordLength_8b;
    USART_InitStructure.USART_StopBits = USART_StopBits_1;
    USART_InitStructure.USART_Parity = USART_Parity_No;
    USART_InitStructure.USART_Mode = USART_Mode_Rx | USART_Mode_Tx;
    USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;

    /* 配置USART1 */ 
    USART_Init(USART1, &USART_InitStructure);
}

void ChangeCommBDR1(void)												
{
    unsigned long i;
    USART_InitTypeDef USART_InitStructure;
												
	i=19200;
	ExUartRxOverTime=22/SLOW_TIME_TICK+1;

    USART_InitStructure.USART_BaudRate = i;									
    USART_InitStructure.USART_WordLength = USART_WordLength_8b;
    USART_InitStructure.USART_StopBits = USART_StopBits_1;
    USART_InitStructure.USART_Parity = USART_Parity_No;
    USART_InitStructure.USART_Mode = USART_Mode_Rx | USART_Mode_Tx;
    USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;

    /* 配置USART1 */ 
    USART_Init(USART1, &USART_InitStructure);
}

void ExUartOverHandel(void)
{
	if (DMA_GetCurrDataCounter(DMA2_Stream2) != USART1_DMA_DATA_LEN)		// DMA已接收到数据
	{
		if (SlowTimeBaseFlag.bit.EXUART == 1)								// 1ms时基
		{
			ExUartRxOverTimer++;
			SlowTimeBaseFlag.bit.EXUART = 0;
		}
		
		if (ExUartRxOverTimer > ExUartRxOverTime)							// 超时：ExUartRxOverTime=22/2+1=12ms
		{
			ExUartRxOverTimer = 0;
			RS485_RDE1_RX;	
		}
	}
	else
	{
		ExUartRxOverTimer = 0;
	}
	
	if (READ_RDE1 == 0)			
	{
		if (Tx1Cnt < 400)							//RDE1为低电平状态(TX状态)持续时间大于400*500us = 200ms，则强制切换到RX状态
		{
			Tx1Cnt ++;								
		}
		else
		{
			RS485_RDE1_RX;
			Tx1Cnt = 0;
		}
	}
	else
	{
		Tx1Cnt=0;
	}
}

void ExUartDataProcess(void)						//数据帧处理
{
	CANAddr_Real = DIStatus.bit.DI20 * 8 + DIStatus.bit.DI21 * 4 + DIStatus.bit.DI22 * 2 + DIStatus.bit.DI23 * 1;

	ExUartFrameProcess();	//数据帧处理				
	ExUartTrans();			//发送
}
