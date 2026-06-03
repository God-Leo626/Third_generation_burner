#include "display_module.h"
#include "iot_cmd.h"
#include "iot_basic.h"
#include "iot_cmd.h"
#include "delay.h"
#include "sys_data.h"
#include "iwdg.h"
 
static char display_buf[512];
static uint8_t dis_init_sign = 0; //为了防止在重新链接服务器的时候 在那打点

typedef struct _AT_CMD_ANALYSIS_ST_
{
	uint32_t end_time;
	uint32_t len;
	uint8_t  buf[IOT_BUF_SIZE];
} CMD_ANALYSIS;


static uint8_t  burn_fifo_buf[IOT_BUF_SIZE];
static volatile FIFO_INFO iot_intpt_fifo;
static volatile CMD_ANALYSIS cmd_analysis;

FIFO_INFO *vIotCmdInitFifo(void)
{
    iot_intpt_fifo.buf = burn_fifo_buf;
	iot_intpt_fifo.buf_len = IOT_BUF_SIZE;
	return &iot_intpt_fifo;
}


static void prvDelayMs(uint32_t ms)
{
	uint32_t i,k;
	for(i = 10490; i>0 ;i--)
	{
		for(k = 4 * ms ; k > 0 ; k--);
	}
}
static void prvDelayUs(uint32_t us)
{
	uint32_t i,k;
	for(i = 40; i>0 ;i--)
	{
		for(k =  us ; k > 0 ; k--);
	}
}
static uint8_t * prvStrFindSubString( uint8_t * p_str, uint8_t * p_sub_str )
{
	uint16_t i;
	
	while( *p_str )
	{
		i = 0;
		while (( p_str[i]!=0 )&&( p_str[i] == p_sub_str[i] ))
		{
			if ( p_sub_str[i+1]==0 )
			{	
				return p_str;
			}
			i++;
		}
		p_str++;
	}
	return NULL;
}
static uint8_t xprvAnalysisFifoData(uint8_t tmp)
{
    uint8_t ret;
	uint32_t now_time;
	static uint32_t last_time;
    now_time = xTaskGetTickCount();
	now_time = now_time-last_time;

	if ( now_time > IOT_CMD_INTERVAL_TIME_OUT )
	{
		//TRACE_WP("[Serial]clear at cmd buf time=%d,len=%d :%s\r\n",now_time,cmd_analysis.len,cmd_analysis.buf);
		cmd_analysis.len = 0;
		
	}
	last_time = xTaskGetTickCount();

	// AT缓冲为空
	if ( 0==cmd_analysis.len )	
	{
		// 收到有效的AT字符(ASCII码排在空格以后的字符，不含空格)，判断为AT命令开始
		if (( tmp>=' ' )&&( tmp<0x80 ))		
		{
			// 保存数据到AT缓冲
			cmd_analysis.buf[cmd_analysis.len++] = tmp;		
		}
	}
	else
	{
		// 保存数据到AT缓冲
        if (( tmp>=' ' )&&( tmp<0x80 ))		
		{
			// 保存数据到AT缓冲
			cmd_analysis.buf[cmd_analysis.len++] = tmp;	
            cmd_analysis.end_time = xTaskGetTickCount();	
		}
		if( tmp == 0x0a || tmp == '}')
		{
			cmd_analysis.buf[cmd_analysis.len++] = 0;
			return 1;	
		} 
		// AT缓冲满 丢弃数据，重新接收
		if ( cmd_analysis.len >= IOT_BUF_SIZE )	
		{
			cmd_analysis.len = 0;		
		}
	}
	return 0;
}



//该函数主要用来分割订单信息中的内容
int extract_integer_from_string(const char *str, const char *key) {
    char search_str[128];
	// 构造搜索字符串，例如 "count":%d (index 为 0 时不影响)
    snprintf(search_str, sizeof(search_str), "\"%s\":", key); 
	TRACE_WP("search_str = %s\r\n",search_str);
    char *pos = strstr(str, search_str);
    if (pos != NULL) {
        pos += strlen(search_str); // 跳过 key 和冒号
        while (*pos == ' ' || *pos == ',') pos++; // 跳过空格和逗号
        char num_str[16];
        int i = 0;
        while (*pos >= '0' && *pos <= '9' && i < sizeof(num_str) - 1) {
            num_str[i++] = *pos++;
        }
        num_str[i] = '\0'; // 终止字符串
        return atoi(num_str); // 将字符串转换为整数
    }
    // 如果未找到，返回 -1 或其他错误代码
    return -1;
}



/**
 * cmd          发送的命令
 * ack          希望收到的命令
 * times        循环等待的次数
 * waittime     循环等待的时间
 */
uint8_t len;
uint8_t xIotSendCmd(char *cmd,char *ack,uint8_t times,uint16_t waittime)
{
	int i,j;
	uint8_t s_time = 0;
	uint8_t ret,dat;
	uint16_t buf_len;
	uint8_t *p;
	uint8_t *find_cmd = NULL;
	IWDG_Feed();//喂狗
    if( (cmd == NULL) || (ack == NULL))
    {
        IOT_TRACE_WP_LOW("cmd = NULL OR ack = NULL");
        return RESULT_ERROR;
    }   
	vFifoUatrClearFifo(&iot_intpt_fifo);
	cmd_analysis.len = 0;	
    vIotBasicSendData(cmd);
	for(i=0;i<times;i++)
	{
		if(((waittime * i)/2000 != s_time) && (dis_init_sign == 0))
		{
			s_time = (waittime * i)/2000;
			strcat(display_buf,".");
			vDisplayModuleWifiMoudleInit(display_buf);
			vDisplayModuleUpdatInfa();
		}
		vTaskDelay(waittime);	
		while(1)
		{
			if ( xFifoUatrGetFifoCount(&iot_intpt_fifo) == 0 )	
			{
				break;
			}
			dat = xFifoUatrGetFifoDat(&iot_intpt_fifo);		
			ret = xprvAnalysisFifoData(dat);
			if(ret == 1)
			{
				IOT_TRACE_WP_HIGH("\r\n");
				find_cmd = prvStrFindSubString( cmd_analysis.buf, (uint8_t *) ack ); 
				if (  find_cmd != NULL )
				{
					IOT_TRACE_WP_HIGH("[8266]%s \r\n", find_cmd);
					return RESULT_SUCCESS;
				}
				else
				{
					// IOT_TRACE_WP_HIGH("[8266]CHECK CMD ERROR \r\n");
					IOT_TRACE_WP_HIGH("[ERR 8266]%s \r\n", cmd_analysis.buf);
					cmd_analysis.len = 0;		
				}
			}
		}
	}
    // 指令超时
	IOT_TRACE_WP_LOW("[8266]Time out AT cmd\r\n");
	return RESULT_ERROR;
}






/*AT+CIPSEND=374
POST /api/license/download HTTP/1.1\r\nAuthorization: 
Bearer eyJhbGciOiJIUzI1NiIsInR5cCI6IkpXVCJ9.eyJ1c2VyIjoidXNlcjExIiwib3JkZXIiOiJXVzIwMj
QwNjEyMDE1IiwiYnVybmVyIjoiYzEiLCJpYXQiOjE3MjUzNTM3MDF9.H35vg2QzTNWycfBre42pRwWCBBauL9Ok
VRlu3jySlvA\r\nContent-Length: 59\r\nContent-Type: application/json\r\n
Host: 161.189.172.202\r\n\r\n{"order": "WW20240612015", "burner": "c1", "product": "p2"}*/
//p_certificate 这个是证书
//p_order 工单号
//burner_num  烧录器信息
//p_chip_id   芯片的id
//output_str  返回的license数据
//服务器返回{"code":0,"msg":"ok","data":{"license":"Y 1010000001 e7c1bb56-09ec-43d0-9ff0-f4f204ba9930 d0:27:04:0e:09:5e d0:27:04:0e:09:5f CK-BL602-4SW-WH 138"} 
uint8_t xIotCmdGetLicense(char *p_certificate,char *p_order,char *p_burner_num,char *p_chip_id, char *output_str)
{
	char send_buf_1[25] = {0};
	char send_buf_2[540] = {0}; 
	char *p = &send_buf_2[350];
	uint16_t data_len = 0; // {\"order\": \"WW20240612015\", \"burner\": \"c1\", \"product\": \"p3\"} 长度
	uint16_t send_len = 0; 
	
	//这个42是一些"order" "burner" "product" "status"等的长度 完整的一包见上面的玩意
	//data_len = 42 + strlen(p_work_number) +  strlen(p_burner_num) + strlen (p_chip_id);

	// send_len = sprintf(send_buf_2,"POST /api/license/download HTTP/1.1\r\nAuthorization: Bearer \
	// %s\r\nContent-Length: %d\r\nContent-Type: application/json\r\nHost: %s\r\n\r\n{\"order\": \"%s\", \"burner\": \"%s\", \"product\": \"%s\"}\r\n",
	// p_certificate,data_len,SERVER_IP,p_work_number,p_burner_num,p_chip_id);

	data_len = sprintf(p,"{\"order\": \"%s\", \"burner\": \"%s\", \"product\": \"%s\"}\r\n",p_order,p_burner_num,p_chip_id);
	send_len = sprintf(send_buf_2,"POST /api/license/download HTTP/1.1\r\nAuthorization: Bearer %s\r\nContent-Length: %d\r\nContent-Type: application/json\r\nHost: %s\r\n\r\n%s",p_certificate,data_len,SERVER_IP,p);
	
TRACE_WP("111111111444444\r\n");
	//发送要写入的长度
	sprintf(send_buf_1,"AT+CIPSEND=%d\r\n",send_len);
	if(xIotSendCmd(send_buf_1,"OK",5,30) != RESULT_SUCCESS) 
	{
		TRACE_WP("1111111115555555\r\n");
		return RESULT_ERROR;
	}
	TRACE_WP("send_buf_2:\r\n%s\r\n",send_buf_2);
	if(xIotSendCmd(send_buf_2,"license",60,200) != RESULT_SUCCESS) //?????????????????????????????????
	{
		TRACE_WP("11111111166666666\r\n");
		return RESULT_ERROR;
	}
	if(output_str == NULL)
	{
		TRACE_WP("11111111177777777\r\n");
		return RESULT_ERROR;
	}
	TRACE_WP("1111111118888888888\r\n");
	strcpy(output_str,(char *)cmd_analysis.buf);
}




//int	烧录状态，1成功，2失败
uint8_t xIotCmdSendLicenseResult(char *p_certificate,char *p_order,char *p_burner_num,char *p_chip_id, uint8_t result_sign)
{
	char send_buf_1[25] = {0};
	char send_buf_2[550] = {0}; 
	char *p = &send_buf_2[350];
	uint16_t data_len = 0; // {\"order\": \"WW20240612015\", \"burner\": \"c1\", \"product\": \"p3\"} 长度
	uint16_t send_len = 0; 

	data_len = sprintf(p,"{\"order\": \"%s\", \"burner\": \"%s\", \"product\": \"%s\",\"status\":%d}\r\n",p_order,p_burner_num,p_chip_id,result_sign);
	send_len = sprintf(send_buf_2,"POST /api/license/ack HTTP/1.1\r\nAuthorization: Bearer %s\r\nContent-Length: %d\r\nContent-Type: application/json\r\nHost: %s\r\n\r\n%s",p_certificate,data_len,SERVER_IP,p);
TRACE_WP("333333334444444444\r\n");
	//发送要写入的长度
	sprintf(send_buf_1,"AT+CIPSEND=%d\r\n",send_len);
	if(xIotSendCmd(send_buf_1,"OK",5,30) != RESULT_SUCCESS) 
	{
		TRACE_WP("333333335555555555\r\n");
		return RESULT_ERROR;
	}
	if(xIotSendCmd(send_buf_2,"\"msg\":\"ok\"",60,200) == RESULT_SUCCESS) 
	{
		TRACE_WP("33333333366666666\r\n");
		TRACE_WP("p_chip_id = %s\r\ncmd_analysis.buf = %s\r\n",p_chip_id,cmd_analysis.buf);
		p =  prvStrFindSubString( cmd_analysis.buf, (uint8_t *) "\"msg\":\"ok\",\"data\":{\"id\":\"" );
		if(p != NULL)
		{
			TRACE_WP("3333333333777777777777\r\n");
			p+=strlen("\"msg\":\"ok\",\"data\":{\"id\":\"");
			for(send_len = 0; send_len < strlen(p_chip_id);send_len++ )
			{	
				if(p[send_len] != p_chip_id[send_len])
				{
					TRACE_WP("3333333333888888888\r\n");
					TRACE_WP("send_len = %d p[send_len] = %c  p_chip_id[send_len]= %c\r\n",send_len,p[send_len],p_chip_id[send_len]);	
					return RESULT_ERROR;
				}
				TRACE_WP("3333333333999999999\r\n");
			}
			TRACE_WP("33333333331010101010\r\n");
			TRACE_WP("BURN_SUCCESS\r\n");
			return RESULT_SUCCESS;
		}
		TRACE_WP("3333333333--1111111111\r\n");
		return RESULT_ERROR;	
	}
	TRACE_WP("33333333331212121212\r\n");
	return RESULT_ERROR;
}




uint8_t xIotCmdGetOrderInfo(char *p_certificate,char *p_order,char *p_burner_num)
{
	char send_buf_1[25] = {0};
	char send_buf_2[650] = {0}; 
	char *p = &send_buf_2[450];
	char *p1 = NULL;
	uint16_t data_len = 0; // {\"order\": \"WW20240612015\", \"burner\": \"c1\", \"product\": \"p3\"} 长度
	uint16_t send_len = 0; 


	data_len = sprintf(p,"{\"order\": \"%s\", \"burner\": \"%s\"}\r\n",p_order,p_burner_num);
	send_len = sprintf(send_buf_2,"POST /api/license/burner-status HTTP/1.1\r\nAuthorization: Bearer %s\r\nContent-Length: %d\r\nContent-Type: application/json\r\nHost: %s\r\n\r\n%s",p_certificate,data_len,SERVER_IP,p);
	
	// TRACE_WP("send_len=%d\r\n",send_len);

	//发送要写入的长度
	sprintf(send_buf_1,"AT+CIPSEND=%d\r\n",send_len);
	if(xIotSendCmd(send_buf_1,"OK",5,30) != RESULT_SUCCESS) 
	{
		return RESULT_ERROR;
	}
	if(xIotSendCmd(send_buf_2,"burners",60,200) != RESULT_SUCCESS) 
	{
		return RESULT_ERROR;
	}


	int count = extract_integer_from_string((char *)cmd_analysis.buf,"count");
	int left = extract_integer_from_string((char *)cmd_analysis.buf, "left");
    int release_success = extract_integer_from_string((char *)cmd_analysis.buf, "release_success");
    int current = extract_integer_from_string((char *)cmd_analysis.buf, "current");

	TRACE_WP("count: %d\n", count);
    TRACE_WP("left: %d\n", left);
    TRACE_WP("release_success: %d\n", release_success);
    TRACE_WP("current: %d\n", current);

	//设置订单的总数
	if(count >= 0)
	{
		vSysDataSetLicenseTotalCount(count);
	}
	//本烧录器已经用了多少个
	if(current >= 0)
	{
		vSysDataSetLicenseAlreadyUsedCount(current);
	}
	//这个订单还剩下多少个
	if(left >= 0)
	{
		xSysDataSetOrderDataRemainCount(left);
	}
	return RESULT_SUCCESS;
}




uint8_t vIotCmdWifiModuleReLink(void)
{
	if(xIotSendCmd("AT+CIPSTART=\"SSL\",\"messerver.sonoff.co\",443\r\n","OK",30,200) != RESULT_SUCCESS) 
	{
		return RESULT_ERROR;
	}	
}








uint8_t xIotCmdInitModule(void)
{
	char output_buf[512];
	char seng_wifi_informa[100] = {0} ; 
	
	//IOT的初始化
	if(burn_tool_self_save_info.burn_mode == MODE_IOT)
	{
		strcat(display_buf,"初始化IOT \n");
		if(xStoreIotReadInfoForEeprom() != RESULT_SUCCESS)
		{	
			strcat(display_buf,"#ff0000 初始化IOT信息异常,请用上位机重新导入 \n");
			vDisplayModuleDataOrIotInit(display_buf);
			return	RESULT_ERROR;
		}
		sprintf(output_buf,"#00ff00  工单号:%s\n",iot_load_info.order_buf);
		strcat(display_buf,output_buf);
		sprintf(output_buf,"#00ff00  烧录器账号:%s\n",iot_load_info.burner_buf);
		strcat(display_buf,output_buf);
		sprintf(output_buf,"#00ff00  许可证长度: %d  校验和:0x%x\n",iot_load_info.bearer_len,iot_load_info.bearer_check_sum);
		strcat(display_buf,output_buf);
		vDisplayModuleDataOrIotInit(display_buf);
		vDisplayModuleUpdatInfa();
	}
	else
	{
		return	RESULT_OTHER;
	}

	memset(display_buf,0,512);

    if(xIotSendCmd("ATE0\r\n","OK",8,30) != RESULT_SUCCESS)
	{
		vUsart3WifiInit(921600);
		if(xIotSendCmd("ATE0\r\n","OK",8,30) != RESULT_SUCCESS)
		{
			strcat(display_buf,"#ff0000 初始化模块失败: 请检测模块接触是否不良 \n错误码: ATE0\n");
			vDisplayModuleWifiMoudleInit(display_buf);
			return RESULT_ERROR;
		}
	}

	if(xIotSendCmd("AT\r\n","OK",8,30) != RESULT_SUCCESS)
	{
		strcat(display_buf,"#ff0000 初始化模块失败: 请检测模块接触是否不良 \n错误码: AT\n");
		vDisplayModuleWifiMoudleInit(display_buf);
		return RESULT_ERROR;
	}

	if(xIotSendCmd("AT+CWMODE_DEF=1\r\n","OK",8,30) != RESULT_SUCCESS)//STA模式
	{
		strcat(display_buf,"#ff0000 初始化模块失败: 请检测模块接触是否不良 \n错误码: AT+CWMODE_DEF=1\n");
		vDisplayModuleWifiMoudleInit(display_buf);
		return RESULT_ERROR;
	}

	if(xIotSendCmd("AT+CIPMUX=0\r\n","OK",8,30) != RESULT_SUCCESS) //设置单链接模式
	{
		strcat(display_buf,"#ff0000 初始化模块失败: 请检测模块接触是否不良 \n错误码: AT+CIPMUX=0\n");
		vDisplayModuleWifiMoudleInit(display_buf);
		return RESULT_ERROR;
	}

	//wifi名字
	sprintf((char*)seng_wifi_informa,"AT+CWHOSTNAME=\"SONOFF_BURN_%X\"\r\n",xSysDataGetChipId());
	if(xIotSendCmd(seng_wifi_informa,"OK",8,30) != RESULT_SUCCESS) //wifi名字
	{
		strcat(display_buf,"#ff0000 初始化模块失败: 请检测模块接触是否不良 \n错误码: AT+CWHOSTNAME\n");
		vDisplayModuleWifiMoudleInit(display_buf);
		return RESULT_ERROR;
	}	

	strcat(display_buf,"正在尝试链接wifi,请在周围设置一个热点 : \n账号: SONOFF_2_4G \n密码: SONOFF_2_4G\n并保证该WiFi的频段为2.4G");
	vDisplayModuleWifiMoudleInit(display_buf);

	sprintf((char*)seng_wifi_informa,"AT+CWJAP=\"%s\",\"%s\"\r\n",WIFI_SSID,WIFI_PASSWORD);
	TRACE_WP("seng_wifi_informa = %s",seng_wifi_informa);
	if(xIotSendCmd(seng_wifi_informa,"WIFI GOT IP",100,200) != RESULT_SUCCESS) //链接wifi
	{
		strcat(display_buf,"\n\n #ff0000 联网失败: 请确保周围是否有WiFi开启 \n账号: SONOFF_2_4G \n密码 SONOFF_2_4G,\n并保证该WiFi的频段为2.4G\n");
		vDisplayModuleWifiMoudleInit(display_buf);
		return RESULT_ERROR;
	}	

	strcat(display_buf,"\n#00ff00 链接wifi成功\n");
	vDisplayModuleWifiMoudleInit(display_buf);

	if(xIotSendCmd("AT+CWAUTOCONN=1\r\n","OK",5,300) != RESULT_SUCCESS) //设置上电自动链接
	{
		strcat(display_buf,"#ff0000 设置自带链接失败: 请检测模块接触是否不良\n 错误码: AT+CWAUTOCONN=1\n");
		vDisplayModuleWifiMoudleInit(display_buf);
		return RESULT_ERROR;
	}	

	//设置发送的缓存数组大小
	if(xIotSendCmd("AT+CIPSSLSIZE=4096\r\n","OK",5,40) != RESULT_SUCCESS) 
	{
		strcat(display_buf,"#ff0000 设置缓存数组大小失败\n  错误码: AT+CIPSSLSIZE=4096\n");
		vDisplayModuleWifiMoudleInit(display_buf);
		return RESULT_ERROR;
	}


	//链接服务器
	strcat(display_buf,"正在链接云端");
	vDisplayModuleWifiMoudleInit(display_buf);	
	if(xIotSendCmd("AT+CIPSTART=\"SSL\",\"messerver.sonoff.co\",443\r\n","OK",30,200) != RESULT_SUCCESS) 
	{
		strcat(display_buf,"#ff0000 链接超时 请确认链接的wifi是否可以上网");
		return RESULT_ERROR;
	}	
	strcat(display_buf,"\n#00ff00 链接云端成功\n");
	vDisplayModuleWifiMoudleInit(display_buf);
	dis_init_sign = 1;
	vSysDataIotSetUpdatOrderSign();
}


// 调试的时候用的	
// //获取Licesne
// xIotCmdGetLicense("eyJhbGciOiJIUzI1NiIsInR5cCI6IkpXVCJ9.eyJ1c2VyIjoidGVzdEBzb25vZmYiLCJvcmRlciI6IldXMjAyNDA2MTIwMTUiLCJidXJuZXIiOiJjMSIsImlhdCI6MTcyNTg2OTUzMH0.Oc3zRii01ee7RmXnEvEj2hochxhbYhKjTKrj9lVufSw",
// 				  "WW20240612015",
// 				  "c1",
// 				  "11111111",
// 				  output_buf);

// TRACE_WP_LOW("%s",output_buf);

// xIotCmdSendLicenseResult("eyJhbGciOiJIUzI1NiIsInR5cCI6IkpXVCJ9.eyJ1c2VyIjoidGVzdEBzb25vZmYiLCJvcmRlciI6IldXMjAyNDA2MTIwMTUiLCJidXJuZXIiOiJjMSIsImlhdCI6MTcyNTg2OTUzMH0.Oc3zRii01ee7RmXnEvEj2hochxhbYhKjTKrj9lVufSw",
// 						 "WW20240612015",
// 						 "c1",
// 						 "11111111",
// 						 1);


