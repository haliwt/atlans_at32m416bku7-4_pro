#ifndef __BSP_UVC_H
#define __BSP_UVC_H
#include "at32m412_416_wk_config.h"


void uvc_led_on(void);
void uvc_led_off(void);


void wk_tmr4_ch3_set_duty(uint8_t duty_percent);


void Hardware_Stop_All_Actuators(void);

#endif 

