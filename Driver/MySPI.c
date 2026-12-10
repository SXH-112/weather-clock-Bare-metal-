#include "stm32f10x.h"  

#define MySPI_SCK_Pin GPIO_Pin_13
#define MySPI_SS_Pin GPIO_Pin_8
#define MySPI_MOSI_Pin GPIO_Pin_15
#define MySPI_MISO_Pin GPIO_Pin_14


void MySPI_W_SS(uint8_t BitValue)
{
	GPIO_WriteBit(GPIOB,MySPI_SS_Pin,(BitAction)BitValue);
}

void MySPI_Init(void)
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB,ENABLE);
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_SPI2,ENABLE);
	
	GPIO_InitTypeDef GPIO_InitStruct;
	GPIO_InitStruct.GPIO_Mode=GPIO_Mode_AF_PP;
	GPIO_InitStruct.GPIO_Pin=MySPI_SCK_Pin|MySPI_MOSI_Pin;
	GPIO_InitStruct.GPIO_Speed=GPIO_Speed_50MHz;
	GPIO_Init(GPIOB,&GPIO_InitStruct);
	
	GPIO_InitStruct.GPIO_Mode=GPIO_Mode_IPU;
	GPIO_InitStruct.GPIO_Pin=MySPI_MISO_Pin;
	GPIO_InitStruct.GPIO_Speed=GPIO_Speed_50MHz;
	GPIO_Init(GPIOB,&GPIO_InitStruct);
	
	GPIO_InitStruct.GPIO_Mode=GPIO_Mode_Out_PP;
	GPIO_InitStruct.GPIO_Pin=MySPI_SS_Pin;
	GPIO_InitStruct.GPIO_Speed=GPIO_Speed_50MHz;
	GPIO_Init(GPIOB,&GPIO_InitStruct);
	
	SPI_InitTypeDef SPI_InitSructure;
	SPI_InitSructure.SPI_BaudRatePrescaler=SPI_BaudRatePrescaler_2;
	SPI_InitSructure.SPI_CPHA=SPI_CPHA_1Edge;
	SPI_InitSructure.SPI_CPOL=SPI_CPOL_Low;
	SPI_InitSructure.SPI_CRCPolynomial=7;
	SPI_InitSructure.SPI_DataSize=SPI_DataSize_8b;
	SPI_InitSructure.SPI_Direction=SPI_Direction_2Lines_FullDuplex;
	SPI_InitSructure.SPI_FirstBit=SPI_FirstBit_MSB;
	SPI_InitSructure.SPI_Mode=SPI_Mode_Master;
	SPI_InitSructure.SPI_NSS=SPI_NSS_Soft;
	SPI_Init(SPI2,&SPI_InitSructure);
	
	SPI_Cmd(SPI2,ENABLE);
	
	MySPI_W_SS(1);
}

void MySPI_Start(void)
{
	MySPI_W_SS(0);
}

void MySPI_Stop(void)
{
	MySPI_W_SS(1);
}

uint8_t  MySPI_SwapByte(uint8_t SendByte)
{
	uint8_t a;
	while(SPI_I2S_GetFlagStatus(SPI2,SPI_I2S_FLAG_TXE)!=SET);
	SPI_I2S_SendData(SPI2,SendByte);
	while(SPI_I2S_GetFlagStatus(SPI2,SPI_I2S_FLAG_RXNE)!=SET);
	a=SPI_I2S_ReceiveData(SPI2);
	return a;
}


