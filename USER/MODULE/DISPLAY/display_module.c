/*
 * @Author: “HP “1357243695@qq.com”
 * @Date: 2024-10-17 09:42:21
 * @LastEditors: error: error: git config user.name & please set dead value or install git && error: git config user.email & please set dead value or install git & please set dead value or install git
 * @LastEditTime: 2025-06-03 17:27:20
 * @FilePath: \1.third_generation_burner\USER\MODULE\DISPLAY\display_module.c
 * @Description: 这是默认设置,请设置`customMade`, 打开koroFileHeader查看配置 进行设置: https://github.com/OBKoro1/koro1FileHeader/wiki/%E9%85%8D%E7%BD%AE
 */

#include "display_module.h"
#include "display_task.h"
#include "debug.h"
#include "lvgl.h"
#include "string.h"
#include "gui_guider.h"           // Gui Guider 生成的界面和控件的声明
#include "events_init.h"          // Gui Guider 生成的初始化事件、回调函数

typedef  struct _STR_SCREEN_
{
   lv_obj_t *screen; 
   lv_obj_t *label_1;
   lv_obj_t *label_2;
   lv_obj_t *label_3;
}STR_SCREEN;   


typedef  struct _BURN_SCREEN_
{
   lv_obj_t *screen; 
   lv_obj_t *label_trigger_nums;    //触发次数
   lv_obj_t *label_data_total;      //总量
   lv_obj_t *label_data_surplus;    //剩余量
   lv_obj_t *label_data_my_already; //本烧录器烧录的数量 
   lv_obj_t *label_license;         //显示license
   lv_obj_t *label_p2p;             //显示P2P
   lv_obj_t *label_rolling_code;    //显示滚码
   lv_obj_t *label_burn_result;     //显示烧录的结果
   lv_obj_t *label_log;             //记录烧录过程日志
   lv_obj_t *led;                   //显示烧录状态的LED
   lv_obj_t *bar;                   //显示进度条
}BURN_SCREEN;


static STR_SCREEN screen_info;
static STR_SCREEN screen_wifi;
static STR_SCREEN screen_ota_ipc;
static BURN_SCREEN screen_burn;


static volatile DISPLAY_BURN_STATUS display_burn_status;
static volatile DISPLAY_MODULE_INIT_STATUS display_init_info;
static volatile uint8_t updata_sign  = 0;
static lv_ui    guider_ui;               // 声明 界面对象
static char state_buf[10];
char dis_state_buf[10] = {0};
char dis_buf[120] = {0};


//界面更新标志
void vDisplayModuleUpdatInfa(void){ updata_sign = 1;}

//显示初始化界面中的  烧录器信息
void vDisplayModuleBurnInfo(char *input_info) 
{
    if(input_info != NULL)
    {
       strcpy(display_init_info.self_status_buf,input_info); 

       if (screen_info.label_1 != NULL)
       {
            lv_label_set_text(screen_info.label_1,(char *)display_init_info.self_status_buf);
       }
    }
}

//显示初始化界面中的  固件信息
void vDisplayModuleFirInfo(char *input_fir) 
{
    if(input_fir != NULL)
    {
        strcpy(display_init_info.fir_buf,input_fir);  
        if (screen_info.label_2 != NULL)
        {
          lv_label_set_text(screen_info.label_2,(char *)display_init_info.fir_buf);
        }   
        
    }  
}
 
//显示进度条的函数
void vDisplayModuleDisBar(void)
{
    uint8_t   set_bar_num;
    set_bar_num = (200/ (BURN_EVENT_END_NUM - 1)) * vSysDataGetBurnEvent();
    lv_bar_set_value(screen_burn.bar, set_bar_num, LV_ANIM_OFF);
}
 
//显示进度条的函数
void vFlashBurnDisplayModuleDisBar(void)
{
    uint8_t   set_bar_num;
    set_bar_num = (225/ (BURN_EVENT_END_NUM - 1)) * (vSysDataGetBurnEvent());
    lv_bar_set_value(screen_burn.bar, set_bar_num, LV_ANIM_OFF);
}


//显示初始化界面中的  工单信息
void vDisplayModuleDataOrIotInit(char *input_data) 
{
    if(input_data != NULL)
    {
        strcpy(display_init_info.data_buf,input_data); 
        if (screen_info.label_2 != NULL)
        {
           lv_label_set_text(screen_info.label_3,(char *)display_init_info.data_buf);
        }
    }
}



//显示界面二的wifi模块初始化
void vDisplayModuleWifiMoudleInit(char *input_data) 
{
    if(input_data != NULL)
    {
        strcpy(display_init_info.wifi_sta_buf,input_data); 
        if (screen_wifi.label_1 != NULL)
        {  
           lv_label_set_text(screen_wifi.label_1,(char *)display_init_info.wifi_sta_buf);    
        }  
    }  
}


static void prvDisplayState(char *output_buf,BURN_RUN_STATUS burn_result)
{
   if(output_buf == NULL)  
   {
        TRACE_WP("output_buf = null\r\n");
        return;
   }
   switch(burn_result)
   {
        case RUN_STATUS_SUCCESS:
        {
            strncpy(output_buf,"#00ff00 ",8);
        }break;
        case RUN_STATUS_ERROR:
        {
            strncpy(output_buf,"#ff0000 ",8);    
        }break;
        case RUN_STATUS_BUSY:
        {
            strncpy(output_buf,"#ffffff ",8);    
        }break;
        default: break;   
   }
}


static void prvDisLable(lv_obj_t * input_label,BURN_RUN_STATUS burn_result,uint8_t sign,uint32_t uint32_data,char *char_data)
{  
    //表示为数据
    if(input_label == NULL)
    {
        TRACE_WP("input_label = null\r\n");
        return;
    }
    if(sign == 0)
    {
        prvDisplayState(dis_state_buf,burn_result);
        sprintf(dis_buf,"%s%d",dis_state_buf,uint32_data);
        lv_label_set_text(input_label,dis_buf);
    }
    //表示为字符串
    else if(sign == 1)
    {
        if(char_data == NULL)return;
        prvDisplayState(dis_state_buf,burn_result);
        sprintf(dis_buf,"%s%s",dis_state_buf,char_data);
        lv_label_set_text(input_label,dis_buf);
    }
}



//显示数据总量
void vDisplayModuleDisTotalData(BURN_RUN_STATUS burn_result,uint32_t total_data) 
{
    prvDisLable(screen_burn.label_data_total,burn_result,0,total_data,NULL);
}
//显示剩余量
void vDisplayModuleDisSurplusData(BURN_RUN_STATUS burn_result,uint32_t surplus_data) 
{
    prvDisLable(screen_burn.label_data_surplus,burn_result,0,surplus_data,NULL);
}
//本烧录器已经烧录的数量
void vDisplayModuleDisAlreadyData(BURN_RUN_STATUS burn_result,uint32_t already_num) 
{
   prvDisLable(screen_burn.label_data_my_already,burn_result,0,already_num,NULL);
}
//本烧录器已经触发的次数
void vDisplayModuleDisTriggerNums(BURN_RUN_STATUS burn_result,uint32_t trigger_nums) 
{
   prvDisLable(screen_burn.label_trigger_nums,burn_result,0,trigger_nums,NULL);
}



//显示licesne
void vDisplayModuleDisLicense(BURN_RUN_STATUS burn_result,char *license) 
{
   prvDisLable(screen_burn.label_license,burn_result,1,0,license); 
}
//显示p2p
void vDisplayModuleDisP2P(BURN_RUN_STATUS burn_result,char *p2p) 
{
   prvDisLable(screen_burn.label_p2p,burn_result,1,0,p2p); 
}
//显示滚吗
void vDisplayModuleDisRollingCode(BURN_RUN_STATUS burn_result,char *rolling_code) 
{
    prvDisLable(screen_burn.label_rolling_code,burn_result,1,0,rolling_code); 
}
//显示烧录成功的label
void vDisplayModuleDisBurnResult(BURN_RUN_STATUS burn_result,char *s_burn_result) 
{
    prvDisLable(screen_burn.label_burn_result,burn_result,1,0,s_burn_result); 
}



//显示LOG
void vDisplayModuleDisLog(BURN_RUN_STATUS burn_result,char *log) 
{
   prvDisLable(screen_burn.label_log,burn_result,1,0,log); 
}






//static初始化label
static void  prvBurnInterFaceLableInit(lv_obj_t  **input_label,uint16_t x, uint16_t y)
{
    if(input_label == NULL)
    {
        TRACE_WP(" prvBurnInterFaceLableInit   input_label NULL \r\n");
        return;
    }
    *input_label = lv_label_create(guider_ui.screen);
    lv_label_set_recolor(*input_label, true);    
    lv_obj_set_style_text_font(*input_label, &zhongwen_16, 0); 
    lv_obj_align(*input_label, LV_ALIGN_TOP_LEFT, x, y); 
    lv_label_set_long_mode(*input_label, LV_LABEL_LONG_SCROLL_CIRCULAR);  
}




//这里是显示初始化的东西
static void  prvDisplayInitInfo(void) 
{
    screen_info.screen =  lv_obj_create(NULL);
    
    lv_obj_t  *label_init_self_info  = lv_label_create(screen_info.screen);
    //设置特殊字体识别颜色
    lv_label_set_recolor(label_init_self_info, true);
    //支持字符过长自动换行模式
    lv_label_set_long_mode(label_init_self_info, LV_LABEL_LONG_SCROLL_CIRCULAR);
    //设置所需要的字体
    lv_obj_set_style_text_font(label_init_self_info, &zhongwen_22, 0); 
    //父类对其
    lv_obj_align(label_init_self_info, LV_ALIGN_TOP_MID, 0, 5); 
    //显示文字
    lv_label_set_text(label_init_self_info,"初始化设备信息");


    //创建背景框1 主要用于显示烧录器的烧录模式等信息
    lv_obj_t * background1;
    background1 = lv_obj_create(screen_info.screen);
    lv_obj_set_size(background1, 310, 200);
    lv_obj_align(background1, LV_ALIGN_TOP_MID, 0, 30);

    screen_info.label_1 = lv_label_create(background1);
    lv_label_set_recolor(screen_info.label_1, true);
    //支持字符过长自动换行模式
    lv_label_set_long_mode(screen_info.label_1, LV_LABEL_LONG_SCROLL_CIRCULAR);

    lv_obj_set_style_text_font(screen_info.label_1, &zhongwen_16, 0); 
    lv_obj_align(screen_info.label_1, LV_ALIGN_TOP_LEFT, 0, 0);


    //创建背景框2 初始化固件的状态
    lv_obj_t * background2;
    background2 = lv_obj_create(screen_info.screen);
    lv_obj_set_size(background2, 310, 100);
    //设置位置
    lv_obj_align(background2, LV_ALIGN_TOP_MID, 0, 235);

    screen_info.label_2 = lv_label_create(background2);
    lv_label_set_recolor(screen_info.label_2, true);
    lv_obj_set_style_text_font(screen_info.label_2, &zhongwen_16, 0); 
    lv_obj_align(screen_info.label_2, LV_ALIGN_TOP_LEFT, 0, 0);
    lv_obj_set_width(screen_info.label_2, 310);
    lv_label_set_long_mode(screen_info.label_2, LV_LABEL_LONG_SCROLL_CIRCULAR);


    //背景块3 IOT模式下显示的东西为IOT信息（工单 服务器等信息）
    lv_obj_t * background3;
    background3 = lv_obj_create(screen_info.screen);
    lv_obj_set_size(background3, 310, 100);
    //设置位置
    lv_obj_align(background3, LV_ALIGN_TOP_MID, 0, 340);
    screen_info.label_3  = lv_label_create(background3);
    lv_label_set_recolor(screen_info.label_3, true);
    lv_obj_set_style_text_font(screen_info.label_3, &zhongwen_16, 0); 
    lv_obj_align(screen_info.label_3, LV_ALIGN_TOP_LEFT, 0, 0);
    lv_obj_set_width(screen_info.label_3, 310);

    lv_label_set_text(screen_info.label_1,(char *)display_init_info.self_status_buf);
    lv_label_set_text(screen_info.label_2,(char *)display_init_info.fir_buf);
    lv_label_set_text(screen_info.label_3,(char *)display_init_info.data_buf);

}
//显示wifi模块初始化
static void prvDisplayWifiModuleInit(void) 
{
    screen_wifi.screen  = lv_obj_create(NULL);
    lv_obj_t  *label_init_self_info  = lv_label_create(screen_wifi.screen);
    //设置特殊字体识别颜色
    lv_label_set_recolor(label_init_self_info, true);
    //支持字符过长自动换行模式
    lv_label_set_long_mode(label_init_self_info, LV_LABEL_LONG_SCROLL_CIRCULAR);
    //设置所需要的字体
    lv_obj_set_style_text_font(label_init_self_info, &zhongwen_22, 0); 
    //父类对其
    lv_obj_align(label_init_self_info, LV_ALIGN_TOP_MID, 0, 5); 
    //显示文字
    lv_label_set_text(label_init_self_info,"初始化联网环境");

    lv_obj_t * background;
    background = lv_obj_create( screen_wifi.screen);
    lv_obj_set_size(background, 310, 420);
    
    //设置位置
    lv_obj_align(background, LV_ALIGN_TOP_MID, 0, 30);
    screen_wifi.label_1 = lv_label_create(background);
    lv_label_set_recolor(screen_wifi.label_1, true);
    lv_obj_set_style_text_font(screen_wifi.label_1, &zhongwen_16, 0); 
    lv_obj_align(screen_wifi.label_1, LV_ALIGN_TOP_LEFT, 0, 0);
    lv_obj_set_width(screen_wifi.label_1, 310);


}
//烧录界面
static void prvDisplayBurnInterface(void)
{
    uint8_t i = 0;
    uint8_t data_types_num = 0;
    uint8_t dis_fir_crc_buf[80] = {0};
    uint8_t need_burn_sign = 0;
    uint16_t dis_height;//显示数据的高度坐标
    //这个是图形界面生成的界面
    setup_ui(&guider_ui);       
    //在这里的基础上补上一些东西

    //这里是烧录的时候 工单信息的一些东西
    lv_obj_t *label_burn_order = lv_label_create(guider_ui.screen);
    lv_label_set_recolor(label_burn_order, true);    
    lv_obj_set_style_text_font(label_burn_order, &zhongwen_16, 0); 
    lv_obj_align(label_burn_order, LV_ALIGN_TOP_LEFT, 1, 47); 
    //在同一行的时候  第一个变色为#颜色编号  后续为##加颜色编号
    sprintf(display_burn_status.order_buf,"#D4FE01 [工单号]:    ##00ff00 %s\n#D4FE01 [设备号]:    ##00ff00 %s\n#D4FE01 [其他说明]: ##00ff00 %s"        
                                          ,iot_load_info.order_buf,iot_load_info.burner_buf ,iot_load_info.log_buf);
    lv_label_set_text(label_burn_order,(char *)display_burn_status.order_buf);


    //进度条
	screen_burn.bar = lv_bar_create(guider_ui.screen);
	lv_obj_set_pos(screen_burn.bar, 9.5, 469);
	lv_obj_set_size(screen_burn.bar, 301, 5);
	lv_obj_set_scrollbar_mode(screen_burn.bar, LV_SCROLLBAR_MODE_OFF);
	//Write style state: LV_STATE_DEFAULT for style_screen_bar_1_main_main_default
	static lv_style_t style_screen_bar_1_main_main_default;
	if (style_screen_bar_1_main_main_default.prop_cnt > 1)
		lv_style_reset(&style_screen_bar_1_main_main_default);
	else
		lv_style_init(&style_screen_bar_1_main_main_default);
	lv_style_set_radius(&style_screen_bar_1_main_main_default, 10);
	lv_style_set_bg_color(&style_screen_bar_1_main_main_default, lv_color_make(0x21, 0x95, 0xf6));
	lv_style_set_bg_grad_color(&style_screen_bar_1_main_main_default, lv_color_make(0x21, 0x95, 0xf6));
	lv_style_set_bg_grad_dir(&style_screen_bar_1_main_main_default, LV_GRAD_DIR_NONE);
	lv_style_set_bg_opa(&style_screen_bar_1_main_main_default, 60);
	lv_obj_add_style(screen_burn.bar, &style_screen_bar_1_main_main_default, LV_PART_MAIN|LV_STATE_DEFAULT);

	//Write style state: LV_STATE_DEFAULT for style_screen_bar_1_main_indicator_default
	static lv_style_t style_screen_bar_1_main_indicator_default;
	if (style_screen_bar_1_main_indicator_default.prop_cnt > 1)
		lv_style_reset(&style_screen_bar_1_main_indicator_default);
	else
		lv_style_init(&style_screen_bar_1_main_indicator_default);
	lv_style_set_radius(&style_screen_bar_1_main_indicator_default, 10);
	lv_style_set_bg_color(&style_screen_bar_1_main_indicator_default, lv_color_make(0x21, 0x95, 0xf6));
	lv_style_set_bg_grad_color(&style_screen_bar_1_main_indicator_default, lv_color_make(0x21, 0x95, 0xf6));
	lv_style_set_bg_grad_dir(&style_screen_bar_1_main_indicator_default, LV_GRAD_DIR_NONE);
	lv_style_set_bg_opa(&style_screen_bar_1_main_indicator_default, 255);
	lv_obj_add_style(screen_burn.bar, &style_screen_bar_1_main_indicator_default, LV_PART_INDICATOR|LV_STATE_DEFAULT);
	lv_obj_set_style_anim_time(screen_burn.bar, 2000, 0); //填充满的时间
	lv_bar_set_mode(screen_burn.bar, LV_BAR_MODE_NORMAL);
	lv_bar_set_value(screen_burn.bar, 0, LV_ANIM_OFF);
    lv_bar_set_range(screen_burn.bar, 0,200); //设置进度条的值 




    //这个是CRC的
    lv_obj_t *fir_crc = lv_label_create(guider_ui.screen);
    lv_label_set_recolor(fir_crc, true);    
    lv_obj_set_style_text_font(fir_crc, &zhongwen_16, 0); 
    lv_obj_align(fir_crc, LV_ALIGN_TOP_LEFT, 1, 150); 
    lv_label_set_long_mode(fir_crc, LV_LABEL_LONG_SCROLL_CIRCULAR);
    lv_obj_set_size(fir_crc, 310, 20);

    
    lv_obj_t *label_burn_fir_1 = lv_label_create(guider_ui.screen);
    lv_label_set_recolor(label_burn_fir_1, true);    
    lv_obj_set_style_text_font(label_burn_fir_1, &zhongwen_16, 0); 
    lv_obj_align(label_burn_fir_1, LV_ALIGN_TOP_LEFT, 1, 110); 
    if(burn_load_info.fir_check_sign == 0x50)
    {    
        sprintf(display_burn_status.fir_buf,"#D4FE01 [芯片型号]:  %s\n#D4FE01 [固件校验信息]: SHA256\n\n#D4FE01 [固件名称]:\n",burn_tool_self_save_info.burn_chip_name);
        sprintf(dis_fir_crc_buf,"#00ff00 ");	
        for(i=0;i<32;i++)
        {
            sprintf(dis_fir_crc_buf+strlen(dis_fir_crc_buf),"%X",burn_load_info.file_des_sha256[i]);	
        }  
    }
    else
    {
        sprintf(display_burn_status.fir_buf,"#D4FE01 [芯片型号]:  %s\n#D4FE01 [固件校验信息]: 校验和\n\n#D4FE01 [固件名称]:\n",burn_tool_self_save_info.burn_chip_name);
        sprintf(dis_fir_crc_buf,"#00ff00  0x%X",burn_load_info.upgrade_check_sum);	
    }
    lv_label_set_text(label_burn_fir_1,(char *)display_burn_status.fir_buf);    
    lv_label_set_text(fir_crc,(char *)dis_fir_crc_buf);  


    //固件信息显示滚动
    lv_obj_t *label_burn_fir_2 = lv_label_create(guider_ui.screen);
    lv_label_set_recolor(label_burn_fir_2, true);    
    lv_obj_set_style_text_font(label_burn_fir_2, &zhongwen_16, 0); 
    lv_obj_align(label_burn_fir_2, LV_ALIGN_TOP_LEFT, 1, 196); 
    sprintf(display_burn_status.fir_buf, "#00ff00 %s",burn_load_info.file_des_info);
    lv_label_set_long_mode(label_burn_fir_2, LV_LABEL_LONG_SCROLL_CIRCULAR);
    lv_obj_set_size(label_burn_fir_2, 310, 20);
    lv_label_set_text(label_burn_fir_2,(char *)display_burn_status.fir_buf);   


    //led
    screen_burn.led  = lv_led_create(guider_ui.screen);
    lv_obj_align(screen_burn.led, LV_ALIGN_TOP_LEFT, 230, 385);
    lv_led_set_brightness(screen_burn.led, 0);
    lv_obj_set_size(screen_burn.led, 60, 60);
    lv_obj_set_style_bg_color(screen_burn.led, lv_color_hex(0xffffff), LV_PART_MAIN);


    //label_burn_result
    screen_burn.label_burn_result  = lv_label_create(guider_ui.screen);
    lv_label_set_recolor(screen_burn.label_burn_result, true);    
    lv_obj_set_style_text_font(screen_burn.label_burn_result, &zhongwen_22, 0); 
    lv_obj_align(screen_burn.label_burn_result, LV_ALIGN_TOP_LEFT, 230, 350); 


    //label_log
    screen_burn.label_log  = lv_label_create(guider_ui.screen);
    lv_label_set_recolor(screen_burn.label_log, true);    
    lv_obj_set_style_text_font(screen_burn.label_log, &zhongwen_16, 0); 
    lv_obj_align(screen_burn.label_log, LV_ALIGN_TOP_LEFT, 5, 345); 
    lv_obj_set_size(screen_burn.label_log, 195, 100);
    lv_label_set_long_mode( screen_burn.label_log, LV_LABEL_LONG_SCROLL_CIRCULAR);


    lv_obj_t *label_burn_data = lv_label_create(guider_ui.screen);
    lv_label_set_recolor(label_burn_data, true);    
    lv_obj_set_style_text_font(label_burn_data, &zhongwen_16, 0); 
    lv_obj_align(label_burn_data, LV_ALIGN_TOP_LEFT, 1, 218);
    lv_label_set_long_mode(label_burn_data, LV_LABEL_LONG_SCROLL_CIRCULAR);
    sprintf(display_burn_status.data_buf, "#D4FE01 [数据总量]:                  ##D4FE01 [剩余量]:\n#D4FE01 [本机已烧]:                  ##D4FE01 [触发次数]:");
    
    dis_height = 218 + 3 * 20;
    for(i = 0 ; i < NEED_BURN_SIGN_END ; i++)
	{
		if(burn_tool_self_save_info.burn_info_sign & ((uint16_t)1 << i))
		{
            need_burn_sign = i+1;
			switch (need_burn_sign)
			{
				case NEED_BURN_P2P_SIGN:  		
				{
					strcat(display_burn_status.data_buf,"\n#D4FE01 现在烧录的P2P数据:\n");
                    prvBurnInterFaceLableInit(&screen_burn.label_p2p,1,dis_height);
                    vDisplayModuleDisP2P(RUN_STATUS_BUSY,"NO START SO NO P2P");
                    data_types_num++;
				}break;	

				case NEED_BURN_LICENSE_SIGN:
				{					
					strcat(display_burn_status.data_buf,"\n#D4FE01 正在烧录的license数据:\n");       
                    prvBurnInterFaceLableInit(&screen_burn.label_license,1,dis_height+data_types_num*31);
                    vDisplayModuleDisLicense(RUN_STATUS_BUSY,"NO START SO NO LICENSE");
                    data_types_num++;
				}break; 

				case NEED_BURN_ROLLING_CODE_SIGN:   	
				{		
					strcat(display_burn_status.data_buf,"\n#D4FE01 现在烧录的滚码:\n");
                    prvBurnInterFaceLableInit(&screen_burn.label_rolling_code,1,dis_height+data_types_num*31);
                    vDisplayModuleDisRollingCode(RUN_STATUS_BUSY,"NO START SO NO ROLL CODE");
                    data_types_num++;
				}break;     	
				default:break;			
			}
		}
	}
    lv_label_set_text(label_burn_data,(char *)display_burn_status.data_buf);   

    //数据信息 总数据
    prvBurnInterFaceLableInit(&screen_burn.label_data_total,83,218);
    //剩余量
    prvBurnInterFaceLableInit(&screen_burn.label_data_surplus,220,218);
    //已烧录
    prvBurnInterFaceLableInit(&screen_burn.label_data_my_already,83,240);
    //触发次数
    prvBurnInterFaceLableInit(&screen_burn.label_trigger_nums,235,240);  

    vDisplayModuleDisTotalData(RUN_STATUS_BUSY,0);
	vDisplayModuleDisSurplusData(RUN_STATUS_BUSY,0);
	vDisplayModuleDisAlreadyData(RUN_STATUS_BUSY,0);
    vDisplayModuleDisTriggerNums(RUN_STATUS_BUSY,0);
    vDisplayModuleDisBurnResult(RUN_STATUS_BUSY,"未开始");
}

static void prvDisplayIpcIot(void)
{
    // screen_ota_ipc.screen  = lv_obj_create(NULL);
    // lv_obj_t  *label_init_self_info  = lv_label_create(screen_wifi.screen);
    // //设置特殊字体识别颜色
    // lv_label_set_recolor(label_init_self_info, true);
    // //支持字符过长自动换行模式
    // lv_label_set_long_mode(label_init_self_info, LV_LABEL_LONG_SCROLL_CIRCULAR);
    // //设置所需要的字体
    // lv_obj_set_style_text_font(label_init_self_info, &zhongwen_22, 0); 
    // //父类对其
    // lv_obj_align(label_init_self_info, LV_ALIGN_TOP_MID, 0, 5); 
    // if(1)
    // {
    //     //显示文字
    //     lv_label_set_text(label_init_self_info,"上位机导入固件");
    // }
    // else
    // {
    //     //显示文字
    //     lv_label_set_text(label_init_self_info,"OTA模式");
    // }
   
    // lv_obj_t * background;
    // background = lv_obj_create( screen_ota_ipc.screen);
    // lv_obj_set_size(background, 310, 420);
    
    // //设置位置
    // lv_obj_align(background, LV_ALIGN_TOP_MID, 0, 30);
    // screen_ota_ipc.label_1 = lv_label_create(background);
    // lv_label_set_recolor(screen_ota_ipc.label_1, true);
    // lv_obj_set_style_text_font(screen_ota_ipc.label_1, &zhongwen_16, 0); 
    // lv_obj_align(screen_ota_ipc.label_1, LV_ALIGN_TOP_LEFT, 0, 0);
    // lv_obj_set_width(screen_ota_ipc.label_1, 310);
}






//根据烧录的状态 显示
void vDisplayModuleDisBurnDataFromState(void)
{

    uint8_t   log_buf[256] = {0};
    uint8_t   read_licesne_buf[20] = NULL;
    uint32_t  totalcount       = xSysDataGetLicenseTotalCount();
    uint32_t  remaincount      = xSysDataGetOrderDataRemainCount();
    uint32_t  alreadyusedcount = xSysDataGetLicenseAlreadyUsedCount();
    uint32_t  trigger_nums     = vStoreStartNumGetData();
    BURN_RUN_STATUS run_state;


    //获取下license
    vSysDataGetBurnChipLicnse(read_licesne_buf);
    //获取下log
    vSysDataGetBurnChipLog(log_buf);

    //烧录中
    if(xSysDataJudgeBurnResultState(BURN_STATE_BUSY))
    {
       
        run_state = RUN_STATUS_BUSY; 
        lv_label_set_text(screen_burn.label_burn_result,"#D4FE01  烧录中");   
        lv_obj_set_style_bg_color(screen_burn.led, lv_color_hex(0xff0080), LV_PART_MAIN);
        lv_led_on(screen_burn.led);  
        lv_obj_set_style_text_color(screen_burn.label_log, lv_color_hex(0xff0080), 0);

    }
    //烧录失败
    else if(xSysDataJudgeBurnResultState(BURN_STATE_ERROR))
    {
        run_state = RUN_STATUS_ERROR;
        vDisplayModuleDisBurnResult(run_state,"烧录失败");
        lv_obj_align(screen_burn.label_burn_result, LV_ALIGN_TOP_LEFT, 210, 350);    
        lv_obj_set_style_bg_color(screen_burn.led, lv_color_hex(0xff0000), LV_PART_MAIN);
        lv_led_on(screen_burn.led);
        lv_obj_set_style_text_color(screen_burn.label_log, lv_color_hex(0xff0000), 0);
    }
    //烧录成功
    else if(xSysDataJudgeBurnResultState(BURN_STATE_SUCCESS))
    {
        run_state = RUN_STATUS_SUCCESS;
        vDisplayModuleDisBurnResult(run_state,"烧录成功");
        lv_obj_align(screen_burn.label_burn_result, LV_ALIGN_TOP_LEFT, 210, 350);    
        lv_obj_set_style_bg_color(screen_burn.led, lv_color_hex(0x00ff00), LV_PART_MAIN);
        lv_obj_set_style_text_color(screen_burn.label_log, lv_color_hex(0x00ff00), 0);
    }

    
    vDisplayModuleDisLicense(run_state,read_licesne_buf);
    vDisplayModuleDisLog(run_state,log_buf);

    vDisplayModuleDisTotalData(run_state,totalcount);
	vDisplayModuleDisSurplusData(run_state,remaincount);
	vDisplayModuleDisAlreadyData(run_state,alreadyusedcount);
    vDisplayModuleDisTriggerNums(run_state,trigger_nums);
}




//初始化界面
void vDisplayModuleInit(void)
{
    prvDisplayInitInfo();
    prvDisplayWifiModuleInit();
    prvDisplayBurnInterface();
    prvDisplayIpcIot();
}


//显示界面
void vDisplayModuleInterface(void)
{   
    static DISPLAY_INTERFACE_NUMBER dis_num = DISPLAY_INIT_NON; 
    if(updata_sign == 0)
    {  
       return;
    }
    dis_num = xSysDataGetDisNum(); 
    switch (dis_num)
    {
        //初始化开始界面
        case DISPLAY_INIT_INFO:
        {
            lv_scr_load(screen_info.screen);
        }
        break;
        //wifi模块界面(一般用于中间过渡)
        case DISPLAY_WIFI_INFO:
        {
            lv_scr_load(screen_wifi.screen);
        }
        break;
        //显示烧录的信息
        case DISPLAY_BURN_INFO:
        {  
            vDisplayModuleDisBurnDataFromState();
            lv_scr_load(guider_ui.screen);
        }
        break;
        default:
            break;
    }
    updata_sign = 0;
}



