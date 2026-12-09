#ifndef __BSP_NTC_H
#define __BSP_NTC_H
#include "at32m412_416_wk_config.h"

#define PTC_OVER_TEMP_THRESHOLD  100



int8_t get_ptc_ntc_temperature_01c(int16_t *temp_01c);



#endif 

