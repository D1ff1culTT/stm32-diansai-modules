# LCD 简易示波器与频谱绘制模块

整理自 2025 电赛 G 题（`2025/G_project/1.3.6/APP/Oscilloscope`），用于在 ILI9341 屏幕上绘制时域波形、扫频幅频曲线及频谱坐标轴。

## 主要修复与改进
- 新增 `Oscilloscope_SetSampleRate()`，摆脱对外部全局变量 `extern int SAM_FRE;` 的硬耦合（默认 `204800 Hz`）。
- 修复 `LCD_Draw_SineWave()` 循环未受 `data_length` 约束导致的 `data[i + 1]` 越界风险。
- 修复 `LCD_Draw_FreqSpectrum()` **原地篡改输入频谱数组**的问题（改为只读 `const double *data` 实时归一化绘制）。
- 规范头文件保护宏为 `#ifndef __OSCILLOSCOPE_H__`，修正坐标轴标签格式化避免缓冲区溢出。

## 依赖
- `drivers/display/ili9341_touch`（`lcd.h`、`gui.h`）

## 调用示例
```c
#include "oscilloscope.h"

Oscilloscope_SetSampleRate(204800);
LCD_Draw_SineWave_axis(10, 140, 230, 40, 80);

POINT_COLOR = BLACK;
LCD_Draw_SineWave(256, 10, 140, 80, adc_buf, 1024);
```
