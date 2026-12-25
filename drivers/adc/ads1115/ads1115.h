#ifndef __ADS1115_H__
#define __ADS1115_H__

#include "main.h"
#include <stdint.h>

/* 默认使用 hi2c1，可在 main.h 或编译参数中重定义 */
#ifndef ADS1115_I2C_HANDLE
extern I2C_HandleTypeDef hi2c1;
#define ADS1115_I2C_HANDLE hi2c1
#endif

#define ADS1115_ACCURACY 32768  /* 单端输入 15 位有效分辨率 */

/************ POINTER REGISTER *****************/
#define ADS1115_Pointer_ConverReg       0x00  /* Conversion register */
#define ADS1115_Pointer_ConfigReg       0x01  /* Config register */
#define ADS1115_Pointer_LoThreshReg     0x02  /* Lo_thresh register */
#define ADS1115_Pointer_HiThreshReg     0x03  /* Hi_thresh register */

/************ CONFIG REGISTER *****************/
/* Bit[15] */
#define ADS1115_OS_OperationalStatus    0x0000U  /* No effect */
#define ADS1115_OS_SingleConverStart    0x8000U  /* Begin a single conversion */
/* Bits[14:12] */
#define ADS1115_MUX_Differ_01           0x0000U  /* AINp=AIN0, AINn=AIN1 (default) */
#define ADS1115_MUX_Differ_03           0x1000U  /* AINp=AIN0, AINn=AIN3 */
#define ADS1115_MUX_Differ_13           0x2000U  /* AINp=AIN1, AINn=AIN3 */
#define ADS1115_MUX_Differ_23           0x3000U  /* AINp=AIN2, AINn=AIN3 */
#define ADS1115_MUX_Channel_0           0x4000U  /* AINp=AIN0, AINn=GND */
#define ADS1115_MUX_Channel_1           0x5000U  /* AINp=AIN1, AINn=GND */
#define ADS1115_MUX_Channel_2           0x6000U  /* AINp=AIN2, AINn=GND */
#define ADS1115_MUX_Channel_3           0x7000U  /* AINp=AIN3, AINn=GND */
/* Bits[11:9] */
#define ADS1115_PGA_6144                0x0000U  /* FS=±6.144V */
#define ADS1115_PGA_4096                0x0200U  /* FS=±4.096V */
#define ADS1115_PGA_2048                0x0400U  /* FS=±2.048V (default) */
#define ADS1115_PGA_1024                0x0600U  /* FS=±1.024V */
#define ADS1115_PGA_0512                0x0800U  /* FS=±0.512V */
#define ADS1115_PGA_0256                0x0A00U  /* FS=±0.256V */
/* Bit[8] */
#define ADS1115_MODE_ContinuConver      0x0000U  /* Continuous conversion mode */
#define ADS1115_MODE_SingleConver       0x0100U  /* Power-down single-shot mode (default) */
/* Bits[7:5] */
#define ADS1115_DataRate_8              0x0000U  /* 8 SPS */
#define ADS1115_DataRate_16             0x0020U  /* 16 SPS */
#define ADS1115_DataRate_32             0x0040U  /* 32 SPS */
#define ADS1115_DataRate_64             0x0060U  /* 64 SPS */
#define ADS1115_DataRate_128            0x0080U  /* 128 SPS (default) */
#define ADS1115_DataRate_250            0x00A0U  /* 250 SPS */
#define ADS1115_DataRate_475            0x00C0U  /* 475 SPS */
#define ADS1115_DataRate_860            0x00E0U  /* 860 SPS */
/* Bit[4] */
#define ADS1115_COMP_MODE_0             0x0000U  /* Traditional comparator */
#define ADS1115_COMP_MODE_1             0x0010U  /* Window comparator */
/* Bit[3] */
#define ADS1115_COMP_POL_0              0x0000U  /* Active low */
#define ADS1115_COMP_POL_1              0x0008U  /* Active high */
/* Bit[2] */
#define ADS1115_COMP_LAT_0              0x0000U  /* Non-latching */
#define ADS1115_COMP_LAT_1              0x0004U  /* Latching */
/* Bits[1:0] */
#define ADS1115_COMP_QUE_0              0x0000U  /* Assert after 1 conversion */
#define ADS1115_COMP_QUE_1              0x0001U  /* Assert after 2 conversions */
#define ADS1115_COMP_QUE_2              0x0002U  /* Assert after 4 conversions */
#define ADS1115_COMP_QUE_3              0x0003U  /* Disable comparator */

typedef enum
{
    ADS1115_ADDRESS_GND = 0x90,  /* ADDR -> GND (0x48 << 1) */
    ADS1115_ADDRESS_VDD = 0x92,  /* ADDR -> VDD (0x49 << 1) */
    ADS1115_ADDRESS_SDA = 0x94,  /* ADDR -> SDA (0x4A << 1) */
    ADS1115_ADDRESS_SCL = 0x96   /* ADDR -> SCL (0x4B << 1) */
} ADS1115_ADDRESS;

typedef enum
{
    ADS1115_CHANNEL0 = 0U,
    ADS1115_CHANNEL1,
    ADS1115_CHANNEL2,
    ADS1115_CHANNEL3,
    ADS1115_MAX_CHANNEL
} ADS1115_CHANNEL;

typedef struct
{
    /* 芯片寄存器配置 */
    uint16_t OS;
    uint16_t MUX;
    uint16_t PGA;
    uint16_t MODE;
    uint16_t DataRate;
    uint16_t COMP_MODE;
    uint16_t COMP_POL;
    uint16_t COMP_LAT;
    uint16_t COMP_QUE;

    /* 运行时状态与采样结果（电压单位：mV） */
    ADS1115_CHANNEL CHANNEL;
    ADS1115_ADDRESS ADDRESS;
    int16_t ADS1115_RawData[4];
    float ADS1115_Vol[4];
} ADS1115_InitTypeDefine;

void ADS1115_Init(void);
void ADS1115_UserConfig_SingleConver(ADS1115_InitTypeDefine *ADS1115_InitStruct, ADS1115_ADDRESS ADDRESS);
void ADS1115_UserConfig_ContinuConver(ADS1115_InitTypeDefine *ADS1115_InitStruct, ADS1115_ADDRESS ADDRESS);
void ADS1115_Config(ADS1115_InitTypeDefine *ADS1115_InitStruct);

void ADS1115_ReadRawData(ADS1115_InitTypeDefine *ADS1115_InitStruct);
void ADS1115_ScanChannel(ADS1115_InitTypeDefine *ADS1115_InitStruct);
void ADS1115_RawDataToVoltage(ADS1115_InitTypeDefine *ADS1115_InitStruct);

void ADS1115_GetVoltage(ADS1115_InitTypeDefine *ADS1115_InitStruct);
void ADS1115_RefreshAllChannel(ADS1115_InitTypeDefine *ADS1115_InitStruct);
void ADS1115_SetChannel(ADS1115_InitTypeDefine *ADS1115_InitStruct, uint8_t num);

extern ADS1115_InitTypeDefine ADS1115_ADDR_VDD;
extern ADS1115_InitTypeDefine ADS1115_ADDR_GND;

#endif /* __ADS1115_H__ */
