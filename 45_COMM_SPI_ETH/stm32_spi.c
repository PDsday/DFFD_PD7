#include "stm32_spi.h"
#include "delay.h"

void SPI_GPIOConfig(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;
    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOA,ENABLE);  //开启时钟
   
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF;  //引脚初始化
    GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_5 | GPIO_Pin_6 | GPIO_Pin_7;
    GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOA,&GPIO_InitStructure);
	
	GPIO_PinAFConfig(GPIOA,GPIO_PinSource5,GPIO_AF_SPI1);	//PA5 SCLK	
    GPIO_PinAFConfig(GPIOA,GPIO_PinSource6,GPIO_AF_SPI1);	//PA6 MISO
    GPIO_PinAFConfig(GPIOA,GPIO_PinSource7,GPIO_AF_SPI1);	//PA7 MOSI
	
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_OUT;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_2MHz;
	GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
	GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_4;
	GPIO_Init(GPIOA,&GPIO_InitStructure);
	GPIO_SetBits(GPIOA,GPIO_Pin_4);							//PA4 NSS 

}


void spi1_init()
{
	
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_SPI1,ENABLE); //使能SPI1时钟
	
	RCC_APB2PeriphResetCmd(RCC_APB2Periph_SPI1,ENABLE);  //复位SPI1
	RCC_APB2PeriphResetCmd(RCC_APB2Periph_SPI1,DISABLE);  //停止复位SPI1
	
	SPI_InitTypeDef SPI_InitStructure;
	SPI_InitStructure.SPI_Direction=SPI_Direction_2Lines_FullDuplex; 	//SPI双向全双工
	SPI_InitStructure.SPI_BaudRatePrescaler=SPI_BaudRatePrescaler_8;  //波特率预分频值256
	SPI_InitStructure.SPI_CPHA=SPI_CPHA_2Edge; 	 						//串行时钟进行偶次采样
	SPI_InitStructure.SPI_CPOL=SPI_CPOL_High;  							//串行时钟空闲状态为高电平
	SPI_InitStructure.SPI_CRCPolynomial=7;  							//CRC值计算多项式
	SPI_InitStructure.SPI_DataSize=SPI_DataSize_8b; 	 				//SPI数据帧8位
	SPI_InitStructure.SPI_FirstBit=SPI_FirstBit_MSB;  					//数据传输高位在前
	SPI_InitStructure.SPI_Mode=SPI_Mode_Master;  						//SPI主模式，即时钟时序是由主机SCK提供的
	SPI_InitStructure.SPI_NSS=SPI_NSS_Soft; 		 					//NSS信号由软件管理
	SPI_Init(SPI1,&SPI_InitStructure);
	
	SPI_Cmd(SPI1,ENABLE);  												//使能SPI时钟

	SPI_GPIOConfig();
}


void CH394Q_GPIO_Init(void)
{
	GPIO_InitTypeDef GPIO_InitStructure;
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

/*******************************************************************************
 * Function Name  : CH394Q_ResetHW
 * Description    : CH394Q hardware reset
 * Input          : None
 * Return         : None
 *******************************************************************************/
void CH394Q_ResetHW(void)
{

    GPIO_ResetBits(GPIOG, GPIO_Pin_14);
    delay_ms(50);
    GPIO_SetBits(GPIOG, GPIO_Pin_14);
    delay_ms(50);
}

/* unsigned char SPI1_WriteRead(unsigned char mdata)
{
	while(SPI_I2S_GetFlagStatus(SPI1,SPI_I2S_FLAG_TXE)==RESET){
	}		
	SPI_I2S_SendData(SPI1,mdata);  //通过SPI1发送一个字节的数据
	while(SPI_I2S_GetFlagStatus(SPI1,SPI_I2S_FLAG_RXNE)==RESET){
	}
	return SPI_I2S_ReceiveData(SPI1); 
} */


