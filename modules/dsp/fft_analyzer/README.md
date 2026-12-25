# FFT 频谱分析与特征识别模块

提炼自 2025 电赛 G 题（`1.3.5` / `1.3.6`）与谐波失真实验工程（`mode/ADC_simultaneous_fft/AI`），仅依赖标准 C 与 `<math.h>`，可配合 CMSIS-DSP 的 `arm_cfft_f32` + `arm_cmplx_mag_f32` 使用。

## 主要修复与改进
- **修复下标截断 Bug**：`FFT_FindMaxBin()` 返回 `uint16_t`，彻底避免原工程将峰值下标强转为 `uint8_t` 导致高于 $f_s/4$ 时溢出回绕。
- **修复相位计算 Bug**：`FFT_CalcPhaseDeg()` 改用 `atan2f(imag, real)`，解决除零风险与 180° 象限歧义。
- **修复汉宁窗下标下溢**：原 `Han_Win(i, ...)` 在 `i = 0` 时计算 `i - 1` 出现无符号下溢，现已修复。
- 为 `FFT_InterpolatePeakAmp()`、`FFT_CalcTHD()`、`FFT_JudgeWaveType()`、`FFT_JudgeFilterType()` 补充完整的数组越界与除零保护。
- 移除所有全局变量耦合，可安全用于多通道并行分析。

## 采样率计算公式
来自项目备忘 `采样率计算.txt`：
$$f_s = \frac{N}{T_{\text{cycle}}} \times f_{\max}$$
其中 $N$ 为 FFT 点数，$T_{\text{cycle}}$ 为采样窗口内包含的目标最高频周期数。
例如：$N = 1024$，目标频率 $20\text{ kHz}$ 时采 $10$ 个周期，则 $f_s = 1024 / 10 \times 20000 = 204800\text{ Hz}$，频率分辨率 $\Delta f = f_s / N = 200\text{ Hz}$。

## STM32F407 三重同步 ADC + DMA + TIM8 参考配置
- `ADC1/2/3`：`ADC_TRIPLEMODE_REGSIMULT`，`DMA_NORMAL`，`ExternalTrigConv = TIM8_TRGO`
- `TIM8`：主频 `128 MHz` 时，`ARR = 625 - 1` 对应 `204.8 kHz`，`ARR = 125 - 1` 对应 `1.024 MHz`。

## 调用示例
```c
#include "arm_math.h"
#include "arm_const_structs.h"
#include "fft_analyzer.h"

/* fft_input[2*i] = sample, fft_input[2*i+1] = 0 */
arm_cfft_f32(&arm_cfft_sR_f32_len1024, fft_input, 0, 1);
arm_cmplx_mag_f32(fft_input, fft_mag, 1024);

uint16_t peak_bin = FFT_FindMaxBin(fft_mag, 1024, 2);
float freq_hz = (float)peak_bin * sample_rate / 1024.0f;
float phase_deg = FFT_CalcPhaseDeg(fft_input, peak_bin);
float thd_pct = FFT_CalcTHD(fft_mag, 1024, peak_bin, 5, 2);
FFT_WaveType wave = FFT_JudgeWaveType(fft_mag, 1024, peak_bin);
```
