#ifndef __BSP_CAN_H
#define __BSP_CAN_H

#include "at32m412_416_wk_config.h"




void can_rx_isr(void);


confirm_state AT32M416_CAN1_BusOff_CheckAndRecover(void);



#endif 



