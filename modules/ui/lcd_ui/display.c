#include "display.h"

/**
 * @brief  居中显示文本（可选绘制外框）
 * @param  body       字符串指针
 * @param  y          起始 y 坐标
 * @param  size       字号 (16 / 24 / 32)
 * @param  Rectangle  是否绘制矩形边框
 */
void LCD_display_mid(uint8_t *body, uint16_t y, uint16_t size, bool Rectangle)
{
    if (body == NULL)
    {
        return;
    }

    if (Rectangle)
    {
        uint16_t y_top = (y >= 5U) ? (uint16_t)(y - 5U) : 0U;
        LCD_Fill(0, y_top, lcddev.width, (uint16_t)(y + size + 5U), WHITE);
        Gui_StrCenter(0, y, RED, BLUE, body, (uint8_t)size, 1);

        uint16_t text_w = (uint16_t)(strlen((const char *)body) * (size / 2U));
        uint16_t x1 = (lcddev.width > text_w) ? (uint16_t)((lcddev.width - text_w) / 2U) : 0U;
        uint16_t rx1 = (x1 >= 10U) ? (uint16_t)(x1 - 10U) : 0U;
        uint16_t rx2 = (uint16_t)(x1 + text_w + 10U);
        if (rx2 > lcddev.width)
        {
            rx2 = lcddev.width;
        }
        LCD_DrawRectangle(rx1, y_top, rx2, (uint16_t)(y + size + 5U));
    }
    else
    {
        LCD_Fill(0, y, lcddev.width, (uint16_t)(y + size), WHITE);
        Gui_StrCenter(0, y, RED, BLUE, body, (uint8_t)size, 1);
    }
}

/**
 * @brief  左对齐显示文本（可选绘制外框）
 */
void LCD_display(uint8_t *body, uint16_t x, uint16_t y, uint8_t size, bool Rectangle)
{
    if (body == NULL)
    {
        return;
    }

    if (Rectangle)
    {
        uint16_t y_top = (y >= 5U) ? (uint16_t)(y - 5U) : 0U;
        uint16_t rx1 = (x >= 10U) ? (uint16_t)(x - 10U) : 0U;
        uint16_t text_w = (uint16_t)(strlen((const char *)body) * (size / 2U));
        uint16_t rx2 = (uint16_t)(x + text_w + 10U);
        if (rx2 > lcddev.width)
        {
            rx2 = lcddev.width;
        }
        LCD_Fill(0, y_top, lcddev.width, (uint16_t)(y + size + 5U), WHITE);
        Show_Str(x, y, RED, BLUE, body, size, 1);
        LCD_DrawRectangle(rx1, y_top, rx2, (uint16_t)(y + size + 5U));
    }
    else
    {
        LCD_Fill(x, y, lcddev.width, (uint16_t)(y + size), WHITE);
        Show_Str(x, y, RED, BLUE, body, size, 1);
    }
}

/**
 * @brief  判断当前触摸点是否落在矩形区域 [x, x_end] x [y, y_end] 内
 */
bool touch_or_not(uint16_t x, uint16_t y, uint16_t x_end, uint16_t y_end)
{
    tp_dev.scan(0);
    if ((tp_dev.sta & TP_PRES_DOWN) != 0U)
    {
        if (tp_dev.x >= x && tp_dev.x <= x_end && tp_dev.y >= y && tp_dev.y <= y_end)
        {
            return true;
        }
    }
    return false;
}

/**
 * @brief  绘制文字按钮并检测是否被按下
 */
bool LCD_botton(uint8_t *body, uint16_t x, uint16_t y, uint16_t size, bool Rectangle, bool mid)
{
    if (body == NULL)
    {
        return false;
    }

    uint16_t text_w = (uint16_t)(strlen((const char *)body) * (size / 2U));
    if (mid)
    {
        x = (lcddev.width > text_w) ? (uint16_t)((lcddev.width - text_w) / 2U) : 0U;
        Gui_StrCenter(0, y, RED, BLUE, body, (uint8_t)size, 1);
    }
    else
    {
        Show_Str(x, y, RED, BLUE, body, (uint8_t)size, 1);
    }

    uint16_t rx1 = (x >= 10U) ? (uint16_t)(x - 10U) : 0U;
    uint16_t ry1 = (y >= 5U) ? (uint16_t)(y - 5U) : 0U;
    uint16_t rx2 = (uint16_t)(x + text_w + 10U);
    uint16_t ry2 = (uint16_t)(y + size + 5U);
    if (rx2 > lcddev.width)
    {
        rx2 = lcddev.width;
    }

    if (Rectangle)
    {
        POINT_COLOR = BLACK;
        LCD_ArcRect(rx1, ry1, rx2, ry2, BLACK);
    }

    return touch_or_not(rx1, ry1, rx2, ry2);
}
