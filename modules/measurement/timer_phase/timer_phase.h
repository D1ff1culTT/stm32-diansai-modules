#ifndef __TIMER_PHASE_H__
#define __TIMER_PHASE_H__

#include <stdint.h>

typedef struct
{
    uint32_t min_period_ticks;  /* 有效脉冲最小周期计数值（用于滤除毛刺） */
    uint16_t avg_target;        /* 平均帧数（如 40） */

    /* 运行时累加器 */
    float phase_sum_deg;
    uint16_t sample_count;

    /* 最近一次捕获原始值 */
    float last_period_ticks;
    float last_high_ticks;
    float last_phase_deg;

    /* 平均更新后的结果 */
    float avg_phase_deg;
    float dissipation_D;  /* 损耗因数 D = tan(theta) */
    float quality_Q;      /* 品质因数 Q = 1 / tan(theta) */
    uint8_t updated;      /* 新一轮平均值就绪标志 */
} TimerPhase_HandleTypeDef;

void TimerPhase_Init(TimerPhase_HandleTypeDef *handle, uint32_t min_period_ticks, uint16_t avg_target);

/* 在 HAL_TIM_IC_CaptureCallback 中调用，传入周期计数值 (CCR1) 与高电平计数值 (CCR2) */
void TimerPhase_OnCapture(TimerPhase_HandleTypeDef *handle, uint32_t ccr_period, uint32_t ccr_high);

/* 在主循环中调用：当累计满 avg_target 帧后更新 avg_phase_deg、D 和 Q，返回 1 表示有新结果 */
uint8_t TimerPhase_Update(TimerPhase_HandleTypeDef *handle);

#endif /* __TIMER_PHASE_H__ */
