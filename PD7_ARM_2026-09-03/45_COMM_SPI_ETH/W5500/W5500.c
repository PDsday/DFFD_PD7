#include "ExternPrototype.h"
#include "W5500.h"
#include "stm32f4xx_spi.h"
#include "stm32f4xx_conf.h"
#include "ExterUart.H"
#include "ModBusTcp.h"
#include "stm32_spi.h"
/***************----- 网络参数变量定义 -----***************/
unsigned char S0_Port[2];  //端口0的端口号(502) Modbus TCP/IP约定俗成
unsigned char S1_Port[2];  //端口1的端口号(502) 

unsigned char S0_DIP[4];   //端口0目的IP地址
unsigned char S0_DPort[2]; //端口0目的端口号

unsigned char UDP_DIPR[4];	// UDP(广播)模式,目的主机IP地址
unsigned char UDP_DPORT[2]; // UDP(广播)模式,目的主机端口号

/***************----- 端口的运行模式 -----***************/
unsigned char S0_Mode = 3; //端口0的运行模式,0:TCP服务器模式,1:TCP客户端模式,2:UDP(广播)模式
unsigned char S1_Mode = 3; //端口1的运行模式,0:TCP服务器模式,1:TCP客户端模式,2:UDP(广播)模式

#define TCP_SERVER 0x00	   // TCP服务器模式
#define TCP_CLIENT 0x01	   // TCP客户端模式
#define UDP_MODE 0x02	   // UDP(广播)模式

/***************----- 端口的运行状态 -----***************/
unsigned char S0_State = 0; //端口0状态记录,1:端口完成初始化,2端口完成连接(可以正常传输数据)
unsigned char S1_State = 0; //端口1状态记录,1:端口完成初始化,2端口完成连接(可以正常传输数据)
#define S_INIT 0x01			//端口完成初始化
#define S_CONN 0x02			//端口完成连接,可以正常传输数据

/***************----- 端口收发数据的状态 -----***************/
unsigned char S0_Data;	  //端口0接收和发送数据的状态,1:端口接收到数据,2:端口发送数据完成
unsigned char S1_Data;	  //端口1接收和发送数据的状态,1:端口接收到数据,2:端口发送数据完成
#define S_RECEIVE 0x01	  //端口接收到一个数据包
#define S_TRANSMITOK 0x02 //端口发送一个数据包完成

/***************----- 端口数据缓冲区 -----***************/
// unsigned char Rx_Buffer[2048];   //端口接收数据缓冲区
// unsigned char Tx_Buffer[2048];   //端口发送数据缓冲区
unsigned char Rx_Buffer[MB_TCP_BUF_SIZE]; //端口接收数据缓冲区 2021-11-20修改
unsigned char Tx_Buffer[MB_TCP_BUF_SIZE]; //端口发送数据缓冲区 2021-11-20修改
unsigned char W5500_Interrupt;			  // W5500中断标志(0:无中断,1:有中断)

u16 usLength;	   //接受到的modbus的数据的长度
u16 lenTCP;		   // TCP发送数据的字节数
u16 lenmodbus;	   // modbus发送的数据中的数据长度
u16 usLengthSend;  //发送的报文头中的数据长度
u16 TCPSendEn = 0; // TCP允许回复数据到上位机，发送数据填充完毕

///////////////////////////////////////////////升级程序临时缓冲区

unsigned char TcpModbusRcv[MB_TCP_BUF_SIZE];
unsigned char TcpModbusSnd[MB_TCP_BUF_SIZE];
unsigned char TcpModbusRcv_1[MB_TCP_BUF_SIZE];
unsigned char TcpModbusSnd_1[MB_TCP_BUF_SIZE];

unsigned char UpFlag = 0;
unsigned int InBootFlag;

u8 TcpPara_RxBuf[7];
u8 TcpRxFullFlag;

TCPMBHead RXReadHead;
//////////////////////////////////ARM升级软件相关变量
#define SJFlagADDR 0x08004000

typedef void (*pFunction)(void);
extern pFunction Jump_To_Bootloader;
extern u32 JumpAddress;
extern u8 UpdataFlag;
extern u16 IAP_fLAG[2]; // = {0Xaa55, 0Xaa55};
extern u8 IAP_Flag;
extern void Jump_bootloader(void);
u16 TcpCom = 0;

bool UP_STM_IN0 = 0;
u8 DSP_STM_RSVD1 = 0;
extern u16 ReadErrRecordOK; // 读历史故障完成标志
extern u16 SaveMode;
extern void UpdateInUartTxFrame(u16 Cmd, u16 Data); // 更新发往DSP的数据帧
extern u16 PendParaID;
extern u16 ReturnSelect;
extern u8 DSPReturnPCFlag;




/*************************************************************
 *	函数名称：	w5500_delay
 *
 *	函数功能：	w5500延时函数
 *
 *	入口参数：	无
 *
 *	返回参数：	无
 *
 *	说明：
 *
 *************************************************************/
void w5500_delay(unsigned long timera, unsigned long timerb)
{
	unsigned long i, j;
	for (i = 0; i < timera; i++)
	{
		for (j = 0; j < timerb; j++)
		{
			;
		}
	}
}
#ifdef ETH_CHIP_W5500
/*************************************************************
 *	函数名称：	W5500_Ctornl_Gpio
 *
 *	函数功能：	控制引脚初始化
 *
 *	入口参数：	无
 *
 *	返回参数：	无
 *
 *	说明：		PA4-NSS
 *				PA8-ETH_RST
 *				PC8-ETH_INT
 *
 *************************************************************/
void W5500_Ctornl_Gpio(void)
{
	GPIO_InitTypeDef GPIO_InitStructure;

	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOA, ENABLE); //使能GPIOA/C时钟

	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_4 | GPIO_Pin_8;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_OUT;	   //复用功能
	GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;	   //推挽输出
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_100MHz; // 100MHz
	GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP;	   //上拉
	GPIO_Init(GPIOA, &GPIO_InitStructure);			   //初始化
	GPIO_SetBits(GPIOA, GPIO_Pin_4 | GPIO_Pin_8);	   //片选.
    
    //	GPIO_InitTypeDef GPIO_InitStructure;
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOG,ENABLE);  //开启时钟
	
     /* PG_14 -> RST */
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_OUT;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_2MHz;
	GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
	GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_14;
	GPIO_Init(GPIOG,&GPIO_InitStructure);
	GPIO_SetBits(GPIOG, GPIO_Pin_14);
	
    /* PG_13 -> INT */
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_13;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN;
    GPIO_Init(GPIOB, &GPIO_InitStructure);
}
/*************************************************************
 *	函数名称：	SPI1速度设置函数
 *
 *	函数功能：	SPI速度=fAPB2/分频系数
 *
 *	入口参数：	无
 *
 *	返回参数：	无
 *
 *	说明：		fAPB2时钟一般为84Mhz：
 *				SPI_BaudRate_Prescaler:SPI_BaudRatePrescaler_2~SPI_BaudRatePrescaler_256
 *************************************************************/
void SPI1_SetSpeed(u8 SPI_BaudRatePrescaler)
{
	assert_param(IS_SPI_BAUDRATE_PRESCALER(SPI_BaudRatePrescaler)); //判断有效性
	SPI1->CR1 &= 0XFFC7;											//位3-5清零，用来设置波特率
	SPI1->CR1 |= SPI_BaudRatePrescaler;								//设置SPI1速度
	SPI_Cmd(SPI1, ENABLE);											//使能SPI1
}

/*************************************************************
 *	函数名称：	SPI_Init
 *
 *	函数功能：	SPI1初始化函数
 *
 *	入口参数：	无
 *
 *	返回参数：	无
 *
 *	说明：		PA4-NSS
 *				PA5-SCK
 *				PA6-MISO
 *               PA7-MOSI
 *************************************************************/
void SPI1_Init(void)
{
	GPIO_InitTypeDef GPIO_InitStructure;
	SPI_InitTypeDef SPI_InitStructure;

	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOA, ENABLE); //使能GPIOB时钟
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_SPI1, ENABLE);  //使能SPI1时钟

	// GPIOFB3,4,5初始化设置
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_5 | GPIO_Pin_6 | GPIO_Pin_7; // PA4~7复用功能输出
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF;						//复用功能
	GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;						//推挽输出
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_100MHz;					// 100MHz
	GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP;						//上拉
	GPIO_Init(GPIOA, &GPIO_InitStructure);								//初始化

	GPIO_PinAFConfig(GPIOA, GPIO_PinSource5, GPIO_AF_SPI1); // PA5复用为 SPI1
	GPIO_PinAFConfig(GPIOA, GPIO_PinSource6, GPIO_AF_SPI1); // PA6复用为 SPI1
	GPIO_PinAFConfig(GPIOA, GPIO_PinSource7, GPIO_AF_SPI1); // PA7复用为 SPI1

	//这里只针对SPI口初始化
	RCC_APB2PeriphResetCmd(RCC_APB2Periph_SPI1, ENABLE);  //复位SPI1
	RCC_APB2PeriphResetCmd(RCC_APB2Periph_SPI1, DISABLE); //停止复位SPI1

	SPI_InitStructure.SPI_Direction = SPI_Direction_2Lines_FullDuplex; //设置SPI单向或者双向的数据模式:SPI设置为双线双向全双工
	SPI_InitStructure.SPI_Mode = SPI_Mode_Master;					   //设置SPI工作模式:设置为主SPI
	SPI_InitStructure.SPI_DataSize = SPI_DataSize_8b;				   //设置SPI的数据大小:SPI发送接收8位帧结构
	SPI_InitStructure.SPI_CPOL = SPI_CPOL_Low;						   //时钟悬空低
	SPI_InitStructure.SPI_CPHA = SPI_CPHA_1Edge;					   //数据捕获于第1个时钟沿
	SPI_InitStructure.SPI_NSS = SPI_NSS_Soft;						   // NSS信号由硬件（NSS管脚）还是软件（使用SSI位）管理:内部NSS信号有SSI位控制
	SPI_InitStructure.SPI_BaudRatePrescaler = SPI_BaudRatePrescaler_2; //定义波特率预分频的值:波特率预分频值为256
	SPI_InitStructure.SPI_FirstBit = SPI_FirstBit_MSB;				   //指定数据传输从MSB位还是LSB位开始:数据传输从MSB位开始
	SPI_InitStructure.SPI_CRCPolynomial = 7;						   // CRC值计算的多项式
	SPI_Init(SPI1, &SPI_InitStructure);								   //根据SPI_InitStruct中指定的参数初始化外设SPIx寄存器

	SPI_Cmd(SPI1, ENABLE); //使能SPI外设

	SPI1_SetSpeed(SPI_BaudRatePrescaler_4); //设置为21M时钟

	W5500_Ctornl_Gpio(); //控制引脚初始化

	// SPI1_ReadWriteByte(0xff);//启动传输
}




/*******************************************************************************
 * 函数名  : W5500_Socket_Set
 * 描述    : W5500端口初始化配置
 * 输入    : 无
 * 输出    : 无
 * 返回值  : 无
 * 说明    : 分别设置4个端口,根据端口工作模式,将端口置于TCP服务器、TCP客户端或UDP模式.
 *			从端口状态字节Socket_State可以判断端口的工作情况
 *******************************************************************************/
void W5500_Socket_Set(void)
{
	if (S0_State == 0) //端口0初始化配置
	{
		if (S0_Mode == TCP_SERVER) // TCP服务器模式
		{
			if (Socket_Listen(0) == TRUE)
				S0_State = S_INIT;
			else
				S0_State = 0;
		}
		/*
		else if(S0_Mode==TCP_CLIENT)//TCP客户端模式
		{
			if(Socket_Connect(0)==TRUE)
				S0_State=S_INIT;
			else
				S0_State=0;
		}
		else//UDP模式
		{
			if(Socket_UDP(0)==TRUE)
				S0_State=S_INIT|S_CONN;
			else
				S0_State=0;
		}
		*/
	}
	
	if (S1_State == 0) //端口1初始化配置
	{
		if (S1_Mode == TCP_SERVER) // TCP服务器模式
		{
			if (Socket_Listen(1) == TRUE)
				S1_State = S_INIT;
			else
				S1_State = 0;
		}
	}
}

/*******************************************************************************
* 函数名  : W5500_ParaProcess
* 描述    : 参数处理
* 输入    : 无
* 输出    : 无
* 返回值  : 无
* 说明    :

*******************************************************************************/
u16 W5500_ParaProcess(u16 ProcessCode, u16 ParaID, u16 NewPara)
{
	unsigned int ReSult;

	ReSult = SysParaTable[ParaID].DATA; //读参数或更改参数不成功均返回当前实际参数值

	if (ProcessCode) //改参数
	{
		if (ParaID >= 429) //只允许修改小于429的参数(大于429的参数仅ARM使用)
		{
			ReSult = 0;
			return (ReSult);
		}

		UpDateParaID = ParaID; //待更改参数ID
		SysParaTable[ParaID].DATA = NewPara;
		ReSult = NewPara;
		UpDateFlag = 1; //参数有更改，待慢速层中进行后续计算
	}
	return (ReSult);
}

/*******************************************************************************
 * 函数名  : Process_Socket_Data
 * 描述    : W5500接收并发送接收到的数据
 * 输入    : s:端口号
 * 输出    : 无
 * 返回值  : 无
 * 说明    : 本过程先调用S_rx_process()从W5500的端口接收数据缓冲区读取数据,
 *			然后将读取的数据从Rx_Buffer拷贝到Temp_Buffer缓冲区进行处理。
 *			处理完毕，将数据从Temp_Buffer拷贝到Tx_Buffer缓冲区。调用S_tx_process()
 *			发送数据。
 *******************************************************************************/


/*******************************************************************************
 * 函数名  : SPI1_Send_Byte
 * 描述    : SPI1发送1个字节数据
 * 输入    : dat:待发送的数据
 * 输出    : 无
 * 返回值  : 无
 * 说明    : 无
 *******************************************************************************/
void SPI1_Send_Byte(unsigned char dat)
{
	SPI_I2S_SendData(SPI1, dat); //写1个字节数据
	while (SPI_I2S_GetFlagStatus(SPI1, SPI_I2S_FLAG_TXE) == RESET)
	{
	} //等待发送区空
}

/*******************************************************************************
 * 函数名  : SPI1_Send_Short
 * 描述    : SPI1发送2个字节数据(16位)
 * 输入    : dat:待发送的16位数据
 * 输出    : 无
 * 返回值  : 无
 * 说明    : 无
 *******************************************************************************/
void SPI1_Send_Short(unsigned short dat)
{
	SPI1_Send_Byte(dat / 256); //写数据高位
	SPI1_Send_Byte(dat);	   //写数据低位
}

/*******************************************************************************
 * 函数名  : Write_W5500_1Byte
 * 描述    : 通过SPI1向指定地址寄存器写1个字节数据
 * 输入    : reg:16位寄存器地址,dat:待写入的数据
 * 输出    : 无
 * 返回值  : 无
 * 说明    : 无
 *******************************************************************************/
void Write_W5500_1Byte(unsigned short reg, unsigned char dat)
{
	GPIO_ResetBits(W5500_SCS_PORT, W5500_SCS); //置W5500的SCS为低电平

	SPI1_Send_Short(reg);						 //通过SPI1写16位寄存器地址
	SPI1_Send_Byte(FDM1 | RWB_WRITE | COMMON_R); //通过SPI1写控制字节,1个字节数据长度,写数据,选择通用寄存器
	SPI1_Send_Byte(dat);						 //写1个字节数据

	w5500_delay(10, 10);
	GPIO_SetBits(W5500_SCS_PORT, W5500_SCS); //置W5500的SCS为高电平
}

/*******************************************************************************
 * 函数名  : Write_W5500_2Byte
 * 描述    : 通过SPI1向指定地址寄存器写2个字节数据
 * 输入    : reg:16位寄存器地址,dat:16位待写入的数据(2个字节)
 * 输出    : 无
 * 返回值  : 无
 * 说明    : 无
 *******************************************************************************/
void Write_W5500_2Byte(unsigned short reg, unsigned short dat)
{
	GPIO_ResetBits(W5500_SCS_PORT, W5500_SCS); //置W5500的SCS为低电平

	SPI1_Send_Short(reg);						 //通过SPI1写16位寄存器地址
	SPI1_Send_Byte(FDM2 | RWB_WRITE | COMMON_R); //通过SPI1写控制字节,2个字节数据长度,写数据,选择通用寄存器
	SPI1_Send_Short(dat);						 //写16位数据

	w5500_delay(10, 10);
	GPIO_SetBits(W5500_SCS_PORT, W5500_SCS); //置W5500的SCS为高电平
}

/*******************************************************************************
 * 函数名  : Write_W5500_SOCK_4Byte
 * 描述    : 通过SPI1向指定端口寄存器写4个字节数据
 * 输入    : s:端口号,reg:16位寄存器地址,*dat_ptr:待写入的4个字节缓冲区指针
 * 输出    : 无
 * 返回值  : 无
 * 说明    : 无
 *******************************************************************************/
void Write_W5500_SOCK_4Byte(SOCKET s, unsigned short reg, unsigned char *dat_ptr)
{
	GPIO_ResetBits(W5500_SCS_PORT, W5500_SCS); //置W5500的SCS为低电平

	SPI1_Send_Short(reg);								  //通过SPI1写16位寄存器地址
	SPI1_Send_Byte(FDM4 | RWB_WRITE | (s * 0x20 + 0x08)); //通过SPI1写控制字节,4个字节数据长度,写数据,选择端口s的寄存器

	SPI1_Send_Byte(*dat_ptr++); //写第1个字节数据
	SPI1_Send_Byte(*dat_ptr++); //写第2个字节数据
	SPI1_Send_Byte(*dat_ptr++); //写第3个字节数据
	SPI1_Send_Byte(*dat_ptr++); //写第4个字节数据

	GPIO_SetBits(W5500_SCS_PORT, W5500_SCS); //置W5500的SCS为高电平
}
/*******************************************************************************
 * 函数名  : Write_W5500_nByte
 * 描述    : 通过SPI1向指定地址寄存器写n个字节数据
 * 输入    : reg:16位寄存器地址,*dat_ptr:待写入数据缓冲区指针,size:待写入的数据长度
 * 输出    : 无
 * 返回值  : 无
 * 说明    : 无
 *******************************************************************************/
void Write_W5500_nByte(unsigned short reg, unsigned char *dat_ptr, unsigned short size)
{
	unsigned short i;

	GPIO_ResetBits(W5500_SCS_PORT, W5500_SCS); //置W5500的SCS为低电平

	SPI1_Send_Short(reg);						//通过SPI1写16位寄存器地址
	SPI1_Send_Byte(VDM | RWB_WRITE | COMMON_R); //通过SPI1写控制字节,N个字节数据长度,写数据,选择通用寄存器

	for (i = 0; i < size; i++) //循环将缓冲区的size个字节数据写入W5500
	{
		SPI1_Send_Byte(*dat_ptr++); //写一个字节数据
	}
	w5500_delay(10, 10);
	GPIO_SetBits(W5500_SCS_PORT, W5500_SCS); //置W5500的SCS为高电平
}

/*******************************************************************************
 * 函数名  : Write_W5500_SOCK_1Byte
 * 描述    : 通过SPI1向指定端口寄存器写1个字节数据
 * 输入    : s:端口号,reg:16位寄存器地址,dat:待写入的数据
 * 输出    : 无
 * 返回值  : 无
 * 说明    : 无
 *******************************************************************************/
void Write_W5500_SOCK_1Byte(SOCKET s, unsigned short reg, unsigned char dat)
{
	GPIO_ResetBits(W5500_SCS_PORT, W5500_SCS); //置W5500的SCS为低电平

	SPI1_Send_Short(reg);								  //通过SPI1写16位寄存器地址
	SPI1_Send_Byte(FDM1 | RWB_WRITE | (s * 0x20 + 0x08)); //通过SPI1写控制字节,1个字节数据长度,写数据,选择端口s的寄存器
	SPI1_Send_Byte(dat);								  //写1个字节数据

	w5500_delay(10, 10);
	GPIO_SetBits(W5500_SCS_PORT, W5500_SCS); //置W5500的SCS为高电平
}

/*******************************************************************************
 * 函数名  : Write_W5500_SOCK_2Byte
 * 描述    : 通过SPI1向指定端口寄存器写2个字节数据
 * 输入    : s:端口号,reg:16位寄存器地址,dat:16位待写入的数据(2个字节)
 * 输出    : 无
 * 返回值  : 无
 * 说明    : 无
 *******************************************************************************/
void Write_W5500_SOCK_2Byte(SOCKET s, unsigned short reg, unsigned short dat)
{
	GPIO_ResetBits(W5500_SCS_PORT, W5500_SCS); //置W5500的SCS为低电平

	SPI1_Send_Short(reg);								  //通过SPI1写16位寄存器地址
	SPI1_Send_Byte(FDM2 | RWB_WRITE | (s * 0x20 + 0x08)); //通过SPI1写控制字节,2个字节数据长度,写数据,选择端口s的寄存器
	SPI1_Send_Short(dat);								  //写16位数据

	w5500_delay(10, 10);
	GPIO_SetBits(W5500_SCS_PORT, W5500_SCS); //置W5500的SCS为高电平
}

/*******************************************************************************
 * 函数名  : Read_W5500_1Byte
 * 描述    : 读W5500指定地址寄存器的1个字节数据
 * 输入    : reg:16位寄存器地址
 * 输出    : 无
 * 返回值  : 读取到寄存器的1个字节数据
 * 说明    : 无
 *******************************************************************************/
unsigned char Read_W5500_1Byte(unsigned short reg)
{
	unsigned char i;

	GPIO_ResetBits(W5500_SCS_PORT, W5500_SCS); //置W5500的SCS为低电平

	SPI1_Send_Short(reg);						//通过SPI1写16位寄存器地址
	SPI1_Send_Byte(FDM1 | RWB_READ | COMMON_R); //通过SPI1写控制字节,1个字节数据长度,读数据,选择通用寄存器
	w5500_delay(5, 10);
	i = SPI_I2S_ReceiveData(SPI1);

	SPI1_Send_Byte(0x00);
	w5500_delay(5, 10);			   //发送一个哑数据
	i = SPI_I2S_ReceiveData(SPI1); //读取1个字节数据

	w5500_delay(10, 10);
	GPIO_SetBits(W5500_SCS_PORT, W5500_SCS); //置W5500的SCS为高电平
	return i;								 //返回读取到的寄存器数据
}

/*******************************************************************************
 * 函数名  : Read_W5500_SOCK_1Byte
 * 描述    : 读W5500指定端口寄存器的1个字节数据
 * 输入    : s:端口号,reg:16位寄存器地址
 * 输出    : 无
 * 返回值  : 读取到寄存器的1个字节数据
 * 说明    : 无
 *******************************************************************************/
unsigned char Read_W5500_SOCK_1Byte(SOCKET s, unsigned short reg)
{
	unsigned char i;

	GPIO_ResetBits(W5500_SCS_PORT, W5500_SCS); //置W5500的SCS为低电平

	SPI1_Send_Short(reg);								 //通过SPI1写16位寄存器地址
	SPI1_Send_Byte(FDM1 | RWB_READ | (s * 0x20 + 0x08)); //通过SPI1写控制字节,1个字节数据长度,读数据,选择端口s的寄存器
	w5500_delay(5, 10);
	i = SPI_I2S_ReceiveData(SPI1);
	SPI1_Send_Byte(0x00); //发送一个哑数据
	w5500_delay(5, 10);
	i = SPI_I2S_ReceiveData(SPI1); //读取1个字节数据

	w5500_delay(10, 10);
	GPIO_SetBits(W5500_SCS_PORT, W5500_SCS); //置W5500的SCS为高电平

	return i; //返回读取到的寄存器数据
}

/*******************************************************************************
 * 函数名  : Read_W5500_SOCK_2Byte
 * 描述    : 读W5500指定端口寄存器的2个字节数据
 * 输入    : s:端口号,reg:16位寄存器地址
 * 输出    : 无
 * 返回值  : 读取到寄存器的2个字节数据(16位)
 * 说明    : 无
 *******************************************************************************/
unsigned short Read_W5500_SOCK_2Byte(SOCKET s, unsigned short reg)
{
	unsigned short i;

	GPIO_ResetBits(W5500_SCS_PORT, W5500_SCS); //置W5500的SCS为低电平

	SPI1_Send_Short(reg);								 //通过SPI1写16位寄存器地址
	SPI1_Send_Byte(FDM2 | RWB_READ | (s * 0x20 + 0x08)); //通过SPI1写控制字节,2个字节数据长度,读数据,选择端口s的寄存器
	w5500_delay(5, 10);
	i = SPI_I2S_ReceiveData(SPI1);

	SPI1_Send_Byte(0x00); //发送一个哑数据
	w5500_delay(5, 10);
	i = SPI_I2S_ReceiveData(SPI1); //读取高位数据

	SPI1_Send_Byte(0x00); //发送一个哑数据
	w5500_delay(5, 10);
	i *= 256;
	i += SPI_I2S_ReceiveData(SPI1); //读取低位数据

	w5500_delay(10, 10);
	GPIO_SetBits(W5500_SCS_PORT, W5500_SCS); //置W5500的SCS为高电平
	return i;								 //返回读取到的寄存器数据
}



/**********************************************************************
 * 函数名  : Read_SOCK_Data_Buffer
 * 描述    : 从W5500接收数据缓冲区中读取数据
 * 输入    : s:端口号,*dat_ptr:数据保存缓冲区指针
 * 输出    : 无
 * 返回值  : 读取到的数据长度,rx_size个字节
 * 说明    : 无
 *************************************************************************/
u16 offset_test1 = 0; //测试用
u16 offset_test2 = 0; //测试用
unsigned short Read_SOCK_Data_Buffer(SOCKET s, unsigned char *dat_ptr)
{
	unsigned short rx_size;
	unsigned short offset, offset1;
	unsigned short i;
	unsigned char j;

	//【Sn_RX_RSR=0x0026：Socket n接收缓存寄存器，地址：0x0026-0x0027,Sn_RX_RSR中显示了 Socket n 接收缓存中已接收和保存的数据大小
	rx_size = Read_W5500_SOCK_2Byte(s, Sn_RX_RSR); //【读Socket n接收缓存中已接收到的长度(单位：Byte)

	if (rx_size == 65535)
		return 0; //未接收到任何数据返回0（无外接W5500时spi接收口全为ff）
	if (rx_size == 0)
		return 0; //没接收到数据则返回
	// if(rx_size>1460) rx_size=1460;						//初始化已设置：Write_W5500_SOCK_2Byte(0, Sn_MSSR, 1460);//最大分片字节数=1460(0x5b4)
	if (rx_size > MB_TCP_BUF_SIZE)
		rx_size = MB_TCP_BUF_SIZE; //初始化已设置：Write_W5500_SOCK_2Byte(0, Sn_MSSR, 1460);//最大分片字节数=1460(0x5b4)

	offset = Read_W5500_SOCK_2Byte(s, Sn_RX_RD); //【读Socket n接收缓存中数据的首地址

	offset_test1 = offset;

	offset1 = offset;
	offset &= (S_RX_SIZE - 1); //将范围为0x0000~0xFFFF的偏移地址，转换到范围为0x0000~0x800(Socket 0)实际的物理地址
	


	/*
	见W5500资料P32：

	16KB 的接收内存中分配了对应 Socket n 的接收缓存区，用于为来自网络传输的数据做
	缓存。Socket n 的接收缓存区。Socket n 接收缓存区的 16 位偏移地址支持 64KB 的寻址范
	围（从 0x000 到 0xFFFF），关于他的配置请参考‘Socket n 接受读指针寄存器(Sn_RX_RD)’
	以及 Socket n 接受写指针寄存器(Sn_RX_WR)。然而，这 16 位偏移地址会自动转化为指定的
	16KB 接 收 内存的物理地址，如图 2 0 所示。请参考‘ 4.2 章节’中，关于
	Sn_RX_RD & Sn_RX_WR 的介绍。
	*/

	// offset=0x0000,offset&=(S_RX_SIZE-1)=0x0000
	// offset=0x00A8,offset&=(S_RX_SIZE-1)=0x00A8
	// offset=0x072E,offset&=(S_RX_SIZE-1)=0x072E
	// offset=0x0819,offset&=(S_RX_SIZE-1)=0x0019
	// offset=0x0F71,offset&=(S_RX_SIZE-1)=0x0771

	offset_test2 = offset; //【Socket 0 2Kb物理地址从0x0000到0x0800

	// GpioDataRegs.GPBCLEAR.bit.GPIO57 = 1;  		//置W5500的SCS为低电平
	GPIO_ResetBits(W5500_SCS_PORT, W5500_SCS);			//置W5500的SCS为低电平
	SPI1_Send_Short(offset);							//写16位地址
	SPI1_Send_Byte(VDM | RWB_READ | (s * 0x20 + 0x18)); //写控制字节,N个字节数据长度,读数据,选择端口s的寄存器


	
	// 0*0x20+0x18代表：BSB=00011，即选择Socket 0接收缓存
	w5500_delay(5, 10);
	j = SPI_I2S_ReceiveData(SPI1);

	if ((offset + rx_size) < S_RX_SIZE) //如果最大地址未超过W5500接收缓冲区寄存器的最大地址
	{
		for (i = 0; i < rx_size; i++) //循环读取rx_size个字节数据
		{
			SPI1_Send_Byte(0x00); //发送一个哑数据
			w5500_delay(5, 10);
			j = SPI_I2S_ReceiveData(SPI1); //读取1个字节数据
			*dat_ptr = j;				   //将读取到的数据保存到数据保存缓冲区
			dat_ptr++;					   //数据保存缓冲区指针地址自增1
		}
	}
	else //如果最大地址超过W5500接收缓冲区寄存器的最大地址：如Socket 0最大地址0x0800
	{
		offset = S_RX_SIZE - offset;
		for (i = 0; i < offset; i++) //循环读取出前offset个字节数据
		{
			SPI1_Send_Byte(0x00); //发送一个哑数据
			w5500_delay(5, 10);
			j = SPI_I2S_ReceiveData(SPI1); //读取1个字节数据
			*dat_ptr = j;				   //将读取到的数据保存到数据保存缓冲区
			dat_ptr++;					   //数据保存缓冲区指针地址自增1
		}
		// GpioDataRegs.GPBSET.bit.GPIO57  = 1;      	    //置W5500的SCS为高电平
		w5500_delay(10, 10);
		GPIO_SetBits(W5500_SCS_PORT, W5500_SCS);			//置W5500的SCS为高电平
															// GpioDataRegs.GPBCLEAR.bit.GPIO57 = 1;  		//置W5500的SCS为低电平
		GPIO_ResetBits(W5500_SCS_PORT, W5500_SCS);			//置W5500的SCS为低电平
		SPI1_Send_Short(0x00);								//写16位地址
		SPI1_Send_Byte(VDM | RWB_READ | (s * 0x20 + 0x18)); //写控制字节,N个字节数据长度,读数据,选择端口s的寄存器
		w5500_delay(5, 10);
		j = SPI_I2S_ReceiveData(SPI1);

		for (; i < rx_size; i++) //循环读取后rx_size-offset个字节数据
		{
			SPI1_Send_Byte(0x00); //发送一个哑数据
			w5500_delay(5, 10);
			j = SPI_I2S_ReceiveData(SPI1); //读取1个字节数据
			*dat_ptr = j;				   //将读取到的数据保存到数据保存缓冲区
			dat_ptr++;					   //数据保存缓冲区指针地址自增1
		}

		//缓存区采用的是递推覆盖式接收数据，从0x0000开始，接收满2K(0x0800)后，有重新回到0x0000
	}

	// GpioDataRegs.GPBSET.bit.GPIO57  = 1;      	//置W5500的SCS为高电平
	w5500_delay(10, 10);
	GPIO_SetBits(W5500_SCS_PORT, W5500_SCS); //置W5500的SCS为高电平

	offset1 += rx_size; //更新实际物理地址,即下次读取接收到的数据的起始地址
	Write_W5500_SOCK_2Byte(s, Sn_RX_RD, offset1);
	Write_W5500_SOCK_1Byte(s, Sn_CR, RECV); //发送启动接收命令
	return rx_size;							//返回接收到数据的长度
}

/*******************************************************************************
 * 函数名  : Write_SOCK_Data_Buffer
 * 描述    : 将数据写入W5500的数据发送缓冲区
 * 输入    : s:端口号,*dat_ptr:数据保存缓冲区指针,size:待写入数据的长度
 * 输出    : 无
 * 返回值  : 无
 * 说明    : 无
 *******************************************************************************/
#ifdef ETH_CHIP_W5500
void Write_SOCK_Data_Buffer(SOCKET s, unsigned char *dat_ptr, unsigned short size)
{
	unsigned short offset, offset1;
	unsigned short i;

	//如果是UDP模式,可以在此设置目的主机的IP和端口号
	if ((Read_W5500_SOCK_1Byte(s, Sn_MR) & 0x0f) != SOCK_UDP) //如果Socket打开失败
	{
		Write_W5500_SOCK_4Byte(s, Sn_DIPR, UDP_DIPR);							 //设置目的主机IP
		Write_W5500_SOCK_2Byte(s, Sn_DPORTR, UDP_DPORT[0] * 256 + UDP_DPORT[1]); //设置目的主机端口号
	}

	offset = Read_W5500_SOCK_2Byte(s, Sn_TX_WR);
	offset1 = offset;
	offset &= (S_TX_SIZE - 1); //计算实际的物理地址

	// GpioDataRegs.GPBCLEAR.bit.GPIO57 = 1;  		//置W5500的SCS为低电平
	GPIO_ResetBits(W5500_SCS_PORT, W5500_SCS);			 //置W5500的SCS为低电平
	SPI1_Send_Short(offset);							 //写16位地址
	SPI1_Send_Byte(VDM | RWB_WRITE | (s * 0x20 + 0x10)); //写控制字节,N个字节数据长度,写数据,选择端口s的寄存器
	// BSB=00010 选择Socket 0发送缓存

	if ((offset + size) < S_TX_SIZE) //如果最大地址未超过W5500发送缓冲区寄存器的最大地址
	{
		for (i = 0; i < size; i++) //循环写入size个字节数据
		{
			SPI1_Send_Byte(*dat_ptr++); //写入一个字节的数据
		}
	}
	else //如果最大地址超过W5500发送缓冲区寄存器的最大地址
	{
		offset = S_TX_SIZE - offset;
		for (i = 0; i < offset; i++) //循环写入前offset个字节数据
		{
			SPI1_Send_Byte(*dat_ptr++); //写入一个字节的数据
		}
		// GpioDataRegs.GPBSET.bit.GPIO57  = 1;      	//置W5500的SCS为高电平
		w5500_delay(10, 10);
		GPIO_SetBits(W5500_SCS_PORT, W5500_SCS);			 //置W5500的SCS为高电平
															 // GpioDataRegs.GPBCLEAR.bit.GPIO57 = 1;  		//置W5500的SCS为低电平
		GPIO_ResetBits(W5500_SCS_PORT, W5500_SCS);			 //置W5500的SCS为低电平
		SPI1_Send_Short(0x00);								 //写16位地址
		SPI1_Send_Byte(VDM | RWB_WRITE | (s * 0x20 + 0x10)); //写控制字节,N个字节数据长度,写数据,选择端口s的寄存器

		for (; i < size; i++) //循环写入size-offset个字节数据
		{
			SPI1_Send_Byte(*dat_ptr++); //写入一个字节的数据
		}
	}
	// GpioDataRegs.GPBSET.bit.GPIO57  = 1;      	//置W5500的SCS为高电平
	w5500_delay(10, 10);
	GPIO_SetBits(W5500_SCS_PORT, W5500_SCS); //置W5500的SCS为高电平
	offset1 += size;						 //更新实际物理地址,即下次写待发送数据到发送数据缓冲区的起始地址
	Write_W5500_SOCK_2Byte(s, Sn_TX_WR, offset1);
	Write_W5500_SOCK_1Byte(s, Sn_CR, SEND); //发送启动发送命令
}
#endif
/*******************************************************************************
 * 函数名  : W5500_Hardware_Reset
 * 描述    : 硬件复位W5500
 * 输入    : 无
 * 输出    : 无
 * 返回值  : 无
 * 说明    : W5500的复位引脚保持低电平至少500us以上,才能重围W5500
 *******************************************************************************/
void W5500_Hardware_Reset(void)
{
	GPIO_ResetBits(W5500_RST_PORT, W5500_RST); //复位引脚拉低
	w5500_delay(2500, 1000);
	// delay_ms(50);
	GPIO_SetBits(W5500_RST_PORT, W5500_RST); //复位引脚拉高
	w5500_delay(850, 10000);
	// delay_ms(200);
	// while((Read_W5500_1Byte(PHYCFGR)&LINK)==0);//等待以太网连接完成
}

/******************************************************************************
 * 函数名  : W5500_Init
 * 描述    : 初始化W5500寄存器函数
 * 输入    : 无
 * 输出    : 无
 * 返回值  : 无
 * 说明    : 在使用W5500之前，先对W5500初始化
 *******************************************************************************/
void W5500_Init(void)
{
	u8 i = 0;

	Write_W5500_1Byte(MR, RST); //软件复位W5500,置1有效,复位后自动清0
	// delay_ms(10);               //延时10ms,自己定义该函数
	w5500_delay(500, 1000);

	//设置网关(Gateway)的IP地址,Gateway_IP为4字节unsigned char数组,自己定义
	//使用网关可以使通信突破子网的局限，通过网关可以访问到其它子网或进入Internet
	Write_W5500_nByte(GAR, Gateway_IP, 4);

	//设置子网掩码(MASK)值,SUB_MASK为4字节unsigned char数组,自己定义
	//子网掩码用于子网运算
	Write_W5500_nByte(SUBR, Sub_Mask, 4);

	//设置物理地址,PHY_ADDR为6字节unsigned char数组,自己定义,用于唯一标识网络设备的物理地址值
	//该地址值需要到IEEE申请，按照OUI的规定，前3个字节为厂商代码，后三个字节为产品序号
	//如果自己定义物理地址，注意第一个字节必须为偶数
	Write_W5500_nByte(SHAR, Phy_Addr, 6);

	//设置本机的IP地址,IP_ADDR为4字节unsigned char数组,自己定义
	//注意，网关IP必须与本机IP属于同一个子网，否则本机将无法找到网关
	Write_W5500_nByte(SIPR, IP_Addr, 4);

	//设置发送缓冲区和接收缓冲区的大小，参考W5500数据手册
	for (i = 0; i < 8; i++)
	{
		Write_W5500_SOCK_1Byte(i, Sn_RXBUF_SIZE, 0x02); // Socket Rx memory size=2k
		Write_W5500_SOCK_1Byte(i, Sn_TXBUF_SIZE, 0x02); // Socket Tx mempry size=2k
	}

	//设置重试时间，默认为2000(200ms)
	//每一单位数值为100微秒,初始化时值设为2000(0x07D0),等于200毫秒
	Write_W5500_2Byte(RTR, 0x07d0);

	//设置重试次数，默认为8次
	//如果重发的次数超过设定值,则产生超时中断(相关的端口中断寄存器中的Sn_IR 超时位(TIMEOUT)置“1”)
	Write_W5500_1Byte(RCR, 8);

	//启动中断，参考W5500数据手册确定自己需要的中断类型
	// IMR_CONFLICT是IP地址冲突异常中断,IMR_UNREACH是UDP通信时，地址无法到达的异常中断
	//其它是Socket事件中断，根据需要添加
	Write_W5500_1Byte(IMR, IM_IR7 | IM_IR6);
  //Write_W5500_1Byte(SIMR, S0_IMR);
	Write_W5500_1Byte(SIMR, S0_IMR | S1_IMR);	//2026-05-16 同时开启SOCKET0和SOCKET1
	
	Write_W5500_SOCK_1Byte(0, Sn_IMR, IMR_SENDOK | IMR_TIMEOUT | IMR_RECV | IMR_DISCON | IMR_CON);
	Write_W5500_SOCK_1Byte(1, Sn_IMR, IMR_SENDOK | IMR_TIMEOUT | IMR_RECV | IMR_DISCON | IMR_CON);
	// UsartPrintf(USART3,"初始化寄存器完成\r\n");
}

/*******************************************************************************
 * 函数名  : Detect_Gateway
 * 描述    : 检查网关服务器
 * 输入    : 无
 * 输出    : 无
 * 返回值  : 成功返回TRUE(0xFF),失败返回FALSE(0x00)
 * 说明    : 无
 *******************************************************************************/
unsigned char Detect_Gateway(void)
{
	unsigned char ip_adde[4];
	unsigned char inittry = 0x06;
	static unsigned char wrtemp = 0;

	ip_adde[0] = IP_Addr[0] + 1;
	ip_adde[1] = IP_Addr[1] + 1;
	ip_adde[2] = IP_Addr[2] + 1;
	ip_adde[3] = IP_Addr[3] + 1;

	//检查网关及获取网关的物理地址
	Write_W5500_SOCK_4Byte(0, Sn_DIPR, ip_adde); //向目的地址寄存器写入与本机IP不同的IP值
	Write_W5500_SOCK_1Byte(0, Sn_MR, MR_TCP);	 //设置socket为TCP模式
	Write_W5500_SOCK_1Byte(0, Sn_CR, OPEN);		 //打开Socket
	w5500_delay(2500, 1000);
	// Delay(5);//延时5ms

  //  UsartPrintf(USART3,"%x\r\n",adf);


	if (Read_W5500_SOCK_1Byte(0, Sn_SR) != SOCK_INIT) //如果socket打开失败
	{
		Write_W5500_SOCK_1Byte(0, Sn_CR, CLOSE); //打开不成功,关闭Socket
		return FALSE;							 //返回FALSE(0x00)
	}

	Write_W5500_SOCK_1Byte(0, Sn_CR, CONNECT); //设置Socket为Connect模式

	do
	{
		inittry = inittry - 1;
		wrtemp = Read_W5500_SOCK_1Byte(0, Sn_IR); //读取Socket0中断标志寄存器
		if (wrtemp != 0)
		{
			Write_W5500_SOCK_1Byte(0, Sn_IR, wrtemp);
		}
		// delay_ms(5);//延时5ms
		w5500_delay(250, 1000);
		if ((wrtemp & IR_TIMEOUT) == IR_TIMEOUT)
		{
			return 0x02; // 0x02;
		}
		else if (Read_W5500_SOCK_1Byte(0, Sn_DHAR) != 0xff)
		{
			Write_W5500_SOCK_1Byte(0, Sn_CR, CLOSE); //关闭Socket
			return 0x03;
		}
		else
		{
			return 0x00;
		}
	} while (inittry);
	/////////////////
	/////////////////
}

/*******************************************************************************
 * 函数名  : Detect_Gateway_1
 * 描述    : 检查网关服务器  
 * 输入    : 无
 * 输出    : 无
 * 返回值  : 成功返回TRUE(0xFF),失败返回FALSE(0x00)
 * 说明    : 无
 *******************************************************************************/
unsigned char Detect_Gateway_1(void)
{
	unsigned char ip_adde[4];
	unsigned char inittry = 0x06;
	static unsigned char wrtemp = 0;

	ip_adde[0] = IP_Addr[0] + 1;
	ip_adde[1] = IP_Addr[1] + 1;
	ip_adde[2] = IP_Addr[2] + 1;
	ip_adde[3] = IP_Addr[3] + 1;

	//检查网关及获取网关的物理地址
	Write_W5500_SOCK_4Byte(1, Sn_DIPR, ip_adde); //向目的地址寄存器写入与本机IP不同的IP值
	Write_W5500_SOCK_1Byte(1, Sn_MR, MR_TCP);	 //设置socket为TCP模式
	Write_W5500_SOCK_1Byte(1, Sn_CR, OPEN);		 //打开Socket
	w5500_delay(2500, 1000);
	// Delay(5);//延时5ms

  //  UsartPrintf(USART3,"%x\r\n",adf);


	if (Read_W5500_SOCK_1Byte(1, Sn_SR) != SOCK_INIT) //如果socket打开失败
	{
		Write_W5500_SOCK_1Byte(1, Sn_CR, CLOSE); //打开不成功,关闭Socket
		return FALSE;							 //返回FALSE(0x00)
	}

	Write_W5500_SOCK_1Byte(1, Sn_CR, CONNECT); //设置Socket为Connect模式

	do
	{
		inittry = inittry - 1;
		wrtemp = Read_W5500_SOCK_1Byte(1, Sn_IR); //读取Socket1中断标志寄存器
		if (wrtemp != 0)
		{
			Write_W5500_SOCK_1Byte(1, Sn_IR, wrtemp);
		}
		// delay_ms(5);//延时5ms
		w5500_delay(250, 1000);
		if ((wrtemp & IR_TIMEOUT) == IR_TIMEOUT)
		{
			return 0x02; // 0x02;
		}
		else if (Read_W5500_SOCK_1Byte(1, Sn_DHAR) != 0xff)
		{
			Write_W5500_SOCK_1Byte(1, Sn_CR, CLOSE); //关闭Socket
			return 0x03;
		}
		else
		{
			return 0x00;
		}
	} while (inittry);
	/////////////////
	/////////////////
}

/*******************************************************************************
 * 函数名  : Socket_Init
 * 描述    : 指定Socket(0~7)初始化
 * 输入    : s:待初始化的端口
 * 输出    : 无
 * 返回值  : 无
 * 说明    : 无
 *******************************************************************************/
void Socket_Init(SOCKET s)
{
	//设置分片长度，参考W5500数据手册，该值可以不修改
	// Write_W5500_SOCK_2Byte(0, Sn_MSSR, 1460);//最大分片字节数=1460(0x5b4)
	Write_W5500_SOCK_2Byte(0, Sn_MSSR, MB_TCP_BUF_SIZE); //最大分片字节数=1460(0x5b4)
														 //设置指定端口 0
	Write_W5500_SOCK_2Byte(0, Sn_PORT, S0_Port[0] * 256 + S0_Port[1]);
}

/*******************************************************************************
 * 函数名  : Socket_Init_1
 * 描述    : 指定Socket(0~7)初始化
 * 输入    : s:待初始化的端口
 * 输出    : 无
 * 返回值  : 无
 * 说明    : 无
 *******************************************************************************/
void Socket_Init_1(SOCKET s)
{
	//设置分片长度，参考W5500数据手册，该值可以不修改
	// Write_W5500_SOCK_2Byte(0, Sn_MSSR, 1460);//最大分片字节数=1460(0x5b4)
	Write_W5500_SOCK_2Byte(1, Sn_MSSR, MB_TCP_BUF_SIZE); //最大分片字节数=1460(0x5b4)
														 //设置指定端口 1
	Write_W5500_SOCK_2Byte(1, Sn_PORT, S1_Port[0] * 256 + S1_Port[1]);
}

/*******************************************************************************
 * 函数名  : Socket_Connect
 * 描述    : 设置指定Socket(0~7)为客户端与远程服务器连接
 * 输入    : s:待设定的端口
 * 输出    : 无
 * 返回值  : 成功返回TRUE(0xFF),失败返回FALSE(0x00)
 * 说明    : 当本机Socket工作在客户端模式时,引用该程序,与远程服务器建立连接
 *			如果启动连接后出现超时中断，则与服务器连接失败,需要重新调用该程序连接
 *			该程序每调用一次,就与服务器产生一次连接
 *******************************************************************************/
unsigned char Socket_Connect(SOCKET s)
{
	Write_W5500_SOCK_1Byte(s, Sn_MR, MR_TCP); //设置socket为TCP模式
	Write_W5500_SOCK_1Byte(s, Sn_CR, OPEN);	  //打开Socket
	// Delay(5);//延时5ms
	if (Read_W5500_SOCK_1Byte(s, Sn_SR) != SOCK_INIT) //如果socket打开失败
	{
		Write_W5500_SOCK_1Byte(s, Sn_CR, CLOSE); //打开不成功,关闭Socket
		return FALSE;							 //返回FALSE(0x00)
	}
	Write_W5500_SOCK_1Byte(s, Sn_CR, CONNECT); //设置Socket为Connect模式
	return TRUE;							   //返回TRUE,设置成功
}

/*******************************************************************************
 * 函数名  : Socket_Listen
 * 描述    : 设置指定Socket(0~7)作为服务器等待远程主机的连接
 * 输入    : s:待设定的端口
 * 输出    : 无
 * 返回值  : 成功返回TRUE(0xFF),失败返回FALSE(0x00)
 * 说明    : 当本机Socket工作在服务器模式时,引用该程序,等等远程主机的连接
 *			该程序只调用一次,就使W5500设置为服务器模式
 *******************************************************************************/
unsigned char Socket_Listen(SOCKET s)
{
	Write_W5500_SOCK_1Byte(s, Sn_MR, MR_TCP); //设置socket为TCP模式
	Write_W5500_SOCK_1Byte(s, Sn_CR, OPEN);	  //打开Socket
	// Delay(5);//延时5ms
	if (Read_W5500_SOCK_1Byte(s, Sn_SR) != SOCK_INIT) //如果socket打开失败
	{
		Write_W5500_SOCK_1Byte(s, Sn_CR, CLOSE); //打开不成功,关闭Socket
		return FALSE;							 //返回FALSE(0x00)
	}
	Write_W5500_SOCK_1Byte(s, Sn_CR, LISTEN); //设置Socket为侦听模式
	// Delay(5);//延时5ms
	if (Read_W5500_SOCK_1Byte(s, Sn_SR) != SOCK_LISTEN) //如果socket设置失败
	{
		Write_W5500_SOCK_1Byte(s, Sn_CR, CLOSE); //设置不成功,关闭Socket
		return FALSE;							 //返回FALSE(0x00)
	}

	return TRUE;

	//至此完成了Socket的打开和设置侦听工作,至于远程客户端是否与它建立连接,则需要等待Socket中断，
	//以判断Socket的连接是否成功。参考W5500数据手册的Socket中断状态
	//在服务器侦听模式不需要设置目的IP和目的端口号
}

/*******************************************************************************
 * 函数名  : Socket_UDP
 * 描述    : 设置指定Socket(0~7)为UDP模式
 * 输入    : s:待设定的端口
 * 输出    : 无
 * 返回值  : 成功返回TRUE(0xFF),失败返回FALSE(0x00)
 * 说明    : 如果Socket工作在UDP模式,引用该程序,在UDP模式下,Socket通信不需要建立连接
 *			该程序只调用一次，就使W5500设置为UDP模式
 *******************************************************************************/
unsigned char Socket_UDP(SOCKET s)
{
	Write_W5500_SOCK_1Byte(s, Sn_MR, MR_UDP); //设置Socket为UDP模式*/
	Write_W5500_SOCK_1Byte(s, Sn_CR, OPEN);	  //打开Socket*/
	// Delay(5);//延时5ms
	if (Read_W5500_SOCK_1Byte(s, Sn_SR) != SOCK_UDP) //如果Socket打开失败
	{
		Write_W5500_SOCK_1Byte(s, Sn_CR, CLOSE); //打开不成功,关闭Socket
		return FALSE;							 //返回FALSE(0x00)
	}
	else
		return TRUE;

	//至此完成了Socket的打开和UDP模式设置,在这种模式下它不需要与远程主机建立连接
	//因为Socket不需要建立连接,所以在发送数据前都可以设置目的主机IP和目的Socket的端口号
	//如果目的主机IP和目的Socket的端口号是固定的,在运行过程中没有改变,那么也可以在这里设置
}

/*******************************************************************************
 * 函数名  : W5500_Interrupt_Process
 * 描述    : W5500中断处理程序框架
 * 输入    : 无
 * 输出    : 无
 * 返回值  : 无
 * 说明    : 无
 *******************************************************************************/
void W5500_Interrupt_Process(void)
{
	unsigned char i, j;

	// IntDispose:

	i = Read_W5500_1Byte(SIR); //读取端口中断标志寄存器

	if (i == 255) //未接收到任何数据返回0（无外接W5500时spi接收口全为ff）
	{
		i = 0;
	}
	
	if ((i & S0_INT) == S0_INT) // Socket0事件处理
	{
		j = Read_W5500_SOCK_1Byte(0, Sn_IR); //读取Socket0中断标志寄存器
		Write_W5500_SOCK_1Byte(0, Sn_IR, j);
		if (j & IR_CON) //在TCP模式下,Socket0成功连接
		{
			S0_State |= S_CONN; //网络连接状态0x02,端口完成连接，可以正常传输数据
		}
		if (j & IR_DISCON) //在TCP模式下Socket断开连接处理
		{
			Write_W5500_SOCK_1Byte(0, Sn_CR, CLOSE); //关闭端口,等待重新打开连接
			Socket_Init(0);							 //指定Socket(0~7)初始化,初始化端口0
			S0_State = 0;							 //网络连接状态0x00,端口连接失败
		}
		if (j & IR_SEND_OK) // Socket0数据发送完成,可以再次启动S_tx_process()函数发送数据
		{
			S0_Data |= S_TRANSMITOK; //端口发送一个数据包完成
		}
		if (j & IR_RECV) // Socket接收到数据,可以启动S_rx_process()函数
		{
			S0_Data |= S_RECEIVE; //端口接收到一个数据包
		}
		if (j & IR_TIMEOUT) // Socket连接或数据传输超时处理
		{
			Write_W5500_SOCK_1Byte(0, Sn_CR, CLOSE); // 关闭端口,等待重新打开连接
			Socket_Init(0);							 //指定Socket(0~7)初始化,初始化端口0
			S0_State = 0;							 //网络连接状态0x00,端口连接失败
		}
	}
	
	if ((i & S1_INT) == S1_INT) // Socket1事件处理
	{
		j = Read_W5500_SOCK_1Byte(1, Sn_IR); //读取Socket1中断标志寄存器
		Write_W5500_SOCK_1Byte(1, Sn_IR, j);
		if (j & IR_CON) //在TCP模式下,Socket1成功连接
		{
			S1_State |= S_CONN; //网络连接状态0x02,端口完成连接，可以正常传输数据
		}
		if (j & IR_DISCON) //在TCP模式下Socket断开连接处理
		{
			Write_W5500_SOCK_1Byte(1, Sn_CR, CLOSE); //关闭端口,等待重新打开连接
			Socket_Init_1(1);							 //指定Socket(0~7)初始化,初始化端口1
			S1_State = 0;							 //网络连接状态0x00,端口连接失败
		}
		if (j & IR_SEND_OK) // Socket1数据发送完成,可以再次启动S_tx_process()函数发送数据
		{
			S1_Data |= S_TRANSMITOK; //端口发送一个数据包完成
		}
		if (j & IR_RECV) // Socket接收到数据,可以启动S_rx_process()函数
		{
			S1_Data |= S_RECEIVE; //端口接收到一个数据包
		}
		if (j & IR_TIMEOUT) // Socket连接或数据传输超时处理
		{
			Write_W5500_SOCK_1Byte(1, Sn_CR, CLOSE); // 关闭端口,等待重新打开连接
			Socket_Init_1(1);					     //指定Socket(0~7)初始化,初始化端口1
			S1_State = 0;							 //网络连接状态0x00,端口连接失败
		}
	}
	
	// if(Read_W5500_1Byte(SIR) != 0)
	// goto IntDispose;
}

/*******************************************************************************
 * 函数名  : Ethernet_Init
 * 描述    : 以太网初始化函数
 * 输入    :
 * 输出    : 无
 * 返回值  : 无
 * 说明    : 无
 *******************************************************************************/




unsigned short Read_W5500_SOCK_nByte(SOCKET s, unsigned short reg,unsigned char *buffer,unsigned char nbyte)
{
	unsigned short i;

	GPIO_ResetBits(W5500_SCS_PORT, W5500_SCS); //置W5500的SCS为低电平

	SPI1_Send_Short(reg);								 //通过SPI1写16位寄存器地址
	SPI1_Send_Byte(FDM2 | RWB_READ | (s * 0x20 + 0x08)); //通过SPI1写控制字节,2个字节数据长度,读数据,选择端口s的寄存器
	w5500_delay(5, 10);
	i = SPI_I2S_ReceiveData(SPI1);

	for(i = 0;i<nbyte;i++)
	{
		SPI1_Send_Byte(0x00); //发送一个哑数据
		w5500_delay(5, 10);
		*(buffer+i) = SPI_I2S_ReceiveData(SPI1); //读取高位数据
	}

	w5500_delay(10, 10);
	GPIO_SetBits(W5500_SCS_PORT, W5500_SCS); //置W5500的SCS为高电平
	return i;								 //返回读取到的寄存器数据
}


unsigned char source_ip[4];
unsigned char target_ip[4];
unsigned char source_port[2];
unsigned char target_port[2];
void read_register_result(void)
{	
	Read_W5500_SOCK_nByte(0, 0x0004,source_port,2);
	w5500_delay(10, 10);
	Read_W5500_SOCK_nByte(0, 0x000C,target_ip,4);
	w5500_delay(10, 10);
	Read_W5500_SOCK_nByte(0, 0x0010,target_port,2);
	w5500_delay(10, 10);
}

void W5500_Initialization(void)
{
	W5500_Init(); //初始化W5500寄存器函数
	read_register_result();
	if (Detect_Gateway() == 0) //检查网关服务器
	{
		Socket_Init(0); //指定初始化端口0
	}
// 	else
// 		return;
	
	if (Detect_Gateway_1() == 0) //检查网关服务器
	{
		Socket_Init_1(1); //指定初始化端口1
	}
}



/* ============================================================================
 *                socket 1 专用收发 —— 与 socket 0 完全独立
 *                粘贴到 W5500.c 末尾，不影响原有任何函数
 * ============================================================================ */

/* 调试打印开关：需要看内部过程时改成 1（需工程已包含 stdio.h 或支持 printf） */
#define S1_DBG_PRINT    0

#if S1_DBG_PRINT
#include <stdio.h>
#define S1_LOG(...)     printf(__VA_ARGS__)
#else
#define S1_LOG(...)     ((void)0)
#endif

/* ---------------------------------------------------------------------------
 * socket 1 的缓冲区地址模式
 *   0 = 用 Sn_RX_WR / Sn_TX_WR 的完整值直接作为 SPI 地址（默认）
 *   1 = 用块内偏移 (ptr & (S_RX_SIZE-1))
 * 收发共用同一个值，由接收函数探测成功后自动设定
 * ------------------------------------------------------------------------- */
unsigned char g_s1_addr_mode = 0;

static unsigned short s1_buf_addr(unsigned short ptr)
{
    if (g_s1_addr_mode == 0) return ptr;
    return (unsigned short)(ptr & (S_RX_SIZE - 1));
}


/* ===========================================================================
 *  Read_SOCK_Data_Buffer_1  ——  socket 1 接收
 *
 *  与 Read_SOCK_Data_Buffer 的区别：
 *   1. Sn_RX_RD 默认原样作为 SPI 地址，不做 & (S_RX_SIZE-1) 掩码
 *      （socket 1 的缓冲区基址是 0x0800，掩码会压成 0，读到 socket 0 的空区）
 *   2. 不做跨边界分段读，避免 offset 被重算为 0
 *   3. 自动探测可用的「地址 + BSB」组合，首次成功后记住
 *   4. 只有确认读到非全 0 数据才更新指针并发 RECV，探测失败不消耗数据
 * =========================================================================== */
unsigned short Read_SOCK_Data_Buffer_1(unsigned char *dat_ptr)
{
    unsigned short rx_size;
    unsigned short rd_ptr;
    unsigned short i;
    unsigned char  j;
    unsigned char  allzero;
    static unsigned char tmp[MB_TCP_BUF_SIZE];   /* 静态，避免占用栈 */
    static int good_combo = -1;                  /* -1 = 尚未找到可用组合 */
    int combo;

    /* --- 1. 等上一条命令(SEND/RECV)执行完 --- */
    {
        unsigned long guard = 0;
        while (Read_W5500_SOCK_1Byte(1, Sn_CR) != 0)
        {
            if (++guard > 100000UL) break;
        }
    }

    /* --- 2. 读接收长度 --- */
    rx_size = Read_W5500_SOCK_2Byte(1, Sn_RX_RSR);
    if (rx_size == 0 || rx_size == 0xFFFF) return 0;
    if (rx_size > MB_TCP_BUF_SIZE) rx_size = MB_TCP_BUF_SIZE;

    rd_ptr = Read_W5500_SOCK_2Byte(1, Sn_RX_RD);

    offset_test1 = rd_ptr;      /* 沿用原工程的调试变量 */
    offset_test2 = rd_ptr;

    /* --- 3. 依次尝试多种组合，找能读出数据的那个 --- */
    for (combo = 0; combo < 6; combo++)
    {
        unsigned short addr;
        unsigned char  bsb;
        unsigned char  mode_try;

        if (good_combo >= 0 && combo != good_combo) continue;

        switch (combo)
        {
        case 0:  mode_try = 0; bsb = 7; addr = rd_ptr;                    break;
        case 1:  mode_try = 1; bsb = 7; addr = rd_ptr & (S_RX_SIZE - 1);  break;
        case 2:  mode_try = 0; bsb = 6; addr = rd_ptr;                    break;
        case 3:  mode_try = 1; bsb = 6; addr = rd_ptr & (S_RX_SIZE - 1);  break;
        case 4:  mode_try = 0; bsb = 7; addr = 0;                         break;
        default: mode_try = 1; bsb = 3; addr = 0;                         break;
        }

        /* 读一次到临时缓冲区 */
        GPIO_ResetBits(W5500_SCS_PORT, W5500_SCS);
        SPI1_Send_Short(addr);
        SPI1_Send_Byte((unsigned char)(VDM | RWB_READ | (bsb << 3)));
        w5500_delay(5, 10);
        j = SPI_I2S_ReceiveData(SPI1);              /* 丢弃第一个字节 */

        for (i = 0; i < rx_size; i++)
        {
            SPI1_Send_Byte(0x00);
            w5500_delay(5, 10);
            tmp[i] = (unsigned char)SPI_I2S_ReceiveData(SPI1);
        }

        w5500_delay(10, 10);
        GPIO_SetBits(W5500_SCS_PORT, W5500_SCS);

        /* 判断这次是否读到有效数据 */
        allzero = 1;
        for (i = 0; i < rx_size; i++)
        {
            if (tmp[i] != 0) { allzero = 0; break; }
        }

        S1_LOG("S1 try combo=%d addr=0x%04X bsb=%d n=%d data: %02X %02X %02X %02X %02X %02X %02X %02X\r\n",
               combo, addr, bsb, rx_size,
               tmp[0], tmp[1], tmp[2], tmp[3], tmp[4], tmp[5], tmp[6], tmp[7]);

        if (!allzero)
        {
            good_combo     = combo;
            g_s1_addr_mode = mode_try;              /* 让发送函数用同一模式 */
            for (i = 0; i < rx_size; i++) dat_ptr[i] = tmp[i];
            break;
        }
    }

    if (combo >= 6)
    {
        S1_LOG("S1 all combos failed, rx_size=%d\r\n", rx_size);
        return 0;                                   /* 全失败，不消耗缓冲数据 */
    }

    /* --- 4. 确认读到数据后，更新读指针并发 RECV 释放缓冲 --- */
    Write_W5500_SOCK_2Byte(1, Sn_RX_RD, (unsigned short)(rd_ptr + rx_size));
    Write_W5500_SOCK_1Byte(1, Sn_CR, RECV);

    return rx_size;
}


/* ===========================================================================
 *  Write_SOCK_Data_Buffer_1  ——  socket 1 发送
 *
 *  与 Write_SOCK_Data_Buffer 的区别：
 *   1. Sn_TX_WR 用 s1_buf_addr() 换算，与接收保持同一模式
 *   2. 不做跨边界分段写（避免地址被重算为 0）
 *   3. 发送前等上一条命令执行完
 *   4. 不处理 UDP 目的地址（socket 1 固定为 TCP 服务端）
 *   5. BSB 固定为 6（Socket 1 TX Buffer = 4*1+2）
 * =========================================================================== */
void Write_SOCK_Data_Buffer_1(unsigned char *dat_ptr, unsigned short size)
{
    unsigned short wr_ptr;
    unsigned short i;

    if (size == 0 || size > MB_TCP_BUF_SIZE) return;

    /* 等上一条命令执行完 */
    {
        unsigned long guard = 0;
        while (Read_W5500_SOCK_1Byte(1, Sn_CR) != 0)
        {
            if (++guard > 100000UL) break;
        }
    }

    wr_ptr = Read_W5500_SOCK_2Byte(1, Sn_TX_WR);

    S1_LOG("S1 send: wr_ptr=0x%04X size=%d mode=%d first=%02X\r\n",
           wr_ptr, size, g_s1_addr_mode, dat_ptr[0]);

    GPIO_ResetBits(W5500_SCS_PORT, W5500_SCS);
    SPI1_Send_Short(s1_buf_addr(wr_ptr));
    SPI1_Send_Byte((unsigned char)(VDM | RWB_WRITE | (1 * 0x20 + 0x10)));  /* BSB = 6 */

    for (i = 0; i < size; i++)
    {
        SPI1_Send_Byte(dat_ptr[i]);
    }

    w5500_delay(10, 10);
    GPIO_SetBits(W5500_SCS_PORT, W5500_SCS);

    /* 更新写指针，启动发送 */
    Write_W5500_SOCK_2Byte(1, Sn_TX_WR, (unsigned short)(wr_ptr + size));
    Write_W5500_SOCK_1Byte(1, Sn_CR, SEND);
}

/* ========================== socket 1 收发结束 ========================== */

#endif


