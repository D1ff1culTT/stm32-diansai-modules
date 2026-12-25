#ifndef __DISPLAY_H__
#define __DISPLAY_H__

#include "main.h"
#include "lcd.h"
#include "gui.h"
#include "touch.h"
#include <stdbool.h>
#include <stdint.h>
#include <string.h>

void LCD_display_mid(uint8_t *body, uint16_t y, uint16_t size, bool Rectangle);
void LCD_display(uint8_t *body, uint16_t x, uint16_t y, uint8_t size, bool Rectangle);
bool touch_or_not(uint16_t x, uint16_t y, uint16_t x_end, uint16_t y_end);
bool LCD_botton(uint8_t *body, uint16_t x, uint16_t y, uint16_t size, bool Rectangle, bool mid);

/* 规范拼写别名，保持对原工程 LCD_botton 调用的兼容 */
#define LCD_Button LCD_botton

#endif /* __DISPLAY_H__ */
