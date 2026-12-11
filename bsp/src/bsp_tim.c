#include "bsp.h"


static void CareTimer_1sTick(void);

/**
  * @brief	TMR1 触发/霍尔 与 TMR11 共享中断服务函数
  * @param	 tmr11 is timer 10ms .
  * @retval 无
  */

void tmr11_irq(void)
{

	 /* add user code begin TMR1_TRG_HALL_TMR11_IRQ 0 */
	
	  /* 1. 检查是否是 TMR11 的溢出/更新中断触发 */
	  if(tmr_interrupt_flag_get(TMR11, TMR_OVF_FLAG) != RESET)
	  {
		  /* ==================== 10ms 用户业务逻辑代码 ==================== */
		  
		  // 静态变量计数，每进 100 次代表过去了 1 秒 (10ms * 100 = 1000ms)
		 // volatile static uint8_t timer_10ms_cnt = 0,tmr_one_min; 
		  
		  cycle_timer_t.timer_10ms_cnt++;
		  if(cycle_timer_t.timer_10ms_cnt > 99)//10ms * 100 = 1000ms = 1s.
		  {
			 cycle_timer_t.timer_10ms_cnt = 0; // 1秒时间到，清零计数器
			 gpro_t.gTimer_fan_ptc_cuonter++;
		     WorkRestTimer_Tick();
			 /* 执行衣物护理机的秒倒计时逻辑 */
			 CareTimer_1sTick();
		
		  }
	
		  /* ============================================================= */
	
		  /* 2. 必须手动清除 TMR11 的中断标志位 */
		  tmr_flag_clear(TMR11, TMR_OVF_FLAG);
	  }
	
	  /* add user code end TMR1_TRG_HALL_TMR11_IRQ 0 */
	
	  /* add user code begin TMR1_TRG_HALL_TMR11_IRQ 1 */
}

/* 2. 衣物护理机秒级倒计时 */
 static void CareTimer_1sTick(void)
{
    if ((gpro_t.door_closed_flag == false) && (g_care_status.remain_seconds > 0))
    {
        g_care_status.remain_seconds--;

        if (g_care_status.remain_seconds == 0)
        {
            g_care_status.process_gear     = CARE_GEAR_0;
            g_care_status.auto_finish_flag = true;
            // tx_semaphore_put(&g_broadcast_sem);
        }
    }

    if ((g_care_status.dry_remain_seconds != 0xFE) && (g_care_status.dry_remain_seconds > 0))
    {
        g_care_status.dry_remain_seconds--;

        if (g_care_status.dry_remain_seconds == 0)
        {
            g_care_status.dry_gear = CARE_GEAR_0;
        }
    }
}


