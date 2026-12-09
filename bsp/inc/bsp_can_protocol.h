#ifndef __BSP_CAN_PROTOCOL_H
#define __BSP_CAN_PROTOCOL_H 
#include <stdbool.h>

#include "at32m412_416_wk_config.h"
#include "tx_api.h"               
#include "at32m412_416_can.h"     

/* CAN FD ID 定义 */
#define CAN_ID_CTRL         0x18000080  // 控制命令接收 ID (扩展帧)
#define CAN_ID_CTRL_2         0x18000050  // 控制命令接收 ID (扩展帧)


//#define CAN_ID_BROADCAST    0x1800000E  // 状态广播发送 ID (扩展帧)

/* 帧固定字节 */
#define FRAME_HEADER        0xAA
#define FRAME_TAIL          0x55

#if 0
/* 功能码定义 (Byte 0) */
#define FUNC_DEODORIZE      0x01        // 除异味
#define FUNC_MITES          0x02        // 除螨
#define FUNC_DISINFECT      0x03        // 消毒
#define FUNC_DRY            0x04        // 干燥
#define FUNC_POWER          0x05        // 开关机
//#endif 
/* 故障码定义 */
#define FAULT_NONE          0x00        // 无故障
#define FAULT_DOOR          0x01        // 门开关异常 (E1)
#define FAULT_SENSOR        0x02        // 传感器异常 (E2)
#define FAULT_OVERTEMP      0x03        // 超温保护
#define FAULT_DOOR_OPEN     0xFF        // 门开暂停
#endif 

/* 协议常量定义 */
#define FRAME_HEADER            0xAA
#define FRAME_TAIL              0x55
#define CAN_ADDR_BROADCAST      0x000E  // 状态广播接收地址
#define CAN_ID_BROADCAST        0x18000080 // 扩展帧ID，最低字节为本机发送地址(0x80~0x8F)
#define CAN_ID_BROADCAST_2      0x18000050

/* 过程型功能枚举 (对应状态广播 Byte0 Bit0~1) */
typedef enum {
    PROCESS_FUNC_OFF        = 0x00, // 关
    PROCESS_FUNC_DEODORIZE  = 0x01, // 除异味
    PROCESS_FUNC_MITE       = 0x02, // 除螨
    PROCESS_FUNC_STERILIZE  = 0x03  // 消毒
} process_func_e;

/* 功能挡位枚举 (对应状态广播 Byte1 Bit0~1 和 Bit2~3) */
typedef enum {
    CARE_GEAR_0 = 0x00, // 0挡 (关 / 自动完成首次提示)
    CARE_GEAR_1 = 0x01, // 1挡
    CARE_GEAR_2 = 0x02, // 2挡
    CARE_GEAR_3 = 0x03  // 3挡
} care_gear_e;

/* 故障码枚举 (对应状态广播 Byte6) */
typedef enum {
    FAULT_NONE              = 0x00, // 无故障
    FAULT_DOOR_SWITCH       = 0x01, // 门开关异常
    FAULT_SENSOR            = 0x02, // 传感器异常
    FAULT_OVER_TEMP         = 0x03, // 超温保护
    FAULT_DOOR_OPEN_PAUSE   = 0xFF  // 门开暂停 (优先级低于真实故障)
} care_fault_e;

/* 衣物护理机全局状态结构体 */
typedef struct {
    /* --- 1. 过程型功能状态 (除异味/除螨/消毒) --- */
    process_func_e process_func;      // 当前过程型功能 (Bit0~1)
    care_gear_e    process_gear;      // 过程型功能挡位 (Bit0~1: 0~3挡)

    uint16_t       remain_seconds;    // 过程型功能剩余时间(秒)，大端发送，仅过程型开启时有效
  
    /* --- 2. 干燥功能状态 (可与过程型功能并行) --- */
    bool           dry_func_en;       // 干燥功能开关 (Bit2: 0=关, 1=开)
    care_gear_e    dry_gear;          // 干燥功能挡位 (Bit2~3: 1~3挡，关闭时填0)

	uint16_t       dry_remain_seconds; // 过程型功能剩余时间(秒)，大端发送，仅过程型开启时有效

    /* --- 3. 环境传感器状态 --- */
    uint8_t        temperature;       // 当前温度 (℃)
    uint8_t        humidity;          // 当前湿度 (%RH，协议预留)

    /* --- 4. 故障与门状态 --- */
    care_fault_e   fault_code;        // 硬件故障码 (0x00~0x03，不含0xFF)
    bool           is_door_open;      // 当前门状态 (true=门开, false=门关)

    /* --- 5. 协议特殊逻辑辅助标志 --- */
    bool           auto_finish_flag;  // 自动完成提示标志：倒计时归0时置true，广播一次"功能开启+0挡"后清零并关闭功能
} care_status_t;

/* 全局状态实例声明 */
extern care_status_t g_care_status;


/* 全局全局状态变量声明 */


/* 异步通信组件声明 */
extern TX_SEMAPHORE   can_rx_semaphore; 
extern can_rxbuf_type g_can_rx_buffer; 

/* 函数声明 */
void protocol_parse_ctrl_frame(uint8_t *p_data, uint8_t len);
void can_parse_thread_handler(void); // 新增解析线程
void broadcast_thread_handler(void);

/* 硬件底层 CAN FD 发送接口伪代码，对接 AT32 硬件时需根据标准库实现 */
error_status AT32_CANFD_SendData(uint32_t id, uint8_t *p_data, uint8_t len);


#endif /* __BSP_CAN_PROTOCOL_H */


