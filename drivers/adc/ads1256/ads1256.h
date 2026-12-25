#ifndef __ADS1256_H__
#define __ADS1256_H__

#include "main.h"
#include <stdint.h>

/* 端口宏定义（与 STM32CubeMX Pin Label 对应） */
#define ADS1256_SCLK_SET    (AD1256_SCLK_GPIO_Port->BSRR  = AD1256_SCLK_Pin)
#define ADS1256_SCLK_RESET  (AD1256_SCLK_GPIO_Port->BSRR  = (uint32_t)AD1256_SCLK_Pin << 16)
#define ADS1256_DIN_SET     (AD1256_DIN_GPIO_Port->BSRR   = AD1256_DIN_Pin)
#define ADS1256_DIN_RESET   (AD1256_DIN_GPIO_Port->BSRR   = (uint32_t)AD1256_DIN_Pin << 16)
#define ADS1256_DOUT_READ   ((AD1256_DOUT_GPIO_Port->IDR & AD1256_DOUT_Pin) ? 1U : 0U)
#define ADS1256_DRDY_READ   ((AD1256_DRDY_GPIO_Port->IDR & AD1256_DRDY_Pin) ? 1U : 0U)
#define ADS1256_CS_SET      (AD1256_CS_GPIO_Port->BSRR    = AD1256_CS_Pin)
#define ADS1256_CS_RESET    (AD1256_CS_GPIO_Port->BSRR    = (uint32_t)AD1256_CS_Pin << 16)
#define ADS1256_RESET_SET   (AD1256_RESET_GPIO_Port->BSRR = AD1256_RESET_Pin)
#define ADS1256_RESET_RESET (AD1256_RESET_GPIO_Port->BSRR = (uint32_t)AD1256_RESET_Pin << 16)

/* 默认基准电压与增益（常见模块为 2.5V 基准） */
#ifndef ADS1256_VREF_DEFAULT
#define ADS1256_VREF_DEFAULT 2.5f
#endif

/* 指令集 */
#define ADS1256_CMD_RDATA    0x01U
#define ADS1256_CMD_RDATAC   0x03U
#define ADS1256_CMD_SDATAC   0x0FU
#define ADS1256_CMD_RREG     0x10U
#define ADS1256_CMD_WREG     0x50U
#define ADS1256_CMD_SELFCAL  0xF0U
#define ADS1256_CMD_SELFOCAL 0xF1U
#define ADS1256_CMD_SELFGCAL 0xF2U
#define ADS1256_CMD_SYSOCAL  0xF3U
#define ADS1256_CMD_SYSGCAL  0xF4U
#define ADS1256_CMD_SYNC     0xFCU
#define ADS1256_CMD_STANDBY  0xFDU
#define ADS1256_CMD_RESET    0xFEU
#define ADS1256_CMD_WAKEUP   0xFFU

/* 寄存器地址 */
#define ADS1256_STATUS       0x00U
#define ADS1256_MUX          0x01U
#define ADS1256_ADCON        0x02U
#define ADS1256_DRATE        0x03U
#define ADS1256_IO           0x04U
#define ADS1256_OFC0         0x05U
#define ADS1256_OFC1         0x06U
#define ADS1256_OFC2         0x07U
#define ADS1256_FSC0         0x08U
#define ADS1256_FSC1         0x09U
#define ADS1256_FSC2         0x0AU

/* 输入通道正/负端编码 */
#define ADS1256_MUXP_AIN0    0x00U
#define ADS1256_MUXP_AIN1    0x10U
#define ADS1256_MUXP_AIN2    0x20U
#define ADS1256_MUXP_AIN3    0x30U
#define ADS1256_MUXP_AIN4    0x40U
#define ADS1256_MUXP_AIN5    0x50U
#define ADS1256_MUXP_AIN6    0x60U
#define ADS1256_MUXP_AIN7    0x70U
#define ADS1256_MUXP_AINCOM  0x80U

#define ADS1256_MUXN_AIN0    0x00U
#define ADS1256_MUXN_AIN1    0x01U
#define ADS1256_MUXN_AIN2    0x02U
#define ADS1256_MUXN_AIN3    0x03U
#define ADS1256_MUXN_AIN4    0x04U
#define ADS1256_MUXN_AIN5    0x05U
#define ADS1256_MUXN_AIN6    0x06U
#define ADS1256_MUXN_AIN7    0x07U
#define ADS1256_MUXN_AINCOM  0x08U

/* 内置可编程增益 PGA */
#define ADS1256_GAIN_1       0x00U
#define ADS1256_GAIN_2       0x01U
#define ADS1256_GAIN_4       0x02U
#define ADS1256_GAIN_8       0x03U
#define ADS1256_GAIN_16      0x04U
#define ADS1256_GAIN_32      0x05U
#define ADS1256_GAIN_64      0x06U

/* 输出采样率 */
#define ADS1256_DRATE_30000SPS 0xF0U
#define ADS1256_DRATE_15000SPS 0xE0U
#define ADS1256_DRATE_7500SPS  0xD0U
#define ADS1256_DRATE_3750SPS  0xC0U
#define ADS1256_DRATE_2000SPS  0xB0U
#define ADS1256_DRATE_1000SPS  0xA1U
#define ADS1256_DRATE_500SPS   0x92U
#define ADS1256_DRATE_100SPS   0x82U
#define ADS1256_DRATE_60SPS    0x72U
#define ADS1256_DRATE_50SPS    0x63U
#define ADS1256_DRATE_30SPS    0x53U
#define ADS1256_DRATE_25SPS    0x43U
#define ADS1256_DRATE_15SPS    0x33U
#define ADS1256_DRATE_10SPS    0x23U
#define ADS1256_DRATE_5SPS     0x13U
#define ADS1256_DRATE_2_5SPS   0x03U

int ADS1256_Init(void);
void ADS1256_WriteByte(uint8_t data);
uint8_t ADS1256_ReadByte(void);
void ADS1256_SendCommand(uint8_t command);
void ADS1256_WriteToRegister(uint8_t address, uint8_t data);
uint8_t ADS1256_ReadReg(uint8_t reg_id);
int32_t ADS1256_GetAdc(void);
uint8_t ADS1256_ReadChipID(void);
float ADS1256_RawToVoltage(int32_t raw, float vref, uint8_t gain);
float ADS1256_GetAdc_Channel(uint8_t channel_addr);

#endif /* __ADS1256_H__ */
