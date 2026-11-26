#include "Eth_Init.h"
#include "W5500.h"
//初始化W5500和CH394Q都需要微妙以及毫秒级别的延时函数
//引入delay.c
//delay使用系统滴答计时器，进行延迟，属于阻塞型函数
#include "delay.h"

//所有IP相关，移植此处
/* CH394Q IP Information */
uint8_t CH394Q_MACAddr[6] = {0x0c, 0x29, 0xAB, 0x7C, 0x00, 0x01}; /* CH394Q MAC     */
uint8_t CH394Q_IPAddr[4] = {192, 168, 1, 15};                     /* CH394Q IP      */
uint8_t CH394Q_GWIPAddr[4] = {192, 168, 1, 1};                    /* CH394Q Gateway */
uint8_t CH394Q_IPMask[4] = {255, 255, 255, 0};                    /* CH394Q Mask    */

uint8_t CH394Q_IPAddr2[4] = {0};                /* CH394Q IP      */
uint8_t CH394Q_GWIPAddr2[4] = {192, 168, 1, 1}; /* CH394Q Gateway */
uint8_t CH394Q_IPMask2[4] = {255, 255, 255, 0}; /* CH394Q Mask    */

uint16_t CH394Q_Port = 502; /* CH394Q Port    */

unsigned char Gateway_IP[4]; //网关IP地址
unsigned char Sub_Mask[4];	 //子网掩码
unsigned char Phy_Addr[6];	 //物理地址(MAC)
unsigned char IP_Addr[4];	 //本机IP地址

/*******************************************************************************
 * 函数名  : Load_Net_Parameters
 * 描述    : 装载网络参数
 * 输入    : 无
 * 输出    : 无
 * 返回值  : 无
 * 说明    : 网关、掩码、物理地址、本机IP地址、端口号、目的IP地址、目的端口号、端口工作模式
 *******************************************************************************/
void Load_Net_Parameters(void)
{
    //按客户实际使用IP，则读出出厂地址必须为 192.168.101.x
    IP_Addr[0] = ReadPara(TCPIP1);		// 2025-04-27修改：星辰按192.168.101.1参数存盘出厂
	IP_Addr[1] = ReadPara(TCPIP2);
	IP_Addr[2] = ReadPara(TCPIP3);
	IP_Addr[3] = ReadPara(TCPIP4);

    if(IP_Addr[0]!=192 || IP_Addr[1] != 168)
    {
        ////////////////////加载本机IP地址  //IP将强制默认192.168.101.1
	    IP_Addr[0]=192;
	    IP_Addr[1]=168;
	    IP_Addr[2]=101;
	    IP_Addr[3]=1;
    }
    //网关设置
	Gateway_IP[0] = IP_Addr[0];
	Gateway_IP[1] = IP_Addr[1];
	Gateway_IP[2] = IP_Addr[2];
	Gateway_IP[3] = 244;          //不与客户IP冲突即可

	Sub_Mask[0] = 255;
	Sub_Mask[1] = 255;
	Sub_Mask[2] = 255;
	Sub_Mask[3] = 0;
	//Mac物理地址
 	Phy_Addr[0]=0x0c;
 	Phy_Addr[1]=0x29;
 	Phy_Addr[2]=0xab;
 	Phy_Addr[3]=0x7c;
 	Phy_Addr[4]=0x00;
 	Phy_Addr[5]=0x01 + CANAddr;

    //端口 ModBusTCP约定俗成为502
	S0_Port[0] = 0x01; //
	S0_Port[1] = 0xF6; //

	S1_Port[0] = 0x01; // 2026-05-16 需要新开一个SOCKET，端口号502
	S1_Port[1] = 0xF6; //
	
	S0_Mode = TCP_SERVER; //加载端口0的工作模式,TCP服务端模式
	S1_Mode = TCP_SERVER; //加载端口1的工作模式,TCP服务端模式

#ifdef ETH_CHIP_CH394Q
    CH394Q_IPAddr[0] = IP_Addr[0];
    CH394Q_IPAddr[1] = IP_Addr[1];
    CH394Q_IPAddr[2] = IP_Addr[2];
    CH394Q_IPAddr[3] = IP_Addr[3];

    CH394Q_GWIPAddr[0] = Gateway_IP[0];
    CH394Q_GWIPAddr[1] = Gateway_IP[1];
    CH394Q_GWIPAddr[2] = Gateway_IP[2];
    CH394Q_GWIPAddr[3] = Gateway_IP[3];
#endif
}


void W5500_Set_OPMODE(void)
{
	Write_W5500_1Byte(PHYCFGR,0xD8);
    Write_W5500_1Byte(PHYCFGR,0x58);
	Write_W5500_1Byte(PHYCFGR,0xD8);
    
    //Write_W5500_1Byte(PHYCFGR,0xC8);
    //Write_W5500_1Byte(PHYCFGR,0x48);
	//Write_W5500_1Byte(PHYCFGR,0xC8);
}


/*******************************************************************************
 * 函数名  : W5500_Initialization
 * 描述    : W5500初始货配置
 * 输入    : 无
 * 输出    : 无
 * 返回值  : 无
 * 说明    : 原位于W5500.c，用于初始化W5500，现做出修改，使其能够初始化CH394Q
 *******************************************************************************/


void Ethernet_Init(void)
{
    Load_Net_Parameters(); //装载网络参数
#ifdef ETH_CHIP_W5500
    spi1_init();
	W5500_Ctornl_Gpio(); // w5500控制引脚初始化

	W5500_Hardware_Reset(); //硬件复位W5500
	
	//W5500_Set_OPMODE();		//工作模式设置
    
	W5500_Initialization(); // W5500初始化配置
    
    

#endif

#ifdef ETH_CHIP_CH394Q
    delay_init(144);    //东方工程系统时钟配置为144MHz
    EthInternet_Init(); //包含了SPI初始化，GPIO配置，CH394Q配置
#endif

    ReadPara(TCPIP1) = IP_Addr[0];		// 2025-04-27修改：星辰按192.168.101.1参数存盘出厂
    ReadPara(TCPIP2) = IP_Addr[1];
	ReadPara(TCPIP3) = IP_Addr[2];
	ReadPara(TCPIP4) = IP_Addr[3];
    return;
}



/*******************************************************************************
 * 函数名  : W5500_Handle
 * 描述    : 以太网收发数据处理函数(main 主循环函数里面)
 * 输入    :
 * 输出    : 无
 * 返回值  : 无
 * 说明    : 无
 *******************************************************************************/
unsigned char w5500_temp = 0;
void W5500_Handle(void)
{
#ifdef ETH_CHIP_W5500
	
	if (( (w5500_temp = Read_W5500_1Byte(PHYCFGR)) & LINK) != 0x01 /*&& S0_State == 0x03*/) //网线拔插判断以及处理动作
	{
		{
			if (S0_State == 0x03) 
			{
				Write_W5500_SOCK_1Byte(0, Sn_CR, CLOSE); //关闭端口,等待重新打开连接
				// Write_W5500_nByte(SHAR, Phy_Addr, 6);       //重新配置子网掩码
				Socket_Init(0);							 //指定Socket(0~7)初始化,初始化端口0
				S0_State = 0;							 //网络连接状态0x00,端口连接失败
			}
			
			if(S1_State == 0x03)
			{
				Write_W5500_SOCK_1Byte(1, Sn_CR, CLOSE); //关闭端口,等待重新打开连接
				// Write_W5500_nByte(SHAR, Phy_Addr, 6);       //重新配置子网掩码
				Socket_Init_1(1);						 //指定Socket(0~7)初始化,初始化端口1
				S1_State = 0;							 //网络连接状态0x00,端口连接失败
			}
		}

        //W5500_Initialization(); // W5500初始化配置

        w5500_delay(850, 10000);
		//监测到网口拔插，直接重走以太网初始化流程,修改无效
		//Ethernet_Init();
	}
    else
    {
         W5500_Socket_Set();
        if (Read_W5500_1Byte(SIR) != 0)
        {
            W5500_Interrupt_Process(); // W5500将原来的中断改成了轮询，判断w5500的寄存器值来确定状态  
        }
    }
       
	if ((S0_Data & S_RECEIVE) == S_RECEIVE) //如果Socket0接收到数据
	{
		S0_Data &= ~S_RECEIVE;
	
		Ethernet_RecvData_Analysis();
	}
    
	if ((S1_Data & S_RECEIVE) == S_RECEIVE) //如果Socket1接收到数据
	{
		S1_Data &= ~S_RECEIVE;

		Ethernet_RecvData_Analysis_1();
	}	
#endif

#ifdef ETH_CHIP_CH394Q
    CH394Q_Handle(TcpModbusRcv);  
#endif

} 



