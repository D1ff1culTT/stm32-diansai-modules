# stm32-diansai-modules

全国大学生电子设计竞赛（信号处理 / 仪器仪表方向）**STM32F407 HAL 可复用驱动与算法模块库**。

所有模块均提炼自 2025 年备赛模块验证工程与国赛 G 题《电路模型探究装置》实战工程，已统一转换为 **UTF-8（无 BOM）** 编码，修复了已知边界/指针/逻辑 Bug，并附带独立的 CubeMX 配置与调用说明。

---

## 模块总览

### `drivers/` — 外设芯片驱动

| 类别 | 模块 | 路径 | 通信接口 | 核心功能 |
| :--- | :--- | :--- | :--- | :--- |
| DDS 信号源 | **AD9833** | [`drivers/dds/ad9833/`](drivers/dds/ad9833/) | 软件 SPI（3 线） | 正弦 / 方波 / 三角波输出、频率与相位设定 |
| DDS 信号源 | **AD9959** | [`drivers/dds/ad9959/`](drivers/dds/ad9959/) | 软件 SPI + Profile | 4 通道独立调频/调幅/调相、线性扫频、2FSK、2ASK、回读与断线重初始化 |
| 时钟发生器 | **Si5351A** | [`drivers/dds/si5351/`](drivers/dds/si5351/) | HAL 硬件 I2C | 3 路方波时钟输出（8 kHz ~ 160 MHz，基于 AN619 干净重写） |
| 外部 ADC | **ADS1115** | [`drivers/adc/ads1115/`](drivers/adc/ads1115/) | HAL 硬件 I2C | 16 位 4 通道单端/差分采集，单次与连续模式，输出 mV |
| 外部 ADC | **ADS1256** | [`drivers/adc/ads1256/`](drivers/adc/ads1256/) | 软件 SPI（6 线） | 24 位 8 通道高精度采集、内置 PGA、自校准与双极性电压换算 |
| 显示与触控 | **ILI9341 + XPT2046** | [`drivers/display/ili9341_touch/`](drivers/display/ili9341_touch/) | 硬件 SPI2 + 软件 SPI + I2C1 | 2.8 寸 LCD 底层、中文/ASCII 点阵字库、基础 GUI、电阻触摸与 AT24Cxx 校准存储 |

### `modules/` — 信号处理、测量与 UI 封装

| 类别 | 模块 | 路径 | 依赖 | 核心功能 |
| :--- | :--- | :--- | :--- | :--- |
| DSP 算法 | **fft_analyzer** | [`modules/dsp/fft_analyzer/`](modules/dsp/fft_analyzer/) | 标准 C + `<math.h>`（配合 CMSIS-DSP） | 峰值定位、相位/相位差、汉宁窗/平顶窗、三谱线插值、THD、波形识别、滤波器类型识别 |
| DSP 算法 | **fir_sweep** | [`modules/dsp/fir_sweep/`](modules/dsp/fir_sweep/) | 标准 C + `<math.h>` | 基于实测扫频幅频曲线通过 IDFT + 汉明窗设计线性相位 FIR 滤波器 |
| 测量算法 | **timer_phase** | [`modules/measurement/timer_phase/`](modules/measurement/timer_phase/) | 标准 C + `<math.h>` | TIM PWM 输入捕获测占空比换算相位差（多帧平均）、损耗因数 $D$ 与品质因数 $Q$ |
| UI 封装 | **lcd_ui** | [`modules/ui/lcd_ui/`](modules/ui/lcd_ui/) | `ili9341_touch` | 居中/左对齐文本刷新、触控区域判定、圆角矩形按钮（`LCD_Button`） |
| UI 封装 | **oscilloscope** | [`modules/ui/oscilloscope/`](modules/ui/oscilloscope/) | `ili9341_touch` | 时域波形坐标轴与波形绘制、频谱坐标轴与非破坏性归一化频谱绘制 |

---

## 目录结构

```text
stm32-diansai-modules/
├── drivers/
│   ├── dds/
│   │   ├── ad9833/
│   │   ├── ad9959/
│   │   └── si5351/
│   ├── adc/
│   │   ├── ads1115/
│   │   └── ads1256/
│   └── display/
│       └── ili9341_touch/
└── modules/
    ├── dsp/
    │   ├── fft_analyzer/
    │   └── fir_sweep/
    ├── measurement/
    │   └── timer_phase/
    └── ui/
        ├── lcd_ui/
        └── oscilloscope/
```

---

## 快速移植指南

1. **拷贝所需模块目录**到你的 STM32CubeMX 工程（如 `APP/` 或 `bsp/`）。
2. 在 Keil MDK / CMake 中**添加对应头文件搜索路径**，并将 `.c` 文件加入工程编译。
3. 按照各子目录 `README.md` 中的表格在 CubeMX 中配置对应的 **Pin Label / 外设**（如 `AD9959_CS`、`SPI2`、`I2C1`、`TIM2` 等）。
4. 若使用 `fft_analyzer` 配合 CMSIS-DSP，请在 CubeMX / Keil RTE 中勾选 `DSP` 组件并添加宏 `ARM_MATH_CM4`（针对 F4 系列）。

---

## 整理时已修复的典型 Bug 清单

- **`ad9833`**：修复 `4096 / 360` 整数除法截断；频率字改用 `double` + `uint32_t` 防溢出；调频后自动恢复当前波形模式（方波/三角波不再被复位成正弦波）。
- **`ad9959`**：补齐 `Sweep_Frequency()` 两处 `switch` 缺失的 `break`；修复 `Stop_AD9959()` 误读 `CFTW0_ADD`；修复 `SET_2ASK()` 幅度字位移错误（`>> 22` → `>> 16`）；消除无符号数比较警告。
- **`si5351`**：原参考源码标注“禁止转载”，已依据 Silicon Labs AN619 公开寄存器手册**重新编写**为干净的 HAL 硬件 I2C 驱动。
- **`ads1115`**：修复 `ADS1115_ReadRawData()` 中 `HAL_I2C_Master_Transmit` 长度误传 `3`（数组仅 1 字节）导致的越界读取；补齐连续/单次模式未初始化字段。
- **`ads1256`**：`wait_drdy` 超时循环从 `100` 增至 `400000`；修正 24 位有符号返回值类型并补充双极性电压换算；去除对外部 `usart.h`/`delay_us` 的强耦合。
- **`ili9341_touch`**：修复 `touch.h` 末尾多余反引号；修复 `24cxx.h` 自定义 `enum bool` 与 `<stdbool.h>` 的冲突；补齐 `gui.h` 中 `LCD_ArcRect` 声明；`touch.c` 的 `delay_us` 改为 `static`。
- **`fft_analyzer`**：峰值下标改用 `uint16_t`（修复 `(uint8_t)` 截断）；相位计算改用 `atan2f`；修复汉宁窗 `i=0` 下标下溢；补全 THD/波形/滤波器判别越界与除零保护。
- **`fir_sweep`**：将 `processFIRFilter()` 中缓冲区指针回绕 `index = ...` 移入 `for` 循环内部（核心 Bug）；修正频率映射公式与 `malloc` 判空回收；提升 `M_PI` 精度。
- **`timer_phase`**：封装为无全局变量句柄，增加除零与跨 ±180° 边界均值保护。
- **`lcd_ui` / `oscilloscope`**：补齐 `LCD_botton` 声明并新增 `LCD_Button` 别名；去除全局变量 `SAM_FRE` 耦合；修复画波形越界及画频谱原地篡改数组的问题。

---

## 致谢与说明

- `drivers/dds/ad9833` 原始 HAL 驱动作者：**Bardia Alikhan Afshar**。
- `drivers/display/ili9341_touch` 底层 LCD/GUI 驱动源自：**深圳市全动电子技术有限公司（QDtech / LCDWiki）**。
- `drivers/dds/si5351` 依据 **Silicon Labs AN619** 公开手册全新实现。
