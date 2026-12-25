#ifndef __SI5351_H__
#define __SI5351_H__

#include "main.h"
#include <stdint.h>

/* Si5351A 7-bit I2C 地址为 0x60（HAL 库使用左移 1 位后的 8-bit 地址） */
#ifndef SI5351_I2C_ADDR
#define SI5351_I2C_ADDR (0x60U << 1)
#endif

/* 板载参考晶振频率（Hz），常见模块为 25 MHz */
#ifndef SI5351_XTAL_FREQ_HZ
#define SI5351_XTAL_FREQ_HZ 25000000UL
#endif

/* 寄存器地址（参考 Silicon Labs AN619） */
#define SI5351_REG_OUTPUT_ENABLE_CTRL 3U
#define SI5351_REG_CLK0_CTRL          16U
#define SI5351_REG_CLK1_CTRL          17U
#define SI5351_REG_CLK2_CTRL          18U
#define SI5351_REG_SYNTH_PLLA         26U
#define SI5351_REG_SYNTH_PLLB         34U
#define SI5351_REG_SYNTH_MS0          42U
#define SI5351_REG_SYNTH_MS1          50U
#define SI5351_REG_SYNTH_MS2          58U
#define SI5351_REG_PLL_RESET          177U
#define SI5351_REG_XTAL_LOAD_CAP      183U

/* R 分频定义（置于 MultiSynth 寄存器 byte2 的 bit[6:4]） */
#define SI5351_R_DIV_1   0x00U
#define SI5351_R_DIV_2   0x10U
#define SI5351_R_DIV_4   0x20U
#define SI5351_R_DIV_8   0x30U
#define SI5351_R_DIV_16  0x40U
#define SI5351_R_DIV_32  0x50U
#define SI5351_R_DIV_64  0x60U
#define SI5351_R_DIV_128 0x70U

/* CLK 控制寄存器时钟源选择 */
#define SI5351_CLK_SRC_PLLA 0x00U
#define SI5351_CLK_SRC_PLLB 0x20U

/* 驱动接口（基于 STM32 HAL 硬件 I2C） */
HAL_StatusTypeDef SI5351_Init(I2C_HandleTypeDef *hi2c);
HAL_StatusTypeDef SI5351_EnableChannel(uint8_t ch0, uint8_t ch1, uint8_t ch2);
HAL_StatusTypeDef SI5351_SetFrequency(uint8_t channel, uint32_t freq_hz);

#endif /* __SI5351_H__ */
