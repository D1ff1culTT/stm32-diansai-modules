# AD9959 四通道 DDS 驱动（STM32 HAL）

合并自 2025 电赛 G 题实战工程（`2025/G_project/1.3.6`）与扫频测试工程（`mode/AD9959/AD9959_frqSweep`），支持 **4 通道独立调频/调幅/调相、硬件线性扫频、2FSK、2ASK** 与寄存器回读。

## 主要修复与改进
- 修复 `Sweep_Frequency()` 两处 `switch (Channel)` 漏写 `break;` 导致的串扰问题。
- 修复 `Stop_AD9959()` 错误读取 `CFTW0_ADD` 的问题，改为读取 `CFR_ADD`。
- 修复 `SET_2ASK()` 中 `a_stop_word[1]` 位移错误（`>> 22` 改为 `>> 16`）。
- 消除无符号数 `< 0` 的编译警告，对频率与幅度越界进行安全钳位（移除测试占位值）。
- 补充角度制接口 `Write_PhaseDeg()` 以及保留旧大小写兼容别名 `Write_Frequence()`。
- 修复 `Freq2Word()` 中 `500 MHz` 系统时钟下频率字舍入精度；注意 `AD9959_Reinit()` 可在插拔同轴线导致输出异常时快速复位恢复。

## CubeMX 引脚标签配置
以下 13 个引脚全部配置为 `GPIO_Output`（推挽输出）：

| CubeMX Pin Label | AD9959 模块引脚 | 说明 |
| :--- | :--- | :--- |
| `AD9959_CS` | CS | 片选 |
| `AD9959_SCK` | SCLK | 串行时钟 |
| `AD9959_UP` | IO_UPDATE | 更新锁存 |
| `AD9959_RST` | RESET | 复位 |
| `AD9959_PDC` | PWR_DOWN | 掉电控制（低电平工作） |
| `AD9959_SD0` ~ `AD9959_SD3` | SDIO0 ~ SDIO3 | 串行数据（单线模式下主要使用 SDIO0） |
| `AD9959_P0` ~ `AD9959_P3` | P0 ~ P3 | Profile 调制/扫频触发引脚 |

## 调用示例
```c
#include "ad9959.h"

Init_AD9959();                    /* 初始化并 20 倍频至 500 MHz 系统时钟 */
Write_frequence(2, 10000);        /* CH2 输出 10 kHz */
Write_Amplitude(2, 1023);         /* CH2 最大幅度 (0~1023) */
Write_PhaseDeg(2, 90.0f);         /* CH2 相位 90° */

/* 硬件线性扫频：CH3 从 1 Hz 扫至 5 MHz，步进 1 Hz，每步 2040 ns */
Sweep_Frequency(3, 1, 5000000, 1, 2040, 0);
```
