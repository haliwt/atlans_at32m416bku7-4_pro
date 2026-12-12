#include "bsp.h"


TempHystCtrl_t tempcompare_t;



// 任务结构体：这次我们直接检查标志位
typedef struct {
	uint32_t last_tick; 	   // 记录上一次真正运行时的系统绝对时间戳
    //volatile uint8_t *task_f; // 指向定时器置位的标志位
    //uint32_t period;        // 任务运行周期
    uint32_t period_ms;     // 存储的是 毫秒(ms) 值，更改名字更清晰
    void (*task_handler)(void);  // 任务函数
} Task_Config_t;

// --- 任务函数声明 ---
static void handler_ntc_adc_value(void);
static void handler_works_hours(void);
static void handler_read_aht30(void);
static void handler_fan_adc_detected(void);
static void handler_door_detected(void);
static void handler_mainboard_fun(void);
static void handler_works_led_blink(void);
static void handler_fan_ptc_detected(void);


// 2. 任务注册表：将标志位地址与函数关联
static Task_Config_t g_tasks[] = {
    // last_tick,  period(ms),  task_handler
  
    {0,            289,        handler_works_hours},
    {0,            461,        handler_read_aht30},
    {0,            633,        handler_ntc_adc_value},         // 10ms*100=1000ms =1s
    {0,            504,        handler_fan_adc_detected},       //500 *10ms =5000ms = 5s 
    {0,            10,         handler_door_detected},
    {0,            30,         handler_mainboard_fun},             //10ms *20 = 200ms
    {0,            100,        handler_works_led_blink},           //1s blink 
    {0,			   408,		   handler_fan_ptc_detected}
 };


#define TASK_COUNT     (sizeof(g_tasks) / sizeof(Task_Config_t))

static void care_hardware_output_update(void);

static void care_machine_init(void);

static void power_on_cycle_handler(void);



static void Hardware_Stop_Process_Actuators(void);// 关闭除味/除螨/消毒相关外设


/************************************************************************
 *
 * Function Name:void power_on_cycle_handler(void)
 * 功能:
 * 参数:无
 * 返回值:无
 *
 ************************************************************************/
void power_main_power_handler(void)
{
  if(gpro_t.dc_power < 7){
	  AHT30_Init();
	  care_machine_init();
	  gpro_t.dc_power = 0xf0;  
  }
  else{
    power_on_cycle_handler();


  }
}


/************************************************************************
 *
 * Function Name:void power_on_cycle_handler(void)
 * 功能:
 * 参数:无
 * 返回值:无
 *
 ************************************************************************/
void power_on_cycle_handler(void)
{
	uint8_t i ;

	// 获取当前系统的绝对时间戳
      uint32_t current_tick = tx_time_get();
    // 通过时间片轮询核心算法，分时调用各个功能模块
    for (i = 0; i < TASK_COUNT; i++) 
    {
        // 使用纯 Tick 单位进行无符号减法，完美天然支持死循环绕回（Overflow）
		if ((current_tick - g_tasks[i].last_tick) >= g_tasks[i].period_ms) 
        {
            // 【工业级进化：防轰炸饱和截断】
            // 如果卡顿/被高优先级抢占的时间超过了 2 个周期，直接对齐当前时间，放弃追赶
            if ((current_tick - g_tasks[i].last_tick) > ( g_tasks[i].period_ms * 2)) 
            {
                g_tasks[i].last_tick = current_tick;
            }
            else 
            {
                // 如果只是正常范围内的轻微抖动，滚动累加周期，死锁锁相，消除长期长跑漂移
                g_tasks[i].last_tick += g_tasks[i].period_ms;
            }
            
            // 触发对应周期的执行函数（确保不为 NULL，防止空指针崩溃）
            if (g_tasks[i].task_handler != NULL)
            {
                g_tasks[i].task_handler(); 
            }
        }
    }


}
/**
  * @brief  
  * @note  
  * @param
  * @intverl
**/
int16_t temp_01c;

static void handler_ntc_adc_value(void)
{
    static int8_t ret = 0x10, fault_counter;
   
	
	ret = get_ptc_ntc_temperature_01c(&temp_01c);
	
	if (ret == 0 || ret == 1) {
		temp_01c = temp_01c / 10;		   // 整数部分，例如 295 -> 29
		//int16_t temp_dec = abs(temp_01c % 10);	   // 小数部分（取绝对值防负数出负号），例如 295 -> 5
		//printf("Temp: %s%d.%d C\r\n", (temp_01c < 0 && temp_int == 0) ? "-" : "", temp_int, temp_dec);
	

    if(ret == 0){

       if( temp_01c > PTC_OVER_TEMP_THRESHOLD){
              fault_counter ++ ;
			  if(fault_counter>3){
                  gpro_t.high_temperature_flag = true;
				  DRY_OFF();
              
			  }
           
	   }
	   else{

	      fault_counter  =0;
	      gpro_t.high_temperature_flag = false;

	   }
	   
	}
	}

}

/**
  * @brief  fan run is ok
  * @note  
  * @param
  * @intverl
**/
uint8_t check_aht30_flag;

static void handler_read_aht30(void)
{
 //  uint8_t check_aht30_flag; 
 //TempHystCtrl_t  temp_ref;
  check_aht30_flag = AHT30_Read_Data(&gpro_t.aht30_temperature_value, &gpro_t.aht30_humidity_value);
  if(check_aht30_flag == 0){

     gpro_t.send_aht30_data_flag = true;
	 g_care_status.temperature =(uint8_t)gpro_t.aht30_temperature_value;
     g_care_status.humidity   = (uint8_t)gpro_t.aht30_humidity_value;
	 TempCtrl_Process(&tempcompare_t,gpro_t.aht30_temperature_value);
  }
  else{

      gpro_t.send_aht30_data_flag = false;

  }
}
/**
  * @brief  fan run is ok
  * @note  
  * @param
  * @intverl
**/
static void handler_fan_adc_detected(void)
{

    if(g_care_status.process_func == PROCESS_FUNC_OFF) return ;
	
    if(gpro_t.fan_fault_flag== true){

	    uvc_led_off();
		PLASMA_OFF();
	    NEGATIVE_OFF();
        fan_fault_sound();
        return ;
	}
	fan_presence_monitor_handler(&gpro_t.fan_voltage_mv,&gpro_t.fan_fault_flag);
}

static void handler_fan_ptc_detected(void)
{
	if(gpro_t.fan_ptc_fault_flag== true){
	
		   DRY_OFF();
		   fan_ptc_fault_sound();
		   return ;
	}
	fan_ptc_presence_monitor_handler(&gpro_t.fan_ptc_voltage_mv,&gpro_t.fan_ptc_fault_flag);
	
}

/**
  * @brief  fan run is ok
  * @note  
  * @param
  * @intverl
**/
uint8_t door_counter;
static void handler_door_detected(void)
{

   
	door_counter++;

    /* 1. 消毒功能安全互锁：若门打开（door_closed_flag == true），UV-C 必须立即强制断电并暂停计时 */
    door_light_detect_handler(&gpro_t.light_voltage_mv,&gpro_t.door_closed_flag);

	if(g_care_status.process_func == PROCESS_FUNC_STERILIZE && gpro_t.door_closed_flag == true)
    {
        uvc_led_off();//gpio_bits_write(UV_C_PORT, UV_C_PIN, FALSE); /* 强制关闭 UV-C 灯具 */
                                            //door is open is "1"
        g_care_status.fault_code = 	0xFF;
	    return;
    }
	else if(gpro_t.door_closed_flag == false){
		
	
		if(g_care_status.fault_code != 0x01 && g_care_status.fault_code != 0x02 && g_care_status.fault_code != 0x03){
	        g_care_status.fault_code =	0;	
		}

	}

	if (gpro_t.uvc_led_flag ==true && gpro_t.door_closed_flag == FALSE)
	{
			uvc_led_on();
			
	}
	else if (gpro_t.uvc_led_flag ==true && gpro_t.door_closed_flag == true){

	       uvc_led_off();

	}

}
/**
  * @brief  mainboard of function is runing .
  * @note  
  * @param
  * @intverl
**/
static void handler_mainboard_fun(void)
{
   care_hardware_output_update();
   
}
/**
  * @brief 
  * @note  
  * @param
  * @intverl
**/
static void handler_works_led_blink(void)
{
	LED_POWER_TOGGLE();
	

}

/**
  * @brief 
  * @note  
  * @param
  * @intverl
**/
static void handler_works_hours(void)
{
	CycleTimer_GetRemainingMs(&cycle_timer_t);
}
/************************************************************************
 *
 * Function Name: static void care_hardware_output_update(void)
 * 功能: 内部执行模块输出控制（根据当前状态驱动硬件：风扇、等离子、UV-C、PTC）
 * 参数:无
 * 返回值:无
 *
 ************************************************************************/
uint8_t fan_speed_2,counter_1,counter_2;
static void care_hardware_output_update(void)
{
    static bool fan_ptc_flag = false;
	counter_1++;
  /* 安全检查：如果发生 PTC 高温报警（>=98度）或风扇故障，强制关闭高危模块 */
    if (gpro_t.ptc_alarm_flag == true|| gpro_t.fan_fault_flag == true || gpro_t.high_temperature_flag == true)
    {
        counter_2++;
        return;
    }

	

	if(g_care_status.dry_func_en == true && gpro_t.high_temperature_flag == false){//(gpro_t.is_dry_active){ 
	    fan_speed_2++;
       
	    if(cycle_timer_t.wr_rest_ten_minutes_flag == false){
			
			DRY_ON();
			fan_ptc_gear_fun(g_care_status.dry_gear);
		}
	    else{
		    DRY_ON();
			fan_ptc_stop();//fan_ptc_gear_fun(g_care_status.dry_gear);
         }

	}
	else if(g_care_status.dry_func_en == false){//if(gpro_t.is_dry_active == false){

	       if(gpro_t.fan_ptc_run_one_minute_flag == true &&  fan_ptc_flag == false){
		   	   gpro_t.fan_ptc_run_one_minute_flag = false;
		       DRY_OFF();
               gpro_t.gTimer_fan_ptc_cuonter = 0;
               fan_ptc_flag = true;
		   }
		   if(fan_ptc_flag == true && gpro_t.gTimer_fan_ptc_cuonter >60){
          
		      fan_ptc_stop();//WT.EDIT 2026-12-09
		      fan_ptc_flag = false;

		   }
    }

	if(gpro_t.door_closed_flag==true){

          return ;

	}

	if(g_care_status.process_gear == CARE_GEAR_0 &&  g_care_status.auto_finish_flag == true){
		
        // g_care_status.auto_finish_flag = true; // 通知广播线程：发完这次“功能开+0挡”后，再彻底关闭功能
            g_care_status.process_func = PROCESS_FUNC_OFF;
            PLASMA_OFF();  
	        NEGATIVE_OFF();
	        if( gpro_t.uvc_led_flag == true){

			    gpro_t.uvc_led_flag = false;

			   uvc_led_off();
			}
			else{

			  uvc_led_off();

			}


			fan_stop();

		   if(g_care_status.dry_func_en  == false){
              DRY_OFF();
		      fan_ptc_set_gear(0);
		   }
		   return ;
	}


	

	/* 2. 过程型模块控制（除异味 / 除螨 / 消毒） */
    if(g_care_status.process_func != PROCESS_FUNC_OFF){
	
		    PLASMA_ON();  
			NEGATIVE_ON();  
	        if(gpro_t.uvc_led_flag == true) uvc_led_on();
			
	        /* 消毒专属：开启 UV-C 灯具 */
	
	}

	    /* 共用风扇档位策略：根据档位设置风扇 PWM 占空比 */
		switch (g_care_status.process_gear)
		{

			case GEAR_0:

			break;

	        case GEAR_1:
				fan_set_gear(1);/* 低档 30% 占空比 */
			break;
			
			case GEAR_2:
				fan_set_gear(2); /* 中档 50% 占空比 */
			break;
			
			case GEAR_3:
				fan_set_gear(3);  /* 高档 100% 占空比 */
			break;
		}
}
	
       



/**
 * @brief  
 * @param
 * @input 
 * @retval 
 */
static void care_machine_init(void)
{
    /* 初始化结构体变量 */

    g_care_status.process_func = PROCESS_FUNC_OFF;

    gpro_t.door_closed_flag = false ;  //door is close .
    gpro_t.fan_fault_flag = false;
    gpro_t.ptc_alarm_flag = false;
	g_care_status.dry_func_en = true;
	g_care_status.dry_remain_seconds = 0xFE;
	g_care_status.dry_gear = 0x03; /* 干燥作为维持型功能，默认常驻 */
	
}
/**
 * @brief  
 * @param
 * @input 
 * @retval 
 */
void main_board_task(void)
{
	
	/* 1. 最高安全优先级：发生真实硬件故障(E1/E2/超温) 或 门开暂停(0xFF) */
	if (g_care_status.fault_code != FAULT_NONE || g_care_status.is_door_open)
	{
		/* 立即切断所有危险负载（紫外线灯、臭氧、PTC加热器等），确保人身安全 */
		//Hardware_Stop_All_Actuators();
		uvc_led_off();
	}

	
		/* 2. 正常无故障且关门状态：并行执行“过程型功能”与“干燥功能” */

		/* A. 执行过程型功能 (除异味 / 除螨 / 消毒 三选一) */
		switch (g_care_status.process_func)
		{
			case PROCESS_FUNC_DEODORIZE: // 0x01: 除异味
				//Hardware_Run_Deodorize(g_care_status.process_gear);
				// buzzer_sound_on();
			
				fan_gear_fun(g_care_status.process_gear);
				/* 共用风扇档位策略：根据档位设置风扇 PWM 占空比 */
			
				PLASMA_ON();  
				NEGATIVE_ON();
			break;

			case PROCESS_FUNC_MITE: 	 // 0x02: 除螨
				//Hardware_Run_Mite(g_care_status.process_gear);
				// buzzer_sound_on();
			
				fan_gear_fun(g_care_status.process_gear);
			
			    PLASMA_ON();  
				NEGATIVE_ON();
			break;

			case PROCESS_FUNC_STERILIZE: // 0x03: 消毒
				
                fan_gear_fun(g_care_status.process_gear);
				if(g_care_status.is_door_open == false){
			       uvc_led_on();
			    }
				else{
				   uvc_led_off();

				}
				PLASMA_ON();  
				NEGATIVE_ON();
			break;

			case PROCESS_FUNC_OFF:
				 //buzzer_sound_on();
			
                Hardware_Stop_Process_Actuators(); // 关闭除味/除螨/消毒相关外设
			break;
			
			default:
				Hardware_Stop_Process_Actuators(); // 关闭除味/除螨/消毒相关外设
			break;
		}

		/* B. 并行执行干燥功能 (独立于过程型功能) */
		if (g_care_status.dry_func_en)
		{
			//g_care_status.process_dry_gear = 
			gpro_t.fan_ptc_run_one_minute_flag = false;
			DRY_ON();
			fan_ptc_gear_fun(g_care_status.dry_gear);
			
		}
		else
		{
            
			gpro_t.fan_ptc_run_one_minute_flag = true;
			g_care_status.dry_gear = GEAR_0;
			DRY_OFF();
		}
	

	
	
}
/**
 * @brief  
 * @param
 * @input 
 * @retval 
 */
void fan_gear_fun(care_gear_e gear_level)
{
     	switch (gear_level)
		{

			case GEAR_0:
              //   fan_set_gear(0);
			break;

	        case GEAR_1:
				fan_set_gear(1);/* 低档 30% 占空比 */
			break;
			
			case GEAR_2:
				fan_set_gear(2); /* 中档 50% 占空比 */
			break;
			
			case GEAR_3:
				fan_set_gear(3);  /* 高档 100% 占空比 */
			break;
		}


}

/**
 * @brief  single for ptc fan of level
 * @param
 * @input 
 * @retval 
 */

void fan_ptc_gear_fun(care_gear_e gear_level)
{
     	switch (gear_level)
		{

			case GEAR_0:
              //   fan_set_gear(0);
			break;

	        case GEAR_1:
				fan_ptc_set_gear(1);/* 低档 30% 占空比 */
			break;
			
			case GEAR_2:
				fan_ptc_set_gear(2); /* 中档 50% 占空比 */
			break;
			
			case GEAR_3:
				fan_ptc_set_gear(3);  /* 高档 100% 占空比 */
			break;
		}


}
/**
 * @brief  
 * @param
 * @input 
 * @retval 
 */
static void Hardware_Stop_Process_Actuators(void)// 关闭除味/除螨/消毒相关外设
{
    if(g_care_status.dry_func_en == false){
          DRY_OFF();
    }

	if(g_care_status.process_func == PROCESS_FUNC_OFF){// == false && gpro_t.fun_disinfect_flag == false && gpro_t.fun_mite_flag == false){

            PLASMA_OFF();  
	        NEGATIVE_OFF();

			if( gpro_t.uvc_led_flag == true){

			    gpro_t.uvc_led_flag = false;

			   uvc_led_off();
			} 
			else{
			    uvc_led_off();

			}
		   fan_stop();

		   if(g_care_status.dry_func_en == false){
             DRY_OFF();
		     fan_ptc_set_gear(0);
		   }
		   return ;
	}


}


