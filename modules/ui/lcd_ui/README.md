# LCD 触控按钮与文本显示封装（lcd_ui）

整理自 2025 电赛 G 题（`2025/G_project/1.3.6/APP/LCD/display.*`），在 `ili9341_touch` 驱动之上封装居中/左对齐带刷新文字显示、区域触控判定及圆角矩形按钮。

## 主要修复与改进
- 清理重复 `#include "main.h"` 和无用的 `#include "test.h"`、冗余全局变量 `int i = 100;` 与 `extern uint8_t page;`。
- 补齐 `display.h` 中缺失的 `LCD_botton()` 函数声明，并提供拼写规范的 `LCD_Button` 别名。
- 为坐标计算补充边界保护，防止字符串过长或坐标靠近屏幕边缘时产生无符号下溢。

## 依赖
- `drivers/display/ili9341_touch`（`lcd.h`、`gui.h`、`touch.h`）

## 调用示例
```c
#include "display.h"

LCD_display_mid((uint8_t *)"Freq = 1000Hz", 62, 16, false);

if (LCD_Button((uint8_t *)"Start", 0, 120, 32, true, true))
{
    /* 处理按钮按下事件 */
}
```
