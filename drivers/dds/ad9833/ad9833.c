/*************************************************************************************
 * Title    : Analog Devices AD9833 DDS Wave Generator Library for STM32 Using HAL
 * Author   : Bardia Alikhan Afshar <bardia.a.afshar@gmail.com>
 * Software : IAR Embedded Workbench for ARM / Keil MDK-ARM
 * Hardware : Any STM32 device
 *************************************************************************************/
#include "ad9833.h"

/* ------------------- Module Variables ---------------- */
static uint16_t FRQLW = 0;      /* LSB of Frequency Tuning Word */
static uint16_t FRQHW = 0;      /* MSB of Frequency Tuning Word */
static uint16_t phaseVal = 0;   /* Phase Tuning Value */
static uint8_t WKNOWN = SIN;    /* Current Waveform Selection */

static uint16_t ad9833_wave_word(uint8_t wave)
{
    switch (wave)
    {
    case SQR:
        return 0x2028U; /* Square wave (OPBITEN=1, DIV2=1) */
    case TRI:
        return 0x2002U; /* Triangle wave (MODE=1) */
    case SIN:
    default:
        return 0x2000U; /* Sinusoidal wave */
    }
}

/* ---------------- Software SPI Function ---------------- */
static void writeSPI(uint16_t word, AD9833_Typedef AD9833)
{
    for (uint8_t i = 0; i < 16; i++)
    {
        if (word & 0x8000U)
        {
            HAL_GPIO_WritePin(AD9833.PORT, AD9833.DATA, GPIO_PIN_SET);
        }
        else
        {
            HAL_GPIO_WritePin(AD9833.PORT, AD9833.DATA, GPIO_PIN_RESET);
        }
        ASM_NOP();
        HAL_GPIO_WritePin(AD9833.PORT, AD9833.SCK, GPIO_PIN_RESET); /* Valid on falling edge */
        ASM_NOP();
        HAL_GPIO_WritePin(AD9833.PORT, AD9833.SCK, GPIO_PIN_SET);
        word <<= 1;
    }
    HAL_GPIO_WritePin(AD9833.PORT, AD9833.DATA, GPIO_PIN_RESET);
    ASM_NOP();
}

/* ---------------- Sets Output Wave Type ---------------- */
void AD9833_SetWave(uint16_t Wave, AD9833_Typedef AD9833)
{
    if (Wave > TRI)
    {
        return;
    }

    WKNOWN = (uint8_t)Wave;
    HAL_GPIO_WritePin(AD9833.PORT, AD9833.SS, GPIO_PIN_RESET);
    writeSPI(ad9833_wave_word(WKNOWN), AD9833);
    HAL_GPIO_WritePin(AD9833.PORT, AD9833.SS, GPIO_PIN_SET);
}

/* ------- Sets Wave Frequency (Hz) & Phase (Degree) in FREQ0 & PHASE0 ------- */
void AD9833_SetWaveData(float Frequency, float Phase, AD9833_Typedef AD9833)
{
    ASM_NOP();

    /* Tuning Word for Phase (0 - 360 degree) */
    if (Phase < 0.0f)
    {
        Phase = 0.0f;
    }
    if (Phase > 360.0f)
    {
        Phase = 360.0f;
    }
    phaseVal = (uint16_t)(((uint32_t)(Phase * (4096.0f / 360.0f)) & 0x0FFFU) | 0xC000U);

    /* Tuning Word for Frequency (28-bit) */
    if (Frequency < 0.0f)
    {
        Frequency = 0.0f;
    }
    uint32_t freq = (uint32_t)(((double)Frequency * 268435456.0) / (double)FMCLK + 0.5);
    FRQHW = (uint16_t)(((freq & 0x0FFFC000UL) >> 14) | 0x4000UL); /* FREQ0 MSB */
    FRQLW = (uint16_t)((freq & 0x00003FFFUL) | 0x4000UL);         /* FREQ0 LSB */

    /* Write registers */
    HAL_GPIO_WritePin(AD9833.PORT, AD9833.DATA, GPIO_PIN_SET);
    HAL_GPIO_WritePin(AD9833.PORT, AD9833.SCK, GPIO_PIN_SET);
    HAL_GPIO_WritePin(AD9833.PORT, AD9833.SS, GPIO_PIN_SET);
    HAL_GPIO_WritePin(AD9833.PORT, AD9833.SS, GPIO_PIN_RESET);

    ASM_NOP();
    writeSPI(0x2100U, AD9833);                  /* B28=1, RESET=1 */
    writeSPI(FRQLW, AD9833);
    writeSPI(FRQHW, AD9833);
    writeSPI(phaseVal, AD9833);
    writeSPI(ad9833_wave_word(WKNOWN), AD9833); /* Clear RESET & restore waveform mode */
    ASM_NOP();
    HAL_GPIO_WritePin(AD9833.PORT, AD9833.SS, GPIO_PIN_SET);
    ASM_NOP();
}
