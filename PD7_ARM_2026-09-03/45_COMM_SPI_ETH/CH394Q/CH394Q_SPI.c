/********************************** (C) COPYRIGHT *******************************
 * File Name          : CH394Q_SPI.C
 * Author             : WCH
 * Version            : V1.0.1
 * Date               : 2024/12/09
 * Description        : Hardware abstraction layer for CH39Q SPI V1.0.0
 *******************************************************************************/
#include <CH394Q_SPI.h>
#include "stm32_spi.h"
#ifdef ETH_CHIP_CH394Q
/*******************************************************************************
 * Function Name  : CH394Q_SPIPort_Init
 * Description    : SPI port initialization
 * Input          : None
 * Return         : None
 *******************************************************************************/
void CH394Q_SPIPort_Init(void)
{
    spi1_init();
}

/*******************************************************************************
 * Function Name  : SPI1_WriteRead
 * Description    : SPI read and write one byte
 * Input          : uint8_t Data
 * Return         : None
 *******************************************************************************/
uint8_t SPI1_WriteRead(uint8_t data)
{
    while (SPI_I2S_GetFlagStatus(SPI1, SPI_I2S_FLAG_TXE) == RESET);
    SPI_I2S_SendData(SPI1, data);
    while (SPI_I2S_GetFlagStatus(SPI1, SPI_I2S_FLAG_RXNE) == RESET);
    return SPI_I2S_ReceiveData(SPI1);
}

/******************************************************************************
 * Function Name  : SPIWriteCH394QData
 * Description    : SPI write data
 * Input          : uint8_t mdata
 * Output         : None
 * Return         : None
 *******************************************************************************/
void SPIWriteCH394QData(uint8_t mdata)
{
    SPI1_WriteRead(mdata);
}

/*******************************************************************************
 * Function Name  : SPIReadCH394QData
 * Description    : SPI read data
 * Input          : None
 * Output         : None
 * Return         : uint8_t i
 *******************************************************************************/
uint8_t SPIReadCH394QData(void)
{
    uint8_t i;
    i = SPI1_WriteRead(0x00);
    return i;
}

/******************************************************************************
 * Function Name  : CH394Q_Write
 * Description    : Write a byte
 * Input          : addr: Write data address
                    data: Write data
 * Output         : None
 * Return         : None
 *******************************************************************************/
void CH394Q_Write(uint32_t addr, uint8_t data)
{
    SPICH394QStart();
    SPIWriteCH394QData((addr & 0x00ff0000) >> 16);
    SPIWriteCH394QData((addr & 0x0000ff00) >> 8);
    SPIWriteCH394QData((addr & 0x000000f8) + 4);
    SPIWriteCH394QData(data);
    SPIEndCH394Q();
}

/******************************************************************************
 * Function Name  : CH394Q_Read
 * Description    : Read a byte data
 * Input          : addr: Read data address
 * Output         : None
 * Return         : data
 *******************************************************************************/
uint8_t CH394Q_Read(uint32_t addr)
{
    uint8_t data = 0;
    SPICH394QStart();
    SPIWriteCH394QData((addr & 0x00ff0000) >> 16);
    SPIWriteCH394QData((addr & 0x0000ff00) >> 8);
    SPIWriteCH394QData((addr & 0x000000f8));
    data = SPIReadCH394QData();
    SPIEndCH394Q();
    return data;
}

/******************************************************************************
 * Function Name  : CH394Q_WriteBuf
 * Description    : Write len byte data
 * Input          : addr: Write data address
                    buf: Write data
                    len: Length
 * Output         : None
 * Return         : len
 *******************************************************************************/
uint16_t CH394Q_WriteBuf(uint32_t addr, uint8_t *buf, uint16_t len)
{

    uint16_t i = 0;
    SPICH394QStart();
    SPIWriteCH394QData((addr & 0x00ff0000) >> 16);
    SPIWriteCH394QData((addr & 0x0000ff00) >> 8);
    SPIWriteCH394QData((addr & 0x000000f8) + 4);
    for (i = 0; i < len; i++)
    {
        SPIWriteCH394QData(buf[i]);
    }
    SPIEndCH394Q();

    return len;
}

/******************************************************************************
 * Function Name  : CH394Q_ReadBuf
 * Description    : Read len byte data
 * Input          : addr: Read data address
                    buf: Store read data
                    len: Length
 * Output         : None
 * Return         : len
 *******************************************************************************/
uint16_t CH394Q_ReadBuf(uint32_t addr, uint8_t *buf, uint16_t len)
{

    uint16_t i = 0;
    SPICH394QStart();
    SPIWriteCH394QData((addr & 0x00ff0000) >> 16);
    SPIWriteCH394QData((addr & 0x0000ff00) >> 8);
    SPIWriteCH394QData((addr & 0x000000f8));
    for (i = 0; i < len; i++)
    {
        buf[i] = SPIReadCH394QData();
    }
    SPIEndCH394Q();
    return len;
}


#endif
