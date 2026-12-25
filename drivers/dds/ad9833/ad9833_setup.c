#include "ad9833_setup.h"

void AD9833_Init(AD9833_Typedef AD9833)
{
    /* Set all AD9833 control pins to idle High */
    HAL_GPIO_WritePin(AD9833.PORT, AD9833.DATA, GPIO_PIN_SET);
    HAL_GPIO_WritePin(AD9833.PORT, AD9833.SCK, GPIO_PIN_SET);
    HAL_GPIO_WritePin(AD9833.PORT, AD9833.SS, GPIO_PIN_SET);

    /* Default output: 10 kHz sine wave, 0 deg phase */
    AD9833_SetWave(SIN, AD9833);
    AD9833_SetWaveData(10000.0f, 0.0f, AD9833);
}
