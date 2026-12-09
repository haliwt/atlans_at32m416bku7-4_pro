#ifndef __BSP_ADC_H
#define __BSP_ADC_H
#include "at32m412_416_wk_config.h"


int8_t get_adc2_channel_voltage_mv(adc2_channel_id_t ch, uint16_t *voltage_mv);




#endif 



