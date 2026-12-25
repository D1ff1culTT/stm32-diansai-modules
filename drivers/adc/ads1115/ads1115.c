#include "ads1115.h"

ADS1115_InitTypeDefine ADS1115_ADDR_GND;
ADS1115_InitTypeDefine ADS1115_ADDR_VDD;

void ADS1115_Init(void)
{
    /* 预留：如使用非默认 I2C 初始化流程可在此补充 */
}

/**
 * @brief 配置 ADS1115 为单次转换模式（默认 ±4.096V, 475 SPS, 通道 0）
 */
void ADS1115_UserConfig_SingleConver(ADS1115_InitTypeDefine *ADS1115_InitStruct, ADS1115_ADDRESS ADDRESS)
{
    if (ADS1115_InitStruct == NULL)
    {
        return;
    }
    ADS1115_InitStruct->OS = ADS1115_OS_SingleConverStart;
    ADS1115_InitStruct->MUX = ADS1115_MUX_Channel_0;
    ADS1115_InitStruct->PGA = ADS1115_PGA_4096;
    ADS1115_InitStruct->MODE = ADS1115_MODE_SingleConver;
    ADS1115_InitStruct->DataRate = ADS1115_DataRate_475;
    ADS1115_InitStruct->COMP_MODE = ADS1115_COMP_MODE_0;
    ADS1115_InitStruct->COMP_POL = ADS1115_COMP_POL_0;
    ADS1115_InitStruct->COMP_LAT = ADS1115_COMP_LAT_0;
    ADS1115_InitStruct->COMP_QUE = ADS1115_COMP_QUE_3;
    ADS1115_InitStruct->ADDRESS = ADDRESS;
    ADS1115_InitStruct->CHANNEL = ADS1115_CHANNEL0;
    ADS1115_Config(ADS1115_InitStruct);
}

/**
 * @brief 配置 ADS1115 为连续转换模式（默认 ±6.144V, 475 SPS, 通道 0）
 */
void ADS1115_UserConfig_ContinuConver(ADS1115_InitTypeDefine *ADS1115_InitStruct, ADS1115_ADDRESS ADDRESS)
{
    if (ADS1115_InitStruct == NULL)
    {
        return;
    }
    ADS1115_InitStruct->OS = ADS1115_OS_OperationalStatus;
    ADS1115_InitStruct->MUX = ADS1115_MUX_Channel_0;
    ADS1115_InitStruct->PGA = ADS1115_PGA_6144;
    ADS1115_InitStruct->MODE = ADS1115_MODE_ContinuConver;
    ADS1115_InitStruct->DataRate = ADS1115_DataRate_475;
    ADS1115_InitStruct->COMP_MODE = ADS1115_COMP_MODE_0;
    ADS1115_InitStruct->COMP_POL = ADS1115_COMP_POL_0;
    ADS1115_InitStruct->COMP_LAT = ADS1115_COMP_LAT_0;
    ADS1115_InitStruct->COMP_QUE = ADS1115_COMP_QUE_3;
    ADS1115_InitStruct->ADDRESS = ADDRESS;
    ADS1115_InitStruct->CHANNEL = ADS1115_CHANNEL0;
    ADS1115_Config(ADS1115_InitStruct);
}

/**
 * @brief 将配置写入 ADS1115 CONFIG 寄存器
 */
void ADS1115_Config(ADS1115_InitTypeDefine *ADS1115_InitStruct)
{
    if (ADS1115_InitStruct == NULL)
    {
        return;
    }

    uint16_t config = (uint16_t)(
        ADS1115_InitStruct->OS |
        ADS1115_InitStruct->MUX |
        ADS1115_InitStruct->PGA |
        ADS1115_InitStruct->MODE |
        ADS1115_InitStruct->DataRate |
        ADS1115_InitStruct->COMP_MODE |
        ADS1115_InitStruct->COMP_POL |
        ADS1115_InitStruct->COMP_LAT |
        ADS1115_InitStruct->COMP_QUE
    );

    uint8_t write_buf[3];
    write_buf[0] = ADS1115_Pointer_ConfigReg;
    write_buf[1] = (uint8_t)((config >> 8) & 0xFFU);
    write_buf[2] = (uint8_t)(config & 0xFFU);

    HAL_I2C_Master_Transmit(&ADS1115_I2C_HANDLE, ADS1115_InitStruct->ADDRESS, write_buf, 3U, 100U);
}

/**
 * @brief 读取当前通道的 16 位有符号原始采样值
 */
void ADS1115_ReadRawData(ADS1115_InitTypeDefine *ADS1115_InitStruct)
{
    if (ADS1115_InitStruct == NULL || ADS1115_InitStruct->CHANNEL >= ADS1115_MAX_CHANNEL)
    {
        return;
    }

    uint8_t reg_ptr = ADS1115_Pointer_ConverReg;
    uint8_t result[2] = {0};

    /* 仅发送 1 字节转换寄存器地址（修复原代码 length=3 越界 Bug） */
    if (HAL_I2C_Master_Transmit(&ADS1115_I2C_HANDLE, ADS1115_InitStruct->ADDRESS, &reg_ptr, 1U, 100U) != HAL_OK)
    {
        return;
    }
    if (HAL_I2C_Master_Receive(&ADS1115_I2C_HANDLE, ADS1115_InitStruct->ADDRESS, result, 2U, 100U) != HAL_OK)
    {
        return;
    }

    ADS1115_InitStruct->ADS1115_RawData[ADS1115_InitStruct->CHANNEL] =
        (int16_t)(((uint16_t)result[0] << 8) | result[1]);
}

/**
 * @brief 按当前 CHANNEL 字段更新 ADS1115 输入多路复用器
 */
void ADS1115_ScanChannel(ADS1115_InitTypeDefine *ADS1115_InitStruct)
{
    if (ADS1115_InitStruct == NULL)
    {
        return;
    }

    switch (ADS1115_InitStruct->CHANNEL)
    {
    case ADS1115_CHANNEL0:
        ADS1115_InitStruct->MUX = ADS1115_MUX_Channel_0;
        break;
    case ADS1115_CHANNEL1:
        ADS1115_InitStruct->MUX = ADS1115_MUX_Channel_1;
        break;
    case ADS1115_CHANNEL2:
        ADS1115_InitStruct->MUX = ADS1115_MUX_Channel_2;
        break;
    case ADS1115_CHANNEL3:
        ADS1115_InitStruct->MUX = ADS1115_MUX_Channel_3;
        break;
    default:
        return;
    }

    ADS1115_Config(ADS1115_InitStruct);
}

/**
 * @brief 按当前 PGA 量程将原始数据转换为电压值（单位：mV）
 */
void ADS1115_RawDataToVoltage(ADS1115_InitTypeDefine *ADS1115_InitStruct)
{
    if (ADS1115_InitStruct == NULL || ADS1115_InitStruct->CHANNEL >= ADS1115_MAX_CHANNEL)
    {
        return;
    }

    float lsb_mv = 0.0f;
    switch (ADS1115_InitStruct->PGA)
    {
    case ADS1115_PGA_0256:
        lsb_mv = 0.0078125f;
        break;
    case ADS1115_PGA_0512:
        lsb_mv = 0.015625f;
        break;
    case ADS1115_PGA_1024:
        lsb_mv = 0.03125f;
        break;
    case ADS1115_PGA_2048:
        lsb_mv = 0.0625f;
        break;
    case ADS1115_PGA_4096:
        lsb_mv = 0.125f;
        break;
    case ADS1115_PGA_6144:
        lsb_mv = 0.1875f;
        break;
    default:
        lsb_mv = 0.0f;
        break;
    }

    ADS1115_InitStruct->ADS1115_Vol[ADS1115_InitStruct->CHANNEL] =
        (float)ADS1115_InitStruct->ADS1115_RawData[ADS1115_InitStruct->CHANNEL] * lsb_mv;
}

/**
 * @brief 读取当前通道并换算电压（mV）
 */
void ADS1115_GetVoltage(ADS1115_InitTypeDefine *ADS1115_InitStruct)
{
    ADS1115_ReadRawData(ADS1115_InitStruct);
    ADS1115_RawDataToVoltage(ADS1115_InitStruct);
}

/**
 * @brief 轮询读取当前通道（丢弃前 2 次采样以消除切换毛刺）并切换至下一通道
 */
void ADS1115_RefreshAllChannel(ADS1115_InitTypeDefine *ADS1115_InitStruct)
{
    if (ADS1115_InitStruct == NULL)
    {
        return;
    }

    ADS1115_ReadRawData(ADS1115_InitStruct);
    ADS1115_ReadRawData(ADS1115_InitStruct);
    ADS1115_ReadRawData(ADS1115_InitStruct);
    ADS1115_RawDataToVoltage(ADS1115_InitStruct);

    ADS1115_InitStruct->CHANNEL++;
    if (ADS1115_InitStruct->CHANNEL >= ADS1115_MAX_CHANNEL)
    {
        ADS1115_InitStruct->CHANNEL = ADS1115_CHANNEL0;
    }

    ADS1115_ScanChannel(ADS1115_InitStruct);
}

void ADS1115_SetChannel(ADS1115_InitTypeDefine *ADS1115_InitStruct, uint8_t num)
{
    if (ADS1115_InitStruct == NULL || num >= ADS1115_MAX_CHANNEL)
    {
        return;
    }

    ADS1115_InitStruct->CHANNEL = (ADS1115_CHANNEL)num;
    ADS1115_ScanChannel(ADS1115_InitStruct);
}
