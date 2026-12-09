#ifndef __BSP_ADC_H
#define __BSP_ADC_H
#include "at32m412_416_wk_config.h"


/* 通道下标枚举，严格对应 Sequence 1 ~ 4 */
typedef enum {
    ADC2_CH_FAN_1 = 0, // IN0: FAN_ADC_1
    ADC2_CH_LIGHT = 1, // IN1: LIGHT_ADC
    ADC2_CH_PTC   = 2, // IN5: PTC_ADC
    ADC2_CH_FAN_2 = 3, // IN7: FAN_ADC_2
    ADC2_CH_TOTAL
} adc2_channel_id_t;


int8_t get_adc2_channel_voltage_mv(adc2_channel_id_t ch, uint16_t *voltage_mv);




#endif 



