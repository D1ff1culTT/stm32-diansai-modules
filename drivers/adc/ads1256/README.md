# ADS1256 24 位高精度 ADC 驱动（STM32 HAL）

整理自 `mode/LC-ADC-1256/ADS1256-master_1 - 副本`，使用软件 SPI 通信，支持 8 路单端或 4 路差分输入、内置 PGA（1~64 倍）及自校准。

## 主要修复与改进
- 移除对外部 `usart.h` / `printf` 和外部 `delay_us` 的强耦合，内置基于 `SysTick` 的 `ads1256_delay_us()`。
- **修复超时过短 Bug**：`wait_drdy()` 超时循环从 `100` 提升至 `400000`（原循环在 168 MHz 下不到 2 μs，会导致自校准与采样读数提前超时）。
- **修正负数符号问题**：`ADS1256_GetAdc()` 返回值改为 `int32_t`，并新增 `ADS1256_RawToVoltage()` 实现正确的双极性电压换算。
- 修复 `ADS1256_GetAdc_Channel()` 实际返回电压值（单位：V，默认 `Vref = 2.5V, Gain = 1`）。

## CubeMX 引脚标签配置
| CubeMX Pin Label | 模式 | ADS1256 引脚 |
| :--- | :--- | :--- |
| `AD1256_SCLK` | `GPIO_Output` | SCLK |
| `AD1256_DIN` | `GPIO_Output` | DIN |
| `AD1256_DOUT` | `GPIO_Input` | DOUT |
| `AD1256_DRDY` | `GPIO_Input` | DRDY |
| `AD1256_CS` | `GPIO_Output` | CS |
| `AD1256_RESET` | `GPIO_Output` | RST |

## 调用示例
```c
#include "ads1256.h"

if (ADS1256_Init() == 0)
{
    uint8_t id = ADS1256_ReadChipID(); /* 正常应为 3 */
    float v0 = ADS1256_GetAdc_Channel(ADS1256_MUXP_AIN0 | ADS1256_MUXN_AINCOM);
    (void)id;
    (void)v0;
}
```
