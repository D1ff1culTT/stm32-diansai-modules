#include "ad9959.h"

/* 通道使能字节：bit4~7 对应 CH0~CH3 */
static const uint8_t CSR_DATA[4] = {0x10U, 0x20U, 0x40U, 0x80U};

/* 功能寄存器 2 默认值 */
static uint8_t FR2_DATA[2] = {0x20U, 0x00U};

/* 通道默认初始参数 */
uint32_t SinFre[4] = {3000U, 3000U, 3000U, 3000U};
uint32_t SinAmp[4] = {0U, 0U, 1023U, 0U};
uint32_t SinPhr[4] = {0U, 0U, 0U, 0U};

static void ad9959_set_profile_pin(uint8_t channel, GPIO_PinState state)
{
    switch (channel)
    {
    case 0:
        HAL_GPIO_WritePin(AD9959_P0_GPIO_Port, AD9959_P0_Pin, state);
        break;
    case 1:
        HAL_GPIO_WritePin(AD9959_P1_GPIO_Port, AD9959_P1_Pin, state);
        break;
    case 2:
        HAL_GPIO_WritePin(AD9959_P2_GPIO_Port, AD9959_P2_Pin, state);
        break;
    case 3:
        HAL_GPIO_WritePin(AD9959_P3_GPIO_Port, AD9959_P3_Pin, state);
        break;
    default:
        break;
    }
}

void delay1(uint32_t length)
{
    length = length * 12U;
    while (length--)
    {
        __NOP();
    }
}

void Intserve(void)
{
    AD9959_PWR_RESET;
    CS_SET;
    SCLK_RESET;
    UPDATE_RESET;
    PS0_RESET;
    PS1_RESET;
    PS2_RESET;
    PS3_RESET;
    SDIO0_RESET;
    SDIO1_RESET;
    SDIO2_RESET;
    SDIO3_RESET;
}

void IntReset(void)
{
    Reset_RESET;
    delay1(1);
    Reset_SET;
    delay1(30);
    Reset_RESET;
}

void IO_Update(void)
{
    UPDATE_RESET;
    delay1(2);
    UPDATE_SET;
    delay1(4);
    UPDATE_RESET;
}

void Init_AD9959(void)
{
    /* FR1[22:18]=0x14 (20倍频, 25MHz*20=500MHz), VCO gain=1 (high range), charge pump=75uA */
    uint8_t FR1_DATA[3] = {0xD0U, 0x00U, 0x00U};

    Intserve();
    IntReset();

    WriteData_AD9959(FR1_ADD, 3, FR1_DATA, 1);
    WriteData_AD9959(FR2_ADD, 2, FR2_DATA, 1);

    for (uint8_t ch = 0; ch < 4; ch++)
    {
        Write_frequence(ch, SinFre[ch]);
        Write_Phase(ch, (uint16_t)SinPhr[ch]);
        Write_Amplitude(ch, (uint16_t)SinAmp[ch]);
    }
}

/* 断线或切换同轴负载后调用，恢复 AD9959 内部寄存器并维持当前数组配置 */
void AD9959_Reinit(void)
{
    Init_AD9959();
}

void Channel_Select(uint8_t Channel)
{
    if (Channel > 3U)
    {
        AD9959_error();
        return;
    }
    WriteData_AD9959(CSR_ADD, 1, &CSR_DATA[Channel], 0);
}

void AD9959_error(void)
{
    /* 用户可根据需要覆盖或添加日志提示 */
}

void WriteData_AD9959(uint8_t RegisterAddress, uint8_t NumberofRegisters, const uint8_t *RegisterData, uint8_t update)
{
    if (RegisterData == NULL || NumberofRegisters == 0U)
    {
        return;
    }

    uint8_t control_value = RegisterAddress;

    SCLK_RESET;
    CS_RESET;
    for (uint8_t i = 0; i < 8; i++)
    {
        SCLK_RESET;
        if (control_value & 0x80U)
        {
            SDIO0_SET;
        }
        else
        {
            SDIO0_RESET;
        }
        SCLK_SET;
        control_value <<= 1;
    }
    SCLK_RESET;

    for (uint8_t idx = 0; idx < NumberofRegisters; idx++)
    {
        uint8_t value = RegisterData[idx];
        for (uint8_t i = 0; i < 8; i++)
        {
            SCLK_RESET;
            if (value & 0x80U)
            {
                SDIO0_SET;
            }
            else
            {
                SDIO0_RESET;
            }
            SCLK_SET;
            value <<= 1;
        }
        SCLK_RESET;
    }

    if (update != 0U)
    {
        IO_Update();
    }
    CS_SET;
}

void ReadData_AD9959(uint8_t RegisterAddress, uint8_t NumberofRegisters, uint8_t *RegisterData)
{
    if (RegisterData == NULL || NumberofRegisters == 0U)
    {
        return;
    }

    uint8_t control_value = (uint8_t)(RegisterAddress | 0x80U);
    GPIO_InitTypeDef GPIO_InitStruct = {0};

    CS_RESET;
    SCLK_RESET;
    delay1(4);
    for (uint8_t i = 0; i < 8; i++)
    {
        SCLK_RESET;
        if (control_value & 0x80U)
        {
            SDIO0_SET;
        }
        else
        {
            SDIO0_RESET;
        }
        SCLK_SET;
        control_value <<= 1;
        delay1(2);
    }
    SCLK_RESET;

    /* 切换 SDIO0 为输入读取数据 */
    GPIO_InitStruct.Pin = AD9959_SD0_Pin;
    GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
    HAL_GPIO_Init(AD9959_SD0_GPIO_Port, &GPIO_InitStruct);
    delay1(4);

    for (uint8_t idx = 0; idx < NumberofRegisters; idx++)
    {
        uint8_t value = 0;
        for (uint8_t i = 0; i < 8; i++)
        {
            value <<= 1;
            SCLK_SET;
            delay1(1);
            if (HAL_GPIO_ReadPin(AD9959_SD0_GPIO_Port, AD9959_SD0_Pin) == GPIO_PIN_SET)
            {
                value |= 0x01U;
            }
            SCLK_RESET;
            delay1(1);
        }
        RegisterData[idx] = value;
    }

    delay1(4);
    CS_SET;

    /* 恢复 SDIO0 为推挽输出 */
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull = GPIO_PULLDOWN;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
    HAL_GPIO_Init(AD9959_SD0_GPIO_Port, &GPIO_InitStruct);
}

void Freq2Word(double f, uint8_t *fWord)
{
    if (fWord == NULL)
    {
        return;
    }
    if (f < 0.0)
    {
        f = 0.0;
    }
    if (f > (AD9959_SYSCLK_HZ * 0.5))
    {
        f = AD9959_SYSCLK_HZ * 0.5;
    }
    uint32_t temp = (uint32_t)(f * (4294967296.0 / AD9959_SYSCLK_HZ) + 0.5);
    fWord[0] = (uint8_t)(temp >> 24);
    fWord[1] = (uint8_t)(temp >> 16);
    fWord[2] = (uint8_t)(temp >> 8);
    fWord[3] = (uint8_t)temp;
}

void Amp2Word(uint16_t A, uint8_t *AWord)
{
    if (AWord == NULL)
    {
        return;
    }
    if (A > 1023U)
    {
        A = 1023U;
    }
    uint16_t temp = (uint16_t)(A | 0x1000U); /* 使能幅度乘法器 */
    AWord[0] = 0x00U;
    AWord[1] = (uint8_t)(temp >> 8);
    AWord[2] = (uint8_t)temp;
}

void Phase2Word(uint16_t Phase, uint8_t *PWord)
{
    if (PWord == NULL)
    {
        return;
    }
    uint16_t temp = (uint16_t)(Phase & 0x3FFFU); /* 14-bit: 0~16383 -> 0°~360° */
    PWord[0] = (uint8_t)(temp >> 8);
    PWord[1] = (uint8_t)temp;
}

void Write_frequence(uint8_t Channel, uint32_t Freq)
{
    if (Channel > 3U)
    {
        AD9959_error();
        return;
    }
    if (Freq > (uint32_t)(AD9959_SYSCLK_HZ * 0.5))
    {
        Freq = (uint32_t)(AD9959_SYSCLK_HZ * 0.5);
        AD9959_error();
    }

    uint8_t cftw0_data[4];
    Freq2Word((double)Freq, cftw0_data);
    SinFre[Channel] = Freq;

    WriteData_AD9959(CSR_ADD, 1, &CSR_DATA[Channel], 1);
    WriteData_AD9959(CFTW0_ADD, 4, cftw0_data, 1);
}

void Write_Frequence(uint8_t Channel, uint32_t Freq)
{
    Write_frequence(Channel, Freq);
}

void Write_Amplitude(uint8_t Channel, uint16_t Ampli)
{
    if (Channel > 3U)
    {
        AD9959_error();
        return;
    }
    if (Ampli > 1023U)
    {
        Ampli = 1023U;
        AD9959_error();
    }

    uint8_t acr_data[3];
    Amp2Word(Ampli, acr_data);
    SinAmp[Channel] = Ampli;

    WriteData_AD9959(CSR_ADD, 1, &CSR_DATA[Channel], 1);
    WriteData_AD9959(ACR_ADD, 3, acr_data, 1);
}

/* 原始寄存器接口：Phase 范围 0~16383（对应 0°~360°） */
void Write_Phase(uint8_t Channel, uint16_t Phase)
{
    if (Channel > 3U)
    {
        AD9959_error();
        return;
    }

    uint8_t cpow0_data[2];
    Phase2Word(Phase, cpow0_data);
    SinPhr[Channel] = Phase & 0x3FFFU;

    WriteData_AD9959(CSR_ADD, 1, &CSR_DATA[Channel], 1);
    WriteData_AD9959(CPOW0_ADD, 2, cpow0_data, 1);
}

/* 角度接口：PhaseDeg 范围 0~360° */
void Write_PhaseDeg(uint8_t Channel, float PhaseDeg)
{
    while (PhaseDeg < 0.0f)
    {
        PhaseDeg += 360.0f;
    }
    while (PhaseDeg >= 360.0f)
    {
        PhaseDeg -= 360.0f;
    }
    uint16_t raw = (uint16_t)(PhaseDeg * (16384.0f / 360.0f) + 0.5f) & 0x3FFFU;
    Write_Phase(Channel, raw);
}

uint32_t Get_Freq(void)
{
    uint8_t data[4] = {0};
    ReadData_AD9959(CFTW0_ADD, 4, data);
    uint32_t word = ((uint32_t)data[0] << 24) |
                    ((uint32_t)data[1] << 16) |
                    ((uint32_t)data[2] << 8) |
                    (uint32_t)data[3];
    return (uint32_t)((double)word * (AD9959_SYSCLK_HZ / 4294967296.0) + 0.5);
}

uint16_t Get_Amp(void)
{
    uint8_t data[3] = {0};
    ReadData_AD9959(ACR_ADD, 3, data);
    return (uint16_t)((((uint16_t)data[1] << 8) | data[2]) & 0x03FFU);
}

/* 硬件线性扫频：time_ns 为每步驻留时间（单位 ns，最小步进 8 ns） */
void Sweep_Frequency(uint8_t Channel, uint32_t Start_Freq, uint32_t Stop_Freq, uint32_t Step, uint32_t time_ns, uint8_t NO_DWELL)
{
    if (Channel > 3U)
    {
        AD9959_error();
        return;
    }

    Channel_Select(Channel);
    ad9959_set_profile_pin(Channel, GPIO_PIN_RESET);

    uint8_t cfr_get[3] = {0};
    ReadData_AD9959(CFR_ADD, 3, cfr_get);
    uint8_t cfr_sweep[3] = {
        (uint8_t)(cfr_get[0] | 0x80U), /* AFP=10: Frequency modulation / linear sweep */
        (uint8_t)(cfr_get[1] | 0x40U), /* Enable linear sweep */
        cfr_get[2]
    };
    if (NO_DWELL)
    {
        cfr_sweep[1] |= 0x80U;
    }

    uint8_t fr1_sweep[3] = {0xD3U, 0x00U, 0x00U};
    WriteData_AD9959(CFR_ADD, 3, cfr_sweep, 0);
    WriteData_AD9959(FR1_ADD, 3, fr1_sweep, 0);

    uint8_t start_word[4], stop_word[4], step_word[4];
    Freq2Word((double)Start_Freq, start_word);
    Freq2Word((double)Stop_Freq, stop_word);
    Freq2Word((double)Step, step_word);

    uint32_t time_reg = time_ns / 8U;
    if (time_reg == 0U)
    {
        time_reg = 1U;
    }
    if (time_reg > 255U)
    {
        time_reg = 255U;
    }
    uint8_t lsrr_data[2] = {(uint8_t)time_reg, (uint8_t)time_reg};

    WriteData_AD9959(CFTW0_ADD, 4, start_word, 0);
    WriteData_AD9959(CW1_ADD, 4, stop_word, 0);
    WriteData_AD9959(RDW_ADD, 4, step_word, 0);
    WriteData_AD9959(FDW_ADD, 4, step_word, 0);
    WriteData_AD9959(LSRR_ADD, 2, lsrr_data, 1);

    ad9959_set_profile_pin(Channel, GPIO_PIN_SET);
}

void Stop_AD9959(void)
{
    uint8_t cfr_data[3] = {0};
    ReadData_AD9959(CFR_ADD, 3, cfr_data);
    cfr_data[0] |= 0x02U;
    WriteData_AD9959(CFR_ADD, 3, cfr_data, 1);
}

void SET_2FSK(uint8_t Channel, double f_start, double f_stop)
{
    if (Channel > 3U)
    {
        AD9959_error();
        return;
    }

    uint8_t f_start_word[4];
    uint8_t f_stop_word[4];
    uint8_t cfr_data[3] = {0x80U, 0x23U, 0x30U};
    uint8_t fr1_data[3] = {0xD0U, 0x00U, 0x00U};

    Channel_Select(Channel);
    WriteData_AD9959(FR1_ADD, 3, fr1_data, 0);
    WriteData_AD9959(CFR_ADD, 3, cfr_data, 0);

    Freq2Word(f_start, f_start_word);
    Freq2Word(f_stop, f_stop_word);
    WriteData_AD9959(CFTW0_ADD, 4, f_start_word, 0);
    WriteData_AD9959(CW1_ADD, 4, f_stop_word, 1);
}

void SET_2ASK(uint8_t Channel, double f, uint16_t A_start, uint16_t A_stop)
{
    if (Channel > 3U)
    {
        AD9959_error();
        return;
    }
    if (A_stop > 1023U)
    {
        A_stop = 1023U;
    }

    uint8_t f_word[4];
    uint8_t a_start_word[3];
    uint8_t a_stop_word[4] = {0x00U, 0x00U, 0x00U, 0x00U};
    uint8_t cfr_data[3] = {0x40U, 0x03U, 0x30U};
    uint8_t fr1_data[3] = {0xD0U, 0x00U, 0x00U};

    Amp2Word(A_start, a_start_word);

    /* CW1 高 10 位 [31:22] 存放幅度值 */
    uint32_t temp = ((uint32_t)(A_stop & 0x03FFU)) << 22;
    a_stop_word[0] = (uint8_t)(temp >> 24);
    a_stop_word[1] = (uint8_t)(temp >> 16);
    a_stop_word[2] = (uint8_t)(temp >> 8);
    a_stop_word[3] = (uint8_t)temp;

    Freq2Word(f, f_word);

    Channel_Select(Channel);
    WriteData_AD9959(FR1_ADD, 3, fr1_data, 0);
    WriteData_AD9959(CFR_ADD, 3, cfr_data, 0);
    WriteData_AD9959(ACR_ADD, 3, a_start_word, 0);
    WriteData_AD9959(CW1_ADD, 4, a_stop_word, 0);
    WriteData_AD9959(CFTW0_ADD, 4, f_word, 1);
}
