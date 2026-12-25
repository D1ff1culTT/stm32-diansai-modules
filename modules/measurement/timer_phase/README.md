# 定时器双通道输入捕获测相位 / D·Q 计算模块

提炼自 `mode/TIMER_Phase/ADC_simultaneous`，通过外部异或门/鉴相电路将两路同频信号的相位差转换为占空比脉冲，利用 **STM32 TIM PWM Input 模式**测量高电平脉宽与周期，进而平均换算相位差、损耗因数 $D=\tan\theta$ 与品质因数 $Q=1/\tan\theta$。

## 主要修复与改进
- 封装为无全局变量句柄 `TimerPhase_HandleTypeDef`，去除对 LCD 显示的强耦合。
- 修复原代码中 `ccr_period == 0`、`tanf(rad) == 0` 的除零风险。
- 优化相位跨越 ±180° 边界时的均值展开逻辑，确保 `sample_count >= avg_target` 时中断不再覆盖待读取批次。

## CubeMX 配置（以 TIM2 为例）
- `Slave Mode`：`Reset Mode`，`Trigger Source`：`TI1FP1`
- `Channel 1`：`Input Capture direct mode`（上升沿捕获周期 `CCR1`）
- `Channel 2`：`Input Capture indirect mode`（下降沿捕获高电平脉宽 `CCR2`）
- 开启 `TIM2 global interrupt`。

## 调用示例
```c
#include "timer_phase.h"

TimerPhase_HandleTypeDef g_phase;

/* 初始化 */
TimerPhase_Init(&g_phase, 2000, 40);
HAL_TIM_IC_Start_IT(&htim2, TIM_CHANNEL_1);
HAL_TIM_IC_Start_IT(&htim2, TIM_CHANNEL_2);

/* 捕获回调 */
void HAL_TIM_IC_CaptureCallback(TIM_HandleTypeDef *htim)
{
    if (htim->Instance == TIM2 && htim->Channel == HAL_TIM_ACTIVE_CHANNEL_1)
    {
        TimerPhase_OnCapture(&g_phase, TIM2->CCR1, TIM2->CCR2);
    }
}

/* 主循环 */
if (TimerPhase_Update(&g_phase))
{
    /* 读取 g_phase.avg_phase_deg / dissipation_D / quality_Q */
}
```
