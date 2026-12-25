#ifndef __AD9959_H__
#define __AD9959_H__

#include "main.h"
#include <stdint.h>

/* AD9959 寄存器地址定义 */
#define CSR_ADD   0x00  /* Channel Select Register (1 Byte) */
#define FR1_ADD   0x01  /* Function Register 1 (3 Bytes) */
#define FR2_ADD   0x02  /* Function Register 2 (2 Bytes) */
#define CFR_ADD   0x03  /* Channel Function Register (3 Bytes) */
#define CFTW0_ADD 0x04  /* Channel Frequency Tuning Word 0 (4 Bytes) */
#define CPOW0_ADD 0x05  /* Channel Phase Offset Word 0 (2 Bytes) */
#define ACR_ADD   0x06  /* Amplitude Control Register (3 Bytes) */
#define LSRR_ADD  0x07  /* Linear Sweep Ramp Rate (2 Bytes) */
#define RDW_ADD   0x08  /* Linear Sweep Rising Delta Word (4 Bytes) */
#define FDW_ADD   0x09  /* Linear Sweep Falling Delta Word (4 Bytes) */
#define CW1_ADD   0x0A  /* Channel Word 1 (4 Bytes) */
#define CW2_ADD   0x0B  /* Channel Word 2 (4 Bytes) */
#define CW3_ADD   0x0C  /* Channel Word 3 (4 Bytes) */
#define CW4_ADD   0x0D  /* Channel Word 4 (4 Bytes) */

/* 兼容旧宏名 */
#define CW1 CW1_ADD
#define CW2 CW2_ADD
#define CW3 CW3_ADD
#define CW4 CW4_ADD

/* AD9959 系统时钟参数：默认 25 MHz 晶振 × 20 倍频 = 500 MHz */
#ifndef AD9959_SYSCLK_HZ
#define AD9959_SYSCLK_HZ 500000000.0
#endif

/* AD9959 管脚宏定义（与 STM32CubeMX Pin Label 对应） */
#define CS_SET              HAL_GPIO_WritePin(AD9959_CS_GPIO_Port,  AD9959_CS_Pin,  GPIO_PIN_SET)
#define CS_RESET            HAL_GPIO_WritePin(AD9959_CS_GPIO_Port,  AD9959_CS_Pin,  GPIO_PIN_RESET)
#define SCLK_SET            HAL_GPIO_WritePin(AD9959_SCK_GPIO_Port, AD9959_SCK_Pin, GPIO_PIN_SET)
#define SCLK_RESET          HAL_GPIO_WritePin(AD9959_SCK_GPIO_Port, AD9959_SCK_Pin, GPIO_PIN_RESET)
#define UPDATE_SET          HAL_GPIO_WritePin(AD9959_UP_GPIO_Port,  AD9959_UP_Pin,  GPIO_PIN_SET)
#define UPDATE_RESET        HAL_GPIO_WritePin(AD9959_UP_GPIO_Port,  AD9959_UP_Pin,  GPIO_PIN_RESET)
#define PS0_SET             HAL_GPIO_WritePin(AD9959_P0_GPIO_Port,  AD9959_P0_Pin,  GPIO_PIN_SET)
#define PS0_RESET           HAL_GPIO_WritePin(AD9959_P0_GPIO_Port,  AD9959_P0_Pin,  GPIO_PIN_RESET)
#define PS1_SET             HAL_GPIO_WritePin(AD9959_P1_GPIO_Port,  AD9959_P1_Pin,  GPIO_PIN_SET)
#define PS1_RESET           HAL_GPIO_WritePin(AD9959_P1_GPIO_Port,  AD9959_P1_Pin,  GPIO_PIN_RESET)
#define PS2_SET             HAL_GPIO_WritePin(AD9959_P2_GPIO_Port,  AD9959_P2_Pin,  GPIO_PIN_SET)
#define PS2_RESET           HAL_GPIO_WritePin(AD9959_P2_GPIO_Port,  AD9959_P2_Pin,  GPIO_PIN_RESET)
#define PS3_SET             HAL_GPIO_WritePin(AD9959_P3_GPIO_Port,  AD9959_P3_Pin,  GPIO_PIN_SET)
#define PS3_RESET           HAL_GPIO_WritePin(AD9959_P3_GPIO_Port,  AD9959_P3_Pin,  GPIO_PIN_RESET)
#define SDIO0_SET           HAL_GPIO_WritePin(AD9959_SD0_GPIO_Port, AD9959_SD0_Pin, GPIO_PIN_SET)
#define SDIO0_RESET         HAL_GPIO_WritePin(AD9959_SD0_GPIO_Port, AD9959_SD0_Pin, GPIO_PIN_RESET)
#define SDIO1_SET           HAL_GPIO_WritePin(AD9959_SD1_GPIO_Port, AD9959_SD1_Pin, GPIO_PIN_SET)
#define SDIO1_RESET         HAL_GPIO_WritePin(AD9959_SD1_GPIO_Port, AD9959_SD1_Pin, GPIO_PIN_RESET)
#define SDIO2_SET           HAL_GPIO_WritePin(AD9959_SD2_GPIO_Port, AD9959_SD2_Pin, GPIO_PIN_SET)
#define SDIO2_RESET         HAL_GPIO_WritePin(AD9959_SD2_GPIO_Port, AD9959_SD2_Pin, GPIO_PIN_RESET)
#define SDIO3_SET           HAL_GPIO_WritePin(AD9959_SD3_GPIO_Port, AD9959_SD3_Pin, GPIO_PIN_SET)
#define SDIO3_RESET         HAL_GPIO_WritePin(AD9959_SD3_GPIO_Port, AD9959_SD3_Pin, GPIO_PIN_RESET)
#define AD9959_PWR_SET      HAL_GPIO_WritePin(AD9959_PDC_GPIO_Port, AD9959_PDC_Pin, GPIO_PIN_SET)
#define AD9959_PWR_RESET    HAL_GPIO_WritePin(AD9959_PDC_GPIO_Port, AD9959_PDC_Pin, GPIO_PIN_RESET)
#define Reset_SET           HAL_GPIO_WritePin(AD9959_RST_GPIO_Port, AD9959_RST_Pin, GPIO_PIN_SET)
#define Reset_RESET         HAL_GPIO_WritePin(AD9959_RST_GPIO_Port, AD9959_RST_Pin, GPIO_PIN_RESET)

/* 基础与初始化接口 */
void delay1(uint32_t length);
void Intserve(void);
void IntReset(void);
void IO_Update(void);
void Init_AD9959(void);
void AD9959_Reinit(void);
void Channel_Select(uint8_t Channel);
void AD9959_error(void);

/* 寄存器读写 */
void WriteData_AD9959(uint8_t RegisterAddress, uint8_t NumberofRegisters, const uint8_t *RegisterData, uint8_t update);
void ReadData_AD9959(uint8_t RegisterAddress, uint8_t NumberofRegisters, uint8_t *RegisterData);

/* 点频 / 调幅 / 调相（保留原 API 大小写并补充别名） */
void Write_frequence(uint8_t Channel, uint32_t Freq);
void Write_Frequence(uint8_t Channel, uint32_t Freq);
void Write_Amplitude(uint8_t Channel, uint16_t Ampli);
void Write_Phase(uint8_t Channel, uint16_t Phase);
void Write_PhaseDeg(uint8_t Channel, float PhaseDeg);

/* 回读与高级模式（扫频 / 2FSK / 2ASK / 停止） */
uint32_t Get_Freq(void);
uint16_t Get_Amp(void);
void Sweep_Frequency(uint8_t Channel, uint32_t Start_Freq, uint32_t Stop_Freq, uint32_t Step, uint32_t time_ns, uint8_t NO_DWELL);
void SET_2FSK(uint8_t Channel, double f_start, double f_stop);
void SET_2ASK(uint8_t Channel, double f, uint16_t A_start, uint16_t A_stop);
void Stop_AD9959(void);

/* 参数转寄存器字辅助函数 */
void Freq2Word(double f, uint8_t *fWord);
void Amp2Word(uint16_t A, uint8_t *AWord);
void Phase2Word(uint16_t Phase, uint8_t *PWord);

#endif /* __AD9959_H__ */
