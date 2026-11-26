#include "ExternPrototype.h"
#include "UserMainTask.h"
#include "CL2351.h"

#define DISPLAY_LEN (sizeof(displayBuff) / sizeof(displayBuff[0]))

u16 DisplayMenu = 0;
u16 SysErrState = 0;
u16 ErrCode = 0;

//				   0	 1	   2	 3	   L	 4个led		故障码L3210
u8 selectBuf[6] = {0xef, 0xf7, 0xfb, 0xfd, 0xfe, 0xdf};
u8 displayBuff[6] = {0, 0, 0, 0, 0, 0};

extern u8 Init_flag3;
extern u8 Init_flag;
extern u8 InUartErrFlag; // 与DSP通讯失败标志：1失败
extern u64 ServerFault;
extern u16 FlashValifyErr;
extern u16 CANAddr_Real;
extern u8 InUart2ErrFlag;
extern bool Arm_Dsp_CommErr_Handle_Flag;	   			// 2.5秒后才允许打包参数给DSP

// selectBuf为位选数据，低电平选中
// selectBuf[0]为最右边的数码管，即g4=0，其他=1，就选择了g4数码管；其他以此类推
// selectBuf[5]为3个led指示灯，即g5=0，其他=1，就选择了g5指示灯
// displayBuff为段选数据，高电平选中

/*
   位：		  bit7	  bit6	  bit5	  bit4	  bit3	  bit2	  bit1	  bit0
   数码管：    dp      	g		f	   e	   d	   c	   b	   a
   LED：      						   黄	   红	   绿
       a
      --
    f|g |b
     |--|
    e|  |c
      -- .dp
      d
*/

u8 hexCode[] = // 段码表
    {
        0x3F, // 0		0
        0x06, // 1		1
        0x5B, // 2		2
        0x4F, // 3		3
        0x66, // 4		4
        0x6D, // 5		5
        0x7D, // 6		6
        0x07, // 7		7
        0x7F, // 8		8
        0x6F, // 9		9
        0x77, // A		10
        0x7C, // b		11
        0x39, // C		12
        0x5E, // d		13
        0x79, // E		14
        0x71, // F		15
        0x00, // 熄灭	16
        0x38, // L		17
        0x76, // H		18
        0x39, // C		19
        0x40, // -		20
        0x31, // T		21
        0x79, // E		22
        0x50, // r		23
        0x5E, // d		24
        0x54, // n		25
        0x04, // i		26
        0x78, // t		27
        0x80, // .		28
        0x73, // P		29
        0xF6, // H.		30
        0x9C, // u.		31
        0xFF, // 8.		32
		0x74, // h		33
		0x6E, // y		34
		0x31, // R		35
		0x3E, // U		36
		0x37, // N		37
		0xD0, // r.		38
};

void CL2351_GPIO_Configuration(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;

    /* 配置SPI3引脚：SCK (PB.3)、MISO (PB.4)和MOSI (PB.5) */
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_3 | GPIO_Pin_4 | GPIO_Pin_5;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_OUT;
    GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
    GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_NOPULL;
    GPIO_Init(GPIOB, &GPIO_InitStructure);

    /* 配置PG.15 */
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_15;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_OUT;
    GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
    GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_NOPULL;
    GPIO_Init(GPIOG, &GPIO_InitStructure);
}

/*******************************************************************************
 * 函数名 : Display_Precess
 * 描  述 : 3位数码管显示处理函数
 * 输  入 : 无
 * 输  出 : 无
 * 返  回 : 无
 *******************************************************************************/
void Display_Precess(void)
{
    // if (CANAddr == 0)								// 0地址上电，星辰协议
    {
		/*
		displayBuff[4] = hexCode[1];     				// i
		displayBuff[3] = hexCode[24];    				// d
		displayBuff[2] = hexCode[CANAddr_Real];  		// 显示实时拨码地址
		displayBuff[5] = 0xFF;							// LED全亮
		*/
		
        if (ReadPara(PARAVALIFYERR) != 0)				// ARM与读SD卡参数校验错误
        {
            displayBuff[4] = hexCode[22]; 				// 数码管显示Err
            displayBuff[3] = hexCode[23];
            displayBuff[2] = hexCode[23];
			displayBuff[5] = 0x08;						// 红灯亮
            return;
        }

      //if (InUartErrFlag == 1)  						// ARM与DSP通讯异常
		if ((InUartErrFlag == 1) && Arm_Dsp_CommErr_Handle_Flag) // ARM与DSP通讯异常	
        {
            displayBuff[4] = hexCode[22]; 				// 数码管显示Er.d
            displayBuff[3] = hexCode[38];			 
            displayBuff[2] = hexCode[13];	
			displayBuff[5] = 0x08;						// 红灯亮
            return;
        }
		
        if (InUart2ErrFlag) 							// ARM与CHG通讯异常
        {
            displayBuff[4] = hexCode[22]; 				// 数码管显示Er.C
            displayBuff[3] = hexCode[38];			 	
            displayBuff[2] = hexCode[12];		
			displayBuff[5] = 0x08;						// 红灯亮
            return;
        }

        if (ReadPara(PW_ON_DISP) == 4) 					// 数码管全灭、LED全灭
        {
            displayBuff[2] = hexCode[16];
            displayBuff[3] = hexCode[16];
            displayBuff[4] = hexCode[16];
            displayBuff[5] = 0x00;
        }
        else if (ReadPara(PW_ON_DISP) == 8) 			// 数码管全亮、LED全亮
        {
           
            displayBuff[2] = hexCode[32];
            displayBuff[3] = hexCode[32];
            displayBuff[4] = hexCode[32];
            displayBuff[5] = 0xFF;
        }
        else
        {
			displayBuff[5] |= 0x04;										//绿灯亮
			
			if ((ReadPara(DEFECT_CODE)  	 != 0) ||					//DSP低16位故障
			    (ReadPara(DEFECT_CODET) 	 != 0) ||					//DSP高16位故障
			    (ReadPara(DEFECT_CODEH) 	 != 0) ||					//ARM低16故位障
			    (ReadPara(DEFECT_CODEM) 	 != 0) ||					//ARM高16位故障
			    (ReadPara(CHARG_DEFECT_CODE) != 0))						//CHG低16位故障
			{
				Display_Driver_Machine_Error();							//有任何故障产生，则显示十进制故障码
				displayBuff[5] |= 0x08;									//红灯亮
				if ((ReadPara(SYS_ST_CODE) & 0x0004) == 0x0004)	
				{
					displayBuff[5] |= 0x10;								//黄灯亮
				}
				else
				{
					displayBuff[5] &= 0xEF;								//黄灯灭
				}
			}
			else														//无任何故障产生，则显示状态
			{
				displayBuff[5] &= 0xF7;									//红灯灭
				
				if ((ReadPara(SYS_ST_CODE) & 0x0001) == 0x0000)			//驱动器状态为：半控整流未完成
				{
				    displayBuff[4] = hexCode[12]; 						//数码管显示Chg
					displayBuff[3] = hexCode[33];			 			
					displayBuff[2] = hexCode[9];	
					displayBuff[5] &= 0xEF;								//黄灯灭		 			
				}
				else if ((ReadPara(SYS_ST_CODE) & 0x0007) == 0x0003)	//驱动器状态为：半控整流已完成+就绪+非使能
				{
				    displayBuff[4] = hexCode[23]; 						//数码管显示rdy
					displayBuff[3] = hexCode[13];			 			
					displayBuff[2] = hexCode[34];			 			
					displayBuff[5] &= 0xEF;								//黄灯灭
				}
				else if ((ReadPara(SYS_ST_CODE) & 0x0007) == 0x0007)	//驱动器状态为：半控整流已完成+就绪+使能
				{
				    displayBuff[4] = hexCode[23]; 						//数码管显示rUN
					displayBuff[3] = hexCode[36];			 			
					displayBuff[2] = hexCode[37];	
					displayBuff[5] |= 0x10;								//黄灯亮					
				}
			}
        }
    }
}

/*******************************************************************************
 * 函数名 : Up_CL2351_Disp
 * 描  述 : 数码管显示
 * 输  入 : 无
 * 输  出 : 无
 * 返  回 : 无
 *******************************************************************************/
void Up_CL2351_Disp(void)
{

    static u8 i, j;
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
        SET_SRCLK; // 在SCK的上升沿将数据储存到存储器里
        step = 0;
        i++;
        break;
    }

    if (i == 16)
    {
        i = 0;
        data = ((u16)displayBuff[j] << 8) + selectBuf[j]; // 段码 +　位码
        if (++j == DISPLAY_LEN)                           // DISPLAY_LEN = 6
        {
            j = 0;
        }
        SET_RCLK; // 在RCK的上升沿将数据储存到锁存器里
    }
    else
    {
        CLEAR_RCLK;
    }
}



//PWX??*2024-7-19??********************************
                                //    Bit0            Bit1        Bit2           Bit3          
static u16 DSP_L_ERROR_Code[16] = {   0x100,         0x050,       0x090,        0x825,                            
                                //    Bit4            Bit5         Bit6          Bit7  
                                      0x826,         0x827,       0x140,        0x450, 
                                //    Bit8            Bit9         Bit10         Bit11  
                                      0x110,         0x021,       0x020,        0x731,
                                //    Bit12           Bit13        Bit14         Bit15
                                      0x711,         0x000,       0x430,        0x000};

                                //    Bit0            Bit1        Bit2           Bit3                     
static u16 DSP_T_ERROR_Code[16] = {  0x818,          0x000,       0x200,        0x671,
                                //    Bit4            Bit5         Bit6          Bit7 
                                     0x672,          0x816,       0x130,        0x190, 
                                //    Bit8            Bit9         Bit10         Bit11    
                                     0x741,          0x742,       0x000,        0x420,  
                                //    Bit12            Bit13       Bit14         Bit15     
                                     0x451,          0x452,       0x000,        0x000};
 
                                 //    Bit0           Bit1        Bit2           Bit3           
static u16 ARM_H_ERROR_Code[16] = {    0x000,        0x16b,       0x820,         0x821, 
                                 //    Bit4           Bit5        Bit6           Bit7
                                       0x000,        0x822,       0x823,         0x000, 
                                 //    Bit8         Bit9           Bit10         Bit11     
                                       0x817,        0x000,       0x000,         0x810, 
                                 //    Bit12         Bit13        Bit14          Bit15          
                                       0x801,        0x802,       0x000,         0x000};

                                 //    Bit0           Bit1        Bit2           Bit3     
static u16 ARM_M_ERROR_Code[16] = {    0x819,         0x824,      0x210,         0x000, 
                                 //    Bit4           Bit5        Bit6           Bit7
                                       0x000,         0x000,      0x000,         0x000, 
                                 //     Bit8          Bit9         Bit10          Bit11   
                                       0x000,         0x000,      0x000,         0x000,  
                                 //     Bit12         Bit13       Bit14          Bit15  
                                       0x000,         0x000,      0x000,         0x000};

                                 //    Bit0           Bit1        Bit2           Bit3  
static u16 CHA_C_ERROR_Code[16] = {    0x000,         0x701,      0x703,         0x704,  
                                 //    Bit4           Bit5        Bit6           Bit7
                                       0x709,         0x815,      0x813,         0x812, 
                                 //    Bit8           Bit9        Bit10          Bit11
                                       0x000,         0x000,      0x814,         0x706,
                                 //    Bit12          Bit13       Bit14          Bit15      
                                       0x681,         0x682,      0x683,         0x684};
// PWX新增*2024-6-26*********************
#define List_MaxLenth 51
static u16 DisplayCode_List[List_MaxLenth] = {0}; // 轮询的待显示的Code码
static u8 DisplayCode_Num = 0;                                                                             // 当前已有的Code数量
static u8 DisplayCode_Sort = 0;

// 当前显示的Code序号

void Add_DisplayCode(u16 Code)
{
    u8 i = 0, j=0;
    if (DisplayCode_Num < List_MaxLenth)
    {
        for (i = 0; i < List_MaxLenth; i++)
        {

			if(DisplayCode_List[i] < Code)		
			{
				if(DisplayCode_List[i] == 0)
				{
					DisplayCode_List[i] = Code;
					DisplayCode_Num++;
					return;
				}
			}
			else if(DisplayCode_List[i] == Code)	// 确认是否已经插入过此故障码，避免重复插入
			{
				return;
			}
			else
			{
				for(j = List_MaxLenth - 1;j > i;j--)
				{
					DisplayCode_List[j] = DisplayCode_List[j - 1];
				}
				
				DisplayCode_List[i] = Code;
				DisplayCode_Num++;
				return;
			}
        }
	}

}

void Delet_DisplayCode(u16 Code)
{
    u8 i = 0, j = 0;
    for (i = 0; i < List_MaxLenth; i++)
    {
        if (DisplayCode_List[i] == Code)
        {
            DisplayCode_List[i] = 0;
            DisplayCode_Num--;
			
			for(j = i;j<List_MaxLenth -1;j++)
			{
				 DisplayCode_List[j] = DisplayCode_List[j+1];
			}
			
			DisplayCode_List[List_MaxLenth-1] = 0x00;	//末尾补0
            return;
        }
    }

}

u8 Display_Status_Code()
{
    u8 Parent_Code_H = 0; // 主码高位
    u8 Parent_Code_L = 0; // 主码低位
    u8 Child_Code = 0;    // 子码

    static u8 Delay_Show = 0;

    if (Delay_Show == 3) // 2s切换一个显示的错误码
    {
        if (DisplayCode_List[++DisplayCode_Sort] == 0) // 下一个要显示的码是0码？
        {
            // 查询到另一个非0Code码，且不超出数组大小
            // 超出则退出
            while (((DisplayCode_Sort < List_MaxLenth) && (DisplayCode_List[DisplayCode_Sort] == 0)))  //往前查询是否存在可现实的非0码
            {
                DisplayCode_Sort++;
            }
        }
        //Delay_Show = 0;
    }
    if (DisplayCode_Sort >= List_MaxLenth)
    {
        DisplayCode_Sort = 0;
    }

    if(Delay_Show < 3)     //显示约2S
    {
        Parent_Code_H = (DisplayCode_List[DisplayCode_Sort] >> 8) & 0x0F;
        Parent_Code_L = (DisplayCode_List[DisplayCode_Sort] >> 4) & 0x0F;
        Child_Code = DisplayCode_List[DisplayCode_Sort] & 0x0F;

        displayBuff[4] = hexCode[Parent_Code_H];
        displayBuff[3] = hexCode[Parent_Code_L] | 0x80;
        displayBuff[2] = hexCode[Child_Code];
    }
    else if(Delay_Show < 4) //熄灯约500ms
    {
        displayBuff[2] = hexCode[16];
        displayBuff[3] = hexCode[16];
        displayBuff[4] = hexCode[16];
        Delay_Show = 0;
    }
    

    Delay_Show++;
    return 1;
}

void Read_Driver_Machine_Error()
{
     int i;
    u16 DSP_L_Code = 0x0000;
    u16 DSP_T_Code = 0x0000;
    u16 ARM_H_Code = 0x0000;
    u16 ARM_M_Code = 0x0000;
    u16 CHA_C_Code = 0x0000;

    DSP_L_Code = ReadPara(DEFECT_CODE);
    DSP_T_Code = ReadPara(DEFECT_CODET);
    ARM_H_Code = ReadPara(DEFECT_CODEH);
    ARM_M_Code = ReadPara(DEFECT_CODEM);
    CHA_C_Code = ReadPara(CHARG_DEFECT_CODE);

    // DisplayCode_List[0] = 0x1d0 + CANAddr_Real;

    for (i = 0; i < 16; i++)
    {
        if (((DSP_L_Code >> i) & 0x0001) == 0x0001)
        {
            Add_DisplayCode(DSP_L_ERROR_Code[i]);
        }
        else
        {
            Delet_DisplayCode(DSP_L_ERROR_Code[i]);
        }
		
		
		//Tcode的首位 与ARM通讯故障，改为由ARM的InUartErrFlag判断
		if(i > 0)
		{
			if (((DSP_T_Code >> i) & 0x0001) == 0x0001)
			{
				Add_DisplayCode(DSP_T_ERROR_Code[i]);
			}
			else
			{
				Delet_DisplayCode(DSP_T_ERROR_Code[i]);
			}
		}
		else
		{
			if(InUartErrFlag == 1)
			{
				Add_DisplayCode(DSP_T_ERROR_Code[0]);
			}
			else
			{
				Delet_DisplayCode(DSP_T_ERROR_Code[0]);
			}
		}

		if (((ARM_H_Code >> i) & 0x0001) == 0x0001)
        {
            Add_DisplayCode(ARM_H_ERROR_Code[i]);
        }
        else
        {
            Delet_DisplayCode(ARM_H_ERROR_Code[i]);
        }
		
		if (((ARM_M_Code >> i) & 0x0001) == 0x0001)
        {
            Add_DisplayCode(ARM_M_ERROR_Code[i]);
        }
        else
        {
            Delet_DisplayCode(ARM_M_ERROR_Code[i]);
        }
		if (((CHA_C_Code >> i) & 0x0001) == 0x0001)
        {
            Add_DisplayCode(CHA_C_ERROR_Code[i]);
        }
        else
        {
            Delet_DisplayCode(CHA_C_ERROR_Code[i]);
        }
    }


}

void Display_Driver_Machine_Error()
{
    static u8 DRIVR_MACHINE_ON = 0;

    u16 CANAddrs_Code = 0x1d0 + CANAddr_Real;
    
    if(DRIVR_MACHINE_ON == 0)
    {
        Add_DisplayCode(CANAddrs_Code);
        DRIVR_MACHINE_ON++;
    }
    else if(DRIVR_MACHINE_ON <= 4)
    {
        DRIVR_MACHINE_ON++;
    }
    else if(DRIVR_MACHINE_ON == 5)
    {
        Delet_DisplayCode(CANAddrs_Code);
        DRIVR_MACHINE_ON++;
    }
    else
    {
        Read_Driver_Machine_Error();
    }
    Display_Status_Code();
}
// end***********************************

