#include "ModBusTcp.h"
#include "string.h"
#include "boot_upgrader.h"

extern unsigned short Read_W5500_SOCK_2Byte(SOCKET s, unsigned short reg);
extern unsigned short Read_W5500_SOCK_1Byte(SOCKET s, unsigned short reg);
extern unsigned short Read_SOCK_Data_Buffer_1(unsigned char *dat_ptr);
extern void           Write_SOCK_Data_Buffer_1(unsigned char *dat_ptr, unsigned short size);

static u16 Recv_Length; 	// 获取以太网接收数据的长度（字节数）
static u16 Recv_Length_1; 	// 获取以太网接收数据的长度（字节数） 新增端口1
extern unsigned short CH394Q_Recv_Lenth;

////各功能码ModBus校验的函数指针
static u8 (*Function_01_Check)(void);
static u8 (*Function_02_Check)(void);
static u8 (*Function_03_Check)(void);
static u8 (*Function_04_Check)(void);
static u8 (*Function_05_Check)(void);
static u8 (*Function_06_Check)(void);
static u8 (*Function_10_Check)(void);
static u8 (*Function_0F_Check)(void);
////////////////////////////////////////////
/////各功能码处理的函数指针
static void (*Function_01_Analysis)(void);
static void (*Function_02_Analysis)(void);
static void (*Function_03_Analysis)(void);
static void (*Function_04_Analysis)(void);
static void (*Function_05_Analysis)(void);
static void (*Function_06_Analysis)(void);
static void (*Function_10_Analysis)(void);
static void (*Function_0F_Analysis)(void);
/////////////////////////////////////////////

//-----------------------------------------------以下Demo仅供参考-------------------------------------------------------
// 处理01功能码数据的Demo
static void Function_01_Analysis_Demo(void)
{
    // 请求：MBAP 功能码 + 起始地址H 起始地址L +数量H 数量L
    // 响应：MBAP 功能码 数据长度 数据（一个地址的数据为1位）

    // 此Demo返回指定数量个1
    int i;
    // u16 Coil_Adress;    //线圈（继电器）地址
    u16 Coil_num;

    //  Coil_Adress = TcpModbusRcv[8]*256 + TcpModbusRcv[9];
    Coil_num = TcpModbusRcv[10] * 256 + TcpModbusRcv[11];

    // 封装回复帧
    TcpModbusSnd[0] = TcpModbusRcv[0];
    TcpModbusSnd[1] = TcpModbusRcv[1];
    TcpModbusSnd[2] = 0x00;
    TcpModbusSnd[3] = 0x00;

    TcpModbusSnd[6] = TcpModbusRcv[6];
    TcpModbusSnd[7] = 0x01;

    TcpModbusSnd[8] = ((Coil_num / 8) + ((Coil_num % 8) ? 1 : 0)); // 向上取整计算

    lenTCP = 9;
    // 根据读取的数量计算字节数
    for (i = 0; i < TcpModbusSnd[8]; i++)
    {
        if (i == TcpModbusSnd[8] - 1)
        {
            TcpModbusSnd[9 + i] = ~(0xFF & (0xFF << Coil_num % 8));
        }
        else
        {
            TcpModbusSnd[9 + i] = 0xFF;
        }
        lenTCP++;
    }

    TcpModbusSnd[4] = (lenTCP - 6) / 256;
    TcpModbusSnd[5] = lenTCP - 6;
}

// 判断01功能码数据的Demo
static u8 Function_01_Check_Demo(void)
{
    return 1;
}

// 处理02功能码数据的Demo
static void Function_02_Analysis_Demo(void)
{
    // 请求：MBAP 功能码 + 起始地址H 起始地址L +数量H 数量L
    // 响应：MBAP 功能码 数据长度 数据（一个地址的数据为1位）

    // 此Demo返回指定数量个1
    int i;
    // u16 Coil_Adress;    //线圈（继电器）地址
    u16 Coil_num;

    // Coil_Adress = TcpModbusRcv[8]*256 + TcpModbusRcv[9];
    Coil_num = TcpModbusRcv[10] * 256 + TcpModbusRcv[11];

    // 封装回复帧
    TcpModbusSnd[0] = TcpModbusRcv[0];
    TcpModbusSnd[1] = TcpModbusRcv[1];
    TcpModbusSnd[2] = 0x00;
    TcpModbusSnd[3] = 0x00;
    TcpModbusSnd[4] = 0x00;
    TcpModbusSnd[5] = 0x00;
    TcpModbusSnd[6] = TcpModbusRcv[6];
    TcpModbusSnd[7] = 0x02;

    TcpModbusSnd[8] = ((Coil_num / 8) + ((Coil_num % 8) ? 1 : 0)); // 向上取整计算

    lenTCP = 9;
    // 根据读取的数量计算字节数
    for (i = 0; i < TcpModbusSnd[8]; i++)
    {
        if (i == TcpModbusSnd[8] - 1)
        {
            TcpModbusSnd[9 + i] = ~(0xFF & (0xFF << Coil_num % 8));
        }
        else
        {
            TcpModbusSnd[9 + i] = 0xFF;
        }
        lenTCP++;
    }
    TcpModbusSnd[4] = (lenTCP - 6) / 256;
    TcpModbusSnd[5] = lenTCP - 6;
}

// 判断02功能码数据的Demo
static u8 Function_02_Check_Demo(void)
{
    return 1;
}

// 处理03功能码数据的Demo
static void Function_03_Analysis_Demo(void)
{
    // 起始地址 寄存器数量
    int i = 0;
    //    u16 Register_adress = 0; //上位机意图访问寄存器的地址
    u16 Register_num = 0; // 上位机访问寄存器的数量

    //    Register_adress = TcpModbusRcv[8]*256 + TcpModbusRcv[9];
    Register_num = TcpModbusRcv[10] * 256 + TcpModbusRcv[11];

    // 封装回复帧
    TcpModbusSnd[0] = TcpModbusRcv[0];
    TcpModbusSnd[1] = TcpModbusRcv[1];
    TcpModbusSnd[2] = 0x00;
    TcpModbusSnd[3] = 0x00;
    TcpModbusSnd[4] = 0x00;
    TcpModbusSnd[5] = 0x00;
    TcpModbusSnd[6] = TcpModbusRcv[6];
    TcpModbusSnd[7] = 0x03;

    TcpModbusRcv[8] = 0;
    lenTCP = 9;
    for (i = 0; i < (Register_num * 2); i++)
    {
        TcpModbusSnd[9 + i] = 0xFF;
        TcpModbusSnd[8]++;
        lenTCP++;
    }
	TcpModbusSnd[4] = (lenTCP-6)/256;
    TcpModbusSnd[5] = (lenTCP-6);
}
// 判断03功能码数据时候合法
static u8 Function_03_Check_Demo(void)
{
    return 1;
}

// 处理04功能码数据的Demo
static void Function_04_Analysis_Demo(void)
{
    // 请求：MBAP+功能码+起始地址H 起始地址L+ 寄存器数量H 寄存器数量L（共12字节）
    // 响应：MBAP + 功能码 + 数据长度 + 寄存器数据 (长度：9+寄存器数量×2)
    int i;
    // u16 Register_Adress = 0;
    u16 Register_num = 0;

    // Register_Adress =  TcpModbusRcv[8]*256 + TcpModbusRcv[9];
    Register_num = TcpModbusRcv[10] * 256 + TcpModbusRcv[11];

    TcpModbusSnd[0] = TcpModbusRcv[0];
    TcpModbusSnd[1] = TcpModbusRcv[1];
    TcpModbusSnd[2] = 0x00;
    TcpModbusSnd[3] = 0x00;
    TcpModbusSnd[4] = 0x00;
    TcpModbusSnd[5] = 0x00;
    TcpModbusSnd[6] = TcpModbusRcv[6];
    TcpModbusSnd[7] = 0x04;

    TcpModbusSnd[8] = Register_num * 2;
    lenTCP = 9;

    for (i = 0; i < TcpModbusSnd[8]; i++)
    {
        TcpModbusSnd[9 + i] = 0xFF;
        lenTCP++;
    }
    TcpModbusSnd[4] = (lenTCP - 6) / 256;
    TcpModbusSnd[5] = lenTCP - 6;
}
// 判断04功能码数据的Demo
static u8 Function_04_Check_Demo(void)
{

    return 1;
}

// 处理05功能码数据的Demo
static void Function_05_Analysis_Demo(void)
{
    int i = 0;
    lenTCP = 0;
    for (i = 0; i < Recv_Length; i++)
    {
        TcpModbusSnd[i] = TcpModbusRcv[i];
        lenTCP++;
    }
}
// 判断05功能码数据的Demo
static u8 Function_05_Check_Demo(void)
{
    return 1;
}

// 处理06功能码数据Demo
static void Function_06_Analysis_Demo(void)
{
    // 数据处理

    // 封装回复帧
    TcpModbusSnd[0] = TcpModbusRcv[0];
    TcpModbusSnd[1] = TcpModbusRcv[1];
    TcpModbusSnd[2] = 0x00;
    TcpModbusSnd[3] = 0x00;
    TcpModbusSnd[4] = 0x00;
    TcpModbusSnd[5] = 0x06;
    TcpModbusSnd[6] = TcpModbusRcv[6];
    TcpModbusSnd[7] = 0x06;
    TcpModbusSnd[8] = TcpModbusRcv[8];
    TcpModbusSnd[9] = TcpModbusRcv[9];
    TcpModbusSnd[10] = TcpModbusRcv[10];
    TcpModbusSnd[11] = TcpModbusRcv[11];
    lenTCP = 12;
}
// 判断06功能码接收数据是否合法Demo
static u8 Function_06_Check_Demo(void)
{
    /****************************************************************************************************************************************************************/
    // 错误码：   01            02           03          04                05             07             08             0A              0B
    // 描述： 非法功能码    非法数据地址   非法数据值   从站设备故障     已确认/请等待    从属设备忙     存储奇偶性差异    不可用网关     网关目标设备响应失效
    /****************************************************************************************************************************************************************/
    u16 Register_Adress = 0x0000; // 起始地址
                                  //     u16 Data_Length = 0;          //接收数据的字节数
                                  //     u16 Register_num = 0;         //寄存器的数量

    unsigned char *Data_Ptr = NULL;                            // 指向接收数据的指针
    Register_Adress = TcpModbusRcv[8] * 256 + TcpModbusRcv[9]; // 获取寄存器起始地址
                                                               //     Register_num = TcpModbusRcv[10] * 256 + TcpModbusRcv[11];  //寄存器数量
                                                               //     Data_Length = TcpModbusRcv[12];

    Data_Ptr = &TcpModbusRcv[13];

    // 1、非法功能码例如，认为0x0000地址为只读区，06功能码意图写入，认为是非法功能码错误
    if (Register_Adress == 0x0000) // 非法判断的条件，自行调整
    {
        // 封装错误帧
        TcpModbusSnd[0] = TcpModbusRcv[0];
        TcpModbusSnd[1] = TcpModbusRcv[1];
        TcpModbusSnd[2] = 0x00;
        TcpModbusSnd[3] = 0x00;
        TcpModbusSnd[4] = 0x00;
        TcpModbusSnd[5] = 0x03;
        TcpModbusSnd[6] = TcpModbusRcv[6];
        TcpModbusSnd[7] = TcpModbusRcv[7] + 0x80;
        TcpModbusSnd[8] = 0x01;
        lenTCP = 9;

        // 如果有额外CRC校验位，回复时注意添加校验位，并修改
        //  TcpModbusSnd[4] = 0x00
        //  TcpModbusSnd[5] = 0x03;
        //  lenTCP = 9;
        // 使其大小正确
        return 0;
    }

    // 2、非法数据地址，例如，此地址无法访问，不可读也不可写
    if (Register_Adress == 0x0001) // 非法判断的条件，自行调整
    {
        // 封装错误帧
        TcpModbusSnd[0] = TcpModbusRcv[0];
        TcpModbusSnd[1] = TcpModbusRcv[1];
        TcpModbusSnd[2] = 0x00;
        TcpModbusSnd[3] = 0x00;
        TcpModbusSnd[4] = 0x00;
        TcpModbusSnd[5] = 0x03;
        TcpModbusSnd[6] = TcpModbusRcv[6];
        TcpModbusSnd[7] = TcpModbusRcv[7] + 0x80;
        TcpModbusSnd[8] = 0x02;
        lenTCP = 9;

        // 如果有额外CRC校验位，回复时注意添加校验位，并修改
        //  TcpModbusSnd[4] = 0x00
        //  TcpModbusSnd[5] = 0x03;
        //  lenTCP = 9;
        // 使其大小正确
        return 0;
    }

    // 3、非法数据值，例如：06功能码中，意图写入的某个数值是不被允许的，认为是非法数据地址错误
    if (*(Data_Ptr) == 0xFF) // 非法判断条件，假设写入的数值不允许是0xFF
    {
        // 封装错误帧
        TcpModbusSnd[0] = TcpModbusRcv[0];
        TcpModbusSnd[1] = TcpModbusRcv[1];
        TcpModbusSnd[2] = 0x00;
        TcpModbusSnd[3] = 0x00;
        TcpModbusSnd[4] = 0x00;
        TcpModbusSnd[5] = 0x03;
        TcpModbusSnd[6] = TcpModbusRcv[6];
        TcpModbusSnd[7] = TcpModbusRcv[7] + 0x80;
        TcpModbusSnd[8] = 0x03;
        lenTCP = 9;

        // 如果有额外CRC校验位，回复时注意添加校验位，并修改
        //  TcpModbusSnd[4] = 0x00
        //  TcpModbusSnd[5] = 0x03;
        //  lenTCP = 9;
        // 使其大小正确
        return 0;
    }

    // 4、从站设备故障，例如：意图写入SD卡，但SD上电未检测到，无法写入，认为是从站设备故障
    if (0) // 非法判断条件，自行调整
    {
        // 封装错误帧
        TcpModbusSnd[0] = TcpModbusRcv[0];
        TcpModbusSnd[1] = TcpModbusRcv[1];
        TcpModbusSnd[2] = 0x00;
        TcpModbusSnd[3] = 0x00;
        TcpModbusSnd[4] = 0x00;
        TcpModbusSnd[5] = 0x03;
        TcpModbusSnd[6] = TcpModbusRcv[6];
        TcpModbusSnd[7] = TcpModbusRcv[7] + 0x80;
        TcpModbusSnd[8] = 0x04;
        lenTCP = 9;

        // 如果有额外CRC校验位，回复时注意添加校验位，并修改
        //  TcpModbusSnd[4] = 0x00
        //  TcpModbusSnd[5] = 0x03;
        //  lenTCP = 9;
        // 使其大小正确
        return FALSE;
    }

    // 5、确认，从站已接受此请求，请求主机
    // 7、从属设备忙
    // 8、存储奇偶性错误
    // A、不可用网关路径
    // B、网关目标设备响应失败

    return 1;
}

// 处理10功能码数据Demo
static void Function_10_Analysis_Demo(void)
{
    // 数据处理

    // 封装回复帧
    TcpModbusSnd[0] = TcpModbusRcv[0];
    TcpModbusSnd[1] = TcpModbusRcv[1];
    TcpModbusSnd[2] = 0x00;
    TcpModbusSnd[3] = 0x00;
    TcpModbusSnd[4] = 0x00;
    TcpModbusSnd[5] = 0x06;
    TcpModbusSnd[6] = TcpModbusRcv[6];
    TcpModbusSnd[7] = 0x10;
    TcpModbusSnd[8] = TcpModbusRcv[8];
    TcpModbusSnd[9] = TcpModbusRcv[9];
    TcpModbusSnd[10] = TcpModbusRcv[10];
    TcpModbusSnd[11] = TcpModbusRcv[11];
    lenTCP = 12;
}
// 判断10功能码接收数据是否合法Demo
static u8 Function_10_Check_Demo(void)
{
    /****************************************************************************************************************************************************************/
    // 错误码：   01            02           03          04                05             07             08             0A              0B
    // 描述： 非法功能码    非法数据地址   非法数据值   从站设备故障     已确认/请等待    从属设备忙     存储奇偶性差异    不可用网关     网关目标设备响应失效
    /****************************************************************************************************************************************************************/
    u16 Register_Adress = 0x0000; // 起始地址
    u16 Data_Length = 0;          // 接收数据的字节数
    u16 Register_num = 0;         // 寄存器的数量

    unsigned char *Data_Ptr = NULL;                            // 指向接收数据的指针
    Register_Adress = TcpModbusRcv[8] * 256 + TcpModbusRcv[9]; // 获取寄存器起始地址
    Register_num = TcpModbusRcv[10] * 256 + TcpModbusRcv[11];  // 寄存器数量
    Data_Length = TcpModbusRcv[12];

    Data_Ptr = &TcpModbusRcv[13];

    // 1、非法功能码例如，认为0x0000地址为只读区，10功能码意图写入，认为是非法功能码错误
    if (Register_Adress == 0x0000) // 非法判断的条件，自行调整
    {
        // 封装错误帧
        TcpModbusSnd[0] = TcpModbusRcv[0];
        TcpModbusSnd[1] = TcpModbusRcv[1];
        TcpModbusSnd[2] = 0x00;
        TcpModbusSnd[3] = 0x00;
        TcpModbusSnd[4] = 0x00;
        TcpModbusSnd[5] = 0x03;
        TcpModbusSnd[6] = TcpModbusRcv[6];
        TcpModbusSnd[7] = TcpModbusRcv[7] + 0x80;
        TcpModbusSnd[8] = 0x01;
        lenTCP = 9;

        // 如果有额外CRC校验位，回复时注意添加校验位，并修改
        //  TcpModbusSnd[4] = 0x00
        //  TcpModbusSnd[5] = 0x03;
        //  lenTCP = 9;
        // 使其大小正确
        return 0;
    }

    // 2、非法数据地址，例如，写入数据长度，和后续接收字节长度不相符，认为是非法数据地址错误
    if ((Data_Length > (Recv_Length - 13)) || (Data_Length / 2 != Register_num)) // 非法判断的条件，自行调整
    {
        // 封装错误帧
        TcpModbusSnd[0] = TcpModbusRcv[0];
        TcpModbusSnd[1] = TcpModbusRcv[1];
        TcpModbusSnd[2] = 0x00;
        TcpModbusSnd[3] = 0x00;
        TcpModbusSnd[4] = 0x00;
        TcpModbusSnd[5] = 0x03;
        TcpModbusSnd[6] = TcpModbusRcv[6];
        TcpModbusSnd[7] = TcpModbusRcv[7] + 0x80;
        TcpModbusSnd[8] = 0x02;
        lenTCP = 9;

        // 如果有额外CRC校验位，回复时注意添加校验位，并修改
        //  TcpModbusSnd[4] = 0x00
        //  TcpModbusSnd[5] = 0x03;
        //  lenTCP = 9;
        // 使其大小正确
        return 0;
    }

    // 3、非法数据值，例如：10功能码中，意图写入的某个数值是不被允许的，认为是非法数据地址错误
    if (*(Data_Ptr) == 0xFF) // 非法判断条件，假设写入的首位不允许是0xFF
    {
        // 封装错误帧
        TcpModbusSnd[0] = TcpModbusRcv[0];
        TcpModbusSnd[1] = TcpModbusRcv[1];
        TcpModbusSnd[2] = 0x00;
        TcpModbusSnd[3] = 0x00;
        TcpModbusSnd[4] = 0x00;
        TcpModbusSnd[5] = 0x03;
        TcpModbusSnd[6] = TcpModbusRcv[6];
        TcpModbusSnd[7] = TcpModbusRcv[7] + 0x80;
        TcpModbusSnd[8] = 0x03;
        lenTCP = 9;

        // 如果有额外CRC校验位，回复时注意添加校验位，并修改
        //  TcpModbusSnd[4] = 0x00
        //  TcpModbusSnd[5] = 0x03;
        //  lenTCP = 9;
        // 使其大小正确
        return 0;
    }

    // 4、从站设备故障，例如：意图写入SD卡，但SD上电未检测到，无法写入，认为是从站设备故障
    if (0) // 非法判断条件，自行调整
    {
        // 封装错误帧
        TcpModbusSnd[0] = TcpModbusRcv[0];
        TcpModbusSnd[1] = TcpModbusRcv[1];
        TcpModbusSnd[2] = 0x00;
        TcpModbusSnd[3] = 0x00;
        TcpModbusSnd[4] = 0x00;
        TcpModbusSnd[5] = 0x03;
        TcpModbusSnd[6] = TcpModbusRcv[6];
        TcpModbusSnd[7] = TcpModbusRcv[7] + 0x80;
        TcpModbusSnd[8] = 0x04;
        lenTCP = 9;

        // 如果有额外CRC校验位，回复时注意添加校验位，并修改
        //  TcpModbusSnd[4] = 0x00
        //  TcpModbusSnd[5] = 0x03;
        //  lenTCP = 9;
        // 使其大小正确
        return FALSE;
    }

    // 5、确认，从站已接受此请求，请求主机
    // 7、从属设备忙
    // 8、存储奇偶性错误
    // A、不可用网关路径
    // B、网关目标设备响应失败

    return 1;
}

// 处理0F功能码数据的Demo
static void Function_0F_Analysis_Demo(void)
{
    int i = 0;
    lenTCP = 0;
    for (i = 0; i < 12; i++)
    {
        TcpModbusSnd[i] = TcpModbusRcv[i];
        lenTCP++;
    }
    TcpModbusSnd[4] = (lenTCP - 6) / 256;
    TcpModbusSnd[5] = lenTCP - 6;
}
// 判断0F功能码数据的Demo
static u8 Function_0F_Check_Demo(void)
{
    return 1;
}

//-----------------------------------------------以上Demo仅供参考-------------------------------------------------------

/*******************************************************************************
 * 函数名  : ModBus_Function_Init
 * 描述    :  注册各个功能码的处理函数
 * 输入    : 无
 * 输出    : 无
 * 返回值  : 无
 * 说明    : 无
 *******************************************************************************/
void ModBus_Function_Init(void)
{
    // 注册01功能码的校验函数
    Function_01_Check = Function_01_Check_Demo;

    // 注册02功能码的校验函数
    Function_02_Check = Function_02_Check_Demo;

    // 注册03功能码的校验函数
    Function_03_Check = Function_03_Check_Demo;

    // 注册04功能码的校验函数
    Function_04_Check = Function_04_Check_Demo;

    // 注册05功能码的校验函数
    Function_05_Check = Function_05_Check_Demo;

    // 注册06功能码的校验函数
    Function_06_Check = Function_06_Check_Demo;

    // 注册10功能码的校验函数
    Function_10_Check = Function_10_Check_Demo;

    // 注册0F功能码的校验函数
    Function_0F_Check = Function_0F_Check_Demo;

    ///////////----------------------------我是分割线---------------------------///////////////

    // 注册01功能码的处理函数
    Function_01_Analysis = Function_01_Analysis_Demo;

    // 注册02功能码的处理函数
    Function_02_Analysis = Function_02_Analysis_Demo;

    // 注册03功能码的处理函数
    Function_03_Analysis = Function_03_Analysis_Demo;

    // 注册04功能码的处理函数
    Function_04_Analysis = Function_04_Analysis_Demo;

    // 注册05功能码的处理函数
    Function_05_Analysis = Function_05_Analysis_Demo;

    // 注册06功能码的处理函数
    Function_06_Analysis = Function_06_Analysis_Demo;

    // 注册10功能码的处理函数
    Function_10_Analysis = Function_10_Analysis_Demo;

    // 注册0F功能码的处理函数
    Function_0F_Analysis = Function_0F_Analysis_Demo;
}

/*******************************************************************************
 * 函数名  : Ethernet_RecvData_Analysis
 * 描述    : 以太网接收数据处理
 * 输入    : 无
 * 输出    : 无
 * 返回值  : 无
 * 说明    : 无
 *******************************************************************************/
void Ethernet_RecvData_Analysis()
{
#ifdef ETH_CHIP_W5500
    //SPI获取W5500芯片缓存区数据，返回实际读到以太网缓存字节量
    Recv_Length = Read_SOCK_Data_Buffer(0, TcpModbusRcv);
#endif

#ifdef ETH_CHIP_CH394Q
    //CH394Q已在CH394Q_Handle函数完成数据读取
    Recv_Length = CH394Q_Recv_Lenth;
#endif

    if (Recv_Length > MB_TCP_FUNC) // ModBus协议接收数据，必须验证功能码，接收数据至少大于7个字节
    {
        if ((TcpModbusRcv[MB_TCP_PID] * 256 + TcpModbusRcv[MB_TCP_PID + 1]) == MB_TCP_PROTOCOL_ID) // 判断PID协议编码，ModbusTCP应为0x0000
        {
            switch (TcpModbusRcv[MB_TCP_FUNC])
            {
            case 0x01:
                if (Function_01_Check())
                {
                    Function_01_Analysis();
                }
                break;
            case 0x02:
                if (Function_02_Check())
                {
                    Function_02_Analysis();
                }
                break;
            case 0x03:
                if (Function_03_Check())
                {
                    Function_03_Analysis();
                }
                break;
            case 0x04:
                if (Function_04_Check())
                {
                    Function_04_Analysis();
                }
                break;
            case 0x05:
                if (Function_05_Check())
                {
                    Function_05_Analysis();
                }
                break;
            case 0x06:
                if (Function_06_Check())
                {
                    Function_06_Analysis();
                }
                break;
            case 0x10:
                if (Function_10_Check())
                {
                    Function_10_Analysis();
                }
                break;
            case 0x0F:
                if (Function_0F_Check())
                {
                    Function_0F_Analysis();
                }
                break;
            case 0x11:
				if ((S1_State == 0x01))	//只有一个套接字连接成功(0x03)时才允许进行以太网升级
				{											//bit1=1打标CONN成功状态
					Fuction_11_Analysis();
				}
                break;
            default:
                // 非法功能码

                break;
            }
            if (lenTCP > 0)
            {
                Write_SOCK_Data_Buffer(0, TcpModbusSnd, lenTCP); // 回复
                lenTCP = 0;                                      // 清零接收长度
                memset(TcpModbusSnd, 0, sizeof(TcpModbusSnd));   // 清零接收数组
            }
        }
    }
    else // 接收数据小于7个字节，接收数据有误
    {
        // 无处理
    }

#ifdef ETH_CHIP_CH394Q
    CH394Q_Recv_Lenth = 0; // 处理完毕需要归0
#endif
}

/*******************************************************************************
 * 函数名  : Ethernet_RecvData_Analysis_1   【2026-05-16 新增套接字1通信】
 * 描述    : 以太网接收数据处理
 * 输入    : 无
 * 输出    : 无
 * 返回值  : 无
 * 说明    : 无
 *******************************************************************************/
void Ethernet_RecvData_Analysis_1()
{
	unsigned int data0_1,data1_1;
	unsigned int data0_2,data1_2;
	unsigned int data0_3,data1_3;
	
	unsigned int d_wr, d_size;
	d_wr   = Read_W5500_SOCK_2Byte(1, Sn_RX_WR);      /* 写指针：数据写到哪了 */
	d_size = Read_W5500_SOCK_1Byte(1, Sn_RXBUF_SIZE); /* 这块缓冲区分配了多大 */
	data0_1 = 	 Read_W5500_SOCK_2Byte(0, Sn_PORT),
  data0_2 = 	 Read_W5500_SOCK_2Byte(0, Sn_RX_RSR),
  data0_3 = 	 Read_W5500_SOCK_2Byte(0, Sn_RX_RD);
	
	data1_1 =    Read_W5500_SOCK_2Byte(0, Sn_PORT);
	data1_2 =	   Read_W5500_SOCK_2Byte(1, Sn_RX_RSR);  
  data1_3 =    Read_W5500_SOCK_1Byte(1, Sn_SR);    
	
    Recv_Length_1 = Read_SOCK_Data_Buffer_1(TcpModbusRcv_1);

    if (Recv_Length_1 > MB_TCP_FUNC) // ModBus协议接收数据，必须验证功能码，接收数据至少大于7个字节
    {
        if ((TcpModbusRcv_1[MB_TCP_PID] * 256 + TcpModbusRcv_1[MB_TCP_PID + 1]) == MB_TCP_PROTOCOL_ID) // 判断PID协议编码，ModbusTCP应为0x0000
        {
            switch (TcpModbusRcv_1[MB_TCP_FUNC])
            {
            case 0x01:
                break;
            case 0x02:
                break;
            case 0x03:
                break;
            case 0x04:
                break;
            case 0x05:
                break;
            case 0x06:
                break;
            case 0x10:
                break;
            case 0x0F:
                break;
            case 0x11:
							if ((S0_State == 0x01))	//只有一个套接字连接成功(0x03)时才允许进行以太网升级
							{											//bit1=1打标CONN成功状态
								memcpy(TcpModbusRcv,TcpModbusRcv_1,Recv_Length_1);	//升级的信息全部使用s0的缓冲区
								Fuction_11_Analysis();
								
								if (lenTCP > 0)
								{
									Write_SOCK_Data_Buffer_1(TcpModbusSnd, lenTCP); // 端口1（502）回复
									lenTCP = 0;                                      // 清零接收长度
									memset(TcpModbusSnd, 0, sizeof(TcpModbusSnd));   // 清零接收数组
								}
							}
                break;
            default:
                // 非法功能码
								Recv_Length_1 = 0;
                break;
            }
			

        }
    }
    else // 接收数据小于7个字节，接收数据有误
    {
        // 无处理
				Recv_Length_1 = 0;
    }
}

