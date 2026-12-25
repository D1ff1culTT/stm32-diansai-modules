# 基于扫频响应的 FIR 滤波器设计模块

整理自 2025 电赛 G 题（`2025/G_project/1.3.6/APP/FIR`），根据实测扫频幅频响应曲线通过**频域采样 + 共轭对称 + IDFT + 汉明窗**动态生成线性相位 FIR 滤波器系数。

## 主要修复与改进
- **修复核心卷积 Bug**：将 `processFIRFilter()` 中 `index = (index > 0) ? index - 1 : filter->order;` 移入 `for` 循环内部（原代码写在循环外，导致每个抽头系数都乘以同一个采样点）。
- 修复头文件缺失 `#ifndef` 守卫、移除多余 `#include "complex.h"`，并将 `M_PI` 精度由 `3.14` 提升至 `3.14159265358979323846`。
- 修复正频率映射频率计算公式（`k * sample_rate / N` 替代原 `k * sample_rate / (2 * N)`）以及奇偶阶数下的共轭对称边界。
- 补充 `malloc` / `calloc` 失败判空与资源释放，确保 `freeFIRFilter(NULL)` 安全。

## 调用示例
```c
#include "fir_sweep.h"

SweepResponse sweep = {
    .num_points = num,
    .frequencies = freq_hz_arr,
    .magnitudes = mag_linear_arr,
};

FIRFilter *fir = createFIRFromSweep(&sweep, 64, 204800.0);
if (fir != NULL)
{
    double y = processFIRFilter(fir, sample);
    freeFIRFilter(fir);
}
```

> **提示**：在 STM32 MCU 上使用本模块时，请确保启动文件/CubeMX 中配置的 `Heap_Size` 足够（64 阶大约需要数 KB 堆空间）。
