# ADS1115 16 位四通道 I2C ADC 驱动（STM32 HAL）

整理自 2019 C 题自研工程（`mode/ADS1115/1(2)`），支持单次/连续转换模式与 4 路单端或差分输入采集，输出电压单位为 **mV**。

## 主要修复与改进
- **修复严重越界 Bug**：`ADS1115_ReadRawData()` 中 `HAL_I2C_Master_Transmit` 的长度由 `3` 改为 `1`（原 `Writebuff` 仅 1 字节）。
- **补全结构体初始化**：`ADS1115_UserConfig_ContinuConver()` 与单次模式显式初始化 `ADDRESS`、`CHANNEL` 和 `COMP_QUE`，避免栈上未初始化值污染配置寄存器。
- `ADS1115_Config()` 改用按位或 `|` 拼接寄存器位；`ADS1115_SetChannel()` 参数改为标准 `uint8_t`。
- 新增 `ADS1115_I2C_HANDLE` 宏（默认 `hi2c1`），方便切换到 `hi2c2` 等外设。

## CubeMX 配置
- 开启 `I2C1`（标准/快速模式），连接 `SCL`/`SDA`。
- I2C 从地址由芯片 `ADDR` 引脚接线决定：
  - `GND`：`ADS1115_ADDRESS_GND` (`0x90`)
  - `VDD`：`ADS1115_ADDRESS_VDD` (`0x92`)
  - `SDA`：`ADS1115_ADDRESS_SDA` (`0x94`)
  - `SCL`：`ADS1115_ADDRESS_SCL` (`0x96`)

## 调用示例
```c
#include "ads1115.h"

ADS1115_UserConfig_SingleConver(&ADS1115_ADDR_GND, ADS1115_ADDRESS_GND);

/* 切换通道读取电压（单位：mV） */
ADS1115_SetChannel(&ADS1115_ADDR_GND, 0);
ADS1115_ReadRawData(&ADS1115_ADDR_GND); /* 切换后建议丢弃前 1~2 次 */
ADS1115_ReadRawData(&ADS1115_ADDR_GND);
ADS1115_GetVoltage(&ADS1115_ADDR_GND);
float mv = ADS1115_ADDR_GND.ADS1115_Vol[0];
```
