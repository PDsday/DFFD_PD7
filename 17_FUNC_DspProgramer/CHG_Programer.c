
#include "stm32f4xx_conf.h"
#include "CL2351.h"
#include "IO.h"

#define CANRX_FIFO_NUM  64
u32 Updata_Chg_Boot_Cnt[5] = {0};
u16	CANAddr_Now = 0; 
extern u8 displayBuff[6];
extern u8 hexCode[];
extern u8 selectBuf[6];
extern void DSP_Programer(void);

/*******************************************************************************
* 函数名 : USART_RCC_Configuration
* 描  述 : 配置USART的系统时钟
* 输  入 : 无
* 输  出 : 无
* 返  回 : 无
*******************************************************************************/
void USART_RCC_ConfigurationCHGProgram(void)
{
    /* 允许GPIOA的时钟 */
    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOA, ENABLE);
	
    /* 允许GPIOB的时钟 */
    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOB, ENABLE);
	
    /* 允许USART1的时钟 */
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_USART1, ENABLE);

    /* 允许USART3的时钟 */
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_USART3, ENABLE);
}

/*******************************************************************************
* 函数名 : USART_NVIC_Configuration
* 描  述 : 配置USART中断向量表基地址
* 输  入 : 无
* 输  出 : 无
* 返  回 : 无
*******************************************************************************/
void USART_NVIC_ConfigurationCHGProgram(void)
{
    NVIC_InitTypeDef NVIC_InitStructure;

    /* Configure the NVIC Preemption Priority Bits */  
    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_0);
  
    /* 允许USART3中断 */
    NVIC_InitStructure.NVIC_IRQChannel = USART3_IRQn;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = 1;
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&NVIC_InitStructure);
}

/*******************************************************************************
* 函数名 : USART_GPIO_Configuration
* 描  述 : 配置USART_GPIO端口
* 输  入 : 无
* 输  出 : 无
* 返  回 : 无
*******************************************************************************/
void USART_GPIO_ConfigurationCHGProgram(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;
	
	/*AF功能的映*/
    GPIO_PinAFConfig(GPIOA,GPIO_PinSource10, GPIO_AF_USART1);
    GPIO_PinAFConfig(GPIOA,GPIO_PinSource9, GPIO_AF_USART1);
    GPIO_PinAFConfig(GPIOB, GPIO_PinSource10, GPIO_AF_USART3);
    GPIO_PinAFConfig(GPIOB, GPIO_PinSource11, GPIO_AF_USART3);
		
    /* Configure USART1 Rx (PA.10) as input floating */
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_10;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF;
    GPIO_Init(GPIOA, &GPIO_InitStructure);
    
	/* Configure USART1 Tx (PA.09) as alternate function push-pull */
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_9;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF;
    GPIO_Init(GPIOA, &GPIO_InitStructure);
	
	/* Configure USART3 Rx (PB.11) as input floating */
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_11;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF;
    GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
    GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP;
    GPIO_Init(GPIOB, &GPIO_InitStructure);

    /* Configure USART3 Tx (PB.10) as alternate function push-pull */
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_10;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF;
    GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
    GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_NOPULL;
    GPIO_Init(GPIOB, &GPIO_InitStructure);
}

/*******************************************************************************
* 函数名 : USART_Configuration
* 描  述 : 配置USART
* 输  入 : 无
* 输  出 : 无
* 返  回 : 无
*******************************************************************************/

void USART_ConfigurationARMProgram(void)
{
    USART_InitTypeDef USART_InitStructure;
    
    /* 配置USART_RCC */
    USART_RCC_ConfigurationCHGProgram();
    
    /* 配置USART_NVTC */
    USART_NVIC_ConfigurationCHGProgram();
    
    /* 配置USART_GPIOs */
    USART_GPIO_ConfigurationCHGProgram();

    USART_InitStructure.USART_BaudRate = 115200;
    USART_InitStructure.USART_WordLength = USART_WordLength_9b;	
    USART_InitStructure.USART_StopBits = USART_StopBits_1;
    USART_InitStructure.USART_Parity = USART_Parity_Even;
    USART_InitStructure.USART_Mode = USART_Mode_Rx | USART_Mode_Tx;
    USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
    
    /* 配置USART1 */
    USART_Init(USART1, &USART_InitStructure);
    
    /* 配置UART3 */
    USART_Init(USART3, &USART_InitStructure);

    /* 允许 USART1 */
    USART_Cmd(USART1, ENABLE);
	
    /* 允许 UART3 */
    USART_Cmd(USART3, ENABLE);
}

/*******************************************************************************
* 函数名 : CHG_Programer
* 描  述 : 建立DSP串口编程透明传输通道
* 输  入 : 无
* 输  出 : 无
* 返  回 : 无
*******************************************************************************/
void CHG_Programer(void)
{
    u32 CHGCnt = 0;

    u8 CANRxFIFO[CANRX_FIFO_NUM];
    u8 *pRead = CANRxFIFO;
    u8 *pWrite = CANRxFIFO;

    u8 Rx2FIFO[CANRX_FIFO_NUM];
    u8 *pRead2 = Rx2FIFO;
    u8 *pWrite2 = Rx2FIFO;

    /* 配置USART */
    USART_ConfigurationARMProgram();

	RESET_CHG;	//WKO2=,CDO2=
		
    while (CHGCnt < 800000)  		 // 100000约4.8ms；200000约9.6ms；800000约40ms
    {
        CHGCnt++;
    }
    CHGCnt = 0;
	
	SET_CHG;	//WKO2=,CDO2=
	
	displayBuff[4] = hexCode[29];    // P
    displayBuff[3] = hexCode[23];    // r
    displayBuff[2] = hexCode[12];    // C
    displayBuff[1] = hexCode[20];    // -
    displayBuff[0] = hexCode[12];    // C
    displayBuff[5] = 0x98;    		 // 红灯亮 黄灯亮 绿灯亮
      
    while (1)
    {
		{   //显示：PrC
            static u8 k,j;
            static u8 step;
            static u16 data;

            switch (step)
            {
            case 0:
                CLEAR_SRCLK;
                data & 0x8000 ? SET_SER : CLEAR_SER;
                data <<= 1;
                step++;
                break;
            case 1:
                SET_SRCLK;    // 在SCK的上升沿将数据储存到存储器里
                step = 0;
                k++;
                break;
            }

            if (k == 16)
            {
                k = 0;
                data = ((u16)displayBuff[j] << 8) + selectBuf[j];//段码 +　位码
                if (++j == 6)		// DISPLAY_LEN = 6
                {
                    j = 0;
                }
                SET_RCLK;       // 在RCK的上升沿将数据储存到锁存器里
            }
            else
            {
                CLEAR_RCLK;
            }
        }
		
        if(USART_GetFlagStatus(USART1, USART_FLAG_RXNE) != RESET) 	// 接收星辰232刷机上位机下发的数据
        {
			Updata_Chg_Boot_Cnt[0] ++;
            *pWrite = USART_ReceiveData(USART1);   					// 写入FIFO
            if (pWrite == (&CANRxFIFO[CANRX_FIFO_NUM-1]))
            {
                pWrite = CANRxFIFO;
            }
            else
            {
                pWrite++;
            }
            if (pWrite == pRead)
            {
                if (pRead == (&CANRxFIFO[CANRX_FIFO_NUM-1]))
                {
                    pRead = CANRxFIFO;
                }
                else
                {
                    pRead++;
                }
            }      
        }

        if (pRead != pWrite)    // 从FIFO中读出数据发送给DSP
        {
            if (USART_GetFlagStatus(USART3, USART_FLAG_TXE) != RESET) // 检测到发送为空
            {
				Updata_Chg_Boot_Cnt[1] ++;
                USART_SendData(USART3, *pRead);
                if (pRead == (&CANRxFIFO[CANRX_FIFO_NUM-1]))
                {
                    pRead = CANRxFIFO;
                }
                else
                {
                    pRead++;
                }
            }
        }

        if(USART_GetFlagStatus(USART3, USART_FLAG_RXNE) != RESET) // 查询串口3接收标志
        {
			Updata_Chg_Boot_Cnt[2] ++;
            /* 接收USART3的数据 */
            //RxBuffer1 = USART_ReceiveData(USART3); 
            *pWrite2 = USART_ReceiveData(USART3); // 写入FIFO2
            if (pWrite2 == (&Rx2FIFO[CANRX_FIFO_NUM-1]))
            {
                pWrite2 = Rx2FIFO;
            }
            else
            {
                pWrite2++;
            }
            if (pWrite2 == pRead2)
            {
                if (pRead2 == (&Rx2FIFO[CANRX_FIFO_NUM-1]))
                {
                    pRead2 = Rx2FIFO;
                }
                else
                {
                    pRead2++;
                }
            }
        }

        if (pRead2 != pWrite2)
        {
			if (USART_GetFlagStatus(USART1, USART_FLAG_TXE) != RESET) // 检测到发送为空
			{
				Updata_Chg_Boot_Cnt[3] ++;
				USART_SendData(USART1, *pRead2);   // 从FIFO2中读出数据用串口1发送
				if (pRead2 == (&Rx2FIFO[CANRX_FIFO_NUM-1]))
				{
					pRead2 = Rx2FIFO;
				}
				else
				{
					pRead2++;
				}
			}
        }
    }	
}

/*******************************************************************************
* 函数名 : Programer
* 描  述 : 选择DSP或充电器透传刷机
* 输  入 : 无
* 输  出 : 无
* 返  回 : 无
*******************************************************************************/
void Programer(void)
{
	{
		u16 i;
		u16 CANAddr_Old = 0;
		u16 Read_CANAddr_Times = 0;
		u32 InData = 0;
		u32 OutData = 0;
		u8 ID20_Temp = 0;
		u8 ID21_Temp = 0;
		u8 ID22_Temp = 0;
		u8 ID23_Temp = 0;

		while (Read_CANAddr_Times < 100)	
		{
			CLEAR_IO_IN_ST; 					// 输入锁存
			CLEAR_IO_OUT_ST; 					// 输出锁存置低
			
			SET_IO_IN_ST; 						// 输入保持
			CLEAR_IO_CLK; 						// IO时钟输出置低
			
			OutData = 0; 						// OD9对应WKO2，若设置为0xFFFFFFFF则无法拉低PRG_ARM2，无法刷机 

			for (i = 0; i < 24; i++)
			{				
				if (i <= 15) 					// 可省略
				{
					if (OutData & (1 << (i & 0x000f)))
					{
						SET_IO_TX; 				// 输出1
					}
					else
					{
						CLEAR_IO_TX; 			// 输出0
					}
				}
		
				InData <<= 1;
				InData |= (READ_IO_RX & 1);

				CLEAR_IO_CLK; 					// IO时钟输出置低
				SET_IO_CLK;   					// IO时钟输出置高
				
				if (i == 15)					// 有M片74HC595则：Y=M*8-1=2*8-1=15
				{
					SET_IO_OUT_ST; 				// 输出锁存置高，锁存
					CLEAR_IO_OUT_ST; 			// 输出锁存置低
				}
			}
			
			CLEAR_IO_OUT_EN; 					// 输出使能置低，允许输出

			ID20_Temp = (InData & (1<<20)) && 1;
			ID21_Temp = (InData & (1<<21)) && 1;
			ID22_Temp = (InData & (1<<22)) && 1;
			ID23_Temp = (InData & (1<<23)) && 1;

			CANAddr_Now = ID20_Temp * 8 + ID21_Temp * 4 + ID22_Temp * 2 + ID23_Temp * 1;
			
			if (CANAddr_Now == CANAddr_Old)
			{
				Read_CANAddr_Times ++;
			}
			else if (Read_CANAddr_Times > 0)
			{
				Read_CANAddr_Times = 0;
			}
			CANAddr_Old = CANAddr_Now;
		}
		
		if (CANAddr_Now !=0x0C)
		{
			DSP_Programer(); //232刷机线拨到D端，同时拨码开关是非“C”地址，再上电，则进入原DSP透传刷机模式
		}
		else
		{
			CHG_Programer(); //232刷机线拨到D端，同时拨码开关拨到“C”地址，再上电，才能进入充电器透传刷机模式
		}
	}
}
