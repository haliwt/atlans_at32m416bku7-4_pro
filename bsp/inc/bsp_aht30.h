#ifndef __BSP_AHT30_H  
#define __BSP_AHT30_H
#include "at32m412_416_wk_config.h"


#define I2C_SCL_GPIO_PORT     GPIOB
#define I2C_SCL_GPIO_PIN      GPIO_PINS_6//GPIO_PINS_5

#define I2C_SDA_GPIO_PORT     GPIOB
#define I2C_SDA_GPIO_PIN      GPIO_PINS_5//GPIO_PINS_6

#define DRY_TARGET_TEMP   40    // 目标关闭温度 (℃)
#define DRY_HYSTERESIS    2     // 回差温度 (℃) -> 低于 38℃ 重新开启



/* ==================== 温控器结构体定义 ==================== */
typedef struct {
    int16_t target_temp;    // 目标关闭温度，例如 40 (℃)
    int16_t hysteresis;     // 回差温度（迟滞），例如 2 (℃) -> 低于 38℃ 才重新开启
    bool    is_initialized; // 首次执行标志：false-首次无迟滞，true-后续带迟滞
    bool    is_heating;     // 当前加热状态：true-已开启(DRY_ON)，false-已关闭(DRY_OFF)
} TempHystCtrl_t;


extern TempHystCtrl_t tempcompare_t;


void AHT30_Init(void);

uint8_t AHT30_Read_Data(int16_t *temperature, int16_t *humidity);

void TempCtrl_Process(TempHystCtrl_t *ctrl, uint8_t current_temp);



#endif 





