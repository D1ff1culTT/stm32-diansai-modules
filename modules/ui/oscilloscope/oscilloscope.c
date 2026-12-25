#include "oscilloscope.h"
#include <stdio.h>

static uint32_t s_sample_rate_hz = 204800UL;

void Oscilloscope_SetSampleRate(uint32_t sample_rate_hz)
{
    if (sample_rate_hz > 0UL)
    {
        s_sample_rate_hz = sample_rate_hz;
    }
}

void LCD_Draw_SineWave_axis(uint16_t x, uint16_t y, uint16_t x_end, uint16_t y_end, uint16_t y_Reference)
{
    POINT_COLOR = RED;
    LCD_DrawLine(x, y, x, y_end);                 /* Y 轴 */
    LCD_DrawLine(x_end - 10, y - 5, x_end, y);    /* X 轴箭头 */
    LCD_DrawLine(x_end - 10, y + 5, x_end, y);
    Show_Str(16, y, RED, BLUE, (uint8_t *)"0", 16, 1);

    LCD_DrawLine(x, y, x_end, y);                 /* X 轴 */
    LCD_DrawLine(x - 5, y_end + 10, x, y_end);    /* Y 轴箭头 */
    LCD_DrawLine(x + 5, y_end + 10, x, y_end);

    float scale = (float)y_Reference / 3.3f;
    uint16_t y_1v = (uint16_t)(y - 1.0f * scale);
    uint16_t y_2v = (uint16_t)(y - 2.0f * scale);
    uint16_t y_3v3 = (uint16_t)(y - 3.3f * scale);

    LCD_DrawLine(x - 5, y_3v3, x + 5, y_3v3);
    Show_Str(16, y_3v3, RED, BLUE, (uint8_t *)"3.3", 16, 1);
    LCD_DrawLine(x - 5, y_1v, x + 5, y_1v);
    Show_Str(16, y_1v, RED, BLUE, (uint8_t *)"1.0", 16, 1);
    LCD_DrawLine(x - 5, y_2v, x + 5, y_2v);
    Show_Str(16, y_2v, RED, BLUE, (uint8_t *)"2.0", 16, 1);
}

void LCD_Draw_SineWave(float view_points, uint16_t x, uint16_t y, uint16_t y_Reference,
                       const double *data, uint16_t data_length)
{
    if (data == NULL || data_length < 2U || view_points < 2.0f || lcddev.width <= (x + 10U))
    {
        return;
    }

    uint16_t count = (uint16_t)view_points;
    if (count > (uint16_t)(data_length - 1U))
    {
        count = (uint16_t)(data_length - 1U);
    }

    float draw_width = (float)(lcddev.width - 2U * x);
    if (draw_width <= 0.0f)
    {
        return;
    }
    float pts_per_px = (float)count / draw_width;
    float scale = (float)y_Reference / 3.3f;

    for (uint16_t i = 0; i < count; i++)
    {
        uint16_t x0 = (uint16_t)((float)i / pts_per_px + x);
        uint16_t x1 = (uint16_t)((float)(i + 1U) / pts_per_px + x);
        uint16_t y0 = (uint16_t)(y - data[i] * scale);
        uint16_t y1 = (uint16_t)(y - data[i + 1U] * scale);
        LCD_DrawLine(x1, y1, x0, y0);
    }
}

void LCD_Draw_FreqSpectrum(uint16_t x, uint16_t y, uint16_t y_Reference,
                           const double *data, uint16_t data_length)
{
    if (data == NULL || data_length < 2U || lcddev.width <= (2U * x))
    {
        return;
    }

    uint16_t map = 55U;
    if (map > (uint16_t)(data_length - 1U))
    {
        map = (uint16_t)(data_length - 1U);
    }

    float draw_width = (float)(lcddev.width - 2U * x);
    float px_step = draw_width / (float)map;
    float y_scale = (float)y_Reference / 3.3f;

    for (uint16_t i = 0; i < map; i++)
    {
        double norm0 = (i == 0U) ? (data[0] / (double)data_length)
                                 : (data[i] / ((double)data_length * 0.5));
        double norm1 = data[i + 1U] / ((double)data_length * 0.5);

        uint16_t x0 = (uint16_t)((float)i * px_step + x);
        uint16_t x1 = (uint16_t)((float)(i + 1U) * px_step + x);
        uint16_t y0 = (uint16_t)(y - norm0 * y_scale);
        uint16_t y1 = (uint16_t)(y - norm1 * y_scale);
        LCD_DrawLine(x1, y1, x0, y0);
    }
}

void LCD_Draw_FreqSpectrum_axis(float view_points, uint16_t x, uint16_t y, uint16_t data_length)
{
    if (data_length == 0U || view_points <= 0.0f || lcddev.width <= (2U * x))
    {
        return;
    }

    POINT_COLOR = RED;
    char text[30];
    float draw_width = (float)(lcddev.width - 2U * x);
    float pts_per_px = view_points / draw_width;
    int max_i = (int)(draw_width * view_points / (float)data_length);
    int step = (int)(view_points / 25.0f);
    if (step <= 0)
    {
        step = 1;
    }

    for (int i = 0; i < max_i; i += step)
    {
        int x_axis = (int)((float)i * 10000.0f * (float)data_length / (float)s_sample_rate_hz / pts_per_px + x);
        if (x_axis < 0 || x_axis >= (int)lcddev.width)
        {
            continue;
        }
        if ((i / step) % 2 == 0)
        {
            LCD_DrawLine((uint16_t)x_axis, (uint16_t)(y - 10U), (uint16_t)x_axis, y);
            snprintf(text, sizeof(text), "%dk", (i / step) * 10);
            int tx = (i == 0) ? (x_axis - (int)x) : (x_axis - 2 * (int)x - 5);
            if (tx < 0)
            {
                tx = 0;
            }
            Show_Str((uint16_t)tx, y, RED, BLUE, (uint8_t *)text, 16, 1);
        }
        else
        {
            LCD_DrawLine((uint16_t)x_axis, (uint16_t)(y - 5U), (uint16_t)x_axis, y);
        }
    }
}
