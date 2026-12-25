#ifndef __FIR_SWEEP_H__
#define __FIR_SWEEP_H__

#include <stdint.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

/* FIR 滤波器结构体 */
typedef struct
{
    int order;       /* 滤波器阶数（抽头数 = order + 1） */
    double *coeffs;  /* 滤波器系数 */
    double *buffer;  /* 环形输入缓冲区 */
    int buf_index;   /* 当前写入索引 */
} FIRFilter;

/* 复数结构体 */
typedef struct
{
    double real;
    double imag;
} Complex;

/* 扫频幅频响应数据结构 */
typedef struct
{
    int num_points;       /* 频率点数 */
    double *frequencies;  /* 频率数组 (Hz) */
    double *magnitudes;   /* 幅度响应（线性值） */
} SweepResponse;

/* 基于扫频响应数据生成 FIR 滤波器（频域采样 + 汉明窗） */
FIRFilter *createFIRFromSweep(const SweepResponse *sweep, int filter_order, double sample_rate);

/* 单点 FIR 滤波处理 */
double processFIRFilter(FIRFilter *filter, double input);

/* 释放 FIR 滤波器动态内存 */
void freeFIRFilter(FIRFilter *filter);

#endif /* __FIR_SWEEP_H__ */
