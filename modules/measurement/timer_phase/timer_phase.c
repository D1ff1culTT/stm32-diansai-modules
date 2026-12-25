#include "timer_phase.h"
#include <math.h>
#include <stddef.h>

#ifndef TP_PI
#define TP_PI 3.14159265358979323846f
#endif

static float normalize_phase_deg(float deg)
{
    while (deg > 180.0f)
    {
        deg -= 360.0f;
    }
    while (deg < -180.0f)
    {
        deg += 360.0f;
    }
    return deg;
}

void TimerPhase_Init(TimerPhase_HandleTypeDef *handle, uint32_t min_period_ticks, uint16_t avg_target)
{
    if (handle == NULL)
    {
        return;
    }
    handle->min_period_ticks = min_period_ticks;
    handle->avg_target = (avg_target == 0U) ? 1U : avg_target;
    handle->phase_sum_deg = 0.0f;
    handle->sample_count = 0U;
    handle->last_period_ticks = 0.0f;
    handle->last_high_ticks = 0.0f;
    handle->last_phase_deg = 0.0f;
    handle->avg_phase_deg = 0.0f;
    handle->dissipation_D = 0.0f;
    handle->quality_Q = 0.0f;
    handle->updated = 0U;
}

void TimerPhase_OnCapture(TimerPhase_HandleTypeDef *handle, uint32_t ccr_period, uint32_t ccr_high)
{
    if (handle == NULL || ccr_period == 0U || ccr_period <= handle->min_period_ticks)
    {
        return;
    }
    if (handle->sample_count >= handle->avg_target)
    {
        return;
    }

    float phase = ((float)ccr_high / (float)ccr_period) * 360.0f;
    phase = normalize_phase_deg(phase);

    /* 防止跨越 ±180° 边界时平均抵消 */
    if (handle->sample_count > 0U && (handle->phase_sum_deg * phase < 0.0f))
    {
        float mean_so_far = handle->phase_sum_deg / (float)handle->sample_count;
        if (fabsf(phase - mean_so_far) > 180.0f)
        {
            phase += (mean_so_far > 0.0f) ? 360.0f : -360.0f;
        }
    }

    handle->last_period_ticks = (float)ccr_period;
    handle->last_high_ticks = (float)ccr_high;
    handle->last_phase_deg = phase;
    handle->phase_sum_deg += phase;
    handle->sample_count++;
}

uint8_t TimerPhase_Update(TimerPhase_HandleTypeDef *handle)
{
    if (handle == NULL || handle->sample_count < handle->avg_target)
    {
        return 0U;
    }

    float avg = normalize_phase_deg(handle->phase_sum_deg / (float)handle->sample_count);

    /* 折叠为阻抗损耗角（相对于 ±90° 纯电抗） */
    float loss_deg;
    if (avg >= 0.0f)
    {
        loss_deg = (avg > 90.0f) ? (avg - 90.0f) : (90.0f - avg);
    }
    else
    {
        loss_deg = (avg > -90.0f) ? (avg + 90.0f) : (-90.0f - avg);
    }

    float rad = loss_deg * (TP_PI / 180.0f);
    float tan_val = tanf(rad);

    handle->avg_phase_deg = loss_deg;
    handle->dissipation_D = tan_val;
    handle->quality_Q = (fabsf(tan_val) > 1e-6f) ? (1.0f / tan_val) : 0.0f;

    handle->phase_sum_deg = 0.0f;
    handle->sample_count = 0U;
    handle->updated = 1U;
    return 1U;
}
