#include "fft_analyzer.h"
#include <math.h>
#include <stddef.h>

#ifndef FFT_PI
#define FFT_PI 3.14159265358979323846f
#endif

uint16_t FFT_FindMaxBin(const float *mag, uint16_t fft_len, uint16_t start_bin)
{
    uint16_t half = fft_len / 2U;
    if (mag == NULL || half == 0U || start_bin >= half)
    {
        return 0U;
    }

    uint16_t max_idx = start_bin;
    for (uint16_t i = (uint16_t)(start_bin + 1U); i < half; i++)
    {
        if (mag[i] > mag[max_idx])
        {
            max_idx = i;
        }
    }
    return max_idx;
}

float FFT_CalcPhaseDeg(const float *cfft_buf, uint16_t bin)
{
    if (cfft_buf == NULL)
    {
        return 0.0f;
    }
    float real = cfft_buf[2U * bin];
    float imag = cfft_buf[2U * bin + 1U];
    return atan2f(imag, real) * (180.0f / FFT_PI);
}

float FFT_CalcPhaseDiffDeg(float phase1_deg, float phase2_deg)
{
    float diff = phase1_deg - phase2_deg;
    while (diff > 180.0f)
    {
        diff -= 360.0f;
    }
    while (diff < -180.0f)
    {
        diff += 360.0f;
    }
    return diff;
}

void FFT_ApplyHanningWindow(float *signal, uint32_t len)
{
    if (signal == NULL || len < 2U)
    {
        return;
    }
    float denom = (float)(len - 1U);
    for (uint32_t n = 0; n < len; n++)
    {
        float w = 0.5f - 0.5f * cosf((2.0f * FFT_PI * (float)n) / denom);
        signal[n] *= w;
    }
}

void FFT_ApplyFlatTopWindow(float *signal, uint32_t len)
{
    if (signal == NULL || len < 2U)
    {
        return;
    }
    static const float coeffs[5] = {1.0f, 1.93f, 1.29f, 0.388f, 0.032f};
    float denom = (float)(len - 1U);

    for (uint32_t n = 0; n < len; n++)
    {
        float w = coeffs[0];
        for (uint32_t k = 1; k <= 4U; k++)
        {
            w -= coeffs[k] * cosf((2.0f * FFT_PI * (float)k * (float)n) / denom);
        }
        signal[n] *= w;
    }
}

float FFT_InterpolatePeakAmp(const float *mag, uint16_t peak_bin, uint16_t fft_len)
{
    uint16_t half = fft_len / 2U;
    if (mag == NULL || peak_bin == 0U || (uint16_t)(peak_bin + 1U) >= half)
    {
        return (mag != NULL && peak_bin < half) ? mag[peak_bin] : 0.0f;
    }

    float y0 = mag[peak_bin - 1U];
    float y1 = mag[peak_bin];
    float y2 = mag[peak_bin + 1U];
    float denom = y0 - 2.0f * y1 + y2;

    if (fabsf(denom) < 1e-6f)
    {
        return y1;
    }

    float delta = 0.5f * (y0 - y2) / denom;
    return y1 - 0.25f * (y0 - y2) * delta;
}

float FFT_CalcTHD(const float *mag, uint16_t fft_len, uint16_t fundamental_bin,
                  uint8_t max_harmonic, uint8_t search_window)
{
    uint16_t half = fft_len / 2U;
    if (mag == NULL || fundamental_bin == 0U || fundamental_bin >= half || max_harmonic < 2U)
    {
        return 0.0f;
    }

    float base_amp = mag[fundamental_bin];
    if (base_amp < 1e-6f)
    {
        return 0.0f;
    }

    float harmonic_sum_sq = 0.0f;
    for (uint8_t order = 2U; order <= max_harmonic; order++)
    {
        uint32_t center = (uint32_t)fundamental_bin * (uint32_t)order;
        if (center >= half)
        {
            break;
        }

        uint32_t start = (center > search_window) ? (center - search_window) : 1U;
        uint32_t end = center + search_window;
        if (end >= half)
        {
            end = (uint32_t)half - 1U;
        }

        float peak = 0.0f;
        for (uint32_t i = start; i <= end; i++)
        {
            if (mag[i] > peak)
            {
                peak = mag[i];
            }
        }
        harmonic_sum_sq += peak * peak;
    }

    return (sqrtf(harmonic_sum_sq) / base_amp) * 100.0f;
}

FFT_WaveType FFT_JudgeWaveType(const float *mag, uint16_t fft_len, uint16_t fundamental_bin)
{
    uint16_t half = fft_len / 2U;
    uint32_t h3_bin = (uint32_t)fundamental_bin * 3U;

    if (mag == NULL || fundamental_bin == 0U || fundamental_bin >= half || h3_bin >= half)
    {
        return WAVE_UNKNOWN;
    }

    float h1 = mag[fundamental_bin];
    float h3 = mag[h3_bin];
    if (h1 < 1e-6f)
    {
        return WAVE_UNKNOWN;
    }
    if (h3 < 1e-6f)
    {
        return WAVE_SINE;
    }

    float ratio = h1 / h3;
    if (ratio > 12.0f)
    {
        return WAVE_SINE;
    }
    if (ratio > 7.0f)
    {
        return WAVE_TRIANGLE;
    }
    return WAVE_SQUARE;
}

const char *FFT_WaveTypeName(FFT_WaveType type)
{
    switch (type)
    {
    case WAVE_SINE:
        return "Sine";
    case WAVE_TRIANGLE:
        return "Triangle";
    case WAVE_SQUARE:
        return "Square";
    case WAVE_UNKNOWN:
    default:
        return "Unknown";
    }
}

FFT_FilterType FFT_JudgeFilterType(const double *amp, uint16_t num_points, float threshold)
{
    if (amp == NULL || num_points < 5U)
    {
        return FILTER_UNKNOWN;
    }

    uint16_t len1 = (uint16_t)((uint32_t)num_points * 20U / 100U);
    uint16_t len2 = (uint16_t)((uint32_t)num_points * 50U / 100U);
    uint16_t len3 = (uint16_t)(num_points - len1 - len2);

    if (len1 == 0U || len2 == 0U || len3 == 0U)
    {
        return FILTER_UNKNOWN;
    }

    double sum1 = 0.0, sum2 = 0.0, sum3 = 0.0;
    for (uint16_t i = 0; i < len1; i++)
    {
        sum1 += amp[i];
    }
    for (uint16_t i = len1; i < (uint16_t)(len1 + len2); i++)
    {
        sum2 += amp[i];
    }
    for (uint16_t i = (uint16_t)(len1 + len2); i < num_points; i++)
    {
        sum3 += amp[i];
    }

    double avg1 = sum1 / (double)len1;
    double avg2 = sum2 / (double)len2;
    double avg3 = sum3 / (double)len3;
    double thr = (double)threshold;

    if (avg2 > avg1 + thr && avg2 > avg3 + thr)
    {
        return FILTER_BANDPASS;
    }
    if (avg2 < avg1 - thr && avg2 < avg3 - thr)
    {
        return FILTER_BANDSTOP;
    }
    if (avg1 > avg3 + thr)
    {
        return FILTER_LOWPASS;
    }
    if (avg1 < avg3 - thr)
    {
        return FILTER_HIGHPASS;
    }
    return FILTER_UNKNOWN;
}

const char *FFT_FilterTypeName(FFT_FilterType type)
{
    switch (type)
    {
    case FILTER_LOWPASS:
        return "LowPass";
    case FILTER_HIGHPASS:
        return "HighPass";
    case FILTER_BANDPASS:
        return "BandPass";
    case FILTER_BANDSTOP:
        return "BandStop";
    case FILTER_UNKNOWN:
    default:
        return "Unknown";
    }
}
