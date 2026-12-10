#include <stdbool.h>
#include <stdint.h>
#include "stm32f10x.h"
#include "Delay.h"
#include "usart.h"
#include <stdio.h>
#include "cpu_tick.h"

#define I2C_CHECK_EVENT(EVENT, TIMEOUT) \
    do { \
        uint32_t timeout = TIMEOUT; \
        while (!I2C_CheckEvent(I2C2, EVENT) && timeout > 0) { \
         cpu_delay_ms(10); \
            timeout -= 10; \
        } \
        if (timeout <= 0) \
            return false; \
    } while (0)\



static bool aht20_write(uint8_t data[], uint32_t length);
static bool aht20_read(uint8_t data[], uint32_t length);
static bool aht20_is_ready(void);
static bool aht20_read_status(uint8_t *status);
static bool aht20_is_busy(void);
bool I2C2_BusRecovery(void);
	
 bool I2C2_BusRecovery(void)
{
    GPIO_InitTypeDef GPIO_InitStruct;

    //1. 复位、关闭I2C2外设，释放引脚控制权
    RCC_APB1PeriphResetCmd(RCC_APB1Periph_I2C2, ENABLE);
   cpu_delay_ms(1);
    RCC_APB1PeriphResetCmd(RCC_APB1Periph_I2C2, DISABLE);
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_I2C2, DISABLE);

    //2. PB10 PB11切换为普通开漏输出Out_OD，不再是复用开漏AF_OD
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);
    GPIO_InitStruct.GPIO_Pin = GPIO_Pin_10 | GPIO_Pin_11;
    GPIO_InitStruct.GPIO_Mode = GPIO_Mode_Out_OD;   //普通开漏！
    GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOB, &GPIO_InitStruct);

    //总线空闲先拉高
    GPIO_SetBits(GPIOB, GPIO_Pin_10 | GPIO_Pin_11);
   cpu_delay_us(10);

    //3. 输出9个SCL时钟脉冲
    for(uint8_t i=0; i<9; i++)
    {
        GPIO_ResetBits(GPIOB, GPIO_Pin_10);  //SCL拉低
        cpu_delay_us(5);
        GPIO_SetBits(GPIOB, GPIO_Pin_10);    //SCL拉高
        cpu_delay_us(5);
    }

    //4. 手动产生STOP时序：SDA低 → SCL高 → SDA高
    GPIO_ResetBits(GPIOB, GPIO_Pin_11);   //SDA=0
    cpu_delay_us(5);
    GPIO_SetBits(GPIOB, GPIO_Pin_10);     //SCL=1
    cpu_delay_us(5);
    GPIO_SetBits(GPIOB, GPIO_Pin_11);     //SDA=1
    cpu_delay_us(10);

    //5. 检查总线是否已经空闲，SDA、SCL都为高
    if( GPIO_ReadInputDataBit(GPIOB,GPIO_Pin_10)==0 || GPIO_ReadInputDataBit(GPIOB,GPIO_Pin_11)==0 )
    {
        return false; //恢复失败，SDA依旧被拉死
    }

    //=====这里交给调用方：重新初始化I2C2（切回AF_OD、开I2C2时钟，I2C_Init、I2C_Cmd(ENABLE)）=====
    return true;
}

bool aht20_init(void)
{
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);
	
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_I2C2, ENABLE);
    
	
	 GPIO_InitTypeDef GPIO_InitStruct;
	 GPIO_InitStruct.GPIO_Pin = GPIO_Pin_10 | GPIO_Pin_11;
    GPIO_InitStruct.GPIO_Mode = GPIO_Mode_AF_OD;   //F1复用开漏
    GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOB, &GPIO_InitStruct);
	
//	RCC_APB1PeriphResetCmd(RCC_APB1Periph_I2C2, ENABLE);
//    RCC_APB1PeriphResetCmd(RCC_APB1Periph_I2C2, DISABLE);//AI添加的，为了解决复位之后初始化失败
	
	I2C_InitTypeDef I2C_InitStruct;
    I2C_StructInit(&I2C_InitStruct);
    I2C_InitStruct.I2C_ClockSpeed = 100000;
    I2C_InitStruct.I2C_Mode = I2C_Mode_I2C;
    I2C_InitStruct.I2C_DutyCycle = I2C_DutyCycle_2;
    I2C_InitStruct.I2C_OwnAddress1 = 0x00;
    I2C_InitStruct.I2C_Ack = I2C_Ack_Enable;
    I2C_InitStruct.I2C_AcknowledgedAddress = I2C_AcknowledgedAddress_7bit;
    I2C_Init(I2C2, &I2C_InitStruct);

   I2C_Cmd(I2C2, ENABLE);
   
    
    cpu_delay_ms(40);
    if (aht20_is_ready())
    {
        return true;
    }
    
    //AHT20校准命令 0xBE 0x08 0x00
    if (!aht20_write((uint8_t[]){0xBE, 0x08, 0x00}, 3))
    {
		
        return false;
    }
    
    for (uint32_t t = 0; t < 20; t++)
    {
       cpu_delay_ms(5);
        if (aht20_is_ready())
        {
            return true;
        }
    }
    
    return false;
}

static bool aht20_write(uint8_t data[], uint32_t length)
{
    I2C_AcknowledgeConfig(I2C2, ENABLE);
    I2C_GenerateSTART(I2C2, ENABLE);
    I2C_CHECK_EVENT(I2C_EVENT_MASTER_MODE_SELECT, 1000);
    I2C_Send7bitAddress(I2C2, 0x70, I2C_Direction_Transmitter);
    I2C_CHECK_EVENT(I2C_EVENT_MASTER_TRANSMITTER_MODE_SELECTED, 1000);
    for (uint32_t i = 0; i < length; i++)
    {
		
        I2C_SendData(I2C2, data[i]);
        I2C_CHECK_EVENT(I2C_EVENT_MASTER_BYTE_TRANSMITTING, 1000);
    }
    I2C_GenerateSTOP(I2C2, ENABLE);
    
    return true;
}

static bool aht20_read(uint8_t data[], uint32_t length)
{
    I2C_AcknowledgeConfig(I2C2, ENABLE);
    I2C_GenerateSTART(I2C2, ENABLE);
    I2C_CHECK_EVENT(I2C_EVENT_MASTER_MODE_SELECT, 1000);
    I2C_Send7bitAddress(I2C2, 0x70, I2C_Direction_Receiver);
    I2C_CHECK_EVENT(I2C_EVENT_MASTER_RECEIVER_MODE_SELECTED, 1000);
    for (uint32_t i = 0; i < length; i++)
    {
        if (i == length - 1)
            I2C_AcknowledgeConfig(I2C2, DISABLE);
        I2C_CHECK_EVENT(I2C_EVENT_MASTER_BYTE_RECEIVED, 1000);
        data[i] = I2C_ReceiveData(I2C2);
    }
    I2C_GenerateSTOP(I2C2, ENABLE);
    
    return true;
}

static bool aht20_read_status(uint8_t *status)
{
    uint8_t cmd = 0x71;
    if (!aht20_write(&cmd, 1))
        return false;
    if (!aht20_read(status, 1))
        return false;
    
    return true;
}

static bool aht20_is_busy(void)
{
    uint8_t status;
    if (!aht20_read_status(&status))
        return false;
    return (status & 0x80) != 0;
}

static bool aht20_is_ready(void)
{
    uint8_t status;
    if (!aht20_read_status(&status))
        return false;
    return (status & 0x08) != 0;
}

bool aht20_start_measurement(void)
{
    return aht20_write((uint8_t[]){0xAC, 0x33, 0x00}, 3);
}

bool aht20_wait_for_measurement(void)
{
    for (uint32_t t = 0; t < 20; t++)
    {
        cpu_delay_ms(10);
        if (!aht20_is_busy())
        {
            return true;
        }
    }
    return false;
}

bool aht20_read_measurement(float *temperature, float *humidity)
{
    uint8_t data[6];
    if (!aht20_read(data, 6))
        return false;
    
    uint32_t raw_humidity = ((uint32_t)data[1] << 12) | 
                            ((uint32_t)data[2] << 4) | 
                            ((uint32_t)(data[3] &0xF0) >> 4);
    uint32_t raw_temperature = ((uint32_t)(data[3] & 0x0F) << 16) | 
                               ((uint32_t)data[4] << 8) | 
                               ((uint32_t)data[5]);
    
    *humidity = (float)raw_humidity * 100.0f / (float)0x100000;
    *temperature = (float)raw_temperature * 200.0f / (float)0x100000 - 50.0f;
    
    return true;
}

void Aht20_Unlock(void)
{
	I2C2_BusRecovery();
	cpu_delay_ms(50);
	aht20_init();
}


