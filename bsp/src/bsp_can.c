#include "bsp.h"

can_rxbuf_type rx_message;
  // 自定义 8 字节接收数组（正好对应 TX_2_ULONG）

uint8_t rx_can_data_flag ;
void can_rx_isr(void)
{
    //can_rx_message_type rx_message;
   // uint8_t frame_len ;
   // can_rxbuf_type rx_message;
	UINT tx_status;

    /* 1. 检查是否是接收中断 */
    if(can_interrupt_flag_get(CAN1, CAN_RIF_FLAG) != RESET) ///*!< receiver interrupt flag */
    {
        /* 2. 从硬件缓冲区中读取 CAN FD 报文 */
       
        can_rxbuf_read(CAN1, &rx_message);

		/* 3. 过滤扩展帧、目标 ID、最小长度(8字节)及固定格式：AA 00 80 02 [xx xx xx] 55 */
       /* 从第 3 字节 (data[2] == 0x80) 切入，并结合关键特征过滤 */
        if ((rx_message.id_type == CAN_ID_EXTENDED) &&
            (rx_message.id == CAN_ID_CTRL || rx_message.id == CAN_ID_CTRL_2) &&
            (rx_message.data_length >= CAN_DLC_BYTES_8) &&
            (rx_message.data[2] == 0x80U) &&
            (rx_message.data[3] == 0x02U) &&
            (rx_message.data[7] == 0x55U))
          {
            /*
             * 4. 将整包发送到 ThreadX 消息队列
             * ISR 中必须使用 TX_NO_WAIT，不可阻塞
             */
            tx_status = tx_queue_send(&can_rx_queue, &rx_message, TX_NO_WAIT);
            rx_can_data_flag++;
            if (tx_status != TX_SUCCESS)
            {
                /* 队列满时记录丢包计数 */
                // g_can_rx_drop_count++;
            }
        }
			
		

			  can_flag_clear(CAN1,CAN_RAFIE_INT|CAN_RFIE_INT|CAN_ROIE_INT|CAN_RIE_INT);
		}
}
		


		#if 0

        /* 3. 过滤协议条件：必须是扩展帧，且 ID 为协议规定的 0x18000080 */
        if((rx_message.id_type == CAN_ID_EXTENDED) && (rx_message.id == CAN_ID_CTRL))
        {


             /* 4. 关键动作：向 ThreadX 释放一个信号量，立刻激活后台的解析线程 */
              tx_semaphore_put(&can_rx_semaphore);
           #if 0
                 /* 提取安全的字节长度，确保传参类型完全匹配 */
               frame_len = (uint8_t)rx_message.data_length;

		     /* 4. 将读取到的硬件数据，直接丢进我们写好的协议解析函数中 */
            /* 修正：将 rx_message.dtl 修改为官方结构体中的真实成员变量 data_length */
            protocol_parse_ctrl_frame(rx_message.data,frame_len);

			#endif 
        }
		#endif 

        /* 5. 关键修正：使用官方正确的 CAN_RIF_FLAG 清除接收中断标志，防止死循环 */
        //can_flag_clear(CAN1, CAN_RIF_FLAG); //CAN_RAFIE_INT|CAN_RFIE_INT|CAN_ROIE_INT|CAN_RIE_INT
  



/**
  * @brief  CAN1 Bus-Off 状态检测与自动恢复函数
  * @note   建议放在周期性任务中调用（例如每 100ms ~ 500ms 调用一次，在发送数据前调用最佳）
  * @return TRUE: 总线正常; FALSE: 刚刚触发了 Bus-Off 并正在执行恢复
  */
confirm_state AT32M416_CAN1_BusOff_CheckAndRecover(void)
{
    /* 检查总线脱离状态位 (BOFF) 或总线脱离中断标志 (BOIF) */
    if(can_flag_get(CAN1,  CAN_EIF_FLAG) != RESET)
    {
        /* 1. 清除 Bus-Off 中断标志 */
        can_flag_clear(CAN1, CAN_EIF_FLAG);

        /* 2. 复位 CAN 控制器以清除错误计数器 (TEC/REC) 并退出 Bus-Off 状态 */
        can_software_reset(CAN1, TRUE);

        /* 3. 退出复位状态，恢复正常通信 */
        can_software_reset(CAN1, FALSE);

        /* 4. 确保工作模式与过滤器重新使能（部分寄存器在软复位后需确认状态） */
        can_mode_set(CAN1, CAN_MODE_COMMUNICATE);
        can_filter_enable(CAN1, CAN_FILTER_NUM_0, TRUE);

        /* 5. 清除可能残留的发送/错误标志，防止发送函数超时卡顿 */
        can_flag_clear(CAN1, CAN_TPIF_FLAG | CAN_BEIF_FLAG | CAN_EPIF_FLAG | CAN_EIF_FLAG);

        return FALSE; // 本次周期刚完成复位恢复，建议跳过本次发送，等下一个周期再发
    }

    return TRUE; // 总线状态正常
}


