#include "bsp.h"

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
		     CycleTimer_Process();
				   
			  
			  /* 执行衣物护理机的秒倒计时逻辑 */
			  #if 1
			/* 执行衣物护理机的秒倒计时逻辑 */
            /* 条件：过程型功能已开启 && 剩余时间>0 && 门未打开 && 无硬件故障 */
           
               if(gpro_t.door_closed_flag == false){
                  g_care_status.remain_seconds--;

			     /* 倒计时自然结束，按协议第5页要求触发“自动关闭完成提示” */
                if(g_care_status.remain_seconds == 0)
                {
                    /* 注意：此处不能把 process_func 设为 0！必须保留原功能码，仅将挡位设为 0 */
                    g_care_status.process_gear     = CARE_GEAR_0; 
                    g_care_status.auto_finish_flag = true; // 通知广播线程：发完这次“功能开+0挡”后，再彻底关闭功能
                    
                    /* 立即唤醒广播线程提前上报状态（不等 500ms 超时） */
                    // tx_semaphore_put(&g_broadcast_sem); // 如果你使用了信号量唤醒广播线程，请取消此行注释
                }
            
             }

			 if(g_care_status.dry_remain_seconds != 0xFE){

                  g_care_status.dry_remain_seconds --;
				  if(g_care_status.dry_remain_seconds==0){
                      g_care_status.dry_gear = CARE_GEAR_0; 
                      
				  }

			 }
			 #endif 
		  }
	
		  /* ============================================================= */
	
		  /* 2. 必须手动清除 TMR11 的中断标志位 */
		  tmr_flag_clear(TMR11, TMR_OVF_FLAG);
	  }
	
	  /* add user code end TMR1_TRG_HALL_TMR11_IRQ 0 */
	
	  /* add user code begin TMR1_TRG_HALL_TMR11_IRQ 1 */
	  
	  /* 注：如果你的项目后续需要用到 TMR1 的霍尔或触发中断，在这里用 else if 判断并处理 TMR1 */
	
	  /* add user code end TMR1_TRG_HALL_TMR11_IRQ 1 */
	
}

