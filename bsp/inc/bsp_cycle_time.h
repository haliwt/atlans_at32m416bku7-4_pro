#ifndef  __BSP_CYCLE_TIME_H
#define __BSP_CYCLE_TIME_H
#include "at32m412_416_wk_config.h"



/* 常用时间单位转换宏 (以毫秒 ms 为基准) */
#define TIME_TWO_HOURS          2 
#define TIME_TEN_MIN            10
#define TIME_HOUR_TO_MS(h)      ((uint32_t)(h) * 3600UL * 1000UL)

/* 周期运行状态枚举 */
typedef enum {
    CYCLE_STATE_STOPPED = 0,    // 停止状态
    CYCLE_STATE_WORKING,        // 工作中 (例如: 2小时)
    CYCLE_STATE_RESTING         // 休息中 (例如: 10分钟)
} cycle_state_t;

/* 状态切换事件枚举 (用于触发一次性动作，如开关继电器、上报状态) */
typedef enum {
    CYCLE_EVENT_NONE = 0,       // 无状态变化
    CYCLE_EVENT_START_WORK,     // 刚刚进入【工作】状态
    CYCLE_EVENT_START_REST,     // 刚刚进入【休息】状态
    CYCLE_EVENT_STOPPED         // 刚刚进入【停止】状态
} cycle_event_t;

/* 周期定时器对象结构体 (支持同时创建多个独立实例) */
typedef struct CYCLE_TIMER{
    cycle_state_t state;        // 当前状态
    volatile uint8_t  timer_one_second_counter;
    volatile uint16_t work_duration_min;  // 工作持续时间 (min)
    bool   wr_rest_ten_minutes_flag;
    volatile uint8_t rest_duration_min;  // 休息持续时间 (ms)
    uint8_t state_start_tick;  // 进入当前状态时的系统绝对时间戳 (ms)
    uint8_t cycle_count;       // 已完成的完整循环次数
    volatile uint8_t timer_one_min_counter;
	volatile uint8_t timer_10ms_cnt;
} Cycle_Timer_T;


extern Cycle_Timer_T cycle_timer_t;

/* ==================== 接口函数声明 ==================== */

/**
  * @brief  初始化周期定时器参数
  * @param  timer:            定时器句柄指针
  * @param  work_duration_ms: 工作时长 (毫秒)
  * @param  rest_duration_ms: 休息时长 (毫秒)
  */
void CycleTimer_Init(void);

/**
  * @brief  启动周期循环 (默认从【工作】状态开始)
  * @param  timer:       定时器句柄指针
  * @param  now_tick_ms: 当前系统绝对时间戳 (毫秒)
  */
//void CycleTimer_Start(cycle_timer_t *timer, uint32_t now_tick_ms);

/**
  * @brief  停止周期循环
  * @param  timer: 定时器句柄指针
  */
//void CycleTimer_Stop(cycle_timer_t *timer);

/**
  * @brief  周期调度轮询函数 (在主循环或定时任务中调用)
  * @param  timer:       定时器句柄指针
  * @param  now_tick_ms: 当前系统绝对时间戳 (毫秒)
  * @return 返回状态切换事件 (仅在切换瞬间返回对应事件，其余时间返回 CYCLE_EVENT_NONE)
  */
void CycleTimer_Process(void);

/**
  * @brief  获取当前状态剩余时间 (毫秒)，方便屏幕倒计时显示或上报
  * @param  timer:       定时器句柄指针
  * @param  now_tick_ms: 当前系统绝对时间戳 (毫秒)
  * @return 当前阶段剩余毫秒数
  */
void CycleTimer_GetRemainingMs(Cycle_Timer_T *timer);





#endif 





