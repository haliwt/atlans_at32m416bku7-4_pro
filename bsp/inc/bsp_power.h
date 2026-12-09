#ifndef __BSP_POWER_H
#define __BSP_POWER_H

#include "at32m412_416_wk_config.h"




void power_main_power_handler(void);

void main_board_task(void);

void fan_gear_fun(care_gear_e gear_level);

void fan_ptc_gear_fun(care_gear_e gear_level);


#endif 


