/********************************** (C) COPYRIGHT *******************************
 * File Name          : CH394Q_NET.c
 * Author             : WCH
 * Version            : V1.0.1
 * Date               : 2024/12/09
 * Description        : CH394Q net program body
 *******************************************************************************/
#include <CH394Q_NET.h>
#include <CH394Q.h>

#include "stm32_spi.h"
#include "Eth_Init.h"
#ifdef ETH_CHIP_CH394Q
//extern uint8_t MyBuffer[8][2048];
uint8_t socketmode[8];
/********************************************************************************
 * Function Name  : CH394Q_TCPServerSocketInit
 * Description    : TCP server socket initialization function
 * Input          : sockindex: socket number
                    mode: Set socket mode
                    sourport: Source port
 * Output         : None
 * Return         : None
 *******************************************************************************/
void CH394Q_TCPServerSocketInit(uint8_t sockindex, uint8_t mode, uint16_t sourport)
{
    CH394Q_Socket_Init(sockindex, mode, sourport);
    CH394Q_Socket_Listen(sockindex);
    socketmode[sockindex] = TCPServer;
}

/********************************************************************************
 * Function Name  : CH394Q_TCPClientSocketInit
 * Description    : TCP client socket initialization function
 * Input          : sockindex: socket number
                    mode: Set socket mode
                    sourport: Source port
                    desip: Destination IP
                    desport: Destination port
 * Output         : None
 * Return         : None
 *******************************************************************************/
void CH394Q_TCPClientSocketInit(uint8_t sockindex, uint8_t mode, uint16_t sourport, uint8_t *desip, uint16_t desport)
{
    CH394Q_Socket_Init(sockindex, mode, sourport);
    CH394Q_Socket_Connect(sockindex, desip, desport);
    socketmode[sockindex] = TCPClient;
}

/********************************************************************************
 * Function Name  : CH394Q_UDPSocketInit
 * Description    : UDP socket initialization function
 * Input          : sockindex: socket number
                    mode: Set socket mode
                    sourport: Source port
 * Output         : None
 * Return         : None
 *******************************************************************************/
void CH394Q_UDPSocketInit(uint8_t sockindex, uint8_t mode, uint16_t sourport)
{
    CH394Q_Socket_Init(sockindex, mode, sourport);
    socketmode[sockindex] = UDP;
}

/********************************************************************************
 * Function Name  : CH394Q_UDPMultiSocketInit
 * Description    : UDP multicast socket initialization function
 * Input          : sockindex: socket number
                    mode: Set socket mode
                    multiip: Multicast IP
                    multimac: Multicast MAC
                    multiport: Multicast port
 * Output         : None
 * Return         : None
 *******************************************************************************/
void CH394Q_UDPMultiSocketInit(uint8_t sockindex, uint8_t mode, uint8_t *multiip, uint8_t *multimac, uint16_t multiport)
{
    CH394Q_SetSn_DIP(sockindex, multiip);
    CH394Q_SetSn_DMAC(sockindex, multimac);
    CH394Q_SetSn_DPORT(sockindex, multiport);
    CH394Q_Socket_Init(sockindex, mode, multiport);
    socketmode[sockindex] = UDP;
}

/********************************************************************************
 * Function Name  : CH394Q_MACRAWSocketInit
 * Description    : MACRAW socket initialization function
 * Input          : sockindex: socket number
                    mode: Set socket mode
 * Output         : None
 * Return         : None
 *******************************************************************************/
void CH394Q_MACRAWSocketInit(uint8_t sockindex, uint8_t mode)
{
    CH394Q_Socket_Init(sockindex, mode, 0);
    socketmode[sockindex] = MACRAW;
}

/********************************************************************************
 * Function Name  : CH394Q_ReopenSocket
 * Description    : Reopen socket
 * Input          : sockindex: socket number
 * Output         : None
 * Return         : None
 *******************************************************************************/
void CH394Q_ReopenSocket(uint8_t sockindex)
{
    CH394Q_SetSn_INT(sockindex, 0xFF);
    CH394Q_Socket_Open(sockindex);
    if (socketmode[sockindex] == TCPServer)
    {
        CH394Q_Socket_Listen(sockindex);
    }
    if (socketmode[sockindex] == TCPClient)
    {
        CH394Q_SetSn_CTRL(sockindex, Sn_CTRL_CONNECT);
        while (CH394Q_GetSn_CTRL(sockindex));
    }
}
/********************************************************************************
 * Function Name  : CH394Q_SocketInterrupt
 * Description    : Socket interrupt function
 * Input          : sockindex: socket number
 * Output         : None
 * Return         : None
 *******************************************************************************/
//void CH394Q_SocketInterrupt(uint8_t sockindex)
//{
//    int len = 0;
////    uint16_t udp_real_len = 0;
////    uint16_t macraw_real_len = 0;
////    uint8_t udp_desip[4];
////    uint16_t udp_desport;
//    uint8_t Sn_STA_state = CH394Q_GetSn_STA(sockindex);		//获取指定套接字的状态寄存器
//    uint8_t Sn_INT_state = CH394Q_GetSn_INT(sockindex);		//获取指定套接字的中断寄存器
//    if (Sn_INT_state & Sn_INT_RECV)
//    {
//        if (CH394Q_GetSn_CTRL(sockindex) != Sn_CTRL_RECV)	//确认socket接收数据流程，读出00代表套接字执行成功，若为其他，则套接字忙
//        {
//            len = CH394Q_GetSn_RX_RS(sockindex);			//获取Sn_RX_RS，套接字接收到的数据长度
//            if (len > 0)
//            {
//                if (Sn_STA_state == SOCK_TCP_ESTABLISHED)
//                {
//                    CH394Q_SetSn_INT(sockindex, Sn_INT_RECV);		//清除接收中断
//                    CH394Q_SocketTCPRecv(sockindex, MyBuffer[sockindex], len);	//按接收数据量，将接收数据送入缓冲区
//                    CH394Q_SocketTCPSend(sockindex, MyBuffer[sockindex], len);	//将缓冲区数据，送出
//                }
//				
//				//不会使用到UDP，减少处理时间
////                else if (Sn_STA_state == SOCK_UDP)
////                {
////                    CH394Q_SetSn_INT(sockindex, Sn_INT_RECV);
////                    while (len > 0)
////                    {
////                        udp_real_len = CH394Q_Socket_UDP_Recv(sockindex, MyBuffer[sockindex], len, udp_desip, &udp_desport);
////                        CH394Q_SocketSendTo(sockindex, MyBuffer[sockindex], udp_real_len, udp_desip, udp_desport);
////                        len = len - udp_real_len - 8;
////                    }
////                }
////                else if (Sn_STA_state == SOCK_MACRAW)
////                {
////                    CH394Q_SetSn_INT(sockindex, Sn_INT_RECV);
////                    while (len > 0)
////                    {
////                        macraw_real_len = CH394Q_Socket_MACRAW_Recv(sockindex, MyBuffer[sockindex], len);
////                        CH394Q_Socket_MACRAW_Send(sockindex, MyBuffer[sockindex], macraw_real_len);
////                        len = len - macraw_real_len - 2;
////                    }
////                }
//            }
//        }
//    }
//    if (Sn_INT_state & Sn_INT_DISCONNECT)
//    {
//        if (Sn_STA_state == SOCK_CLOSE_WAIT)
//        {
//            CH394Q_Socket_Disconnect(sockindex);
//        }
//        //printf(" DISCONNECT\r\n");
//        CH394Q_SetSn_INT(sockindex, Sn_INT_DISCONNECT);
//        while (CH394Q_GetSn_STA(sockindex) != 0x00);
//        CH394Q_ReopenSocket(sockindex);
//    }
//    if (Sn_INT_state & Sn_INT_CONNECT)
//    {
//        //printf(" CONNECT\r\n");
//        CH394Q_SetSn_INT(sockindex, Sn_INT_CONNECT);
//    }
//    if (Sn_INT_state & Sn_INT_SEND_SUC)
//    {
//        CH394Q_SetSn_INT(sockindex, Sn_INT_SEND_SUC);
//    }
//    if (Sn_INT_state & Sn_INT_TIMEOUT)
//    {
//        //printf(" TIMEOUT\r\n");
//        CH394Q_SetSn_INT(sockindex, Sn_INT_TIMEOUT);
//        while (CH394Q_GetSn_STA(sockindex) != 0x00);
//        CH394Q_ReopenSocket(sockindex);
//    }
//}

/********************************************************************************
 * Function Name  : CH394Q_GlobalInterrupt
 * Description    : Global interrupt function
 * Input          : None
 * Output         : None
 * Return         : None
 *******************************************************************************/
void CH394Q_GlobalInterrupt(unsigned char *recv_buff)
{
//    uint8_t i = 0;
    uint8_t SINT_state = CH394Q_GetSINT();
    uint8_t GINT_state = CH394Q_GetGINT();
    uint8_t SINT_socket[8] = {
        SINT_state_SOCK0, SINT_state_SOCK1, SINT_state_SOCK2, SINT_state_SOCK3,
        SINT_state_SOCK4, SINT_state_SOCK5, SINT_state_SOCK6, SINT_state_SOCK7};
//    for (i = 0; i < 8; i++)
//    {
//        if (SINT_state & SINT_socket[i])
//        {
//            CH394Q_SocketInterrupt(i);
//        }
//    }
		
	//进判断socket0，减少处理时间	
	if (SINT_state & SINT_socket[0])
    {
	   My_CH394Q_SocketInterrupt(recv_buff);
       //CH394Q_SocketInterrupt(0);
    }
    if (GINT_state & GINT_IP_CONFLI)
    {
        CH394Q_SetGINT(GINT_IP_CONFLI);		//产生IP冲突，无处理，仅清除中断
    }
    if (GINT_state & GINT_UNREACH)
    {
        CH394Q_SetGINT(GINT_UNREACH);		//产生ICMP报文不可达，无处理，仅清除中断
    }	
    if (GINT_state & GINT_MP)
    {
        CH394Q_SetGINT(GINT_MP);			//产生魔法包唤醒，无处理，仅清除中断
    }
}

#endif
