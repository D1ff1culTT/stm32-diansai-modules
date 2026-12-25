# Si5351A 三通道时钟发生器驱动（STM32 HAL 硬件 I2C）

依据 Silicon Labs AN619 公开寄存器手册全新编写的 **STM32 HAL 硬件 I2C** 驱动，替代原工程中标注禁止转载的软件模拟 I2C 驱动，不依赖特定 CPU 主频延时。

## 特性
- 输出频率范围：**8 kHz ~ 160 MHz**（低频段自动启用 R 分频 1~128）。
- 默认晶振：`25 MHz`（可通过 `SI5351_XTAL_FREQ_HZ` 宏重定义）。
- `CH0`/`CH1` 挂载于 `PLLA`，`CH2` 挂载于 `PLLB`；支持 `SI5351_EnableChannel()` 独立开关。

## CubeMX 配置
- 开启任意 `I2C` 外设（如 `I2C1`，标准模式 100 kHz 或快速模式 400 kHz），连接 `SCL`/`SDA`（模块通常板载上拉电阻）。

## 调用示例
```c
#include "si5351.h"

SI5351_Init(&hi2c1);
SI5351_SetFrequency(0, 5000);      /* CLK0: 5 kHz */
SI5351_SetFrequency(1, 1000000);   /* CLK1: 1 MHz */
SI5351_SetFrequency(2, 10000000);  /* CLK2: 10 MHz */
SI5351_EnableChannel(1, 1, 1);     /* 使能三路输出 */
```

> **提示**：由于 `CLK0` 和 `CLK1` 共用 `PLLA`，若需要两路任意独立非整数倍频率输出，请优先使用 `CH0` 与 `CH2`（分属 `PLLA` 和 `PLLB`）。
