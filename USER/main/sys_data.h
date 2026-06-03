#ifndef __SYS_DATA_H__
#define __SYS_DATA_H__
#include "stdint.h"
#include "tool_config.h"

#define space_progress 0

#ifndef RESULT_SUCCESS
#define RESULT_SUCCESS   (0)
#endif

#ifndef RESULT_ERROR
#define RESULT_ERROR     (1)
#endif

#ifndef RESULT_OTHER
#define RESULT_OTHER     (2)
#endif

//表示现在支持烧录的芯片
typedef enum _BURNER_SUPPORT_CHIP_
{
	NOW_BURN_CHIP_BL602  = 1, 
  NOW_BURN_CHIP_ESP32C3 ,	   	
	NOW_BURN_CHIP_BL702 , 	
	NOW_BURN_CHIP_FLASH ,
	NOW_BURN_CHIP_AB2036A ,
	NOW_BURN_CHIP_CP601A ,
	NOW_BURN_CHIP_CP6018 ,
}BURN_SUPPORT_CHIP;




typedef enum _DISPLAY_INTERFACE_NUMBER_
{
	DISPLAY_INIT_NON  = 0, 
    DISPLAY_INIT_INFO ,	   	 	//显示初始化FLASH的烧录界面
	DISPLAY_WIFI_INFO , 		//显示wifi的初始化界面
    DISPLAY_BURN_INFO ,         //显示烧录的界面
	DISPLAY_END
}DISPLAY_INTERFACE_NUMBER;




typedef enum _BURN_MODE_
{
    MODE_LOCAL  = 1,			//本地模式/单机模式
    MODE_IOT,                   //联网模式	
	MODE_OTA,                   //OTA模式
	MODE_IOT_THREE,             //第三方烧录器  
	MODE_END
}BURN_MODE;

typedef enum _BURN_INFO_SIGN_
{
    NEED_BURN_FIR_SIGN  = 1,		     //固件
	NEED_BURN_P2P_SIGN,   				 //P2P数据
	NEED_BURN_LICENSE_SIGN,				 //licesne数据
    NEED_BURN_ROLLING_CODE_SIGN,         //滚吗之类的东西   
    NEED_BURN_SIGN_END,       
}BURN_INFO_SIGN;

typedef enum _BURN_RUN_STATUS_
{
    RUN_STATUS_SUCCESS  = 1,
    RUN_STATUS_ERROR    = 2,
    RUN_STATUS_BUSY     = 3,
}BURN_RUN_STATUS;



typedef enum _WRITE_LICENSE_SIGN_
{
 	NO_NEED_WRITE_LICENSE = 0XA0,
	NEED_WRITE_LICENSE_MODE_LOCAL = 0X50,
	NEED_WRITE_LICENSE_MODE_IOT = 0X55,   
}WRITE_LICENSE_SIGN;



typedef enum _W25Q_FLASH_ID_
{
    FLASH_ID_BURN  = 1,
    FLASH_ID_DATA  = 2,
    FLASH_ID_OTHER = 3,
}W25Q_FLASH_ID;



typedef enum _SYS_DISPLAY_EVENT_
{
    INIT_READ_FIR_ERROR = 1,
	INIT_READ_DATA_ERROR  ,

	INIT_CHECK_FIR_ERROR  ,
	INIT_CHECK_DATA_ERROR ,
}SYS_DISPLAY_EVENT;


//burn_sign 的前面4个字节用来表示烧录状态
#define BURN_SIGN_RESULT_POSITION    ((uint32_t)0xf0000000)



typedef enum _BURN_FIR_SIGN_
{
	BURN_FIR_SIGN_NON			    = 0,  // 空闲事件
    BURN_FIR_SIGN_BOOTLOAD_SYNC  	   ,  // 判断是否同步成功
    BURN_FIR_SIGN_GET_CHIP_INFO 	   ,  // 判断是否获取芯片INFO 成功
    BURN_FIR_SIGN_SET_BOOTLOAD_HEADER  ,  // 判断是否配置BootLoader header
	BURN_FIR_SIGN_SET_SEGMENT_HEADER   ,  // 判断是否配置segment header
	BURN_FIR_SIGN_WRITE_SEGMENT_DATA   ,  // 判断是否完成segment data 烧录
	BURN_FIR_SIGN_CHECK_CHIP_IMAGE     ,  // 判断是否完成chip image
	BURN_FIR_SIGN_RUN_IMAGE  		   ,  // 是否运行image
	BURN_FIR_SIGN_EFLASH_SYNC  		   ,  // 烧录EFLASH 阶段
	BURN_FIR_SIGN_ERASE_EFLASH		   ,  // 擦除FLASH 是否完成
	BURN_FIR_SIGN_PROG_EFLASH_DATA	   ,  // 是否完成EFLASH 烧录
	BURN_FIR_SIGN_PROG_EFLASH_CHECK	   ,  // 是否完成EFLASH 校验
	BURN_FIR_SIGN_PROG_SHA256_CHECK    ,  // 是否完成SHA256 校验

	FLASH_BURN_FIR_SIGN_STEP_ONE			,
	FLASH_BURN_FIR_SIGN_STEP_TWO			,
	FLASH_BURN_FIR_SIGN_STEP_THREE			,
	FLASH_BURN_FIR_SIGN_STEP_FOUR			,
	
	BURN_LICENSE_READY_START		   , //烧录数据前准备
	BURN_LICENSE_START_READ_FIR        , //烧录之前读取FIR
	BURN_LICENSE_START_READ_PCBA       , //烧录之前读取PCBA
	BURN_LICENSE_START_READ_CHIPID     , //烧录之前读取PCBA
	BURN_LICENSE_START_READ_LICENSE    , //烧录之前读取license
	BURN_LICENSE_START_GET_LICENSE	   , //获取license数据 云端或者是本地
	BURN_LICENSE_START_WRITE_LICENSE   , //烧录之前读取license
	BURN_LICENSE_UPLOAD_LICENSE_STATE  , //上传烧录的结果

	BURN_EVENT_END_NUM  			   , //用来判断进度的玩意

	BURN_STATE_START,					 //开始烧录
	BURN_STATE_BUSY,					 //烧录中
	BURN_STATE_ERROR,					 //烧录失败
	BURN_STATE_SUCCESS,					 //烧录成功
}BURN_FIR_SIGN;




//限制任务的调度时间
typedef enum 
{
	BURN_SCH_TIME,        //烧录任务
	IOT_SCH_TIME,         //云端任务
	DISPLAY_SCH_TIME,     //显示任务
    IPC_SCH_TIME,         //上位机任务
}SYS_TASK_SCHEDULE_TIME;




typedef struct _BURN_FIR_
{
	uint8_t upgrade_start;
	uint8_t read_start;
	uint8_t upgrade_flash_erase;
	uint8_t res;
	uint16_t upgrade_pkt_count;				// 升级文件包计数
	uint16_t upgrade_pkt_index;				// 当前升级文件包计数
	
	uint32_t upgrade_file_len;				// 升级文件长度
	uint32_t read_upgrade_file_len;			// 升级过程中记录文件长度
	uint32_t upgrade_check_sum;				// 升级文件异或和校验
	uint32_t actual_file_len;				// 实际文件长度

	uint8_t receive_checksum;               // 接收的校验和
	uint8_t fir_check_sign;					// 数据写入标志位 0x50  需要写入，0xA0 无需写入
	uint8_t soft_uart_flag;					// 串口选择，0x51 8285 uart0 stm32 uart1 
											// 0xA1 8285 uart1 stm32 uart2										
	uint8_t file_des_sha256[64];			// 文件描述信息
	uint8_t file_des_len;					// 文件信息描述长度
	uint8_t file_des_info[150];				// 文件描述信息
}BURN_FIR;




// burn 升级文件结构体
typedef struct  _BURNFILE_FLASH_BURN_INFO_LOAD_ST_
{
	uint32_t check_start;	
	uint32_t upgrade_file_len;				// 文件长度
	uint32_t upgrade_check_sum;				// 校验值 
	uint32_t actual_file_len;				// 实际文件长度	
	uint8_t fir_check_sign;					// 数据写入标志位 0x50  需要写入，0xA0 无需写入
	uint8_t soft_uart_flag;					// 串口选择，0x51 8285 uart0 stm32 uart1 0xA1 8285 uart1 stm32 uart2
	uint8_t res1;
	uint8_t res2;
	uint8_t file_des_sha256[64];			// 文件SHA256
	uint8_t file_des_len;					// 文件信息描述长度
	uint8_t file_des_info[150];				// 文件描述信息
	uint32_t check_end;
}BURNFILE_FLASH_BURN_INFO_LOAD;



typedef struct  _DATAFILE_FLASH_BURN_INFO_LOAD_ST_
{
	uint32_t	check_start;

	uint32_t	upgrade_file_len;			 // 文件长度
	uint32_t	upgrade_check_sum;			 // 校验值
	uint8_t     file_des_info[64];			 // 文件描述信息

	uint32_t    check_end;
}DATAFILE_FLASH_BURN_INFO_LOAD;




typedef struct  _BURN_TOOL_SAVE_INFO_
{
	uint32_t			 check_start;

	uint8_t				 burn_chip_name[33]; 		 //芯片名字
	uint16_t    		 burn_info_sign;             //主要用来表示烧录的形式  按位或上 _BURN_INFO_SIGN_ 表示功能
	BURN_MODE  			 burn_mode;  			     //烧录的模式为 0：联网模式  1： 本地单机模式  2： OTA模式
	BURN_SUPPORT_CHIP  	 burn_support_chip;          //芯片支持的类型
	uint32_t    		 check_end;
}BURN_TOOL_SAVE_INFO;



typedef struct  _IOT_INFO_LOAD_ST_
{
	uint32_t check_start;	

	uint32_t bearer_len;					// 许可证的长度
	uint32_t bearer_check_sum;				// 许可证的长度
	uint8_t  bearer_buf[256];				// 许可证的内容
	uint8_t  order_buf[32];					// 工单号
	uint8_t  burner_buf[32];				// 烧录器的编号		
	uint8_t  log_buf[256];					// 工单的信息  一般指日期吧
	
	uint32_t check_end;
}IOT_INFO_LOAD;



// 数据文件结构体 96 B
typedef struct  _DEVICE_BURN_DATA_INFO_ST_
{
	uint8_t chip_id[16];						// 设备的chip id
	uint32_t unix_time;							// unix 时间戳
	uint8_t used_enable;						// 是否使用	 
	uint8_t device_id[5];						// 设备序列号
	uint8_t res_u8_1;
	uint8_t res_u8_2;							// 模块名称长度
	uint8_t device_mode[32];					// 模块名称
	uint8_t factory_apikey[16];					// api key
	uint8_t sta_mac[6];							// sta 模式下的mac
	uint8_t sap_mac[6];							// AP 模式下的mac
	uint32_t license_uiid;						// license uiid 
	uint32_t res_u32_1;							// 保留
}DEVICE_BURN_DATA_INFO;
// 数据文件结构体 96 B
typedef struct  _PAGE_DATA_BURN_INFO_ST_
{
	DEVICE_BURN_DATA_INFO	burn_data_info[42];	// 写入设备的数据区	
	uint8_t	buf[64];
}PAGE_DATA_BURN_INFO;



extern IOT_INFO_LOAD		 			  iot_load_info;
extern BURNFILE_FLASH_BURN_INFO_LOAD	  burn_load_info;
extern DATAFILE_FLASH_BURN_INFO_LOAD	  data_load_info;
extern BURN_TOOL_SAVE_INFO				  burn_tool_self_save_info;
extern PAGE_DATA_BURN_INFO  			  g_page_data_burn;
extern BURN_FIR  s_burn_fir;
extern BURN_FIR  s_burn_license;
extern volatile DISPLAY_INTERFACE_NUMBER   display_interface_number;


//系统时间
void xSysDataRecordSysTime(void);
uint32_t vSysDataGetSysTime(void);




//显示界面
DISPLAY_INTERFACE_NUMBER xSysDataGetDisNum(void);
void vSysDataSetDisNum(DISPLAY_INTERFACE_NUMBER num);

//芯片ID
uint32_t xSysDataGetChipId(void);
void vSysDataSetChipId(uint32_t id);

//烧录标志
WRITE_LICENSE_SIGN xSysDataGetDataBurnFlag(void);
void vSysDataSetDataBurnFlag(WRITE_LICENSE_SIGN fir_check_sign);


uint32_t xSysDataGetLicenseRecordNowUsed(void);
uint32_t xSysDataGetLicenseTotalCount(void);
uint32_t xSysDataGetLicenseAlreadyUsedCount(void);
uint32_t xSysDataGetOrderDataRemainCount(void);

void vSysDataSetLicenseRecordNowUsed(uint32_t now_used);
void vSysDataSetLicenseTotalCount(uint32_t total_count);
void vSysDataSetLicenseAlreadyUsedCount(uint32_t already_used_count);
void xSysDataSetOrderDataRemainCount(uint32_t remain_count);


//烧录事件
uint32_t xSysDataJudgeBurnEvent(BURN_FIR_SIGN input_sign);
void vSysDataSetBurnEvent(BURN_FIR_SIGN input_sign);
uint32_t vSysDataGetBurnEvent(void);

//烧录状态
uint32_t xSysDataJudgeBurnResultState(BURN_FIR_SIGN input_sign);
void vSysDataSetBurnResultState(BURN_FIR_SIGN input_sign);
uint32_t vSysDataGetBurnResultState(void);


void vSysDataResetBurnEvent(void);



//设置任务调度的时间
void vSysDataSetTaskScheduleTime(SYS_TASK_SCHEDULE_TIME task,uint32_t input_time);
//获取任务调度的时间
uint32_t vSysDataGetTaskScheduleTime(SYS_TASK_SCHEDULE_TIME task,uint16_t input_time);


//显示函数
void vSysDataSetDisPlayEvent(SYS_DISPLAY_EVENT event);
void vSysDataResetDisPlayEvent(SYS_DISPLAY_EVENT event);
uint32_t xSysDataGetDisPlayEvent(void);


//烧录时间相关
uint32_t xSysDataGetChipBurnTime(void);
void vSysDataResetChipBurnTime(void);
void vSysDataAddChipBurnTime(void);

//烧录开始进度条状态
void prvTestBurnBeginDisBarState(BURN_FIR_SIGN input_sign);
void prvTestFlashBurnBeginDisBarState(BURN_FIR_SIGN input_sign);

// iot 相关
void vSysDataIotSetUpdatOrderSign(void);
void vSysDataIotResetOrderSign(void);
uint8_t vSysDataIotGetUpdatOrderSign(void);


//这个主要是显示LICEN数据用的
void  vSysDataSetBurnChipLicnse(uint8_t *input_licesne);
void  vSysDataGetBurnChipLicnse(uint8_t *output_licesne);

//这个主要是显示LOG用的
void  vSysDataSetBurnChipLog(uint8_t *input_log);
void  vSysDataGetBurnChipLog(uint8_t *output_log);
void vSysDataAddBurnChipLog(uint8_t *input_log);
#endif

