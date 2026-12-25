/**
 * @file    si5351.c
 * @brief   Clean-room Si5351A three-channel clock generator driver using STM32 HAL I2C.
 *          Implemented strictly from the public Silicon Labs AN619 register specification.
 */
#include "si5351.h"

#define SI5351_I2C_TIMEOUT_MS 100U
#define SI5351_MIN_VCO_HZ     600000000UL
#define SI5351_MAX_VCO_HZ     900000000UL
#define SI5351_MIN_FREQ_HZ    8000UL
#define SI5351_MAX_FREQ_HZ    160000000UL

static I2C_HandleTypeDef *s_hi2c = NULL;

static HAL_StatusTypeDef si5351_write_reg(uint8_t reg, uint8_t value)
{
    if (s_hi2c == NULL)
    {
        return HAL_ERROR;
    }
    return HAL_I2C_Mem_Write(s_hi2c, SI5351_I2C_ADDR, reg, I2C_MEMADD_SIZE_8BIT,
                             &value, 1U, SI5351_I2C_TIMEOUT_MS);
}

static HAL_StatusTypeDef si5351_write_synth_params(uint8_t base_reg,
                                                   uint32_t p1, uint32_t p2, uint32_t p3,
                                                   uint8_t r_div_bits)
{
    uint8_t buf[8];
    buf[0] = (uint8_t)((p3 >> 8) & 0xFFU);
    buf[1] = (uint8_t)(p3 & 0xFFU);
    buf[2] = (uint8_t)(((p1 >> 16) & 0x03U) | (r_div_bits & 0x70U));
    buf[3] = (uint8_t)((p1 >> 8) & 0xFFU);
    buf[4] = (uint8_t)(p1 & 0xFFU);
    buf[5] = (uint8_t)((((p3 >> 16) & 0x0FU) << 4) | ((p2 >> 16) & 0x0FU));
    buf[6] = (uint8_t)((p2 >> 8) & 0xFFU);
    buf[7] = (uint8_t)(p2 & 0xFFU);

    return HAL_I2C_Mem_Write(s_hi2c, SI5351_I2C_ADDR, base_reg, I2C_MEMADD_SIZE_8BIT,
                             buf, sizeof(buf), SI5351_I2C_TIMEOUT_MS);
}

static HAL_StatusTypeDef si5351_config_pll(uint8_t pll_reg, uint32_t pll_freq_hz)
{
    uint32_t mult = pll_freq_hz / SI5351_XTAL_FREQ_HZ;
    uint32_t rem = pll_freq_hz % SI5351_XTAL_FREQ_HZ;
    uint32_t denom = 1048575UL;
    uint32_t num = (uint32_t)(((uint64_t)rem * (uint64_t)denom) / (uint64_t)SI5351_XTAL_FREQ_HZ);

    uint32_t frac = (uint32_t)(((uint64_t)128U * (uint64_t)num) / (uint64_t)denom);
    uint32_t p1 = 128U * mult + frac - 512U;
    uint32_t p2 = 128U * num - denom * frac;
    uint32_t p3 = denom;

    return si5351_write_synth_params(pll_reg, p1, p2, p3, 0U);
}

HAL_StatusTypeDef SI5351_Init(I2C_HandleTypeDef *hi2c)
{
    if (hi2c == NULL)
    {
        return HAL_ERROR;
    }
    s_hi2c = hi2c;

    /* 默认关闭所有输出，防止上电瞬态毛刺 */
    HAL_StatusTypeDef st = si5351_write_reg(SI5351_REG_OUTPUT_ENABLE_CTRL, 0xFFU);
    if (st != HAL_OK)
    {
        return st;
    }

    /* 掉电 CLK0~CLK2 等待配置 */
    for (uint8_t ch = 0; ch < 3U; ch++)
    {
        st = si5351_write_reg((uint8_t)(SI5351_REG_CLK0_CTRL + ch), 0x80U);
        if (st != HAL_OK)
        {
            return st;
        }
    }

    /* 默认负载电容 10 pF（0xD2），与常见 25 MHz 晶振匹配 */
    return si5351_write_reg(SI5351_REG_XTAL_LOAD_CAP, 0xD2U);
}

HAL_StatusTypeDef SI5351_EnableChannel(uint8_t ch0, uint8_t ch1, uint8_t ch2)
{
    /* OEB 寄存器低电平使能输出 */
    uint8_t oeb = 0xFFU;
    if (ch0)
    {
        oeb &= (uint8_t)~(1U << 0);
    }
    if (ch1)
    {
        oeb &= (uint8_t)~(1U << 1);
    }
    if (ch2)
    {
        oeb &= (uint8_t)~(1U << 2);
    }
    return si5351_write_reg(SI5351_REG_OUTPUT_ENABLE_CTRL, oeb);
}

HAL_StatusTypeDef SI5351_SetFrequency(uint8_t channel, uint32_t freq_hz)
{
    if (s_hi2c == NULL || channel > 2U)
    {
        return HAL_ERROR;
    }
    if (freq_hz < SI5351_MIN_FREQ_HZ)
    {
        freq_hz = SI5351_MIN_FREQ_HZ;
    }
    if (freq_hz > SI5351_MAX_FREQ_HZ)
    {
        freq_hz = SI5351_MAX_FREQ_HZ;
    }

    /* 低频段通过 R 分频（1~128）将目标频率提升至 MultiSynth 可达范围 */
    uint8_t r_div_step = 0U;
    uint32_t ms_freq = freq_hz;
    while (ms_freq < 500000UL && r_div_step < 7U)
    {
        ms_freq <<= 1;
        r_div_step++;
    }
    uint8_t r_div_bits = (uint8_t)(r_div_step << 4);

    /* 选择偶数整数分频系数使 VCO 落在 600~900 MHz 区间 */
    uint32_t divider = SI5351_MAX_VCO_HZ / ms_freq;
    if (divider < 4U)
    {
        divider = 4U;
    }
    if (divider & 1U)
    {
        divider--;
    }
    uint32_t pll_freq = divider * ms_freq;
    if (pll_freq < SI5351_MIN_VCO_HZ)
    {
        divider += 2U;
        pll_freq = divider * ms_freq;
    }

    /* CH0/CH1 使用 PLLA，CH2 使用 PLLB（便于至少两路独立任意频率输出） */
    uint8_t pll_reg = (channel == 2U) ? SI5351_REG_SYNTH_PLLB : SI5351_REG_SYNTH_PLLA;
    uint8_t ms_reg = (uint8_t)(SI5351_REG_SYNTH_MS0 + channel * 8U);
    uint8_t clk_reg = (uint8_t)(SI5351_REG_CLK0_CTRL + channel);
    uint8_t clk_src = (channel == 2U) ? SI5351_CLK_SRC_PLLB : SI5351_CLK_SRC_PLLA;

    HAL_StatusTypeDef st = si5351_config_pll(pll_reg, pll_freq);
    if (st != HAL_OK)
    {
        return st;
    }

    uint32_t p1 = 128U * divider - 512U;
    st = si5351_write_synth_params(ms_reg, p1, 0U, 1U, r_div_bits);
    if (st != HAL_OK)
    {
        return st;
    }

    /* 0x4F: MS_INT=1 (整数模式), 8mA 驱动强度, 启用对应 PLL 源 */
    uint8_t clk_ctrl = (uint8_t)(0x4FU | clk_src);
    st = si5351_write_reg(clk_reg, clk_ctrl);
    if (st != HAL_OK)
    {
        return st;
    }

    /* 复位对应 PLL */
    uint8_t reset_mask = (channel == 2U) ? 0x80U : 0x20U;
    return si5351_write_reg(SI5351_REG_PLL_RESET, reset_mask);
}
