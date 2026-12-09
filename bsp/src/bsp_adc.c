#include "bsp.h"

/* 定义 DMA 接收缓冲区（必须加 volatile） */
volatile uint16_t g_adc2_dma_buf[4] = {0};

/* 通道下标枚举，严格对应 Sequence 1 ~ 4 */
typedef enum {
    ADC2_CH_FAN_1 = 0, // IN0: FAN_ADC_1
    ADC2_CH_LIGHT = 1, // IN1: LIGHT_ADC
    ADC2_CH_PTC   = 2, // IN5: PTC_ADC
    ADC2_CH_FAN_2 = 3, // IN7: FAN_ADC_2
    ADC2_CH_TOTAL
} adc2_channel_id_t;

/**
 * @brief  通用获取 ADC2 指定通道电压值 (单位: mV)
 * @param  ch: 通道枚举 (ADC2_CH_FAN_1 / LIGHT / PTC / FAN_2)
 * @param  voltage_mv: 输出电压值指针 (mV)
 * @retval 0: 成功, -1: 参数错误
 */
int8_t get_adc2_channel_voltage_mv(adc2_channel_id_t ch, uint16_t *voltage_mv)
{
    if ((voltage_mv == NULL) || (ch >= ADC2_CH_TOTAL))
    {
        return -1;
    }

    /* 直接从 DMA 后台刷新的数组中读取最新值 */
    uint16_t adc_val = g_adc2_dma_buf[ch];

    /* 纯整型换算为毫伏 (3.3V 参考电压 = 3300mV，12位分辨率 4095) */
    *voltage_mv = (uint16_t)(((uint32_t)adc_val * 3300) / 4095);

    return 0;
}




