# ILI9341 2.8 寸 SPI LCD + XPT2046 电阻触摸驱动

整理自 2025 电赛 G 题实战工程（`2025/G_project/1.3.6/APP`），基于 **STM32 HAL 硬件 SPI2 + 软件 SPI 触摸 + I2C1 AT24CXX 校准参数存储**。

## 文件说明
- `lcd.h` / `lcd.c`：ILI9341 底层初始化、方向设置、窗口与 GRAM 写入（硬件 `SPI2`）。
- `font.h`：ASCII 与中文点阵字库（16/24/32 点阵，完整无损转为 UTF-8）。
- `gui.h` / `gui.c`：点、线、矩形、圆角矩形（`LCD_ArcRect`）、圆、三角形、字符串与居中文字绘制。
- `touch.h` / `touch.c`：XPT2046/ADS7846 电阻触摸扫描与四点校准。
- `24cxx.h` / `24cxx.c`：AT24Cxx EEPROM 读写（默认 `AT24C128`），用于掉电保存触摸校准参数。

## 主要修复与改进
- 全部文件由 GB18030 无损转换为 **UTF-8（无 BOM）**，并统一头文件为小写引用（`font.h`, `gui.h`, `lcd.h`, `touch.h`, `24cxx.h`）。
- 修复 `touch.h` 文件末尾多余反引号（``#endif` ``）。
- 修复 `24cxx.h` 自定义 `enum bool` 与 `<stdbool.h>` 的冲突，改用标准 `<stdbool.h>` 与 `"main.h"`。
- 补充 `gui.h` 中缺失的 `LCD_ArcRect()` 函数声明。
- 将 `touch.c` 中的 `delay_us()` 设为 `static`，移除无用的 `tim.h` 依赖并修复其乱码注释。

## CubeMX 配置要点
1. **LCD（硬件 SPI2）**：开启 `SPI2`（全双工主机、8 位、MSB First），并配置 4 个推挽输出引脚：
   - `CS`、`DC`、`RST`、`LED`（背光控制，Pin Label 与 `lcd.h` / `lcd.c` 一致）。
2. **电阻触摸（GPIO 模拟 SPI）**：配置 5 个引脚：
   - 输入上拉：`T_IRQ`、`T_DO`
   - 推挽输出：`T_DIN`、`T_CLK`、`T_CS`
3. **校准存储（硬件 I2C1）**：开启 `I2C1`，连接板载 `AT24Cxx`（若无 EEPROM，可自行屏蔽 `TP_Get_Adjdata` / `TP_Save_Adjdata` 调用）。

## 调用示例
```c
#include "lcd.h"
#include "gui.h"
#include "touch.h"

LCD_Init();
LCD_direction(2);   /* 横/竖屏方向: 0~3 */
TP_Init();
LCD_Clear(WHITE);
Gui_StrCenter(0, 120, RED, WHITE, (uint8_t *)"Hello STM32", 16, 1);
```

> **汉字显示编码说明**：`font.h` 已统一转为 UTF-8 保存（仓库内全部源码均为 UTF-8）；但 `gui.c` 的 `GUI_DrawFont16/24/32` 默认按 **2 字节 GBK 内码**索引汉字。若在工程中需要显示中文汉字，请在编译器中配置执行字符集为 GBK（如 GCC `-fexec-charset=GBK`）或将 `font.h` 按需另存为 GBK。英文/数字/符号不受影响。

## 致谢
底层 LCD/GUI 驱动源自深圳市全动电子技术有限公司（QDtech / LCDWiki）示例工程。
