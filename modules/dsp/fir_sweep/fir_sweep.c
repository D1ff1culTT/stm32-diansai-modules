#include "fir_sweep.h"
#include <math.h>
#include <stdlib.h>

FIRFilter *createFIRFromSweep(const SweepResponse *sweep, int filter_order, double sample_rate)
{
    if (sweep == NULL || sweep->frequencies == NULL || sweep->magnitudes == NULL ||
        sweep->num_points <= 0 || filter_order <= 0 || sample_rate <= 0.0)
    {
        return NULL;
    }

    int N = filter_order + 1;

    FIRFilter *filter = (FIRFilter *)malloc(sizeof(FIRFilter));
    if (filter == NULL)
    {
        return NULL;
    }
    filter->order = filter_order;
    filter->coeffs = (double *)calloc((size_t)N, sizeof(double));
    filter->buffer = (double *)calloc((size_t)N, sizeof(double));
    filter->buf_index = 0;

    Complex *freq_response = (Complex *)calloc((size_t)N, sizeof(Complex));
    if (filter->coeffs == NULL || filter->buffer == NULL || freq_response == NULL)
    {
        free(freq_response);
        freeFIRFilter(filter);
        return NULL;
    }

    /* 1. 构造 0 ~ Fs/2 正频率目标响应（最近邻插值）并施加线性相位 */
    int half = N / 2;
    for (int k = 0; k <= half; k++)
    {
        double freq = (double)k * sample_rate / (double)N;
        double target_mag = sweep->magnitudes[0];
        double min_dist = fabs(sweep->frequencies[0] - freq);

        for (int i = 1; i < sweep->num_points; i++)
        {
            double dist = fabs(sweep->frequencies[i] - freq);
            if (dist < min_dist)
            {
                min_dist = dist;
                target_mag = sweep->magnitudes[i];
            }
        }

        double phase = -M_PI * (double)k * (double)filter_order / (double)N;
        freq_response[k].real = target_mag * cos(phase);
        freq_response[k].imag = target_mag * sin(phase);
    }

    /* 2. 共轭对称填充负频率部分，保证 IDFT 结果为实数系数 */
    int upper = (N % 2 == 0) ? (half - 1) : half;
    for (int k = 1; k <= upper; k++)
    {
        freq_response[N - k].real = freq_response[k].real;
        freq_response[N - k].imag = -freq_response[k].imag;
    }

    /* 3. 执行逆离散傅里叶变换 (IDFT) */
    for (int n = 0; n < N; n++)
    {
        double acc = 0.0;
        for (int k = 0; k < N; k++)
        {
            double angle = 2.0 * M_PI * (double)k * (double)n / (double)N;
            acc += freq_response[k].real * cos(angle) - freq_response[k].imag * sin(angle);
        }
        filter->coeffs[n] = acc / (double)N;
    }

    /* 4. 加汉明窗抑制吉布斯振荡 */
    for (int n = 0; n < N; n++)
    {
        double window = 0.54 - 0.46 * cos(2.0 * M_PI * (double)n / (double)filter_order);
        filter->coeffs[n] *= window;
    }

    free(freq_response);
    return filter;
}

double processFIRFilter(FIRFilter *filter, double input)
{
    if (filter == NULL || filter->coeffs == NULL || filter->buffer == NULL)
    {
        return 0.0;
    }

    /* 写入最新采样点 */
    filter->buffer[filter->buf_index] = input;

    /* 卷积计算：注意 index 回绕必须放在 for 循环内部 */
    double output = 0.0;
    int index = filter->buf_index;
    for (int i = 0; i <= filter->order; i++)
    {
        output += filter->coeffs[i] * filter->buffer[index];
        index = (index > 0) ? (index - 1) : filter->order;
    }

    /* 前移环形缓冲区写指针 */
    filter->buf_index = (filter->buf_index + 1) % (filter->order + 1);
    return output;
}

void freeFIRFilter(FIRFilter *filter)
{
    if (filter == NULL)
    {
        return;
    }
    free(filter->coeffs);
    free(filter->buffer);
    free(filter);
}
