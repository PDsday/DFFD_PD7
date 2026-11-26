#include <CH394Q.h>
#include <CH394Q_NET.h>
#include <CH394Q_SPI.h>

#include "stm32f4xx.h"
#include "stm32f4xx_gpio.h"
#include "stm32f4xx_rcc.h"
#include "delay.h"
#include "stm32_spi.h"
#include "ModBusTcp.h"

#ifdef ETH_CHIP_CH394Q

#define QueryCH394QInterrupt() GPIO_ReadInputDataBit(GPIOG, GPIO_Pin_13)

uint8_t TX_BUFF[8] = {2, 2, 2, 2, 2, 2, 2, 2}; /* Send buffer size    */
uint8_t RX_BUFF[8] = {2, 2, 2, 2, 2, 2, 2, 2}; /* Receive buffer size */

extern uint8_t CH394Q_MACAddr[6];  /* CH394Q MAC     */
extern uint8_t CH394Q_IPAddr[4];   /* CH394Q IP      */
extern uint8_t CH394Q_GWIPAddr[4]; /* CH394Q Gateway */
extern uint8_t CH394Q_IPMask[4];   /* CH394Q Mask    */

extern uint8_t CH394Q_IPAddr2[4];   /* CH394Q IP      */
extern uint8_t CH394Q_GWIPAddr2[4]; /* CH394Q Gateway */
extern uint8_t CH394Q_IPMask2[4];   /* CH394Q Mask    */

extern uint16_t CH394Q_Port; /* CH394Q Port    */

// CH394Q自检
/* Destination IP information */
uint8_t DesIP[4] = {192, 168, 1, 100}; /* Destination IP */
uint16_t DesPort = 1000;               /* Destination port */
/* Multicast IP information */
uint8_t MultiMAC[6] = {0x01, 0x00, 0x5e, 0x01, 0x01, 0x12}; /* Multicast MAC  */
uint8_t MultiIP[4] = {224, 1, 1, 18};                       /* Multicast IP   */
uint16_t MultiPort = 3000;

void EthInternet_Init()
{
    CH394Q_GPIO_Init();
    CH394Q_SPIPort_Init(); // SPI pin initialization

    CH394Q_ResetHW(); // CH394Q hardware reset
    CH394Q_GetCHIPV();

    // CH394Q_ResetSW();
    //CH394Q_PHY_Check();                                                             // PHY Connection Check
    CH394Q_InfParam(CH394Q_IPAddr, CH394Q_IPMask, CH394Q_GWIPAddr, CH394Q_MACAddr); // Set CH394Q network parameters
    CH394Q_SocketBuf_Init(TX_BUFF, RX_BUFF);                                        // Initialize buffer size
    CH394Q_SetGINTE(0XC0);                                                          // Enable global interrupt
    CH394Q_SetSINTE(0XFF);                                                          // Enable socket interrupt
    CH394Q_TCPServerSocketInit(0, Sn_MODE_TCP, CH394Q_Port);
}

unsigned char CH394Q_S0_STA = 0;
unsigned char CH394Q_PHY = 0;
void S0_STA_Check()
{
    // 时刻观测S0套接字状态
    CH394Q_S0_STA = CH394Q_GetSn_STA(0);
    CH394Q_PHY = CH394Q_GetPHYStatus();
    if (CH394Q_S0_STA == 0x13)
    {
        // 处于套接字打开状态，却未能监听，执行监听动作
        CH394Q_Socket_Listen(0);
    }
}

void CH394Q_Handle(unsigned char *Recv_buff)
{

    {
        S0_STA_Check();
        delay_ms(20);
    }
    if (QueryCH394QInterrupt() == 0)
    {
        CH394Q_GlobalInterrupt(Recv_buff);
    }
    else
    {

        if ((CH394Q_GetPHYStatus() & 0x01) == 0)
        {
            // 检测到物理链路断练重置socket0
            CH394Q_Socket_Close(0); // 关闭套接字0
            // CH394Q_ResetSW();
            delay_ms(10);
            CH394Q_TCPServerSocketInit(0, Sn_MODE_TCP, CH394Q_Port); // 重启
        }
    }
}

// unsigned char W5500_RECV_Buffer[256]; // 来自W5500.c 接收数据缓冲区
// unsigned char W5500_SEND_Buffer[256];

unsigned short CH394Q_Recv_Lenth = 0; // 来自W5500.c 接收的数据长度

void My_CH394Q_SocketInterrupt(unsigned char *recv_buff)
{
    uint8_t Sn_STA_state = CH394Q_GetSn_STA(0); // 获取指定套接字的状态寄存器
    uint8_t Sn_INT_state = CH394Q_GetSn_INT(0); // 获取指定套接字的中断寄存器
    if (Sn_INT_state & Sn_INT_RECV)
    {
        if (CH394Q_GetSn_CTRL(0) != Sn_CTRL_RECV) // 确认socket接收数据流程，读出00代表套接字执行成功，若为其他，则套接字忙
        {

            CH394Q_Recv_Lenth = CH394Q_GetSn_RX_RS(0); // 获取Sn_RX_RS，套接字接收到的数据长度
            if (CH394Q_Recv_Lenth > 0)
            {
                //if (Sn_STA_state == SOCK_TCP_ESTABLISHED)
                {
                    CH394Q_SetSn_INT(0, Sn_INT_RECV);                      // 清除接收中断
                    CH394Q_SocketTCPRecv(0, recv_buff, CH394Q_Recv_Lenth);	//按接收数据量，将接收数据送入缓冲区
					Ethernet_RecvData_Analysis();
                }
            }
        }
    }
    if (Sn_INT_state & Sn_INT_DISCONNECT)
    {
        // 接收到对方的FIN解除连接握手，STA会同步变为 0x10
        Sn_INT_state = CH394Q_GetSn_INT(0);

        if (Sn_STA_state == SOCK_CLOSE_WAIT)
        {
            CH394Q_Socket_Disconnect(0); // 向CTRL寄存器写DiSConnect，向对方回复一个FIN包
        }

        // 对该未知写1，以清除对方FIN/ACK产生的的中断
        CH394Q_SetSn_INT(0, Sn_INT_DISCONNECT);
        while (CH394Q_GetSn_STA(0) != 0x00)
            ;
        // 确认当前芯片已经处于Socket关闭状态，再执行socket重连
        CH394Q_ReopenSocket(0);
    }
    if (Sn_INT_state & Sn_INT_CONNECT)
    {
        // printf(" CONNECT\r\n");
        CH394Q_SetSn_INT(0, Sn_INT_CONNECT);
    }
    if (Sn_INT_state & Sn_INT_SEND_SUC)
    {
        CH394Q_SetSn_INT(0, Sn_INT_SEND_SUC);
    }
    if (Sn_INT_state & Sn_INT_TIMEOUT)
    {
        // printf(" TIMEOUT\r\n");
        CH394Q_SetSn_INT(0, Sn_INT_TIMEOUT);
        while (CH394Q_GetSn_STA(0) != 0x00)
            ;
        CH394Q_ReopenSocket(0);
    }
}

void Write_SOCK_Data_Buffer(unsigned char s, unsigned char *dat_ptr, unsigned short size)
{
    if (CH394Q_GetSn_STA(s) == 0x17)
    {
        CH394Q_SocketTCPSend(s, dat_ptr, size); // 将缓冲区数据，送出
    }
}
#endif
