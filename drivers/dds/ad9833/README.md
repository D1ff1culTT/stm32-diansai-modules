# AD9833 DDS 信号发生器驱动（STM32 HAL）

基于 Bardia Alikhan Afshar 开源 HAL 驱动整理，使用软件 SPI 控制，支持输出 **正弦波 (`SIN`)、方波 (`SQR`)、三角波 (`TRI`)** 及频率/相位设定。

## 主要修复与改进
- 修复 `Phase * (4096 / 360)` 整数除法截断问题，改为浮点计算 `4096.0f / 360.0f` 并屏蔽高位。
- 频率调谐字改用 `double` 与 `uint32_t` 计算（四舍五入），避免 32 位有符号溢出和 `+1` 偏置。
- `AD9833_SetWaveData()` 写入新频率/相位后会自动恢复当前 `WKNOWN` 波形模式，防止方波/三角波被复位成正弦波。
- 将 `FMCLK` 与 `ASM_NOP()` 宏包在 `#ifndef` 中，可在工程头文件中自定义晶振频率与微秒级延时。

## CubeMX 配置
将 3 个引脚配置为 `GPIO_Output`（推挽输出、高速），建议放在同一 GPIO 端口（如 `GPIOC`）：
| AD9833 引脚 | 结构体字段 | 示例引脚 |
| :--- | :--- | :--- |
| SDATA (DAT) | `DATA` | `PC0` |
| SCLK (CLK) | `SCK` | `PC1` |
| FSYNC (FSY) | `SS` | `PC2` |

## 调用示例
```c
#include "ad9833.h"
#include "ad9833_setup.h"

AD9833_Typedef dds = {
    .PORT = GPIOC,
    .DATA = GPIO_PIN_0,
    .SCK  = GPIO_PIN_1,
    .SS   = GPIO_PIN_2,
};

AD9833_Init(dds);
AD9833_SetWave(SIN, dds);
AD9833_SetWaveData(10000.0f, 0.0f, dds); /* 10 kHz, 0° */
```

## 注意事项
- 默认 `ASM_NOP()` 映射到 `HAL_Delay(1)`，写一次频率耗时约数十毫秒；如需高速扫频，可在编译选项或 `main.h` 中重定义 `#define ASM_NOP()` 为微秒级延时。
- 模块默认主时钟为 `25 MHz`（`FMCLK = 25000000UL`），最高理论输出约 `12.5 MHz`（正弦波建议 ≤ 5 MHz）。

## 致谢
原始驱动作者：Bardia Alikhan Afshar `<bardia.a.afshar@gmail.com>`。
