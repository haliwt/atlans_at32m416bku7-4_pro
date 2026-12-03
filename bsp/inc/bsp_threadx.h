#ifndef __BSP_THREADX_H
#define __BSP_THREADX_H
#include "at32m412_416_wk_config.h"

#include "tx_api.h"




extern TX_QUEUE can_rx_queue;

void tx_event_flag_set_fun(void);

#endif 


