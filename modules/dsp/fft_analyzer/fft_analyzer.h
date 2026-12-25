#ifndef __FFT_ANALYZER_H__
#define __FFT_ANALYZER_H__

#include <stdint.h>

typedef enum
{
    WAVE_UNKNOWN = 0,
    WAVE_SINE,
    WAVE_TRIANGLE,
    WAVE_SQUARE
} FFT_WaveType;

typedef enum
{
    FILTER_UNKNOWN = 0,
    FILTER_LOWPASS,
    FILTER_HIGHPASS,
    FILTER_BANDPASS,
    FILTER_BANDSTOP
} FFT_FilterType;

/* 频谱峰值搜索（返回 uint16_t，避免原 (uint8_t) 强转截断导致 >255 频点溢出） */
uint16_t FFT_FindMaxBin(const float *mag, uint16_t fft_len, uint16_t start_bin);

/* 基于复数 FFT 结果计算单频点相位（deg，使用 atan2f 消除除零与象限歧义） */
float FFT_CalcPhaseDeg(const float *cfft_buf, uint16_t bin);

/* 计算相位差 p1 - p2 并归一化至 [-180, 180] deg */
float FFT_CalcPhaseDiffDeg(float phase1_deg, float phase2_deg);

/* 窗函数（原地加窗） */
void FFT_ApplyHanningWindow(float *signal, uint32_t len);
void FFT_ApplyFlatTopWindow(float *signal, uint32_t len);

/* 三谱线抛物线峰值插值 */
float FFT_InterpolatePeakAmp(const float *mag, uint16_t peak_bin, uint16_t fft_len);

/* 总谐波失真率 THD（百分比 %） */
float FFT_CalcTHD(const float *mag, uint16_t fft_len, uint16_t fundamental_bin,
                  uint8_t max_harmonic, uint8_t search_window);

/* 基于基波/三次谐波幅值比判别波形类型（正弦 / 三角 / 方波） */
FFT_WaveType FFT_JudgeWaveType(const float *mag, uint16_t fft_len, uint16_t fundamental_bin);
const char *FFT_WaveTypeName(FFT_WaveType type);

/* 基于扫频幅频曲线分段均值识别滤波器类型（低通 / 高通 / 带通 / 带阻） */
FFT_FilterType FFT_JudgeFilterType(const double *amp, uint16_t num_points, float threshold);
const char *FFT_FilterTypeName(FFT_FilterType type);

#endif /* __FFT_ANALYZER_H__ */
