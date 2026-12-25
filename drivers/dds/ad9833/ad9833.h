/*************************************************************************************
 * Title    : Analog Devices AD9833 DDS Wave Generator Library for STM32 Using HAL
 * Author   : Bardia Alikhan Afshar <bardia.a.afshar@gmail.com>
 * Software : IAR Embedded Workbench for ARM / Keil MDK-ARM
 * Hardware : Any STM32 device
 *
 * Modified : Cleaned up for STM32CubeMX HAL reuse (phase/freq calculation fixes,
 *            preserve waveform mode after frequency update, UTF-8 encoding).
 *************************************************************************************/
#ifndef __AD9833_H__
#define __AD9833_H__

#include <math.h>
#include <stdint.h>
#include "main.h"

/* ------------------------- Defines ------------------------- */
#ifndef FMCLK
#define FMCLK 25000000UL        /* Master Clock on AD9833 (Hz) */
#endif

#ifndef ASM_NOP
#define ASM_NOP() HAL_Delay(1)  /* Users may override with a us-level delay */
#endif

typedef struct
{
    GPIO_TypeDef *PORT;
    uint16_t DATA;
    uint16_t SCK;
    uint16_t SS;
} AD9833_Typedef;

enum WaveType
{
    SIN = 0,
    SQR = 1,
    TRI = 2
};

/* ------------------------ Functions ------------------------ */
void AD9833_SetWave(uint16_t Wave, AD9833_Typedef AD9833);
void AD9833_SetWaveData(float Frequency, float Phase, AD9833_Typedef AD9833);

#endif /* __AD9833_H__ */
