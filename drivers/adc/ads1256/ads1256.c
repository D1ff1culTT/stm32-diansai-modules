#include "ads1256.h"

#define ADS1256_DRDY_TIMEOUT_LOOPS 400000UL

/* 模块内部微秒延时（基于 SysTick，避免依赖外部 delay_us 与主频假设） */
static void ads1256_delay_us(uint32_t us)
{
    uint32_t ticks = us * (SystemCoreClock / 1000000UL);
    uint32_t told = SysTick->VAL;
    uint32_t tcnt = 0;

    while (tcnt < ticks)
    {
        uint32_t tnow = SysTick->VAL;
        if (tnow != told)
        {
            if (tnow < told)
            {
                tcnt += told - tnow;
            }
            else
            {
                tcnt += SysTick->LOAD - tnow + told;
            }
            told = tnow;
        }
    }
}

/* 等待 DRDY 拉低（返回 0 成功，-1 超时） */
static int ads1256_wait_drdy(void)
{
    for (uint32_t i = 0; i < ADS1256_DRDY_TIMEOUT_LOOPS; i++)
    {
        if (ADS1256_DRDY_READ == 0U)
        {
            return 0;
        }
    }
    return -1;
}

static int32_t ads1256_read_data_raw(void)
{
    uint32_t read = 0;

    ADS1256_SendCommand(ADS1256_CMD_RDATA);
    ads1256_delay_us(5);

    /* 读取 24 位有符号结果（MSB 在前） */
    read = ((uint32_t)ADS1256_ReadByte() << 16);
    read |= ((uint32_t)ADS1256_ReadByte() << 8);
    read |= (uint32_t)ADS1256_ReadByte();

    /* 符号扩展至 32 位有符号整数 */
    if (read & 0x00800000UL)
    {
        read |= 0xFF000000UL;
    }
    return (int32_t)read;
}

int ADS1256_Init(void)
{
    ADS1256_CS_SET;
    ads1256_delay_us(10);
    ADS1256_SCLK_RESET;
    ads1256_delay_us(10);
    ADS1256_DIN_RESET;
    ads1256_delay_us(10);

    /* 硬件复位脉冲 */
    ADS1256_RESET_RESET;
    ads1256_delay_us(10);
    ADS1256_RESET_SET;
    ads1256_delay_us(100);

    ADS1256_CS_RESET;
    ads1256_delay_us(2);
    if (ads1256_wait_drdy() != 0)
    {
        ADS1256_CS_SET;
        return -1;
    }

    ADS1256_WriteToRegister(ADS1256_STATUS, 0x06U); /* 使能自动校准与输入缓冲 */
    ADS1256_WriteToRegister(ADS1256_ADCON,  ADS1256_GAIN_1);
    ADS1256_WriteToRegister(ADS1256_DRATE,  ADS1256_DRATE_30000SPS);
    ADS1256_WriteToRegister(ADS1256_IO,     0x00U);
    ADS1256_WriteToRegister(ADS1256_MUX,    (uint8_t)(ADS1256_MUXP_AIN0 | ADS1256_MUXN_AINCOM));

    ADS1256_CS_RESET;
    ADS1256_SendCommand(ADS1256_CMD_SELFCAL);
    ads1256_wait_drdy();
    ADS1256_SendCommand(ADS1256_CMD_SYNC);
    ads1256_delay_us(5);
    ADS1256_WriteByte(ADS1256_CMD_WAKEUP);
    ads1256_delay_us(25);
    ADS1256_CS_SET;

    ADS1256_SCLK_RESET;
    ADS1256_DIN_RESET;
    return 0;
}

void ADS1256_WriteByte(uint8_t data)
{
    for (uint8_t i = 0; i < 8; i++)
    {
        if (data & 0x80U)
        {
            ADS1256_DIN_SET;
        }
        else
        {
            ADS1256_DIN_RESET;
        }
        ADS1256_SCLK_SET;
        ads1256_delay_us(1);
        data <<= 1;
        ADS1256_SCLK_RESET;
        ads1256_delay_us(1);
    }
}

uint8_t ADS1256_ReadByte(void)
{
    uint8_t dat = 0;
    ADS1256_SCLK_RESET;
    for (uint8_t i = 0; i < 8; i++)
    {
        ADS1256_SCLK_SET;
        ads1256_delay_us(2);
        dat <<= 1;
        ADS1256_SCLK_RESET;
        if (ADS1256_DOUT_READ)
        {
            dat |= 0x01U;
        }
        ads1256_delay_us(2);
    }
    return dat;
}

void ADS1256_SendCommand(uint8_t command)
{
    ads1256_delay_us(1);
    ads1256_wait_drdy();
    ADS1256_WriteByte(command);
}

void ADS1256_WriteToRegister(uint8_t address, uint8_t data)
{
    ADS1256_CS_RESET;
    ads1256_wait_drdy();
    ADS1256_WriteByte((uint8_t)(ADS1256_CMD_WREG | (address & 0x0FU)));
    ADS1256_WriteByte(0x00U); /* 仅写 1 个寄存器 */
    ADS1256_WriteByte(data);
    ads1256_delay_us(2);
    ADS1256_CS_SET;
}

uint8_t ADS1256_ReadReg(uint8_t reg_id)
{
    uint8_t read = 0;

    ADS1256_CS_RESET;
    ads1256_wait_drdy();
    ADS1256_WriteByte((uint8_t)(ADS1256_CMD_RREG | (reg_id & 0x0FU)));
    ADS1256_WriteByte(0x00U); /* 仅读 1 个寄存器 */
    ads1256_delay_us(5);
    read = ADS1256_ReadByte();
    ADS1256_CS_SET;

    return read;
}

int32_t ADS1256_GetAdc(void)
{
    int32_t data = 0;
    ADS1256_CS_RESET;
    data = ads1256_read_data_raw();
    ads1256_delay_us(5);
    ADS1256_CS_SET;
    return data;
}

uint8_t ADS1256_ReadChipID(void)
{
    ads1256_wait_drdy();
    return (uint8_t)(ADS1256_ReadReg(ADS1256_STATUS) >> 4);
}

/**
 * @brief 将 24 位有符号原始码值换算为电压（单位：V）
 * @param raw   24 位符号扩展后的原始值
 * @param vref  参考电压（常见为 2.5f）
 * @param gain  PGA 放大倍数（1/2/4/8/16/32/64）
 */
float ADS1256_RawToVoltage(int32_t raw, float vref, uint8_t gain)
{
    if (gain == 0U)
    {
        gain = 1U;
    }
    return ((float)raw * (2.0f * vref)) / ((float)gain * 8388607.0f);
}

/**
 * @brief 切换通道并读取电压值（默认 Vref=2.5V, Gain=1，单位：V）
 */
float ADS1256_GetAdc_Channel(uint8_t channel_addr)
{
    ADS1256_WriteToRegister(ADS1256_MUX, channel_addr);
    HAL_Delay(2);
    int32_t raw = ADS1256_GetAdc();
    return ADS1256_RawToVoltage(raw, ADS1256_VREF_DEFAULT, 1U);
}
