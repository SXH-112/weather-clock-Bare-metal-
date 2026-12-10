#include "stm32f10x.h"                  // Device header
#include "MySPI.h" 
#include "W25Q64_Ins.h" 


void W25Q64_Init(void)
{
	MySPI_Init();
}

void W25Q64_ReadID(uint8_t *MID,uint16_t *DID)
{
	MySPI_Start();
	MySPI_SwapByte(W25Q64_JEDEC_ID);
	*MID=MySPI_SwapByte(W25Q64_DUMMY);
	*DID=MySPI_SwapByte(W25Q64_DUMMY);
	*DID<<=8;//*DID=*DID<<8
	*DID|=MySPI_SwapByte(W25Q64_DUMMY);
	MySPI_Stop();
}

void W25Q64_WriteEnable(void)
{
	MySPI_Start();
	MySPI_SwapByte(W25Q64_WRITE_ENABLE);
	MySPI_Stop();
}

void W25Q64_WaitBusy(void)
{
	MySPI_Start();
	MySPI_SwapByte(W25Q64_READ_STATUS_REGISTER_1);
//	while((MySPI_SwapByte(W25Q64_DUMMY)&0x01)==0x01);
	uint8_t sta;
	while(1)
	{
		sta = MySPI_SwapByte(W25Q64_DUMMY);
		if( (sta & 0x01) == 0 )
		{
			break;
		}
	}
	MySPI_Stop();
}

//void W25Q64_PageProgram(uint32_t Address,uint8_t* DataArray,uint16_t Count)
//{
//	uint16_t i;
//	W25Q64_WriteEnable();
//	MySPI_Start();
//	MySPI_SwapByte(W25Q64_PAGE_PROGRAM);
//	MySPI_SwapByte(Address>>16);
//	MySPI_SwapByte(Address>>8);
//	MySPI_SwapByte(Address);
//	for(i=0;i<Count;i++)
//	{
//		MySPI_SwapByte(DataArray[i]);
//	}
//	MySPI_Stop();
//	
//	W25Q64_WaitBusy();
//}

// 参数说明：
// Address：要写到W25Q64的起始地址
// DataArray：你要写的字模数组首地址
// Count：总共要写多少个字节
void W25Q64_PageProgram(uint32_t Address,uint8_t* DataArray,uint32_t Count)
{
	uint32_t i;   // 循环变量，用来发一串字节
	// Address % 256：看当前地址在这一页里面是第几个位置
	// 一页一共256字节，pageRemain = 当前这一页还剩下多少空位可以写
	uint32_t pageRemain = 256 - (Address % 256);

	// while循环：只要还有字节没写完，就一直循环写
	while(Count > 0)
	{
		// 这次要写多长：剩下没写的数据Count 和 本页剩余空位pageRemain，取小的那个
		// 三目运算符：如果Count < pageRemain → writeLen=Count；否则writeLen=pageRemain
		uint32_t writeLen = (Count < pageRemain) ? Count : pageRemain;
		
		// ---------- 这一段就是一次标准页写流程（最多256字节） ----------
		W25Q64_WriteEnable();                // 发送写使能指令0x06，Flash默认不让写，必须先开权限
		MySPI_Start();                       // 拉低SS片选，开始SPI通信
		MySPI_SwapByte(W25Q64_PAGE_PROGRAM); // 发送页编程指令 0x02
		MySPI_SwapByte((Address >> 16) & 0xFF); // 地址第1个字节：高8位
		MySPI_SwapByte((Address >> 8) & 0xFF);  // 地址第2个字节：中间8位
		MySPI_SwapByte(Address & 0xFF);          // 地址第3个字节：低8位

		// 循环，把本次允许写的writeLen个字节挨个发给Flash
		for(i=0; i<writeLen; i++)
		{
			MySPI_SwapByte(DataArray[i]);
		}
		MySPI_Stop();                         // 拉高SS片选，结束这一次页写指令
		W25Q64_WaitBusy();                    // 等待Flash内部烧写完成，不忙再往下走
		// ---------------------------------------------------------------

		Address += writeLen;      // 地址往后移动writeLen个，准备下一段写入
		DataArray += writeLen;    // 数组指针往后挪，下一轮从后面的数据开始发
		Count -= writeLen;        // 剩余待写字节，减掉已经写完的数量

		pageRemain = 256;         // 换到新的一页了，新一页空位默认是满的256
	}
}


void W25Q64_SectorErase(uint32_t Address)
{
	W25Q64_WriteEnable();
	MySPI_Start();
	MySPI_SwapByte(W25Q64_BLOCK_ERASE_4KB);
	MySPI_SwapByte(Address>>16);
	MySPI_SwapByte(Address>>8);
	MySPI_SwapByte(Address);
	MySPI_Stop();
	
	W25Q64_WaitBusy();
}
	
void W25Q64_ChipErase(void)
{
	W25Q64_WriteEnable();
    MySPI_Start();
    MySPI_SwapByte(0xC7);
    MySPI_Stop();
    W25Q64_WaitBusy();
}


void W25Q64_ReadData(uint32_t Address,uint8_t* DataArray,uint32_t Count)
{
	uint16_t i;
	MySPI_Start();
	MySPI_SwapByte(W25Q64_READ_DATA);
	MySPI_SwapByte(Address>>16);
	MySPI_SwapByte(Address>>8);
	MySPI_SwapByte(Address);
	for(i=0;i<Count;i++)
	{
		DataArray[i]=MySPI_SwapByte(W25Q64_DUMMY);
	}
	MySPI_Stop();
}


















