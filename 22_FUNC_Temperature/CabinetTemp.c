#include "stm32f4xx.h"
#include "CabinetTemp.h"
#include "ExternPrototype.h"
#include "adc_config.h"

/* ===== PT100 分度表（41 点，-50°C~+150°C，每 5°C 一点）===== */

/* GD 芯片分度表（默认启用） */
const u16 CabinetTempAdTable_GD[] =
{
    1870, 1917, 1964, 2007, 2050, 2100, 2150, 2200, 2250, 2293,
    2335, 2380, 2424, 2470, 2515, 2561, 2607, 2651, 2695, 2739,
    2783, 2828, 2873, 2912, 2950, 2995, 3040, 3082, 3124, 3165,
    3205, 3248, 3290, 3329, 3368, 3409, 3450, 3490, 3529, 3567,
    3605
};

/* ST 芯片分度表 */
const u16 CabinetTempAdTable_ST[] =
{
	//AD值			温度 PT100阻值Ω
	1870 	,	//	-50	80.13
	1912 	,	//	-45		
	1954 	,	//	-40	84.08
	1997 	,	//	-35	
	2040 	,	//	-30	88.04
	2090 	,	//	-25	
	2140 	,	//	-20	92.04
	2207 	,	//	-15	
	2274 	,	//	-10	98.03
	2297 	,	//	-5	
	2320 	,	//	0	100
	2365 	,	//	5	
	2409 	,	//	10	103.96
	2455 	,	//	15	
	2500 	,	//	20	107.91
	2546 	,	//	25	
	2592 	,	//	30	111.85
	2636 	,	//	35	
	2680 	,	//	40	115.78
	2729 	,	//	45	
	2778 	,	//	50	119.7
	2820 	,	//	55	
	2863 	,	//	60	123.6
	2904 	,	//	65	
	2945 	,	//	70	127.49
	2995 	,	//	75	
	3045 	,	//	80	131.37
	3085 	,	//	85	
	3124 	,	//	90	135.24
	3167 	,	//	95	
	3210 	,	//	100	139.1
	3253 	,	//	105	
	3295 	,	//	110	142.95
	3337 	,	//	115	
	3378 	,	//	120	146.78
	3419 	,	//	125	
	3460 	,	//	130	150.6
	3502 	,	//	135	
	3544 	,	//	140	154.41
	3586 	,	//	145	
  //3628 		//	150	158.21
	3638 		//	150	158.21
};

/* 当前生效分度表指针，默认指向 GD 表（保持原有默认行为不变） */
const u16 *CabinetTempAdTable = CabinetTempAdTable_GD;

/* 根据芯片厂商选择分度表（含默认/异常兜底，防止越界与未初始化） */
void CabinetTempAdTable_Select(void)
{
    switch (GetChipVendor())
    {
        case 2:    /* STM32 → ST 分度表 */
            CabinetTempAdTable = CabinetTempAdTable_ST;
            break;

        case 1:    /* GD32 → GD 分度表（默认） */
        default:   /* 0=未知或其它异常取值 → 默认 GD 表 */
            CabinetTempAdTable = CabinetTempAdTable_GD;
            break;
    }
}

u16 Temp_i[6] = {0};
u16 Temp_Cnt[6] = {0};
s16 Temp_Now[6] = {0};
s16 Temp_Old[6] = {0};
s32 Temp_Sum[6] = {0};
u16 Pt100_GAIN[6] = {3300,3300,3300,3300,3300,3300};//温度校准增益

/*******************************************************************************
* 函数名 : 采样折线法求表格间的温度值
* 描  述 : 温度传感器类型：PT100
* 输  入 : 无
* 输  出 : 无
* 返  回 : 无
*******************************************************************************/
s16	GetCabinetTemp(u8 CabNum)
{
    s16 j;
    u16 Pt100_AD_Value;

    Pt100_AD_Value = ADC_ConvValue[CabNum];
    Pt100_AD_Value = Pt100_AD_Value >> 4;

    Pt100_GAIN[0] = ReadPara(CABINET_TEMP_ADJ5);	//T4温度校准参数
    Pt100_GAIN[1] = ReadPara(CABINET_TEMP_ADJ2);	//T1温度校准参数
    Pt100_GAIN[2] = ReadPara(CABINET_TEMP_ADJ1);	//T2温度校准参数
    Pt100_GAIN[3] = ReadPara(CABINET_TEMP_ADJ0);	//T3温度校准参数
    Pt100_GAIN[4] = ReadPara(CABINET_TEMP_ADJ4);	//T0温度校准参数
  //Pt100_GAIN[5] = ReadPara(CABINET_TEMP_ADJ3);	//预留

    Pt100_AD_Value = Pt100_AD_Value * Pt100_GAIN[CabNum] / 3300;		//6个PT100温度通道使用6个校准系数

    if (Pt100_AD_Value <= CabinetTempAdTable[0]-10)
    {
		return 2000;     												//PT100短路时，进ARM的电压约为0.00V,AD值远小于CabinetTempAdTable[0]；短路显示200°
    }

	if (Pt100_AD_Value >= (CabinetTempAdTable[40]+10))
    {
        return 2000;													//PT100断线时，进ARM的电压约为3.25V,AD值远大于CabinetTempAdTable[40]；断线显示200°
    }

	if (Pt100_AD_Value >= CabinetTempAdTable[Temp_i[CabNum]])
	{
		if (Temp_i[CabNum] < 40)
		{
			Temp_i[CabNum]++;
		}
		return Temp_Old[CabNum];
	}
	else if (Temp_i[CabNum] > 0)
	{
		Temp_i[CabNum]--;
	}

    if ((Pt100_AD_Value > CabinetTempAdTable[0]) && (Pt100_AD_Value <= CabinetTempAdTable[1]))
    {
        Temp_i[CabNum] = 1;
    }

    j = CabinetTempAdTable[Temp_i[CabNum]-1]-CabinetTempAdTable[Temp_i[CabNum]]; 
    j = ((CabinetTempAdTable[Temp_i[CabNum]-1]-Pt100_AD_Value)*5)/j;
    j += ((Temp_i[CabNum]-1)*5);
	j -= 50;
	
    if (Temp_Cnt[CabNum] < 20)
    {
        Temp_Cnt[CabNum] ++;
        Temp_Sum[CabNum] += j;
    }
    else
    {
        Temp_Cnt[CabNum] = 0;
        Temp_Now[CabNum] = Temp_Sum[CabNum] / 20;
        Temp_Sum[CabNum] = 0;
    }

	Temp_Old[CabNum] = Temp_Now[CabNum]*10;
    return (Temp_Now[CabNum]*10);
}
