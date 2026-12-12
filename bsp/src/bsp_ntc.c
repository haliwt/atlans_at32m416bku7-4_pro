#include "bsp.h"




/* ==================== 硬件分压配置（请根据实际电路修改） ==================== */
#define NTC_PULLUP_RES_OHM      (10000U)  // 分压电阻阻值，单位：欧姆 (默认 10kΩ)
#define NTC_TO_GND              (1)       // 1: NTC接GND(3.3V->R->ADC->NTC->GND); 0: NTC接3.3V
#define ADC_MAX_VALUE           (4095U)   // 12位 ADC 满量程

/* ==================== 规格书 R-T 标称阻值表 (-30℃ ~ 120℃) ==================== */
/* 数据来源：RMF52D103F3435FBLXX 规格书第 7~11 页 Rnor 标称值，单位：欧姆 (Ω) */
#define RT_TABLE_START_TEMP     (-30)
#define RT_TABLE_END_TEMP       (120)
#define RT_TABLE_SIZE           (151)     // -30℃ 到 120℃ 共 151 个温度点
#define NTC_WIRE_SAFE_TEMP_01C  (1050)    // 规格书第4页：线材连续使用温度上限 105.0℃

static const uint32_t g_ntc_rt_table[RT_TABLE_SIZE] = {
    /* -30℃ ~ -21℃ (第7页) */
    116509, 110493, 104827, 99488, 94456, 89710, 85233, 81008, 77019, 73252,
    /* -20℃ ~ -11℃ (第7~8页) */
    69693,  66329,  63149,  60140, 57294, 54600, 52049, 49633, 47344, 45174,
    /* -10℃ ~ -1℃ (第8页) */
    43117,  41166,  39315,  37559, 35891, 34307, 32803, 31373, 30015, 28723,
    /* 0℃ ~ 9℃ (第8页) */
    27494,  26325,  25212,  24153, 23144, 22184, 21268, 20396, 19564, 18771,
    /* 10℃ ~ 19℃ (第8页) */
    18015,  17294,  16605,  15948, 15320, 14720, 14148, 13600, 13077, 12577,
    /* 20℃ ~ 29℃ (第8~9页) */
    12099,  11641,  11204,  10785, 10384, 10000, 9632,  9280,  8943,  8620,
    /* 30℃ ~ 39℃ (第9页) */
    8310,   8012,   7728,   7454,  7192,  6940,  6699,  6467,  6244,  6030,
    /* 40℃ ~ 49℃ (第9页) */
    5825,   5628,   5438,   5256,  5080,  4912,  4750,  4594,  4444,  4300,
    /* 50℃ ~ 59℃ (第9页) */
    4161,   4027,   3898,   3774,  3654,  3539,  3428,  3322,  3219,  3119,
    /* 60℃ ~ 69℃ (第9~10页) */
    3023,   2931,   2842,   2756,  2673,  2593,  2516,  2441,  2369,  2299,
    /* 70℃ ~ 79℃ (第10页) */
    2232,   2167,   2105,  2044,  1985,  1929,  1874,  1821,  1770,  1720,
    /* 80℃ ~ 89℃ (第10页) */
    1673,   1626,   1581,  1538,  1496,  1455,  1416,  1378,  1341,  1305,
    /* 90℃ ~ 99℃ (第10页) */
    1270,   1237,   1204,  1173,  1142,  1113,  1084,  1056,  1029,  1003,
    /* 100℃ ~ 109℃ (第10~11页) */
    977,    953,    929,   906,   883,   861,   840,   819,   799,   780,
    /* 110℃ ~ 120℃ (第11页) */
    761,    743,    725,   707,   691,   674,   658,   643,   628,   613,
    599
};

/* 引用外部 DMA 数组及 PTC 通道索引 */
//extern volatile uint16_t g_adc2_dma_buf[4];
#define ADC2_CH_PTC_IDX         (2)       // 对应 Sequence 3 (ADC_CHANNEL_5)

/**
 * @brief  获取 PTC 处 NTC 温度值 (单位: 0.1℃, 范围: -300 ~ 1200)
 * @param  temp_01c: 输出温度指针 (例如 1154 代表 115.4℃)
 * @retval  0: 温度正常 (-30.0℃ ~ 105.0℃)
 *          1: 预警：温度超过线材长期耐温 (105.0℃ ~ 120.0℃)，温度值仍正常输出
 *          2: 超限：温度高于 R-T 表上限 (> 120.0℃)，temp_01c 钳位为 1200
 *         -1: 空指针错误
 *         -2: 传感器开路或短路故障
 */
int8_t get_ptc_ntc_temperature_01c(int16_t *temp_01c)
{

    uint16_t low ,mid;
    uint16_t high ;
	int16_t  base_temp ;
	uint16_t adc_val ;


	if (temp_01c == NULL)
    {
        return -1;
    }

     adc_val = g_adc2_dma_buf[ADC2_CH_PTC_IDX];

    /* 1. 开路/短路硬件故障检测 */
    if ((adc_val <= 10) || (adc_val >= (ADC_MAX_VALUE - 10)))
    {
        return -2;
    }

    /* 2. 计算当前 NTC 电阻值 (单位: 欧姆) */
    uint32_t r_ntc = 0;
#if (NTC_TO_GND == 1)
    r_ntc = ((uint32_t)NTC_PULLUP_RES_OHM * adc_val) / (ADC_MAX_VALUE - adc_val);
#else
    r_ntc = ((uint32_t)NTC_PULLUP_RES_OHM * (ADC_MAX_VALUE - adc_val)) / adc_val;
#endif

    /* 3. 量程边界判断 */
    /* 低温下限 (-30.0℃) */
    if (r_ntc >= g_ntc_rt_table[0])
    {
        *temp_01c = RT_TABLE_START_TEMP * 10; // -300 (-30.0℃)
        return 0;
    }

    /* 高温上限 (> 120.0℃，对应第 11 页末尾 599Ω) */
    if (r_ntc <= g_ntc_rt_table[RT_TABLE_SIZE - 1])
    {
        *temp_01c = RT_TABLE_END_TEMP * 10;   // 1200 (120.0℃)
        return 2;
    }

    /* 4. 二分法查找电阻区间 */
    low = 0;
    high = RT_TABLE_SIZE - 1;
    while ((high - low) > 1)
    {
         mid = (low + high) >> 1;
        if (r_ntc > g_ntc_rt_table[mid])
        {
            high = mid;
        }
        else
        {
            low = mid;
        }
    }

    /* 5. 线性插值计算 0.1℃ 分辨率 */
    uint32_t r_high = g_ntc_rt_table[low];
    uint32_t r_low  = g_ntc_rt_table[high];
    base_temp = RT_TABLE_START_TEMP + (int16_t)low;

    int16_t decimal_01c = (int16_t)(((r_high - r_ntc) * 10) / (r_high - r_low));
	
    *temp_01c = (base_temp * 10) + decimal_01c;

    /* 若超过 105.0℃ 线材长期耐温范围，返回 1 提示主控（温度数值照常精确输出） */
    if (*temp_01c > NTC_WIRE_SAFE_TEMP_01C)
    {
        return 1;
    }

    return 0;
}








