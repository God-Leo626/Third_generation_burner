/*
 * @Author: “HP “1357243695@qq.com”
 * @Date: 2024-09-12 11:28:14
 * @LastEditors: “HP “1357243695@qq.com”
 * @LastEditTime: 2025-01-13 17:18:02
 * @FilePath: \1.third_generation_burner\USER\main\user.c
 * @Description: 这是默认设置,请设置`customMade`, 打开koroFileHeader查看配置 进行设置: https://github.com/OBKoro1/koro1FileHeader/wiki/%E9%85%8D%E7%BD%AE
 */
/*
 * @Author: “HP “1357243695@qq.com”
 * @Date: 2024-09-12 11:28:14
 * @LastEditors: “HP “1357243695@qq.com”
 * @LastEditTime: 2024-12-29 17:16:33
 * @FilePath: \2024_project\project\1.third_generation_burner\USER\main\user.c
 * @Description: 这是默认设置,请设置`customMade`, 打开koroFileHeader查看配置 进行设置: https://github.com/OBKoro1/koro1FileHeader/wiki/%E9%85%8D%E7%BD%AE
 */

#include "user.h"


TaskHandle_t 			P_HEAD_USER_CREATE_TASK;
USB_OTG_CORE_HANDLE  	USB_OTG_dev;



void vUserInitPeriph(void)
{
	uint16_t ret = 0, i = 0;
	uint8_t need_burn_sign = 0;
	DISPLAY_MODULE_INIT_STATUS  display_status = {0};
	uint8_t display_buf[180] = {0};

    //中断分组
    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);
    //把所有GPIO时钟一次性全打开 不差那点电
		RCC_AHB1PeriphClockCmd  (RCC_AHB1Periph_GPIOA | RCC_AHB1Periph_GPIOB |	RCC_AHB1Periph_GPIOC | RCC_AHB1Periph_GPIOD | RCC_AHB1Periph_GPIOE  , ENABLE);						
    //烧录状态指示灯
    vUsisStaburnLedInitGpio();
  
	#if DEBUG_SIGN == 1
	//调试串口
    vUsart1DubugInit(2000000);
		//VUuart4BurnInit(115200);
		vUsart1DubugDmaInit(PRINTF_Buffer);
	#endif
	

    //FLASH
	vW25FlashInit();
    //eeprom
	vEepromAt24cInit();
    //usb
	USBD_Init(&USB_OTG_dev,USB_OTG_FS_CORE_ID,&USR_desc,&USBD_CDC_cb,&USR_cb);
    //lcd
	vLcdInit();
	lv_init();                      //LVGL初始化
	lv_port_disp_init();           	//注册LVGL的显示任务
	
	// 初始化内部IIC的数据
	if(vStoreStartInitGetNum() != RESULT_SUCCESS )      
	{	
		TRACE_WP("************ vStoreStartInitGetNum() ERROR  WILL vStoreStartNumClear **********************\r\n");
		vStoreStartNumClear();
	}


	// //读取芯片信息
	vStoreTaskReadToolChipId();
	sprintf(display_status.self_status_buf,"#00ff00 版本号 : %s\n",TOOL_VER);
	//vStoreIotInfoInEepromMyTest();
	//vStoreSelfInEepromMyTest();

	//读取EEPROM 内 记录设备的一些设别
	display_status.self_status = xStoreSelfReadInformaInfoForEeprom();
	
	if(display_status.self_status == RESULT_SUCCESS)
	{
		strcat(display_status.self_status_buf,"#00ff00 初始化成功 \n");
		switch (burn_tool_self_save_info.burn_mode)
		{
			case MODE_LOCAL: strcat(display_status.self_status_buf,"#00ff00 烧录模式:本地烧录模式\n"); break;
			case MODE_IOT:   strcat(display_status.self_status_buf,"#00ff00 烧录模式:联网烧录模式\n"); break;	
			case MODE_OTA:   strcat(display_status.self_status_buf,"#00ff00 烧录模式:OTA升级模式\n"); break;			
			default:break;			
		}
		strcat(display_status.self_status_buf,"#00ff00 要烧录芯片型号:");
	    strcat(display_status.self_status_buf,burn_tool_self_save_info.burn_chip_name);
		strcat(display_status.self_status_buf,"\n");

		for(i = 0 ; i < NEED_BURN_SIGN_END ; i++)
		{
			if(burn_tool_self_save_info.burn_info_sign & ((uint16_t)1 << i))
			{
				need_burn_sign = i+1;
				switch (need_burn_sign)
				{
					case NEED_BURN_FIR_SIGN: 			strcat(display_status.self_status_buf,"\n#00ff00 需烧录固件"); break;
					case NEED_BURN_P2P_SIGN:  			strcat(display_status.self_status_buf,"\n#00ff00 需烧录P2P数据"); break;	
					case NEED_BURN_LICENSE_SIGN:  	 	strcat(display_status.self_status_buf,"\n#00ff00 需烧录LICENSE数据"); break;	
					case NEED_BURN_ROLLING_CODE_SIGN:   strcat(display_status.self_status_buf,"\n#00ff00 需烧录滚码数据"); break;		
					default:break;
				}
			}
		}
	}
	//这里是检测到了EEPROM 但是没有检测到标志
	else if(display_status.self_status == RESULT_ERROR)
	{
		strcat(display_status.self_status_buf,"#ff0000 初始化失败 \n");
		strcat(display_status.self_status_buf,"#ff0000 检测为新的EEPROM,请使用上位机初始化\n"); 
	}
	//这里是连标志都没有了
	else 
	{
		strcat(display_status.self_status_buf,"#ff0000 初始化失败 \n");
		strcat(display_status.self_status_buf,"#ff0000 未检测到EEPROM \n");  
	}
	//根据模式初始化相关的外设 
	//如果是本地模式或者是第三方烧录器模式 这里的话 数据都是放在FLAHS上的
	for(i = 0 ; i < NEED_BURN_SIGN_END ; i++)
	{
		if(burn_tool_self_save_info.burn_info_sign & ((uint16_t)1 << i))
		{
			need_burn_sign = i + 1;
			switch (need_burn_sign)
			{
				//需要烧录固件  那么就得查询FLASH的信息了
				case NEED_BURN_FIR_SIGN:
				{
					sprintf(display_status.fir_buf,"校验固件:\n");
					//先读取保存在EEPROM上的固件信息 该信息在上位机导入固件的时候 会进行写入
					if(xStoreFirReadFirInfoForEeprom() != RESULT_SUCCESS)
					{	
						strcat(display_status.fir_buf,"#ff0000 初始化固件信息异常 请用上位机重新导入固件\n");
						break;
					}


					//读取flash的校验和
					if(xStoreTaskCheckBurnInFlash() != RESULT_SUCCESS)
					{
						strcat(display_status.fir_buf,"#ff0000 校验固件异常 请用上位机重新导入固件或检查FLAHS是否正常\n");
						break;
					}

					memset(display_buf,0,180);
					if(burn_load_info.file_des_info[0] != 0)
					{	
						sprintf(display_buf,"#00ff00 固件初始化成功 固件信息为 %s\n",burn_load_info.file_des_info);	
					}

					strcat(display_status.fir_buf,display_buf);

					memset(display_buf,0,180);

					switch (burn_load_info.fir_check_sign)
					{
						//sha256
						case 0x50:
						{
							sprintf(display_buf,"#00ff00 文件校验信息: SHA256:\n#00ff00 ");	
							for(i=0;i<32;i++)
							{
								TRACE_WP("%02X",burn_load_info.file_des_sha256[i]);
								sprintf(display_buf+strlen(display_buf),"%X",burn_load_info.file_des_sha256[i]);	
							}
							strcat(display_status.fir_buf,display_buf);
						}
						break;
						//校验和
						case 0xA0:
							TRACE_WP("checksum %02X \r\n",s_burn_fir.receive_checksum );
							sprintf(display_buf,"%X",s_burn_fir.receive_checksum );	
							strcat(display_status.fir_buf,display_buf);
						break;

						default:
							TRACE_WP("read_data_burn_flag ERROR \r\n");
							sprintf(display_buf,"#ff0000 文件校验失败");
							strcat(display_status.fir_buf,display_buf);
					}
				}
				break;

				//本地模式后续再补上吧
				case NEED_BURN_P2P_SIGN:  		
				{
					if(burn_tool_self_save_info.burn_mode == MODE_IOT)
					break;
					strcat(display_status.self_status_buf,"\n#00ff00 需烧录P2P数据");
				}
				break;	
				case NEED_BURN_LICENSE_SIGN:
				{
					if(burn_tool_self_save_info.burn_mode == MODE_IOT)
					break;
					strcat(display_status.self_status_buf,"\n#00ff00 需烧录LICENSE数据"); 
					break;
				}  	 	
				case NEED_BURN_ROLLING_CODE_SIGN:   	
				{
					if(burn_tool_self_save_info.burn_mode == MODE_IOT)
					break;
					strcat(display_status.self_status_buf,"\n#00ff00 需烧录滚码数据");
					break;
				}		
				default:break;			
			}
		}
	}
	vDisplayModuleFirInfo(display_status.fir_buf);	
	vDisplayModuleBurnInfo(display_status.self_status_buf);
	vDisplayModuleUpdatInfa();
}





//创建任务的函数
void vUserCreateTask(void)
{
    BaseType_t xReturn = pdPASS;/* 定义一个创建信息返回值，默认为 pdPASS */
    taskENTER_CRITICAL(); //进入临界区 阻止一些低等级的中断触发

	//云端通信任务
	xReturn =  xTaskCreate	((TaskFunction_t)vIotTask, 		 		//任务函数
							(const char *)IOT_TASK_NAME,     		//任务名称
							(uint32_t)IOT_TASK_STACK_SIZE,   		//任务堆栈大小
							(void *)NULL,					    	//传递给任务函数的参数
							(UBaseType_t)IOT_TASK_PRIORITY,  		//任务优先级
							(TaskHandle_t *)&p_head_iot_task);  	//任务控制块

	// //烧录任务
   	xReturn =  xTaskCreate  ((TaskFunction_t)vBurnTask, 			//任务函数
							(const char *)BURN_TASK_NAME,    	 	//任务名称
							(uint32_t)BURN_TASK_STACK_SIZE,      	//任务堆栈大小
							(void *)NULL,					     	//传递给任务函数的参数
							(UBaseType_t)BURN_TASK_PRIORITY,     	//任务优先级
							(TaskHandle_t *)&p_head_burn_task);  	//任务控制块

	//上位机通信任务
	xReturn =  xTaskCreate	((TaskFunction_t)vIpcTask, 		 		//任务函数
							(const char *)IPC_TASK_NAME,     		//任务名称
							(uint32_t)IPC_TASK_STACK_SIZE,   		//任务堆栈大小
							(void *)NULL,					    	//传递给任务函数的参数
							(UBaseType_t)IPC_TASK_PRIORITY,  		//任务优先级
							(TaskHandle_t *)&p_head_ipc_task);  	//任务控制块	

	//外部接口任务 主要处理和机台的交互信息
	xReturn =  xTaskCreate	((TaskFunction_t)vInterfaceTask, 		//任务函数
							(const char *)INTERFACE_TASK_NAME,     	//任务名称
							(uint32_t)INTERFACE_TASK_STACK_SIZE,   	//任务堆栈大小
							(void *)NULL,					    	//传递给任务函数的参数
							(UBaseType_t)INTERFACE_TASK_PRIORITY,  	//任务优先级
							(TaskHandle_t *)&p_head_interface_task);//任务控制块

	//显示任务
	xReturn =  xTaskCreate	((TaskFunction_t)vDisplayTask, 			//任务函数
							(const char *)DISPLAY_TASK_NAME,     	//任务名称
							(uint32_t)DISPLAY_TASK_STACK_SIZE,   	//任务堆栈大小
							(void *)NULL,					    	//传递给任务函数的参数
							(UBaseType_t)DISPLAY_TASK_PRIORITY,  	//任务优先级
							(TaskHandle_t *)&p_head_display_task);  //任务控制块	

	// 优先级最高的任务 用来监测整个烧录过程
	xReturn =  xTaskCreate ((TaskFunction_t)vSysCoreTask, 			  //任务函数
							  (const char *)SYS_CORE_TASK_NAME,       //任务名称
							  (uint32_t)SYS_CORE_TASK_STACK_SIZE,     //任务堆栈大小
							  (void *)NULL,					    	  //传递给任务函数的参数
							  (UBaseType_t)SYS_CORE_TASK_PRIORITY,    //任务优先级
							  (TaskHandle_t *)&p_head_sys_core_task); //任务控制块

	TRACE_WP("Create TASK OK\r\n");	
	vTaskDelete(P_HEAD_USER_CREATE_TASK); //删除 AppTaskCreate 任务

	//退出临界区
	taskEXIT_CRITICAL();
}




//堆栈溢出判断的函数 防止报错
void vApplicationStackOverflowHook(TaskHandle_t xTask , char* pcTaskName)
{

}
//168m 
void delay_ms(uint32_t ms)
{
	uint32_t i,k;
	for(i = 10490; i>0 ;i--)
	{
		for(k = 4 * ms ; k > 0 ; k--);
	}
}

void delay_us(uint32_t us)
{
	uint32_t i,k;
	for(i = 40; i>0 ;i--)
	{
		for(k =  us ; k > 0 ; k--);
	}
}



