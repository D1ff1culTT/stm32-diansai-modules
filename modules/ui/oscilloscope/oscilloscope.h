#ifndef __OSCILLOSCOPE_H__
#define __OSCILLOSCOPE_H__

#include "main.h"
#include "gui.h"
#include "lcd.h"
#include <stdint.h>

/* 设置频率轴标注所使用的采样率（Hz），默认 204800 */
void Oscilloscope_SetSampleRate(uint32_t sample_rate_hz);

/* 绘制时域波形坐标轴与波形 */
void LCD_Draw_SineWave_axis(uint16_t x, uint16_t y, uint16_t x_end, uint16_t y_end, uint16_t y_Reference);
void LCD_Draw_SineWave(float view_points, uint16_t x, uint16_t y, uint16_t y_Reference,
                       const double *data, uint16_t data_length);

/* 绘制频谱坐标轴与频谱（不修改输入 data 数组） */
void LCD_Draw_FreqSpectrum(uint16_t x, uint16_t y, uint16_t y_Reference,
                           const double *data, uint16_t data_length);
void LCD_Draw_FreqSpectrum_axis(float view_points, uint16_t x, uint16_t y, uint16_t data_length);

#endif /* __OSCILLOSCOPE_H__ */
